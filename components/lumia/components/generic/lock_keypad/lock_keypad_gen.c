/**
 * @file lock_keypad_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "lock_keypad_gen.h"
#include "../../../lumia.h"

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/***********************
 *  STATIC VARIABLES
 **********************/

/***********************
 *  STATIC PROTOTYPES
 **********************/

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * lock_keypad_create(lv_obj_t * parent)
{
    LV_TRACE_OBJ_CREATE("begin");

    static lv_style_t style_keypad;

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&style_keypad);

        lv_style_set_width(&style_keypad, 720);
        lv_style_set_height(&style_keypad, 518);
        lv_style_set_pad_all(&style_keypad, 24);
        lv_style_set_pad_row(&style_keypad, 10);
        lv_style_set_pad_column(&style_keypad, 24);
        lv_style_set_layout(&style_keypad, LV_LAYOUT_FLEX);
        lv_style_set_flex_flow(&style_keypad, LV_FLEX_FLOW_ROW_WRAP);

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    #if LUMIA_CHECK_COMPILE_TARGET(LUMIA_TARGET_ALL)
    if (lumia_check_target(LUMIA_TARGET_ALL)) {
        lv_obj_t * container_0 = container_create(parent);
        lv_obj_set_name_static(container_0, "lock_keypad_#");

        lv_obj_add_style(container_0, &style_keypad, 0);
        key_button_create(container_0, "1");

        key_button_create(container_0, "2");

        key_button_create(container_0, "3");

        key_button_create(container_0, "4");

        key_button_create(container_0, "5");

        key_button_create(container_0, "6");

        key_button_create(container_0, "7");

        key_button_create(container_0, "8");

        key_button_create(container_0, "9");

        lv_obj_t * key_button_9 = key_button_create(container_0, "");
        lv_obj_set_disabled(key_button_9, true);

        key_button_create(container_0, "0");

        lv_obj_t * key_button_11 = key_button_create(container_0, "");
        lv_obj_t * themed_image_0 = themed_image_create(key_button_11);
        lv_image_set_src(themed_image_0, icon_backspace);
        lv_obj_set_align(themed_image_0, LV_ALIGN_CENTER);

        the_root = container_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

