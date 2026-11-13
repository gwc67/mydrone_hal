#ifndef __MENU_H
#define __MENU_H


#include "dlist.h"
#include "mesc.h"
#include <stdint.h>



enum menu_kind {
	MENU_KIND_FOLDER,
	MENU_KIND_LEAF_PLAIN,
	MENU_KIND_LEAF_NUM,
};

enum menu_data_type {
	DATA_TYPE_S32,
	DATA_TYPE_FLOAT,
};

typedef int32_t (*menu_get_s32)(void);
typedef void    (*menu_set_s32)(int32_t val);
typedef float   (*menu_get_f)(void);
typedef void    (*menu_set_f)(float val);
typedef void    (*menu_draw)(void);

/* 保留parent的必要性，zephyr没有任何api函数可以反推node的parent主要 */
struct menu_base {
	enum menu_kind		kind;
	const char		*name;
	struct menu_base	*parent;    			
	sys_dnode_t		node;
};

struct menu_folder {
	struct menu_base base;
	struct menu_base *sel;  /* 当前选中子节点，替代cursor */
	sys_dlist_t children;
	uint8_t view_offset;	/* OLED 分页滚动偏移 */
};

struct menu_leaf_plain {
	struct menu_base base;
	menu_draw draw;
	bool live_fresh;
};

struct menu_leaf_numeric {
    struct menu_base base;

    menu_draw draw;
    enum menu_data_type dtype;

    union {
        int32_t s32;
        float   f;
    } data;

    float data_min;
    float data_max;

    union {
        struct {
            menu_get_s32 get;
            menu_set_s32 set;
        } s32;
        struct {
            menu_get_f get;
            menu_set_f set;
        } f;
    } accessor;

    uint8_t step_idx;
    bool limit_en;
};


#define TO_FOLDER(base_ptr) 	CONTAINER_OF(base_ptr, struct menu_folder, base)
#define TO_PLAIN(base_ptr)	CONTAINER_OF(base_ptr, struct menu_leaf_plain, base)
#define TO_NUMERIC(base_ptr)	CONTAINER_OF(base_ptr, struct menu_leaf_numeric, base)

#define MENU_FROM_NODE(dn, base_ptr)	SYS_DLIST_CONTAINER(dn, base_ptr, node)

int menu_folder_init(struct menu_folder *node,
	struct menu_folder *parent_folder,
	const char* name);

// int menu_leaf_plain_init(struct menu_leaf_plain *node,
// 			  struct menu_folder *parent_folder,
// 			  const char *name,
// 			  void (*draw)(struct menu_base *));

int menu_leaf_plain_init(struct menu_leaf_plain *node,
        struct menu_folder *parent_folder,
        const char *name,
        menu_draw draw,bool is_live);
			  
int menu_leaf_numeric_s32_init(struct menu_leaf_numeric *node,
				struct menu_folder *parent,
				const char *name, 
				menu_draw draw, 
				int32_t data_defalut, 
				menu_set_s32 set, 
				menu_get_s32 get);

int menu_leaf_numeric_float_init(struct menu_leaf_numeric *node,
                                struct menu_folder *parent_folder,
                                const char *name,
                                menu_draw draw,
				float data_defalut,
				menu_set_f set,
				menu_get_f get);


static inline void menu_leaf_numeric_set_range(struct menu_leaf_numeric *num,
					       float min,
					       float max)
{
	if (!num)
		return;

	num->data_min = min;
	num->data_max = max;
	num->limit_en = true;
}

int menu_set_focus(struct menu_folder *root);

void ui_invalidate(void);
void ui_render_run(void);
#endif /* __MENU_H */