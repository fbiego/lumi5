/**
 * @file wd_keyboard.c
 *
 */

/*********************
 *      INCLUDES
 *********************/

#include "wd_keyboard_private_gen.h"
#include "../../lumia.h"

/*********************
 *      DEFINES
 *********************/

#define LV_KB_BTN(width) LV_BUTTONMATRIX_CTRL_POPOVER | width
#define LV_KB_BTN_HIDE(width) LV_BUTTONMATRIX_CTRL_HIDDEN | width

#define LV_KEYBOARD_CTRL (LV_BUTTONMATRIX_CTRL_NO_REPEAT | LV_BUTTONMATRIX_CTRL_CLICK_TRIG )

#ifndef LV_KEYBOARD_CTRL_BUTTON_MODE_TEXT_LOWER
    #define LV_KEYBOARD_CTRL_BUTTON_MODE_TEXT_LOWER     "abc"
#endif
#ifndef LV_KEYBOARD_CTRL_BUTTON_MODE_TEXT_UPPER
    #define LV_KEYBOARD_CTRL_BUTTON_MODE_TEXT_UPPER     "~ABC"
#endif
#ifndef LV_KEYBOARD_CTRL_BUTTON_MODE_SPECIAL
    #define LV_KEYBOARD_CTRL_BUTTON_MODE_SPECIAL        "1#"
#endif

#define KB_SYMBOL_BACKSPACE LV_SYMBOL_BACKSPACE
#define KB_SYMBOL_UPPER LV_SYMBOL_UP
#define KB_SYMBOL_OK LV_SYMBOL_NEW_LINE
#define KB_SYMBOL_NEXT LV_SYMBOL_RIGHT

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 *  STATIC PROTOTYPES
 **********************/
static void keyboard_event_cb(lv_event_t * e);
static void keyboard_draw_event_cb(lv_event_t * e);

/**********************
 *  STATIC VARIABLES
 **********************/

/* LOWERCASE */
static const char *kb_map_lc[] = {
    "q", "w", "e", "r", "t", "y", "u", "i", "o", "p",  "\n",
    " ", "a", "s", "d", "f", "g", "h", "j", "k", "l", " ", "\n",
    KB_SYMBOL_UPPER, "z", "x", "c", "v", "b", "n", "m", KB_SYMBOL_BACKSPACE, "\n",
    "&123", " ", ".",  KB_SYMBOL_OK, "", "\0"
};

static const lv_buttonmatrix_ctrl_t kb_ctrl_lc_map[] = {
    LV_KB_BTN(2), LV_KB_BTN(2), LV_KB_BTN(2), LV_KB_BTN(2), LV_KB_BTN(2), LV_KB_BTN(2), LV_KB_BTN(2), LV_KB_BTN(2), LV_KB_BTN(2), LV_KB_BTN(2),
    LV_KB_BTN_HIDE(1), LV_KB_BTN(2), LV_KB_BTN(2), LV_KB_BTN(2), LV_KB_BTN(2), LV_KB_BTN(2), LV_KB_BTN(2), LV_KB_BTN(2), LV_KB_BTN(2), LV_KB_BTN(2),  LV_KB_BTN_HIDE(1),
    5, LV_KB_BTN(3), LV_KB_BTN(3), LV_KB_BTN(3), LV_KB_BTN(3), LV_KB_BTN(3), LV_KB_BTN(3), LV_KB_BTN(3), 5,
    LV_KEYBOARD_CTRL | 2, 8, LV_KB_BTN(1), LV_KEYBOARD_CTRL | 2
};

/* UPPERCASE */
static const char *kb_map_uc[] = {
    "Q", "W", "E", "R", "T", "Y", "U", "I", "O", "P",  "\n",
    " ", "A", "S", "D", "F", "G", "H", "J", "K", "L", " ", "\n",
    KB_SYMBOL_UPPER, "Z", "X", "C", "V", "B", "N", "M", KB_SYMBOL_BACKSPACE, "\n",
    "&123", " ", ".", KB_SYMBOL_OK, "", "\0"
};

static const lv_buttonmatrix_ctrl_t kb_ctrl_uc_map[] = {
    LV_KB_BTN(2), LV_KB_BTN(2), LV_KB_BTN(2), LV_KB_BTN(2), LV_KB_BTN(2), LV_KB_BTN(2), LV_KB_BTN(2), LV_KB_BTN(2), LV_KB_BTN(2), LV_KB_BTN(2),
    LV_KB_BTN_HIDE(1), LV_KB_BTN(2), LV_KB_BTN(2), LV_KB_BTN(2), LV_KB_BTN(2), LV_KB_BTN(2), LV_KB_BTN(2), LV_KB_BTN(2), LV_KB_BTN(2), LV_KB_BTN(2),  LV_KB_BTN_HIDE(1),
    5, LV_KB_BTN(3), LV_KB_BTN(3), LV_KB_BTN(3), LV_KB_BTN(3), LV_KB_BTN(3), LV_KB_BTN(3), LV_KB_BTN(3), 5,
    LV_KEYBOARD_CTRL | 2, 8, LV_KB_BTN(1), LV_KEYBOARD_CTRL | 2
};

/* SPECIAL CHARS 1 */
static const char *kb_map_spec[] = {
    "1", "2", "3", "4", "5", "6", "7", "8", "9", "0", "\n",
    "@", "#", "$", "%", "&", "*", "(", ")", "-", "\\", "\n",
    LV_SYMBOL_RIGHT,  "!", ";", ":", "'", "\"", "?", "/", KB_SYMBOL_BACKSPACE, "\n",
    "abcd", " ", ",", ".", KB_SYMBOL_OK, ""
};

static const lv_buttonmatrix_ctrl_t kb_ctrl_spec_map[] = {
    LV_KB_BTN(1), LV_KB_BTN(1), LV_KB_BTN(1), LV_KB_BTN(1), LV_KB_BTN(1), LV_KB_BTN(1), LV_KB_BTN(1), LV_KB_BTN(1), LV_KB_BTN(1), LV_KB_BTN(1),
    LV_KB_BTN(1), LV_KB_BTN(1), LV_KB_BTN(1), LV_KB_BTN(1), LV_KB_BTN(1), LV_KB_BTN(1), LV_KB_BTN(1), LV_KB_BTN(1), LV_KB_BTN(1), LV_KB_BTN(1),
    LV_KB_BTN(3), LV_KB_BTN(2), LV_KB_BTN(2), LV_KB_BTN(2), LV_KB_BTN(2), LV_KB_BTN(2), LV_KB_BTN(2), LV_KB_BTN(2), LV_KB_BTN(3),
    LV_KEYBOARD_CTRL | 3, 11, LV_KB_BTN(2), LV_KB_BTN(2), LV_KEYBOARD_CTRL | 3
};


static const char *kb_map_spec_2[] = {
    "1", "2", "3", "4", "5", "6", "7", "8", "9", "0", "\n",
    "^", "[", "]", "{", "}", "<", ">", "€", "$", "¥", "\n",
    LV_SYMBOL_LEFT, LV_SYMBOL_BULLET, "-", "+", "=", "_", "~", "|", KB_SYMBOL_BACKSPACE, "\n",
    "abcd", " ", ",", ".", KB_SYMBOL_OK, ""
};

/* KEYPAD */
static const char *kb_map_num[] = {
    "1", "2", "3", "+", "\n",
    "4", "5", "6", "-", "\n",
    "7", "8", "9", KB_SYMBOL_BACKSPACE, "\n",
    " ", "0", ".", KB_SYMBOL_OK, "\0"
};

static const lv_buttonmatrix_ctrl_t kb_ctrl_num_map[] = {
    1, 1, 1, 1,
    1, 1, 1, 1,
    1, 1, 1, 1,
    LV_KB_BTN_HIDE(1), 1, 1,  LV_BUTTONMATRIX_CTRL_CHECKED | 1
};

/**********************
 *      MACROS
 **********************/

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

void wd_keyboard_constructor_hook(lv_obj_t * obj)
{
    wd_keyboard_t * widget = (wd_keyboard_t *)obj;

    lv_keyboard_set_map(obj, LV_KEYBOARD_MODE_TEXT_LOWER, kb_map_lc, kb_ctrl_lc_map);
    lv_keyboard_set_map(obj, LV_KEYBOARD_MODE_TEXT_UPPER, kb_map_uc, kb_ctrl_uc_map);
    lv_keyboard_set_map(obj, LV_KEYBOARD_MODE_SPECIAL, kb_map_spec, kb_ctrl_spec_map);
    lv_keyboard_set_map(obj, LV_KEYBOARD_MODE_USER_1, kb_map_spec_2, kb_ctrl_spec_map);
    lv_keyboard_set_map(obj, LV_KEYBOARD_MODE_NUMBER, kb_map_num, kb_ctrl_num_map);

    lv_obj_add_event_cb(obj, keyboard_event_cb, LV_EVENT_VALUE_CHANGED, widget);
    lv_obj_add_event_cb(obj, keyboard_draw_event_cb, LV_EVENT_DRAW_TASK_ADDED, widget);
    lv_obj_set_send_draw_task_events(obj, true);

    /* Remove the default keyboeard handler */
    uint32_t i;
    uint32_t event_cnt = lv_obj_get_event_count(obj);
    for(i = 0; i < event_cnt; i++) {
        lv_event_dsc_t * event_dsc = lv_obj_get_event_dsc(obj, i);
        if(lv_event_dsc_get_cb(event_dsc) == lv_keyboard_def_event_cb) {
            lv_obj_remove_event(obj, i);
            break;
        }
    }
}

void wd_keyboard_destructor_hook(lv_obj_t * obj)
{

}

void wd_keyboard_event_hook(lv_event_t * e)
{

}



/**********************
 *   STATIC FUNCTIONS
 **********************/

static void keyboard_event_cb(lv_event_t * e)
{
    lv_obj_t *obj = lv_event_get_current_target(e);
    wd_keyboard_t * widget = (wd_keyboard_t *)lv_event_get_user_data(e);

    lv_keyboard_t *keyboard = (lv_keyboard_t *)obj;
    uint32_t btn_id = lv_buttonmatrix_get_selected_button(obj);


    if (btn_id == LV_BUTTONMATRIX_BUTTON_NONE)
        return;

    const char *txt = lv_buttonmatrix_get_button_text(obj, btn_id);
    if (txt == NULL)
        return;

    if (lv_strcmp(txt, KB_SYMBOL_UPPER) == 0) {
        if (keyboard->mode == LV_KEYBOARD_MODE_TEXT_UPPER)
        {
            if (widget->state == 2) {
                lv_keyboard_set_mode(obj, LV_KEYBOARD_MODE_TEXT_LOWER);
                widget->state = 0;
            } else {
                widget->state = 2;
            }
        } else if (keyboard->mode == LV_KEYBOARD_MODE_TEXT_LOWER)
        {
            widget->state = 1;
            lv_keyboard_set_mode(obj, LV_KEYBOARD_MODE_TEXT_UPPER);
        }
        return;
    } else if (lv_strcmp(txt, LV_SYMBOL_RIGHT) == 0) {
        lv_keyboard_set_mode(obj, LV_KEYBOARD_MODE_USER_1);
        return;
    } else if (lv_strcmp(txt, LV_SYMBOL_LEFT) == 0) {
        lv_keyboard_set_mode(obj, LV_KEYBOARD_MODE_SPECIAL);
        return;
    } else if (lv_strcmp(txt, "&123") == 0) {
        lv_keyboard_set_mode(obj, LV_KEYBOARD_MODE_SPECIAL);
        return;
    } else if (lv_strcmp(txt, "abcd") == 0) {
        lv_keyboard_set_mode(obj, LV_KEYBOARD_MODE_TEXT_LOWER);
        return;
    } else if(lv_strcmp(txt, KB_SYMBOL_OK) == 0) {
        // lv_result_t res = lv_obj_send_event(obj, LV_EVENT_READY, NULL);
        // if(res != LV_RESULT_OK) return;

        if(keyboard->ta) {
            lv_result_t res = lv_obj_send_event(keyboard->ta, LV_EVENT_READY, NULL);
            if(res != LV_RESULT_OK) return;
        }
        return;
    } else if(lv_strcmp(txt, KB_SYMBOL_NEXT) == 0) {
        // lv_result_t res = lv_obj_send_event(obj, LV_EVENT_KEY, NULL);
        // if(res != LV_RESULT_OK) return;

        if(keyboard->ta) {
            lv_result_t res = lv_obj_send_event(keyboard->ta, LV_EVENT_GESTURE, NULL);
            if(res != LV_RESULT_OK) return;
        }
        return;
    }

    /*Add the characters to the text area if set*/
    if(keyboard->ta == NULL) {
        if (widget->state == 1)
        {
            widget->state = 0;
            lv_keyboard_set_mode(obj, LV_KEYBOARD_MODE_TEXT_LOWER);
        }
        return;
    }

    if(lv_strcmp(txt, KB_SYMBOL_BACKSPACE) == 0) {
        lv_textarea_delete_char(keyboard->ta);
    } else {
        lv_textarea_add_text(keyboard->ta, txt);

        if (widget->state == 1)
        {
            widget->state = 0;
            lv_keyboard_set_mode(obj, LV_KEYBOARD_MODE_TEXT_LOWER);
        }
    }

}

static void keyboard_draw_event_cb(lv_event_t * e)
{
    lv_obj_t * obj = lv_event_get_target_obj(e);
    wd_keyboard_t * widget = (wd_keyboard_t *)lv_event_get_user_data(e);
    lv_keyboard_t * keyboard = (lv_keyboard_t *)obj;
    lv_draw_task_t * draw_task = lv_event_get_draw_task(e);
    lv_draw_dsc_base_t * base_dsc = (lv_draw_dsc_base_t *)lv_draw_task_get_draw_dsc(draw_task);
    bool pressed = false;
    if(lv_keyboard_get_selected_button(obj) == base_dsc->id1 && lv_obj_has_state(obj, LV_STATE_PRESSED)) {
        pressed = true;
    }

    /*When the keyboard draws the buttons...*/
    if(base_dsc->part == LV_PART_ITEMS) {

        
        lv_draw_fill_dsc_t * fill_draw_dsc = lv_draw_task_get_fill_dsc(draw_task);
        if(fill_draw_dsc) {
            if (base_dsc->id1 == 21 && keyboard->mode == LV_KEYBOARD_MODE_TEXT_UPPER && widget->state == 2) {
                fill_draw_dsc->color = lumia_subject_get_system_theme_color();
            }
        }
        

        // lv_draw_label_dsc_t * label_draw_dsc = lv_draw_task_get_label_dsc(draw_task);
        // if(label_draw_dsc) {

        //     if (lv_strcmp(label_draw_dsc->text, "#+=") == 0) {
        //         label_draw_dsc->font = inter_regular_26;
        //         label_draw_dsc->ofs_x = 16;
        //         label_draw_dsc->ofs_y = 10;
                
        //     } 
        // }

    }

}