#include "menu_tree.h"
#include "menu.h"
#include <stdbool.h>
#include <stdint.h>
#include <string.h>
#include "event.h"
#include "driver_registry.h"
#include "oled/oled_driver.h"

static float test_f;
static int32_t test_s32;

void oled_draw(void)
{

}

void oled_draw_test_f(void)
{
        // oled_print_float(0, 20, "actual:",test_f, 3,NULL,OLED_6X8);
}

void oled_draw_senosr(void)
{
        // struct imu_data_t data;

	// extern uint32_t s_count16;
	// oled_print_int(0,18,"s_count", s_count16,NULL,OLED_6X8);

	
	
	
        // imu_get_data(&data, SENSOR_CHAN_ACCEL_XYZ);
        
        // oled_print_float(0, 10, "ax:", data.x_f,3, NULL,OLED_6X8);
        // oled_print_float(64, 10,"ay:", data.y_f,3, NULL,OLED_6X8);
        // oled_print_float(0, 18, "az:", data.z_f,3, NULL,OLED_6X8);
        
        // imu_get_data(&data, SENSOR_CHAN_GYRO_XYZ);
        // oled_print_float(64, 18, "gx:", data.x_f,3, NULL,OLED_6X8);
        // oled_print_float(0, 26, "gy:", data.y_f,3, NULL,OLED_6X8);
        // oled_print_float(64, 26, "gz:", data.z_f,3, NULL,OLED_6X8);
}



float test_f_get(void)
{
        return test_f;
}

void test_f_set(float data)
{
        test_f = data;
}

int32_t test_s32_get(void)
{
        return test_s32;
}

void test_s32_set(int32_t data)
{
        test_s32 = data;
}
static struct menu_folder main;
static struct menu_folder sensor;


static struct menu_leaf_plain lx_fused_data;
static struct menu_leaf_plain sbus_channel;
static struct menu_leaf_numeric leaf_C;
static struct menu_leaf_numeric leaf_D;
static struct menu_leaf_plain radar_spd;
static struct menu_leaf_plain leaf_F;
static struct menu_leaf_plain leaf_G;
static struct menu_leaf_plain leaf_H;
static struct menu_leaf_plain leaf_I;

void sbus_draw(void);
void lx_vel_dis_draw(void);
void radar_draw_spd(void);

void menu_tree_init(void)
{
        menu_folder_init(&main, NULL,"main");
        menu_folder_init(&sensor, &main,"sensor");
        menu_leaf_plain_init(&sbus_channel, &sensor, "sbus", sbus_draw,true);
        menu_leaf_plain_init(&lx_fused_data, &sensor, "vel,dis", lx_vel_dis_draw,true);
        menu_leaf_plain_init(&radar_spd, &sensor, "radar_spd", radar_draw_spd,true);

        menu_leaf_numeric_float_init(&leaf_C, &main, "C_data", oled_draw_test_f,1.0f,test_f_set,test_f_get);
        menu_leaf_numeric_s32_init(&leaf_D, &main, "C_s32",oled_draw , 10, test_s32_set , test_s32_get);
        menu_leaf_plain_init(&leaf_F, &main, "F_leaf", oled_draw,false);
        menu_leaf_plain_init(&leaf_G, &main, "G_leaf", oled_draw,false);
        menu_leaf_plain_init(&leaf_H, &main, "H_leaf", oled_draw,false);
        menu_leaf_plain_init(&leaf_I, &main, "I_leaf", oled_draw,false);
        
        menu_set_focus(&main);
        ui_invalidate();
}
DRIVER_INIT_2(menu_tree_init);

