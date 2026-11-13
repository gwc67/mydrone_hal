#ifndef __MENU_COFIG_H
#define __MENU_COFIG_H

/* 路径显示的起始Y坐标 */
#ifndef MENU_PATH_Y
#define MENU_PATH_Y		0
#endif

#ifndef MENU_PATH_FONT
#define MENU_PATH_FONT		OLED_8X16
#endif

/* 菜单项目的初始Y坐标 */
#ifndef MENU_LIST_Y
#define MENU_LIST_Y		16
#endif

#ifndef MENU_LIST_FONT
#define MENU_LIST_FONT		OLED_6X8
#endif

#ifndef MENU_LIST_H
#define MENU_LIST_H		8
#endif

#ifndef MENU_LIST_MAX
#define MENU_LIST_MAX		6
#endif

#ifndef MENU_PATH_DEPTH_MAX
#define MENU_PATH_DEPTH_MAX	8
#endif

#ifndef MENU_PATH_BUF_LEN
#define MENU_PATH_BUF_LEN	16
#endif

#ifndef MENU_STEP_COUNT_FLOAT
#define MENU_STEP_COUNT_FLOAT   7
#endif

#ifndef MENU_STEP_COUNT_S32
#define MENU_STEP_COUNT_S32     8
#endif

// #ifndef MENU_LINE_H
// #define MENU_LINE_H             16
// #endif

// #ifndef MENU_LINE_MAX
// #define MENU_LINE_MAX           4 
// #endif



#endif /* _MENU_COFIG__H */