#include "menu.h"
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include "menu_cofig.h"
#include "menu_input.h"
#include "oled\font.h"
#include "oled\oled_driver.h"
/* 引入 FreeRTOS 头文件 */
#include "FreeRTOS.h"
#include "task.h"
#include "timers.h"
#include "semphr.h"

/* 全局变量 */
static struct menu_base *g_menu_focus;   /* 当前所在 folder 指针 */
static TimerHandle_t ui_refresh_timer = NULL;

/* 线程间通信与状态同步 */
static SemaphoreHandle_t ui_wakeup_sem = NULL;
static volatile uint8_t ui_dirty = 0;    /* 替代 atomic_t */

const float menu_step_values_f[MENU_STEP_COUNT_FLOAT] = { 0.01f, 0.1f, 1.0f, 5.0f, 10.0f, 50.f, 100.0f };
const int32_t menu_step_values_s32[MENU_STEP_COUNT_S32] = { 1, 5, 10 , 20, 50,100 ,500,1000};

static const char * const menu_kind_symbols[] = {
    [MENU_KIND_FOLDER]      = "[+]",
    [MENU_KIND_LEAF_PLAIN]  = " > ",
    [MENU_KIND_LEAF_NUM]    = "[#]",
};

static bool is_editing = false;

/* ========================= FreeRTOS 适配层 ========================= */

/* 唤醒 UI 线程 */
void ui_invalidate(void)
{
    taskENTER_CRITICAL();
    ui_dirty = 1;
    taskEXIT_CRITICAL();
    
    if (ui_wakeup_sem != NULL) {
        xSemaphoreGive(ui_wakeup_sem); /* 释放二值信号量唤醒任务 */
    }
}

/* 定时器回调 (运行在 Tmr Svc 任务中) */
static inline void ui_refresh_timer_cb(TimerHandle_t xTimer)
{
    ui_invalidate();  /* 唤醒 UI 线程 */
}


/* ===========================  初始化结点函数 =========================*/
/* 注：为了节省篇幅，这部分逻辑保持原样，只删除了不需要的注释 */

int menu_folder_init(struct menu_folder *node,
	struct menu_folder *parent_folder,
	const char* name)
{
        if (!node || !name)
                return -EINVAL;
	
        struct menu_base *base = &node->base;

        base->kind = MENU_KIND_FOLDER;
        base->name = name;
        base->parent = &parent_folder->base;
        sys_dnode_init(&base->node);
        sys_dlist_init(&node->children);
        node->sel = NULL;
        node->view_offset = 0;

        /* 父节点非空，把当前的folder挂载到父节点的children链表 */

        if (parent_folder != NULL) {

                sys_dlist_append(&parent_folder->children, &base->node);

                //若是parent_folder->sel没有初始化，则让sel指向当前base
                if (!parent_folder->sel)
                        parent_folder->sel = base;
        }

        return 0;
}


int menu_leaf_plain_init(struct menu_leaf_plain *node,
        struct menu_folder *parent_folder,
        const char *name,
        menu_draw draw,bool is_live)
{
        struct menu_base *base = &node->base;

        if(!node || !name || !parent_folder)
                return -EINVAL;

        base->kind = MENU_KIND_LEAF_PLAIN;
        base->name = name;
        base->parent = &parent_folder->base;
        sys_dnode_init(&base->node);

        node->draw = draw;
	node->live_fresh = is_live;
	
        if (!parent_folder->sel)
                parent_folder->sel = base;
        
        sys_dlist_append(&parent_folder->children, &base->node);

        return 0;
}


static int menu_leaf_numeric_init(struct menu_leaf_numeric *node,
			    struct menu_folder *parent_folder,
			    const char *name,
			    menu_draw draw,enum menu_data_type dtype)
{
        struct menu_base *base = &node->base;

        if (!node)
                return -EINVAL;
        
        base->kind = MENU_KIND_LEAF_NUM;
        base->name = name;
        base->parent = &parent_folder->base;

        sys_dnode_init(&base->node);      //dnode 有什么区别？

        node->draw = draw;
        node->dtype = dtype ;
        node->data_min = 0.0f;
        node->data_max = 0.0f;
        node->limit_en = false;


        if (!parent_folder->sel)
                parent_folder->sel = base;        
        sys_dlist_append(&parent_folder->children, &base->node);
        
        return 0;
        
}


int menu_leaf_numeric_s32_init(struct menu_leaf_numeric *node,
				struct menu_folder *parent,
				const char *name, 
				menu_draw draw, 
				int32_t data_defalut, 
				menu_set_s32 set, 
				menu_get_s32 get)
{
        int ret;

        ret = menu_leaf_numeric_init(node, parent, name, draw, DATA_TYPE_S32);

        if(ret != 0)
                return ret;
        
        node->data.s32 = data_defalut;        
	node->accessor.s32.set = set;
	node->accessor.s32.get = get;
	return 0;
}




int menu_leaf_numeric_float_init(struct menu_leaf_numeric *node,
                                struct menu_folder *parent_folder,
                                const char *name,
                                menu_draw draw,
				float data_defalut,
				menu_set_f set,
				menu_get_f get)
{


        int ret;

        ret = menu_leaf_numeric_init(node, parent_folder, name, draw, DATA_TYPE_FLOAT);

        if(ret != 0)    
                return ret;
        
        node->data.f = data_defalut;        
        
	node->accessor.f.set = set;
	node->accessor.f.get = get;
	return 0;

}

/* ===========================  驱动初始化与焦点设置 =========================*/
int menu_set_focus(struct menu_folder *root)
{
    if(!root)
        return -EINVAL;
        
    CHECKIF(g_menu_focus)
        return -EEXIST;
        
    g_menu_focus = &root->base;

    /* 创建二值信号量 */
    if (ui_wakeup_sem == NULL) {
        ui_wakeup_sem = xSemaphoreCreateBinary();
    }

    /* 创建刷新定时器 (33ms) */
    if (ui_refresh_timer == NULL) {
        ui_refresh_timer = xTimerCreate("ui_ref", pdMS_TO_TICKS(33), pdTRUE, NULL, ui_refresh_timer_cb);
    }

	
    return 0;
}

/* ===========================  FOLDER 操作函数 =========================*/
static void menu_folder_draw_path(struct menu_folder *folder)
{
    if(!folder) return;
	
    struct menu_base *stack[MENU_PATH_DEPTH_MAX];
    uint8_t depth = 0;
    struct menu_base *base = &folder->base;

    while (base && depth < ARRAY_SIZE(stack)) {
        stack[depth++] = base;
        base = base->parent;
    }

    char buf[MENU_PATH_BUF_LEN];
    uint8_t len = 0;

    for (int i = depth - 1; i >= 0; i--) {
        if (len > 0 && len < ARRAY_SIZE(buf) - 1)
            buf[len++] = '/';
        const char *p = stack[i]->name;
        while (p && *p && len < ARRAY_SIZE(buf) - 1)
            buf[len++] = *p++;
    }
    buf[len] = '\0';
    oled_print_str(0, MENU_PATH_Y, buf, NULL, NULL, MENU_PATH_FONT);
}

void menu_folder_sel_next(struct menu_folder* folder)
{
    if(!folder) return;
    sys_dnode_t *dnode;

    if(folder->sel == NULL){
        dnode = sys_dlist_peek_head(&folder->children);
        if(dnode) folder->sel = MENU_FROM_NODE(dnode, folder->sel);
        return;	
    }
    
    dnode = sys_dlist_peek_next(&folder->children, &folder->sel->node);
    if(!dnode) dnode = sys_dlist_peek_head(&folder->children);
    if(dnode) folder->sel = MENU_FROM_NODE(dnode, folder->sel);                            
}

void menu_folder_sel_prev(struct menu_folder *folder)
{
    if(!folder) return;
    sys_dnode_t *dnode;

    if (folder->sel == NULL) {
        dnode = sys_dlist_peek_tail(&folder->children);
        if(dnode) folder->sel = MENU_FROM_NODE(dnode, folder->sel);       
        return; 
    }

    dnode = sys_dlist_peek_prev(&folder->children, &folder->sel->node);
    if(!dnode) dnode = sys_dlist_peek_tail(&folder->children);
    if(dnode) folder->sel = MENU_FROM_NODE(dnode, folder->sel);       		
}

static void menu_folder_update_view_offset(struct menu_folder *folder)
{
    uint8_t idx = 0;
    struct menu_base *child = NULL;

    SYS_DLIST_FOR_EACH_CONTAINER(&folder->children, child, node){
        if (child == folder->sel) break;
        idx++;
    }

    if(child == NULL) return;

    if (idx < folder->view_offset)
        folder->view_offset = idx;
    else if (idx >= folder->view_offset + MENU_LIST_MAX)
        folder->view_offset = idx - MENU_LIST_MAX + 1;
}

static inline void menu_draw_item(int16_t y, struct menu_base *child, bool selected)
{
    oled_print_str(0, y, selected ? ">> " : "   ", menu_kind_symbols[child->kind], child->name, MENU_LIST_FONT);
}

void menu_folder_draw(struct menu_folder *folder)
{
    if(!folder) return;

    menu_folder_draw_path(folder);
    menu_folder_update_view_offset(folder);

    uint8_t idx = 0;
    uint8_t line = 0;

    sys_dnode_t *dnode = sys_dlist_peek_head(&folder->children);
    while (dnode) {
        if (idx >= folder->view_offset) {
            struct menu_base *child = MENU_FROM_NODE(dnode, child);
            menu_draw_item(line * MENU_LIST_H + MENU_LIST_Y, child, child == folder->sel);
            line++;
            if (line >= MENU_LIST_MAX) break;                        
        }
        idx++;
        dnode = sys_dlist_peek_next(&folder->children, dnode);
    }
}


/* ============================ 渲染与交互函数 ================================= */

void menu_render(void)
{
    if(!g_menu_focus) return;
    oled_clear();

    if (g_menu_focus->kind == MENU_KIND_FOLDER) {
        menu_folder_draw(TO_FOLDER(g_menu_focus));
    } else if (g_menu_focus->kind == MENU_KIND_LEAF_PLAIN) {
        struct menu_leaf_plain *leaf = TO_PLAIN(g_menu_focus);
        oled_show_str(0, MENU_PATH_Y, g_menu_focus->name, MENU_PATH_FONT);
        if(leaf && leaf->draw) leaf->draw();
    } else if (g_menu_focus->kind == MENU_KIND_LEAF_NUM){
        struct menu_leaf_numeric *num = TO_NUMERIC(g_menu_focus);

        if(num->dtype == DATA_TYPE_S32)	{
            oled_show_str(0, MENU_PATH_Y, g_menu_focus->name, MENU_PATH_FONT);
            oled_print_int(64, 40, "a:", num->accessor.s32.get(), NULL, MENU_LIST_FONT);
            oled_print_int(64, 48, "s:", num->data.s32, NULL, MENU_LIST_FONT);
            oled_print_int(64, 56, is_editing ? "[ED] " : "[NO] ", menu_step_values_s32[num->step_idx], NULL, MENU_LIST_FONT);
        } else {
            uint8_t demmicl = menu_step_values_f[num->step_idx] > 0.5f ? 0 : 2;
            oled_show_str(0, MENU_PATH_Y, g_menu_focus->name, MENU_PATH_FONT);
            oled_print_float(64, 40, "a:", num->accessor.f.get(), 2, NULL, MENU_LIST_FONT);
            oled_print_float(64, 48, "f:", num->data.f, 2, NULL, MENU_LIST_FONT);
            oled_print_float(64, 56, is_editing ? "[ED] " : "[NO] ", menu_step_values_f[num->step_idx], demmicl, NULL, MENU_LIST_FONT);
        }

        if(num->draw) num->draw();  
    } 
    oled_update();
}

void menu_enter(struct menu_base **focus)
{
    if(!*focus || (*focus)->kind != MENU_KIND_FOLDER) return;
    struct menu_folder *folder = TO_FOLDER(*focus);
    if(!folder->sel) return;

    if(folder->sel->kind == MENU_KIND_LEAF_PLAIN && TO_PLAIN(folder->sel)->live_fresh){
        if (ui_refresh_timer != NULL) {
            xTimerStart(ui_refresh_timer, 0); /* 启动定时器 */
        }
    }
    *focus = folder->sel;
}

void menu_back(void)
{
    if(!g_menu_focus || !g_menu_focus->parent) return;
		
    if(g_menu_focus->kind == MENU_KIND_LEAF_PLAIN && TO_PLAIN(g_menu_focus)->live_fresh) {
        if (ui_refresh_timer != NULL) {
            xTimerStop(ui_refresh_timer, 0); /* 停止定时器 */
        }
    }
    g_menu_focus = g_menu_focus->parent;
}

void menu_input_prev(struct menu_base *focus)
{
    if (!focus) return;

    if (focus->kind == MENU_KIND_FOLDER) {
        menu_folder_sel_prev(TO_FOLDER(focus));
    } else if (focus->kind == MENU_KIND_LEAF_NUM && is_editing) {
        struct menu_leaf_numeric *num = TO_NUMERIC(focus);
        if (num->dtype == DATA_TYPE_FLOAT) {
            	num->data.f += menu_step_values_f[num->step_idx];
            	if (num->limit_en) num->data.f = MIN(num->data.f, num->data_max);
        } else if (num->dtype == DATA_TYPE_S32) {
            	num->data.s32 += menu_step_values_s32[num->step_idx];
            	if (num->limit_en) num->data.s32 = MIN(num->data.s32, (int32_t)num->data_max);
        }
    }
}

void menu_input_next(struct menu_base *focus)
{
    if (!focus) return;

    if (focus->kind == MENU_KIND_FOLDER) {
        menu_folder_sel_next(TO_FOLDER(focus));
    } else if (focus->kind == MENU_KIND_LEAF_NUM && is_editing) {
        struct menu_leaf_numeric *num = TO_NUMERIC(focus);
        if (num->dtype == DATA_TYPE_FLOAT) {
            	num->data.f -= menu_step_values_f[num->step_idx];
            	if (num->limit_en) num->data.f = MAX(num->data.f, num->data_min);
        } else if (num->dtype == DATA_TYPE_S32) {
            	num->data.s32 -= menu_step_values_s32[num->step_idx];
            	if (num->limit_en) num->data.s32 = MAX(num->data.s32, (int32_t)num->data_min);
        }
    }
}

static void menu_action_linux(enum menu_action_e action)
{
    if (!g_menu_focus) return;
    struct menu_leaf_numeric *num = NULL;

    if (g_menu_focus->kind == MENU_KIND_LEAF_NUM) {
        num = TO_NUMERIC(g_menu_focus);
    }

    switch (action) {
    case MENU_ACTION_UP:
        menu_input_prev(g_menu_focus);
        break;
    case MENU_ACTION_DOWN:
        menu_input_next(g_menu_focus);
        break;
    case MENU_ACTION_ENTER: {
        if (num) {
            is_editing = !is_editing;
        } else {
            menu_enter(&g_menu_focus);
        }
        break;
    }
    case MENU_ACTION_BACK_em: {
        if (num && is_editing) {
            is_editing = false;
        } else {
            menu_back();
        }
        break;
    }
    case MENU_ACTION_TOGGLE:
        break;
    case MENU_ACTION_SAVE_DATA: {
        if (!num) break;
        if (num->dtype == DATA_TYPE_S32) 
            num->accessor.s32.set(num->data.s32);
        else if (num->dtype == DATA_TYPE_FLOAT) 
            num->accessor.f.set(num->data.f);
        break;
    }
    case MENU_ACTION_STEP_INC: {
        if (!num) break;
        if (num->dtype == DATA_TYPE_S32) 
            num->step_idx = (num->step_idx + 1) % ARRAY_SIZE(menu_step_values_s32);
        else if (num->dtype == DATA_TYPE_FLOAT) 
            num->step_idx = (num->step_idx + 1) % ARRAY_SIZE(menu_step_values_f);
        break;
    }
    case MENU_ACTION_STEP_DEC: {
        if (!num) break;
        if (num->dtype == DATA_TYPE_S32) 
            num->step_idx = (num->step_idx + ARRAY_SIZE(menu_step_values_s32) - 1) % ARRAY_SIZE(menu_step_values_s32);
        else if (num->dtype == DATA_TYPE_FLOAT) 
            num->step_idx = (num->step_idx + ARRAY_SIZE(menu_step_values_f) - 1) % ARRAY_SIZE(menu_step_values_f);
        break;
    }
    default:
        break;
    }
    ui_invalidate();
}

MENU_INPUT_INITCALL(menu_action_linux);

void ui_render_run(void)
{
	while (1) {
		if (xSemaphoreTake(ui_wakeup_sem, portMAX_DELAY) == pdTRUE) {
			if (!ui_dirty)
				continue;
		
			/* 先清标志再画，绘制期间新脏不丢失 */
			taskENTER_CRITICAL();
			ui_dirty = 0;
			taskEXIT_CRITICAL();
		
			menu_render();  /* 菜单渲染 */
		}
	}
}


