#include "value_to_str.h"
#include "stdio.h"
#include <stdint.h>
#include "mesc.h"

int float_to_str_fast(char *buf, uint32_t buf_size, float value, uint8_t decimal_places)
{
    if (buf == NULL || buf_size < 2) return -1;

    // 1. 处理特殊浮点数 (防崩溃)
    if (IS_NAN(value)) {
        if (buf_size < 4) return -1;
        buf[0] = 'N'; buf[1] = 'a'; buf[2] = 'N'; buf[3] = '\0';
        return 3;
    }
    if (IS_INF(value)) {
        if (buf_size < 4) return -1;
        if (value < 0) { buf[0] = '-'; buf[1] = 'I'; buf[2] = 'N'; buf[3] = 'F'; buf[4] = '\0'; return 4; }
        else { buf[0] = 'I'; buf[1] = 'N'; buf[2] = 'F'; buf[3] = '\0'; return 3; }
    }

    // 2. 限制小数位数并计算缩放因子 (查表法，消灭循环)
    if (decimal_places > 6) decimal_places = 6;
    
    // 预计算 10 的幂，避免运行时循环乘法
    static const uint32_t pow10[] = {1, 10, 100, 1000, 10000, 100000, 1000000};
    uint32_t scale = pow10[decimal_places];

    // 3. 处理负数与极小值 Bug
    int is_negative = 0;
    if (value < 0.0f) {
        is_negative = 1;
        value = -value;
    }

    // 4. 核心转换：放大并四舍五入
    // 使用 double 进行中间计算，防止大数相乘时 float 精度丢失导致末位错误
    // 如果芯片完全不支持 double，请改回 float，但要警惕大数溢出
    uint64_t total = (uint64_t)((double)value * (double)scale + 0.5); 

    // 修复极小负数 Bug：如果四舍五入后变成了 0，则取消负号
    if (total == 0) {
        is_negative = 0;
    }

    uint32_t integer_part = (uint32_t)(total / scale);
    uint32_t fraction_part = (uint32_t)(total % scale);

    uint32_t pos = 0;

    // 写入负号
    if (is_negative) {
        if (pos >= buf_size - 1) return -1;
        buf[pos++] = '-';
    }

    // 5. 写入整数部分 (使用 do-while 优化 0 的情况，减少分支)
    char temp[10]; // 32位整数最大 4294967295，只需 10 字节
    int i = 0;
    
    if (integer_part == 0) {
        temp[i++] = '0';
    } else {
        while (integer_part > 0) {
            temp[i++] = '0' + (integer_part % 10);
            integer_part /= 10;
        }
    }

    if (pos + i >= buf_size) return -1;
    for (int j = i - 1; j >= 0; j--) {
        buf[pos++] = temp[j];
    }

    // 6. 写入小数部分 (消灭嵌套循环)
    if (decimal_places > 0) {
        if (pos >= buf_size - 1) return -1;
        buf[pos++] = '.';

        // 从高位向低位提取，每次除以 10 即可，无需重新算 divisor
        uint32_t divisor = scale / 10; 
        for (uint8_t j = 0; j < decimal_places; j++) {
            if (pos >= buf_size - 1) return -1;
            uint32_t digit = fraction_part / divisor;
            buf[pos++] = '0' + digit;
            fraction_part -= digit * divisor; // 等价于 fraction_part %= divisor，但减法通常更快
            divisor /= 10;
        }
    }

    buf[pos] = '\0';
    return (int)pos;
}


int int32_to_str_fast(char *buf, uint32_t buf_size, int32_t value)
{
    if (buf == NULL || buf_size < 2) {
        return -1;
    }

    uint32_t pos = 0;
    uint32_t uvalue; // 使用无符号整数进行数学运算，速度更快

    /* 1. 处理负数（巧妙化解 INT32_MIN 溢出危机） */
    if (value < 0) {
        if (pos >= buf_size - 1) return -1;
        buf[pos++] = '-';
        
        // 核心魔法：先强转为 uint32_t，再取负。
        // 对于 INT32_MIN (-2147483648)，强转后是 0x80000000，
        // 对其取负（0 - 0x80000000）在无符号运算下依然是 0x80000000 (即 2147483648)。
        // 完美避开了有符号整数取绝对值的溢出未定义行为！
        uvalue = 0U - (uint32_t)value; 
    } else {
        uvalue = (uint32_t)value;
    }

    /* 2. 提取各位数字（逆序存入临时数组） */
    char temp[10]; // 32位无符号整数最大 4294967295，最多 10 位
    int i = 0;

    if (uvalue == 0) {
        temp[i++] = '0';
    } else {
        while (uvalue > 0) {
            temp[i++] = '0' + (uvalue % 10);
            uvalue /= 10;
        }
    }

    /* 3. 检查缓冲区剩余空间 */
    if (pos + i >= buf_size) return -1;

    /* 4. 反转写入目标缓冲区 */
    for (int j = i - 1; j >= 0; j--) {
        buf[pos++] = temp[j];
    }

    buf[pos] = '\0';
    return (int)pos;
}


/**
 * @brief 从字符串中解析浮点数
 * @param str 输入字符串，例如 "kp:1.25" 或 "ki:0.01, kd:0.5"
 * @param array_pf 输出浮点数数组
 * @param arr_size_uc 数组最大容量
 * @return 成功解析的浮点数个数
 */
uint8_t str_to_float(const char *str, float *array_pf, uint8_t arr_size_uc)
{
    if (str == NULL || array_pf == NULL || arr_size_uc == 0) {
        return 0;
    }

    uint8_t count = 0;

    while (*str != '\0' && count < arr_size_uc)
    {
        /* 跳过非数字、非正负号、非小数点的字符 */
        while (*str != '\0' && *str != '-' && *str != '+' && *str != '.' && (*str < '0' || *str > '9')) {
            str++;
        }
        if (*str == '\0') break;

        /* 处理符号 */
        int32_t sign = 1;
        if (*str == '-') { sign = -1; str++; }
        else if (*str == '+') { str++; }

        /* 检查是否为有效数字开头 */
        if (*str < '0' || *str > '9') {
            /* 可能是单独的 '.'，跳过继续查找 */
            if (*str == '.') {
                str++;
            }
            continue;
        }

        /* 解析整数部分 */
        int32_t int_part = 0;
        while (*str >= '0' && *str <= '9') {
            int_part = int_part * 10 + (*str - '0');
            str++;
        }

        /* 解析小数部分 */
        float frac_part = 0.0f;
        float frac_divisor = 1.0f;
        if (*str == '.') {
            str++;
            while (*str >= '0' && *str <= '9') {
                frac_part = frac_part * 10.0f + (float)(*str - '0');
                frac_divisor *= 10.0f;
                str++;
            }
        }

        /* 组合结果 */
        float val = (float)int_part + (frac_part / frac_divisor);
        val *= (float)sign;

        array_pf[count++] = val;
    }

    return count;
}

uint8_t str_to_int16(const char *str, int16_t *array_ps, uint8_t arr_size_uc)
{
    if (str == NULL || array_ps == NULL || arr_size_uc == 0) {
        return 0;
    }

    uint8_t count = 0;
    
    while (*str != '\0' && count < arr_size_uc) 
    {

        while (*str != '\0' && *str != '-' && *str != '+' && (*str < '0' || *str > '9')) {
            str++;
        }
        if (*str == '\0') break;


        int32_t sign = 1;
        if (*str == '-') { sign = -1; str++; }
        else if (*str == '+') { str++; }


        if (*str < '0' || *str > '9') continue;

        int32_t val = 0;
        while (*str >= '0' && *str <= '9') {
            val = val * 10 + (*str - '0');
            str++;
        }
        val *= sign;

        if (val > INT16_MAX) val = INT16_MAX;       // 32767
        else if (val < INT16_MIN) val = INT16_MIN;  // -32768

        array_ps[count++] = (int16_t)val;
    }
    return count;
}