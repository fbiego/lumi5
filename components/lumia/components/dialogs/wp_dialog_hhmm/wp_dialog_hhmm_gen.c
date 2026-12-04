/**
 * @file wp_dialog_hhmm_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "wp_dialog_hhmm_gen.h"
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

static lv_style_t * wp_dialog_hhmm_style_base_grey_ref; /* set in create(), read by a binding callback */
static lv_style_t * wp_dialog_hhmm_style_base_dark_ref; /* set in create(), read by a binding callback */
static void wp_dialog_hhmm_column_0_style_border_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void wp_dialog_hhmm_column_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void wp_dialog_hhmm_column_0_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * wp_dialog_hhmm_create(lv_obj_t * parent, const char * title, const char * text)
{
    LV_TRACE_OBJ_CREATE("begin");

    static lv_style_t style_base;

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&style_base);

        lv_style_set_width(&style_base, 500);
        lv_style_set_bg_opa(&style_base, 255);
        lv_style_set_pad_all(&style_base, 24);
        lv_style_set_border_width(&style_base, 2);

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    #if LUMIA_CHECK_COMPILE_TARGET(LUMIA_TARGET_ALL)
    if (lumia_check_target(LUMIA_TARGET_ALL)) {
        lv_obj_t * column_0 = column_create(parent);
        lv_obj_set_name_static(column_0, "wp_dialog_hhmm_#");
        lv_obj_set_align(column_0, LV_ALIGN_CENTER);
        lv_subject_add_observer_obj(sb_system_theme_color, wp_dialog_hhmm_column_0_style_border_color_binding_cb, column_0, NULL);

        lv_obj_add_style(column_0, &style_base_grey, 0);
        wp_dialog_hhmm_style_base_grey_ref = &style_base_grey;
        lv_subject_add_observer_obj(sb_system_theme, wp_dialog_hhmm_column_0_style_enabled_cb, column_0, NULL);
        lv_obj_add_style(column_0, &style_base_dark, 0);
        wp_dialog_hhmm_style_base_dark_ref = &style_base_dark;
        lv_subject_add_observer_obj(sb_system_theme, wp_dialog_hhmm_column_0_style_enabled_cb_2, column_0, NULL);
        lv_obj_add_style(column_0, &style_base, 0);
        lv_obj_t * wp_title_0 = wp_title_create(column_0);
        lv_obj_set_width(wp_title_0, lv_pct(100));
        lv_obj_set_style_text_align(wp_title_0, LV_TEXT_ALIGN_CENTER, 0);
        lv_label_set_text(wp_title_0, title);

        lv_obj_t * wp_text_0 = wp_text_create(column_0);
        lv_label_set_text(wp_text_0, text);

        lv_obj_t * row_0 = row_create(column_0);
        lv_obj_set_width(row_0, lv_pct(100));
        lv_obj_set_style_flex_main_place(row_0, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_flex_cross_place(row_0, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_t * hour_roller = wp_roller_create(row_0);
        lv_obj_set_name(hour_roller, "hour_roller");
        lv_roller_set_options(hour_roller, "00\n01\n02\n03\n04\n05\n06\n07\n08\n09\n10\n11\n12\n13\n14\n15\n16\n17\n18\n19\n20\n21\n22\n23", LV_ROLLER_MODE_NORMAL);

        lv_obj_t * wp_title_1 = wp_title_create(row_0);
        lv_label_set_text(wp_title_1, ":");
        lv_obj_set_width(wp_title_1, LV_SIZE_CONTENT);

        lv_obj_t * minute_roller = wp_roller_create(row_0);
        lv_obj_set_name(minute_roller, "minute_roller");
        lv_roller_set_options(minute_roller, "00\n01\n02\n03\n04\n05\n06\n07\n08\n09\n10\n11\n12\n13\n14\n15\n16\n17\n18\n19\n20\n21\n22\n23\n24\n25\n26\n27\n28\n29\n30\n31\n32\n33\n34\n35\n36\n37\n38\n39\n40\n41\n42\n43\n44\n45\n46\n47\n48\n49\n50\n51\n52\n53\n54\n55\n56\n57\n58\n59", LV_ROLLER_MODE_NORMAL);

        lv_obj_t * row_1 = row_create(column_0);
        lv_obj_set_width(row_1, lv_pct(100));
        lv_obj_t * cancel_button = wp_button_create(row_1, "Cancel", "none");
        lv_obj_set_name(cancel_button, "cancel_button");
        lv_obj_set_flex_grow(cancel_button, 1);

        lv_obj_t * save_button = wp_button_create(row_1, "Save", "none");
        lv_obj_set_name(save_button, "save_button");
        lv_obj_set_flex_grow(save_button, 1);
        lv_obj_set_checked(save_button, true);

        the_root = column_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void wp_dialog_hhmm_column_0_style_border_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_border_color(obj, lv_subject_get_color(sb_system_theme_color), 0);
}

static void wp_dialog_hhmm_column_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, wp_dialog_hhmm_style_base_grey_ref, 0, lv_subject_get_int(sb_system_theme) == 0);
}

static void wp_dialog_hhmm_column_0_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, wp_dialog_hhmm_style_base_dark_ref, 0, lv_subject_get_int(sb_system_theme) == 1);
}

