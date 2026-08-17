#include <string.h>

#include "screens.h"
#include "images.h"
#include "fonts.h"
#include "actions.h"
#include "vars.h"
#include "styles.h"
#include "ui.h"

#include <string.h>

objects_t objects;

//
// Event handlers
//

lv_obj_t *tick_value_change_obj;

static void event_handler_cb_main_ta_wlan_password(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    if (event == LV_EVENT_VALUE_CHANGED) {
        lv_obj_t *ta = lv_event_get_target(e);
        if (tick_value_change_obj != ta) {
            const char *value = lv_textarea_get_text(ta);
            set_var_txt_wlan_password(value);
        }
    }
}

static void event_handler_cb_main_slider_dimmed_substract_value(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    if (event == LV_EVENT_VALUE_CHANGED) {
        lv_obj_t *ta = lv_event_get_target(e);
        if (tick_value_change_obj != ta) {
            int32_t value = lv_slider_get_value(ta);
            set_var_int_dim_value(value);
        }
    }
}

//
// Screens
//

void create_screen_main() {
    lv_obj_t *obj = lv_obj_create(0);
    objects.main = obj;
    lv_obj_set_pos(obj, 0, 0);
    lv_obj_set_size(obj, 480, 480);
    lv_obj_set_style_bg_color(obj, lv_color_hex(0x03131f), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
    {
        lv_obj_t *parent_obj = obj;
        {
            // PagePanel
            lv_obj_t *obj = lv_tabview_create(parent_obj, LV_DIR_BOTTOM, 0);
            objects.page_panel = obj;
            lv_obj_set_pos(obj, 0, 41);
            lv_obj_set_size(obj, 480, 379);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // VentilationTab
                    lv_obj_t *obj = lv_tabview_add_tab(parent_obj, "Lueftung");
                    objects.ventilation_tab = obj;
                    lv_obj_clear_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
                    {
                        lv_obj_t *parent_obj = obj;
                        {
                            lv_obj_t *obj = lv_obj_create(parent_obj);
                            objects.obj0 = obj;
                            lv_obj_set_pos(obj, -6, -7);
                            lv_obj_set_size(obj, 460, 153);
                            lv_obj_clear_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
                            lv_obj_set_style_bg_color(obj, lv_color_hex(0x0c1529), LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
                            {
                                lv_obj_t *parent_obj = obj;
                                {
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.obj1 = obj;
                                    lv_obj_set_pos(obj, 24, -5);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_obj_set_style_text_font(obj, &ui_font_robotomono_14, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_color(obj, lv_color_hex(0x7c8ba2), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text_static(obj, "Wohnraumlüftung");
                                }
                                {
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.obj2 = obj;
                                    lv_obj_set_pos(obj, -5, -8);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_obj_set_style_text_font(obj, &ui_font_icon_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_color(obj, lv_color_hex(0x00d1f0), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_color(obj, lv_color_hex(0x252424), LV_PART_MAIN | LV_STATE_DISABLED);
                                    lv_label_set_text_static(obj, "k");
                                }
                                {
                                    // lblCurrentEfficiency
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.lbl_current_efficiency = obj;
                                    lv_obj_set_pos(obj, -178, 85);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, 18);
                                    lv_label_set_long_mode(obj, LV_LABEL_LONG_CLIP);
                                    lv_obj_set_style_text_font(obj, &ui_font_robotmono_12, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_color(obj, lv_color_hex(0x00d492), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_align(obj, LV_ALIGN_TOP_RIGHT, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text(obj, "");
                                }
                                {
                                    // LabelCurrentEfficiencyUnit
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.label_current_efficiency_unit = obj;
                                    lv_obj_set_pos(obj, 249, 85);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, 18);
                                    lv_label_set_long_mode(obj, LV_LABEL_LONG_CLIP);
                                    lv_obj_set_style_text_font(obj, &ui_font_robotmono_12, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_color(obj, lv_color_hex(0x00d492), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text_static(obj, "% WRG");
                                }
                                {
                                    // lblCurrentLevelName
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.lbl_current_level_name = obj;
                                    lv_obj_set_pos(obj, 106, 66);
                                    lv_obj_set_size(obj, 214, 18);
                                    lv_label_set_long_mode(obj, LV_LABEL_LONG_CLIP);
                                    lv_obj_set_style_text_font(obj, &ui_font_robotomono_14, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_color(obj, lv_color_hex(0x00d1f0), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text(obj, "");
                                }
                                {
                                    // lblCurrentPowerConsumptionUnit
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.lbl_current_power_consumption_unit = obj;
                                    lv_obj_set_pos(obj, 196, 85);
                                    lv_obj_set_size(obj, 21, 18);
                                    lv_label_set_long_mode(obj, LV_LABEL_LONG_CLIP);
                                    lv_obj_set_style_text_font(obj, &ui_font_robotmono_12, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_color(obj, lv_color_hex(0x7c8ba2), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text_static(obj, "W •");
                                }
                                {
                                    // lblCurrentFlowPercent
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.lbl_current_flow_percent = obj;
                                    lv_obj_set_pos(obj, 185, 37);
                                    lv_obj_set_size(obj, 43, 29);
                                    lv_label_set_long_mode(obj, LV_LABEL_LONG_CLIP);
                                    lv_obj_set_style_text_font(obj, &ui_font_robotomono_bold_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text(obj, "");
                                }
                                {
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    lv_obj_set_pos(obj, 234, 37);
                                    lv_obj_set_size(obj, 14, 29);
                                    lv_label_set_long_mode(obj, LV_LABEL_LONG_CLIP);
                                    lv_obj_set_style_text_font(obj, &ui_font_robotomono_bold_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text_static(obj, "%");
                                }
                                {
                                    // lblCurrentPowerConsumption
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.lbl_current_power_consumption = obj;
                                    lv_obj_set_pos(obj, -232, 85);
                                    lv_obj_set_size(obj, 45, 18);
                                    lv_label_set_long_mode(obj, LV_LABEL_LONG_CLIP);
                                    lv_obj_set_style_text_font(obj, &ui_font_robotmono_12, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_color(obj, lv_color_hex(0x7c8ba2), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_align(obj, LV_ALIGN_TOP_RIGHT, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text(obj, "");
                                }
                                {
                                    lv_obj_t *obj = lv_arc_create(parent_obj);
                                    objects.obj3 = obj;
                                    lv_obj_set_pos(obj, -2, 28);
                                    lv_obj_set_size(obj, 91, 91);
                                    lv_arc_set_value(obj, 25);
                                    lv_obj_clear_flag(obj, LV_OBJ_FLAG_CLICKABLE);
                                    lv_obj_set_style_bg_opa(obj, 0, LV_PART_KNOB | LV_STATE_DEFAULT);
                                    lv_obj_set_style_arc_opa(obj, 0, LV_PART_INDICATOR | LV_STATE_DEFAULT);
                                    lv_obj_set_style_arc_width(obj, 1, LV_PART_INDICATOR | LV_STATE_DEFAULT);
                                    lv_obj_set_style_arc_width(obj, 2, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_arc_color(obj, lv_color_hex(0x014d66), LV_PART_MAIN | LV_STATE_DEFAULT);
                                }
                                {
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.obj4 = obj;
                                    lv_obj_set_pos(obj, 359, 103);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_obj_set_style_text_font(obj, &ui_font_robotmono_12, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_color(obj, lv_color_hex(0xffb900), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text_static(obj, "Abluft");
                                }
                                {
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.obj5 = obj;
                                    lv_obj_set_pos(obj, 23, 103);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_obj_set_style_text_font(obj, &ui_font_robotmono_12, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_color(obj, lv_color_hex(0x00d1f0), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text_static(obj, "Zuluft");
                                }
                                {
                                    lv_obj_t *obj = lv_arc_create(parent_obj);
                                    objects.obj6 = obj;
                                    lv_obj_set_pos(obj, 334, 28);
                                    lv_obj_set_size(obj, 91, 91);
                                    lv_arc_set_value(obj, 25);
                                    lv_obj_clear_flag(obj, LV_OBJ_FLAG_CLICKABLE);
                                    lv_obj_set_style_bg_opa(obj, 0, LV_PART_KNOB | LV_STATE_DEFAULT);
                                    lv_obj_set_style_arc_opa(obj, 0, LV_PART_INDICATOR | LV_STATE_DEFAULT);
                                    lv_obj_set_style_arc_width(obj, 1, LV_PART_INDICATOR | LV_STATE_DEFAULT);
                                    lv_obj_set_style_arc_width(obj, 2, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_arc_color(obj, lv_color_hex(0x67410e), LV_PART_MAIN | LV_STATE_DEFAULT);
                                }
                                {
                                    // imgRotatorSupplyAir
                                    lv_obj_t *obj = lv_img_create(parent_obj);
                                    objects.img_rotator_supply_air = obj;
                                    lv_obj_set_pos(obj, 11, 39);
                                    lv_obj_set_size(obj, 64, 64);
                                    lv_img_set_src(obj, &img_rotator);
                                }
                                {
                                    // imgRotatorExhaustAir
                                    lv_obj_t *obj = lv_img_create(parent_obj);
                                    objects.img_rotator_exhaust_air = obj;
                                    lv_obj_set_pos(obj, 348, 39);
                                    lv_obj_set_size(obj, 64, 64);
                                    lv_img_set_src(obj, &img_rotator);
                                }
                                {
                                    lv_obj_t *obj = lv_obj_create(parent_obj);
                                    objects.obj7 = obj;
                                    lv_obj_set_pos(obj, 359, -8);
                                    lv_obj_set_size(obj, 70, 29);
                                    lv_obj_clear_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
                                    lv_obj_set_style_text_color(obj, lv_color_hex(0xfafafa), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_bg_color(obj, lv_color_hex(0x053345), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_border_color(obj, lv_color_hex(0x02495f), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    {
                                        lv_obj_t *parent_obj = obj;
                                        {
                                            // lblCurrentFlow
                                            lv_obj_t *obj = lv_label_create(parent_obj);
                                            objects.lbl_current_flow = obj;
                                            lv_obj_set_pos(obj, -11, -11);
                                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                            lv_obj_set_style_text_color(obj, lv_color_hex(0x00d1f0), LV_PART_MAIN | LV_STATE_DEFAULT);
                                            lv_obj_set_style_text_font(obj, &ui_font_robotomono_14, LV_PART_MAIN | LV_STATE_DEFAULT);
                                            lv_obj_set_style_bg_color(obj, lv_color_hex(0x053345), LV_PART_MAIN | LV_STATE_DEFAULT);
                                            lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
                                            lv_obj_set_style_radius(obj, 7, LV_PART_MAIN | LV_STATE_DEFAULT);
                                            lv_obj_set_style_clip_corner(obj, false, LV_PART_MAIN | LV_STATE_DEFAULT);
                                            lv_obj_set_style_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
                                            lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN | LV_STATE_DEFAULT);
                                            lv_label_set_text(obj, "");
                                        }
                                        {
                                            // lblCurrentFlowUnit
                                            lv_obj_t *obj = lv_label_create(parent_obj);
                                            objects.lbl_current_flow_unit = obj;
                                            lv_obj_set_pos(obj, 15, -11);
                                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                            lv_obj_set_style_text_color(obj, lv_color_hex(0x00d1f0), LV_PART_MAIN | LV_STATE_DEFAULT);
                                            lv_obj_set_style_text_font(obj, &ui_font_robotomono_14, LV_PART_MAIN | LV_STATE_DEFAULT);
                                            lv_obj_set_style_bg_color(obj, lv_color_hex(0x053345), LV_PART_MAIN | LV_STATE_DEFAULT);
                                            lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
                                            lv_obj_set_style_radius(obj, 7, LV_PART_MAIN | LV_STATE_DEFAULT);
                                            lv_obj_set_style_clip_corner(obj, false, LV_PART_MAIN | LV_STATE_DEFAULT);
                                            lv_obj_set_style_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
                                            lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN | LV_STATE_DEFAULT);
                                            lv_label_set_text(obj, "");
                                        }
                                    }
                                }
                            }
                        }
                        {
                            // btnVentilationLevelOff
                            lv_obj_t *obj = lv_btn_create(parent_obj);
                            objects.btn_ventilation_level_off = obj;
                            lv_obj_set_pos(obj, -7, 163);
                            lv_obj_set_size(obj, 111, 73);
                            lv_obj_add_event_cb(obj, action_action_ventilation_level_changed, LV_EVENT_CLICKED, (void *)0);
                            lv_obj_add_flag(obj, LV_OBJ_FLAG_CHECKABLE);
                            lv_obj_set_style_bg_color(obj, lv_color_hex(0x0c1529), LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_border_color(obj, lv_color_hex(0x292c31), LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_text_color(obj, lv_color_hex(0xffa1ad), LV_PART_MAIN | LV_STATE_CHECKED);
                            lv_obj_set_style_bg_color(obj, lv_color_hex(0x4d0218), LV_PART_MAIN | LV_STATE_CHECKED);
                            lv_obj_set_style_border_color(obj, lv_color_hex(0xec003f), LV_PART_MAIN | LV_STATE_CHECKED);
                            {
                                lv_obj_t *parent_obj = obj;
                                {
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.obj8 = obj;
                                    lv_obj_set_pos(obj, 31, 33);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_obj_set_style_text_font(obj, &ui_font_robotomono_14, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_color(obj, lv_color_hex(0x728097), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text_static(obj, "0%");
                                }
                                {
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    lv_obj_set_pos(obj, 1, -6);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_font(obj, &ui_font_robotomono_bold_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text_static(obj, "Aus");
                                }
                            }
                        }
                        {
                            lv_obj_t *obj = lv_btn_create(parent_obj);
                            objects.obj9 = obj;
                            lv_obj_set_pos(obj, 109, 163);
                            lv_obj_set_size(obj, 111, 73);
                            lv_obj_add_event_cb(obj, action_action_ventilation_level_changed, LV_EVENT_CLICKED, (void *)2);
                            lv_obj_add_flag(obj, LV_OBJ_FLAG_CHECKABLE);
                            lv_obj_set_style_bg_color(obj, lv_color_hex(0x0c1529), LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_border_color(obj, lv_color_hex(0x292c31), LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_text_color(obj, lv_color_hex(0x5ee9b5), LV_PART_MAIN | LV_STATE_CHECKED);
                            lv_obj_set_style_bg_color(obj, lv_color_hex(0x002c22), LV_PART_MAIN | LV_STATE_CHECKED);
                            lv_obj_set_style_border_color(obj, lv_color_hex(0x00bc7d), LV_PART_MAIN | LV_STATE_CHECKED);
                            {
                                lv_obj_t *parent_obj = obj;
                                {
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.obj10 = obj;
                                    lv_obj_set_pos(obj, 31, 33);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_obj_set_style_text_font(obj, &ui_font_robotomono_14, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_color(obj, lv_color_hex(0x728097), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text_static(obj, "25%");
                                }
                                {
                                    // btnVentilationLevelEco
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.btn_ventilation_level_eco = obj;
                                    lv_obj_set_pos(obj, 1, -6);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_font(obj, &ui_font_robotomono_bold_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text_static(obj, "Eco");
                                }
                            }
                        }
                        {
                            lv_obj_t *obj = lv_btn_create(parent_obj);
                            objects.obj11 = obj;
                            lv_obj_set_pos(obj, 225, 163);
                            lv_obj_set_size(obj, 111, 73);
                            lv_obj_add_event_cb(obj, action_action_ventilation_level_changed, LV_EVENT_CLICKED, (void *)3);
                            lv_obj_add_flag(obj, LV_OBJ_FLAG_CHECKABLE);
                            lv_obj_set_style_bg_color(obj, lv_color_hex(0x0c1529), LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_border_color(obj, lv_color_hex(0x292c31), LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_text_color(obj, lv_color_hex(0x53eafd), LV_PART_MAIN | LV_STATE_CHECKED);
                            lv_obj_set_style_bg_color(obj, lv_color_hex(0x053345), LV_PART_MAIN | LV_STATE_CHECKED);
                            lv_obj_set_style_border_color(obj, lv_color_hex(0x00b8db), LV_PART_MAIN | LV_STATE_CHECKED);
                            {
                                lv_obj_t *parent_obj = obj;
                                {
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.obj12 = obj;
                                    lv_obj_set_pos(obj, 31, 33);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_obj_set_style_text_font(obj, &ui_font_robotomono_14, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_color(obj, lv_color_hex(0x728097), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text_static(obj, "50%");
                                }
                                {
                                    // btnVentilationLevelNorm
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.btn_ventilation_level_norm = obj;
                                    lv_obj_set_pos(obj, 1, -6);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_font(obj, &ui_font_robotomono_bold_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text_static(obj, "Norm");
                                }
                            }
                        }
                        {
                            lv_obj_t *obj = lv_btn_create(parent_obj);
                            objects.obj13 = obj;
                            lv_obj_set_pos(obj, 341, 163);
                            lv_obj_set_size(obj, 112, 73);
                            lv_obj_add_event_cb(obj, action_action_ventilation_level_changed, LV_EVENT_CLICKED, (void *)4);
                            lv_obj_add_flag(obj, LV_OBJ_FLAG_CHECKABLE);
                            lv_obj_set_style_bg_color(obj, lv_color_hex(0x0c1529), LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_border_color(obj, lv_color_hex(0x292c31), LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_text_color(obj, lv_color_hex(0xf5ca2e), LV_PART_MAIN | LV_STATE_CHECKED);
                            lv_obj_set_style_bg_color(obj, lv_color_hex(0x461901), LV_PART_MAIN | LV_STATE_CHECKED);
                            lv_obj_set_style_border_color(obj, lv_color_hex(0xfe9a00), LV_PART_MAIN | LV_STATE_CHECKED);
                            {
                                lv_obj_t *parent_obj = obj;
                                {
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.obj14 = obj;
                                    lv_obj_set_pos(obj, 31, 33);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_obj_set_style_text_font(obj, &ui_font_robotomono_14, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_color(obj, lv_color_hex(0x728097), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text_static(obj, "85%");
                                }
                                {
                                    // btnVentilationLevelBoost
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.btn_ventilation_level_boost = obj;
                                    lv_obj_set_pos(obj, 1, -6);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_font(obj, &ui_font_robotomono_bold_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text_static(obj, "Boost");
                                }
                            }
                        }
                        {
                            lv_obj_t *obj = lv_btn_create(parent_obj);
                            objects.obj15 = obj;
                            lv_obj_set_pos(obj, -7, 250);
                            lv_obj_set_size(obj, 150, 49);
                            lv_obj_add_event_cb(obj, action_action_ventilation_level_changed, LV_EVENT_CLICKED, (void *)1);
                            lv_obj_add_flag(obj, LV_OBJ_FLAG_CHECKABLE);
                            lv_obj_set_style_bg_color(obj, lv_color_hex(0x0c1529), LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_border_color(obj, lv_color_hex(0x292c31), LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_text_color(obj, lv_color_hex(0xa3b3ff), LV_PART_MAIN | LV_STATE_CHECKED);
                            lv_obj_set_style_bg_color(obj, lv_color_hex(0x1e1a4d), LV_PART_MAIN | LV_STATE_CHECKED);
                            lv_obj_set_style_border_color(obj, lv_color_hex(0x615fff), LV_PART_MAIN | LV_STATE_CHECKED);
                            {
                                lv_obj_t *parent_obj = obj;
                                {
                                    // btnVentilationLevelNight
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.btn_ventilation_level_night = obj;
                                    lv_obj_set_pos(obj, 38, 5);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_obj_set_style_text_font(obj, &ui_font_robotomono_14, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_color(obj, lv_color_hex(0x728097), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text_static(obj, "Nacht 15%");
                                }
                                {
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.obj16 = obj;
                                    lv_obj_set_pos(obj, -40, 1);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_font(obj, &ui_font_icon_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_color(obj, lv_color_hex(0xa3b3ff), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text_static(obj, "n");
                                }
                            }
                        }
                        {
                            lv_obj_t *obj = lv_btn_create(parent_obj);
                            objects.obj17 = obj;
                            lv_obj_set_pos(obj, 148, 250);
                            lv_obj_set_size(obj, 150, 49);
                            lv_obj_add_event_cb(obj, action_action_ventilation_level_changed, LV_EVENT_CLICKED, (void *)5);
                            lv_obj_add_flag(obj, LV_OBJ_FLAG_CHECKABLE);
                            lv_obj_set_style_bg_color(obj, lv_color_hex(0x0c1529), LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_border_color(obj, lv_color_hex(0x292c31), LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_text_color(obj, lv_color_hex(0xd6adfb), LV_PART_MAIN | LV_STATE_CHECKED);
                            lv_obj_set_style_bg_color(obj, lv_color_hex(0x3c0366), LV_PART_MAIN | LV_STATE_CHECKED);
                            lv_obj_set_style_border_color(obj, lv_color_hex(0xad46ff), LV_PART_MAIN | LV_STATE_CHECKED);
                            {
                                lv_obj_t *parent_obj = obj;
                                {
                                    // btnVentilationLevelParty
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.btn_ventilation_level_party = obj;
                                    lv_obj_set_pos(obj, 32, 5);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_obj_set_style_text_font(obj, &ui_font_robotomono_14, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_color(obj, lv_color_hex(0x728097), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text_static(obj, "Party 100%");
                                }
                                {
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.obj18 = obj;
                                    lv_obj_set_pos(obj, -47, 1);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_font(obj, &ui_font_icon_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_color(obj, lv_color_hex(0xc27aff), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text_static(obj, "m");
                                }
                            }
                        }
                        {
                            lv_obj_t *obj = lv_btn_create(parent_obj);
                            objects.obj19 = obj;
                            lv_obj_set_pos(obj, 304, 250);
                            lv_obj_set_size(obj, 150, 49);
                            lv_obj_add_event_cb(obj, action_action_ventilation_level_changed, LV_EVENT_CLICKED, (void *)100);
                            lv_obj_add_flag(obj, LV_OBJ_FLAG_CHECKABLE);
                            lv_obj_set_style_bg_color(obj, lv_color_hex(0x0c1529), LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_border_color(obj, lv_color_hex(0x292c31), LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_text_color(obj, lv_color_hex(0x58deac), LV_PART_MAIN | LV_STATE_CHECKED);
                            lv_obj_set_style_bg_color(obj, lv_color_hex(0x002c22), LV_PART_MAIN | LV_STATE_CHECKED);
                            lv_obj_set_style_border_color(obj, lv_color_hex(0x00bc7d), LV_PART_MAIN | LV_STATE_CHECKED);
                            {
                                lv_obj_t *parent_obj = obj;
                                {
                                    // btnVentilationLevelAuto
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.btn_ventilation_level_auto = obj;
                                    lv_obj_set_pos(obj, 57, 5);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_obj_set_style_text_font(obj, &ui_font_robotomono_14, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_color(obj, lv_color_hex(0x728097), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text_static(obj, "Auto");
                                }
                                {
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.obj20 = obj;
                                    lv_obj_set_pos(obj, -18, 1);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_font(obj, &ui_font_icon_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_color(obj, lv_color_hex(0x00ce8f), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text_static(obj, "e");
                                }
                            }
                        }
                        {
                            lv_obj_t *obj = lv_obj_create(parent_obj);
                            objects.obj21 = obj;
                            lv_obj_set_pos(obj, -7, 312);
                            lv_obj_set_size(obj, 460, 36);
                            lv_obj_clear_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
                            lv_obj_set_style_bg_color(obj, lv_color_hex(0x0c1529), LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_border_color(obj, lv_color_hex(0x292c31), LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
                            {
                                lv_obj_t *parent_obj = obj;
                                {
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.obj22 = obj;
                                    lv_obj_set_pos(obj, -12, -11);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_obj_set_style_text_font(obj, &ui_font_icon_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_color(obj, lv_color_hex(0x00bcff), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text_static(obj, "k");
                                }
                                {
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.obj23 = obj;
                                    lv_obj_set_pos(obj, 16, -7);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_obj_set_style_text_font(obj, &ui_font_robotmono_12, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_color(obj, lv_color_hex(0x7c8ba2), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text_static(obj, "Außenluft:");
                                }
                                {
                                    // lblVentilationTempOutsideAir
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.lbl_ventilation_temp_outside_air = obj;
                                    lv_obj_set_pos(obj, 86, -8);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_obj_set_style_text_font(obj, &ui_font_robotomono_14, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text(obj, "");
                                }
                                {
                                    // lblTemperatureUnit_1
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.lbl_temperature_unit_1 = obj;
                                    lv_obj_set_pos(obj, 127, -8);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_obj_set_style_text_font(obj, &ui_font_robotomono_14, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text(obj, "");
                                }
                                {
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.obj24 = obj;
                                    lv_obj_set_pos(obj, 303, -11);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_obj_set_style_text_font(obj, &ui_font_icon_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_color(obj, lv_color_hex(0x53e9fc), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text_static(obj, "l");
                                }
                                {
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.obj25 = obj;
                                    lv_obj_set_pos(obj, 327, -7);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_obj_set_style_text_font(obj, &ui_font_robotmono_12, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_color(obj, lv_color_hex(0x7c8ba2), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text_static(obj, "Zuluft:");
                                }
                                {
                                    // lblVentilationTempSupplyAir
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.lbl_ventilation_temp_supply_air = obj;
                                    lv_obj_set_pos(obj, 376, -8);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_obj_set_style_text_font(obj, &ui_font_robotomono_14, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text(obj, "");
                                }
                                {
                                    // lblTemperatureUnit_2
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.lbl_temperature_unit_2 = obj;
                                    lv_obj_set_pos(obj, 417, -8);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_obj_set_style_text_font(obj, &ui_font_robotomono_14, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text(obj, "");
                                }
                            }
                        }
                    }
                }
                {
                    // TemperatureTab
                    lv_obj_t *obj = lv_tabview_add_tab(parent_obj, "Temperatur");
                    objects.temperature_tab = obj;
                    lv_obj_clear_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
                    {
                        lv_obj_t *parent_obj = obj;
                        {
                            lv_obj_t *obj = lv_obj_create(parent_obj);
                            objects.obj26 = obj;
                            lv_obj_set_pos(obj, -6, -5);
                            lv_obj_set_size(obj, 460, 75);
                            lv_obj_clear_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
                            lv_obj_set_style_bg_color(obj, lv_color_hex(0x0c1529), LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_border_color(obj, lv_color_hex(0x292c31), LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
                            {
                                lv_obj_t *parent_obj = obj;
                                {
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.obj27 = obj;
                                    lv_obj_set_pos(obj, 55, -5);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_obj_set_style_text_font(obj, &ui_font_robotmono_12, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_color(obj, lv_color_hex(0x7c8ba2), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text_static(obj, "Soll-Raumtemperatur");
                                }
                                {
                                    // lblRoomTempTarget
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.lbl_room_temp_target = obj;
                                    lv_obj_set_pos(obj, 55, 15);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_label_set_long_mode(obj, LV_LABEL_LONG_CLIP);
                                    lv_obj_set_style_text_font(obj, &ui_font_robotomono_bold_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text(obj, "");
                                }
                                {
                                    // lblTemperatureUnit_3
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.lbl_temperature_unit_3 = obj;
                                    lv_obj_set_pos(obj, 127, 15);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_obj_set_style_text_font(obj, &ui_font_robotomono_bold_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text(obj, "");
                                }
                                {
                                    lv_obj_t *obj = lv_obj_create(parent_obj);
                                    objects.obj28 = obj;
                                    lv_obj_set_pos(obj, 0, -3);
                                    lv_obj_set_size(obj, 45, 46);
                                    lv_obj_clear_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
                                    lv_obj_set_style_text_color(obj, lv_color_hex(0xfafafa), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_bg_color(obj, lv_color_hex(0x053345), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_border_color(obj, lv_color_hex(0x02495f), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    {
                                        lv_obj_t *parent_obj = obj;
                                        {
                                            // lblCurrentFlow_1
                                            lv_obj_t *obj = lv_label_create(parent_obj);
                                            objects.lbl_current_flow_1 = obj;
                                            lv_obj_set_pos(obj, -7, -7);
                                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                            lv_obj_set_style_text_color(obj, lv_color_hex(0x00d1f0), LV_PART_MAIN | LV_STATE_DEFAULT);
                                            lv_obj_set_style_text_font(obj, &ui_font_icon_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                                            lv_obj_set_style_bg_color(obj, lv_color_hex(0x053345), LV_PART_MAIN | LV_STATE_DEFAULT);
                                            lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
                                            lv_obj_set_style_radius(obj, 7, LV_PART_MAIN | LV_STATE_DEFAULT);
                                            lv_obj_set_style_clip_corner(obj, false, LV_PART_MAIN | LV_STATE_DEFAULT);
                                            lv_obj_set_style_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
                                            lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN | LV_STATE_DEFAULT);
                                            lv_label_set_text_static(obj, "X");
                                        }
                                    }
                                }
                                {
                                    // btnRoomTempTargetDecrease
                                    lv_obj_t *obj = lv_btn_create(parent_obj);
                                    objects.btn_room_temp_target_decrease = obj;
                                    lv_obj_set_pos(obj, 236, -3);
                                    lv_obj_set_size(obj, 84, 46);
                                    lv_obj_set_style_text_color(obj, lv_color_hex(0x21d3f3), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_font(obj, &ui_font_robotomono_bold_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_bg_color(obj, lv_color_hex(0x1d293d), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_border_color(obj, lv_color_hex(0x314158), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_border_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_border_color(obj, lv_color_hex(0x314158), LV_PART_MAIN | LV_STATE_CHECKED | LV_STATE_PRESSED);
                                    lv_obj_set_style_bg_color(obj, lv_color_hex(0x314158), LV_PART_MAIN | LV_STATE_CHECKED | LV_STATE_PRESSED);
                                    {
                                        lv_obj_t *parent_obj = obj;
                                        {
                                            lv_obj_t *obj = lv_label_create(parent_obj);
                                            lv_obj_set_pos(obj, 0, 0);
                                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                            lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                                            lv_label_set_text_static(obj, "-");
                                        }
                                    }
                                }
                                {
                                    // btnRoomTempTargetIncrease
                                    lv_obj_t *obj = lv_btn_create(parent_obj);
                                    objects.btn_room_temp_target_increase = obj;
                                    lv_obj_set_pos(obj, 344, -3);
                                    lv_obj_set_size(obj, 84, 46);
                                    lv_obj_set_style_text_color(obj, lv_color_hex(0xd2536a), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_font(obj, &ui_font_robotomono_bold_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_bg_color(obj, lv_color_hex(0x1d293d), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_border_color(obj, lv_color_hex(0x314158), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_border_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_border_color(obj, lv_color_hex(0x314158), LV_PART_MAIN | LV_STATE_CHECKED | LV_STATE_PRESSED);
                                    lv_obj_set_style_bg_color(obj, lv_color_hex(0x314158), LV_PART_MAIN | LV_STATE_CHECKED | LV_STATE_PRESSED);
                                    {
                                        lv_obj_t *parent_obj = obj;
                                        {
                                            lv_obj_t *obj = lv_label_create(parent_obj);
                                            lv_obj_set_pos(obj, 0, 0);
                                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                            lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                                            lv_label_set_text_static(obj, "+");
                                        }
                                    }
                                }
                            }
                        }
                        {
                            lv_obj_t *obj = lv_obj_create(parent_obj);
                            objects.obj29 = obj;
                            lv_obj_set_pos(obj, -6, 76);
                            lv_obj_set_size(obj, 228, 75);
                            lv_obj_clear_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
                            lv_obj_set_style_bg_color(obj, lv_color_hex(0x0c1529), LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_border_color(obj, lv_color_hex(0x292c31), LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
                            {
                                lv_obj_t *parent_obj = obj;
                                {
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.obj30 = obj;
                                    lv_obj_set_pos(obj, -8, -6);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_obj_set_style_text_font(obj, &ui_font_robotmono_12, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_color(obj, lv_color_hex(0x7c8ba2), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text_static(obj, "Aussenluft");
                                }
                                {
                                    // lblRoomTempTarget_1
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.lbl_room_temp_target_1 = obj;
                                    lv_obj_set_pos(obj, -8, 15);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_label_set_long_mode(obj, LV_LABEL_LONG_CLIP);
                                    lv_obj_set_style_text_font(obj, &ui_font_robotomono_bold_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_color(obj, lv_color_hex(0x00bcff), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text(obj, "");
                                }
                                {
                                    // lblTemperatureUnit_4
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.lbl_temperature_unit_4 = obj;
                                    lv_obj_set_pos(obj, 67, 15);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_obj_set_style_text_font(obj, &ui_font_robotomono_bold_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_color(obj, lv_color_hex(0x00bcff), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text(obj, "");
                                }
                                {
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.obj31 = obj;
                                    lv_obj_set_pos(obj, 174, 7);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_obj_set_style_text_font(obj, &ui_font_icon_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_color(obj, lv_color_hex(0x00bcff), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text_static(obj, "k");
                                }
                            }
                        }
                        {
                            lv_obj_t *obj = lv_obj_create(parent_obj);
                            objects.obj32 = obj;
                            lv_obj_set_pos(obj, 227, 76);
                            lv_obj_set_size(obj, 228, 75);
                            lv_obj_clear_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
                            lv_obj_set_style_bg_color(obj, lv_color_hex(0x0c1529), LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_border_color(obj, lv_color_hex(0x292c31), LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
                            {
                                lv_obj_t *parent_obj = obj;
                                {
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.obj33 = obj;
                                    lv_obj_set_pos(obj, -8, -6);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_obj_set_style_text_font(obj, &ui_font_robotmono_12, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_color(obj, lv_color_hex(0x7c8ba2), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text_static(obj, "Zuluft");
                                }
                                {
                                    // lblRoomTempTarget_2
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.lbl_room_temp_target_2 = obj;
                                    lv_obj_set_pos(obj, -8, 15);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_label_set_long_mode(obj, LV_LABEL_LONG_CLIP);
                                    lv_obj_set_style_text_font(obj, &ui_font_robotomono_bold_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_color(obj, lv_color_hex(0x53e9fc), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text(obj, "");
                                }
                                {
                                    // lblTemperatureUnit_5
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.lbl_temperature_unit_5 = obj;
                                    lv_obj_set_pos(obj, 67, 15);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_obj_set_style_text_font(obj, &ui_font_robotomono_bold_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_color(obj, lv_color_hex(0x53e9fc), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text(obj, "");
                                }
                                {
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.obj34 = obj;
                                    lv_obj_set_pos(obj, 174, 7);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_obj_set_style_text_font(obj, &ui_font_icon_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_color(obj, lv_color_hex(0x53e9fc), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text_static(obj, "l");
                                }
                            }
                        }
                        {
                            lv_obj_t *obj = lv_obj_create(parent_obj);
                            objects.obj35 = obj;
                            lv_obj_set_pos(obj, -5, 156);
                            lv_obj_set_size(obj, 227, 75);
                            lv_obj_clear_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
                            lv_obj_set_style_bg_color(obj, lv_color_hex(0x0c1529), LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_border_color(obj, lv_color_hex(0x292c31), LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
                            {
                                lv_obj_t *parent_obj = obj;
                                {
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.obj36 = obj;
                                    lv_obj_set_pos(obj, -8, -6);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_obj_set_style_text_font(obj, &ui_font_robotmono_12, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_color(obj, lv_color_hex(0x7c8ba2), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text_static(obj, "Abluft");
                                }
                                {
                                    // lblRoomTempTarget_3
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.lbl_room_temp_target_3 = obj;
                                    lv_obj_set_pos(obj, -8, 15);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_label_set_long_mode(obj, LV_LABEL_LONG_CLIP);
                                    lv_obj_set_style_text_font(obj, &ui_font_robotomono_bold_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_color(obj, lv_color_hex(0xffb900), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text(obj, "");
                                }
                                {
                                    // lblTemperatureUnit_6
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.lbl_temperature_unit_6 = obj;
                                    lv_obj_set_pos(obj, 67, 15);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_obj_set_style_text_font(obj, &ui_font_robotomono_bold_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_color(obj, lv_color_hex(0xffb900), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text(obj, "");
                                }
                                {
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.obj37 = obj;
                                    lv_obj_set_pos(obj, 174, 7);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_obj_set_style_text_font(obj, &ui_font_icon_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_color(obj, lv_color_hex(0xffb900), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text_static(obj, "X");
                                }
                            }
                        }
                        {
                            lv_obj_t *obj = lv_obj_create(parent_obj);
                            objects.obj38 = obj;
                            lv_obj_set_pos(obj, 227, 156);
                            lv_obj_set_size(obj, 228, 75);
                            lv_obj_clear_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
                            lv_obj_set_style_bg_color(obj, lv_color_hex(0x0c1529), LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_border_color(obj, lv_color_hex(0x292c31), LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
                            {
                                lv_obj_t *parent_obj = obj;
                                {
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.obj39 = obj;
                                    lv_obj_set_pos(obj, -8, -6);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_obj_set_style_text_font(obj, &ui_font_robotmono_12, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_color(obj, lv_color_hex(0x7c8ba2), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text_static(obj, "Fortluft ");
                                }
                                {
                                    // lblRoomTempTarget_4
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.lbl_room_temp_target_4 = obj;
                                    lv_obj_set_pos(obj, -8, 15);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_label_set_long_mode(obj, LV_LABEL_LONG_CLIP);
                                    lv_obj_set_style_text_font(obj, &ui_font_robotomono_bold_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_color(obj, lv_color_hex(0x7c8ba2), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text(obj, "");
                                }
                                {
                                    // lblTemperatureUnit_7
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.lbl_temperature_unit_7 = obj;
                                    lv_obj_set_pos(obj, 67, 15);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_obj_set_style_text_font(obj, &ui_font_robotomono_bold_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_color(obj, lv_color_hex(0x7c8ba2), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text(obj, "");
                                }
                                {
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.obj40 = obj;
                                    lv_obj_set_pos(obj, 174, 7);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_obj_set_style_text_font(obj, &ui_font_icon_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_color(obj, lv_color_hex(0x7c8ba2), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text_static(obj, "k");
                                }
                            }
                        }
                        {
                            lv_obj_t *obj = lv_obj_create(parent_obj);
                            objects.obj41 = obj;
                            lv_obj_set_pos(obj, -6, 238);
                            lv_obj_set_size(obj, 460, 75);
                            lv_obj_clear_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
                            lv_obj_set_style_bg_color(obj, lv_color_hex(0x0c1529), LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_border_color(obj, lv_color_hex(0x292c31), LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
                            {
                                lv_obj_t *parent_obj = obj;
                                {
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.obj42 = obj;
                                    lv_obj_set_pos(obj, 38, 22);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_obj_set_style_text_font(obj, &ui_font_robotmono_12, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_color(obj, lv_color_hex(0x7c8ba2), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text_static(obj, "Kreuz-Gegenstrom-Wärmetauscher");
                                }
                                {
                                    // lblRoomTempTarget_5
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.lbl_room_temp_target_5 = obj;
                                    lv_obj_set_pos(obj, 38, 4);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_label_set_long_mode(obj, LV_LABEL_LONG_CLIP);
                                    lv_obj_set_style_text_font(obj, &ui_font_robotomono_14, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_color(obj, lv_color_hex(0x7c8ba2), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text_static(obj, "Wärmerückgewinnung (WRG)");
                                }
                                {
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.obj43 = obj;
                                    lv_obj_set_pos(obj, -209, 1);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_font(obj, &ui_font_icon_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_color(obj, lv_color_hex(0x53e9fc), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text_static(obj, "E");
                                }
                                {
                                    // lblCurrentEfficiency_1
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.lbl_current_efficiency_1 = obj;
                                    lv_obj_set_pos(obj, -38, 6);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_label_set_long_mode(obj, LV_LABEL_LONG_CLIP);
                                    lv_obj_set_style_text_font(obj, &ui_font_robotomono_bold_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_color(obj, lv_color_hex(0x00d492), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_align(obj, LV_ALIGN_TOP_RIGHT, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text(obj, "");
                                }
                                {
                                    // lblRoomTempTarget_7
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.lbl_room_temp_target_7 = obj;
                                    lv_obj_set_pos(obj, 393, 6);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_label_set_long_mode(obj, LV_LABEL_LONG_CLIP);
                                    lv_obj_set_style_text_font(obj, &ui_font_robotomono_bold_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_color(obj, lv_color_hex(0x00d492), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text_static(obj, "%");
                                }
                            }
                        }
                        {
                            lv_obj_t *obj = lv_obj_create(parent_obj);
                            objects.obj44 = obj;
                            lv_obj_set_pos(obj, -5, 321);
                            lv_obj_set_size(obj, 227, 33);
                            lv_obj_clear_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
                            lv_obj_set_style_bg_color(obj, lv_color_hex(0x0c1529), LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_border_color(obj, lv_color_hex(0x292c31), LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
                            {
                                lv_obj_t *parent_obj = obj;
                                {
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.obj45 = obj;
                                    lv_obj_set_pos(obj, 22, -8);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_label_set_long_mode(obj, LV_LABEL_LONG_CLIP);
                                    lv_obj_set_style_text_font(obj, &ui_font_robotmono_12, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_color(obj, lv_color_hex(0x7c8ba2), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text_static(obj, "Feuchtigkeit");
                                }
                                {
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.obj46 = obj;
                                    lv_obj_set_pos(obj, -93, 0);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_font(obj, &ui_font_icon_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_color(obj, lv_color_hex(0x53e9fc), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text_static(obj, "g");
                                }
                                {
                                    // lblMoisture
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.lbl_moisture = obj;
                                    lv_obj_set_pos(obj, -39, -9);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_label_set_long_mode(obj, LV_LABEL_LONG_CLIP);
                                    lv_obj_set_style_text_font(obj, &ui_font_robotomono_14, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_color(obj, lv_color_hex(0xffffff), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_align(obj, LV_ALIGN_TOP_RIGHT, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text(obj, "");
                                }
                                {
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.obj47 = obj;
                                    lv_obj_set_pos(obj, 157, -9);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_label_set_long_mode(obj, LV_LABEL_LONG_CLIP);
                                    lv_obj_set_style_text_font(obj, &ui_font_robotomono_14, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_color(obj, lv_color_hex(0xffffff), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text_static(obj, "% RH");
                                }
                            }
                        }
                        {
                            lv_obj_t *obj = lv_obj_create(parent_obj);
                            objects.obj48 = obj;
                            lv_obj_set_pos(obj, 227, 321);
                            lv_obj_set_size(obj, 227, 33);
                            lv_obj_clear_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
                            lv_obj_set_style_bg_color(obj, lv_color_hex(0x0c1529), LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_border_color(obj, lv_color_hex(0x292c31), LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
                            {
                                lv_obj_t *parent_obj = obj;
                                {
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.obj49 = obj;
                                    lv_obj_set_pos(obj, 22, -8);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_label_set_long_mode(obj, LV_LABEL_LONG_CLIP);
                                    lv_obj_set_style_text_font(obj, &ui_font_robotmono_12, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_color(obj, lv_color_hex(0x7c8ba2), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text_static(obj, "CO2-Gehalt");
                                }
                                {
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.obj50 = obj;
                                    lv_obj_set_pos(obj, -93, 0);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_font(obj, &ui_font_icon_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_color(obj, lv_color_hex(0x00d492), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text_static(obj, "D");
                                }
                                {
                                    // lblMoisture_1
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.lbl_moisture_1 = obj;
                                    lv_obj_set_pos(obj, -39, -9);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_label_set_long_mode(obj, LV_LABEL_LONG_CLIP);
                                    lv_obj_set_style_text_font(obj, &ui_font_robotomono_14, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_color(obj, lv_color_hex(0xffffff), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_align(obj, LV_ALIGN_TOP_RIGHT, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text(obj, "");
                                }
                                {
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.obj51 = obj;
                                    lv_obj_set_pos(obj, 157, -9);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_label_set_long_mode(obj, LV_LABEL_LONG_CLIP);
                                    lv_obj_set_style_text_font(obj, &ui_font_robotomono_14, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_color(obj, lv_color_hex(0xffffff), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text_static(obj, "PPM");
                                }
                            }
                        }
                    }
                }
                {
                    // BypassFilterTab
                    lv_obj_t *obj = lv_tabview_add_tab(parent_obj, "BypassFilter");
                    objects.bypass_filter_tab = obj;
                    lv_obj_clear_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
                    {
                        lv_obj_t *parent_obj = obj;
                        {
                            lv_obj_t *obj = lv_obj_create(parent_obj);
                            objects.obj52 = obj;
                            lv_obj_set_pos(obj, -6, -5);
                            lv_obj_set_size(obj, 460, 172);
                            lv_obj_clear_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
                            lv_obj_set_style_bg_color(obj, lv_color_hex(0x0c1529), LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_border_color(obj, lv_color_hex(0x292c31), LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
                            {
                                lv_obj_t *parent_obj = obj;
                                {
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.obj53 = obj;
                                    lv_obj_set_pos(obj, -5, 7);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_obj_set_style_bg_color(obj, lv_color_hex(0x0c1529), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_font(obj, &ui_font_icon_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_color(obj, lv_color_hex(0xffb900), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text_static(obj, "4");
                                }
                                {
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.obj54 = obj;
                                    lv_obj_set_pos(obj, 35, -5);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_obj_set_style_text_font(obj, &ui_font_robotomono_14, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_color(obj, lv_color_hex(0xffffff), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text_static(obj, "Bypassklappe (Sommer-Kühlung)");
                                }
                                {
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.obj55 = obj;
                                    lv_obj_set_pos(obj, 35, 13);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_obj_set_style_text_font(obj, &ui_font_robotmono_12, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_color(obj, lv_color_hex(0x525f74), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text_static(obj, "Umgeht den Wärmetauscher bei\nkühlen Sommernächt");
                                }
                                {
                                    lv_obj_t *obj = lv_obj_create(parent_obj);
                                    objects.obj56 = obj;
                                    lv_obj_set_pos(obj, -5, 50);
                                    lv_obj_set_size(obj, 436, 32);
                                    lv_obj_clear_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
                                    lv_obj_set_style_text_color(obj, lv_color_hex(0xfafafa), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_bg_color(obj, lv_color_hex(0x1d293d), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_border_color(obj, lv_color_hex(0x314158), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    {
                                        lv_obj_t *parent_obj = obj;
                                        {
                                            // lblCurrentBypassState
                                            lv_obj_t *obj = lv_label_create(parent_obj);
                                            objects.lbl_current_bypass_state = obj;
                                            lv_obj_set_pos(obj, -6, -15);
                                            lv_obj_set_size(obj, 415, 28);
                                            lv_obj_set_style_text_color(obj, lv_color_hex(0x00d1f0), LV_PART_MAIN | LV_STATE_DEFAULT);
                                            lv_obj_set_style_text_font(obj, &ui_font_robotomono_bold_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                                            lv_obj_set_style_bg_color(obj, lv_color_hex(0x1d293d), LV_PART_MAIN | LV_STATE_DEFAULT);
                                            lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
                                            lv_obj_set_style_radius(obj, 7, LV_PART_MAIN | LV_STATE_DEFAULT);
                                            lv_obj_set_style_clip_corner(obj, false, LV_PART_MAIN | LV_STATE_DEFAULT);
                                            lv_obj_set_style_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
                                            lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                                            lv_label_set_text(obj, "");
                                        }
                                    }
                                }
                                {
                                    // btnBypassAuto
                                    lv_obj_t *obj = lv_btn_create(parent_obj);
                                    objects.btn_bypass_auto = obj;
                                    lv_obj_set_pos(obj, -5, 89);
                                    lv_obj_set_size(obj, 138, 59);
                                    lv_obj_add_flag(obj, LV_OBJ_FLAG_CHECKABLE);
                                    lv_obj_set_style_bg_color(obj, lv_color_hex(0x0c1529), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_border_color(obj, lv_color_hex(0x292c31), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_color(obj, lv_color_hex(0x4edff2), LV_PART_MAIN | LV_STATE_CHECKED);
                                    lv_obj_set_style_bg_color(obj, lv_color_hex(0x053345), LV_PART_MAIN | LV_STATE_CHECKED);
                                    lv_obj_set_style_border_color(obj, lv_color_hex(0x00a7c7), LV_PART_MAIN | LV_STATE_CHECKED);
                                    {
                                        lv_obj_t *parent_obj = obj;
                                        {
                                            lv_obj_t *obj = lv_label_create(parent_obj);
                                            lv_obj_set_pos(obj, 7, 12);
                                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                            lv_obj_set_style_text_font(obj, &ui_font_icon_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                                            lv_label_set_text_static(obj, "9");
                                        }
                                        {
                                            lv_obj_t *obj = lv_label_create(parent_obj);
                                            lv_obj_set_pos(obj, 10, -1);
                                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                            lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                                            lv_obj_set_style_text_font(obj, &ui_font_robotomono_bold_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                                            lv_label_set_text_static(obj, "Auto");
                                        }
                                    }
                                }
                                {
                                    // btnBypassManualOff
                                    lv_obj_t *obj = lv_btn_create(parent_obj);
                                    objects.btn_bypass_manual_off = obj;
                                    lv_obj_set_pos(obj, 293, 89);
                                    lv_obj_set_size(obj, 138, 59);
                                    lv_obj_add_flag(obj, LV_OBJ_FLAG_CHECKABLE);
                                    lv_obj_set_style_bg_color(obj, lv_color_hex(0x0c1529), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_border_color(obj, lv_color_hex(0x292c31), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_color(obj, lv_color_hex(0x9cabf5), LV_PART_MAIN | LV_STATE_CHECKED);
                                    lv_obj_set_style_bg_color(obj, lv_color_hex(0x1e1a4d), LV_PART_MAIN | LV_STATE_CHECKED);
                                    lv_obj_set_style_border_color(obj, lv_color_hex(0x615fff), LV_PART_MAIN | LV_STATE_CHECKED);
                                    {
                                        lv_obj_t *parent_obj = obj;
                                        {
                                            lv_obj_t *obj = lv_label_create(parent_obj);
                                            lv_obj_set_pos(obj, 36, 1);
                                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                            lv_obj_set_style_text_font(obj, &ui_font_robotmono_12, LV_PART_MAIN | LV_STATE_DEFAULT);
                                            lv_label_set_text_static(obj, "Manuell");
                                        }
                                        {
                                            lv_obj_t *obj = lv_label_create(parent_obj);
                                            lv_obj_set_pos(obj, 7, 12);
                                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                            lv_obj_set_style_text_font(obj, &ui_font_icon_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                                            lv_label_set_text_static(obj, "7");
                                        }
                                        {
                                            lv_obj_t *obj = lv_label_create(parent_obj);
                                            lv_obj_set_pos(obj, 8, 9);
                                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                            lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                                            lv_obj_set_style_text_font(obj, &ui_font_robotomono_bold_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                                            lv_label_set_text_static(obj, "Zu");
                                        }
                                    }
                                }
                                {
                                    // btnBypassManualOn
                                    lv_obj_t *obj = lv_btn_create(parent_obj);
                                    objects.btn_bypass_manual_on = obj;
                                    lv_obj_set_pos(obj, 144, 89);
                                    lv_obj_set_size(obj, 138, 59);
                                    lv_obj_add_flag(obj, LV_OBJ_FLAG_CHECKABLE);
                                    lv_obj_set_style_bg_color(obj, lv_color_hex(0x0c1529), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_border_color(obj, lv_color_hex(0x292c31), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_color(obj, lv_color_hex(0xfacd2f), LV_PART_MAIN | LV_STATE_CHECKED);
                                    lv_obj_set_style_bg_color(obj, lv_color_hex(0x461901), LV_PART_MAIN | LV_STATE_CHECKED);
                                    lv_obj_set_style_border_color(obj, lv_color_hex(0xfacd2f), LV_PART_MAIN | LV_STATE_CHECKED);
                                    {
                                        lv_obj_t *parent_obj = obj;
                                        {
                                            lv_obj_t *obj = lv_label_create(parent_obj);
                                            lv_obj_set_pos(obj, 7, 12);
                                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                            lv_obj_set_style_text_font(obj, &ui_font_icon_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                                            lv_label_set_text_static(obj, "5");
                                        }
                                        {
                                            lv_obj_t *obj = lv_label_create(parent_obj);
                                            lv_obj_set_pos(obj, 35, 1);
                                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                            lv_obj_set_style_text_font(obj, &ui_font_robotmono_12, LV_PART_MAIN | LV_STATE_DEFAULT);
                                            lv_label_set_text_static(obj, "Manuell");
                                        }
                                        {
                                            lv_obj_t *obj = lv_label_create(parent_obj);
                                            lv_obj_set_pos(obj, 7, 9);
                                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                            lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                                            lv_obj_set_style_text_font(obj, &ui_font_robotomono_bold_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                                            lv_label_set_text_static(obj, "Auf");
                                        }
                                    }
                                }
                            }
                        }
                        {
                            lv_obj_t *obj = lv_obj_create(parent_obj);
                            objects.obj57 = obj;
                            lv_obj_set_pos(obj, -6, 169);
                            lv_obj_set_size(obj, 460, 185);
                            lv_obj_clear_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
                            lv_obj_set_style_bg_color(obj, lv_color_hex(0x0c1529), LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_border_color(obj, lv_color_hex(0x292c31), LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
                            {
                                lv_obj_t *parent_obj = obj;
                                {
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.obj58 = obj;
                                    lv_obj_set_pos(obj, -5, 7);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_obj_set_style_bg_color(obj, lv_color_hex(0x0c1529), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_font(obj, &ui_font_icon_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_color(obj, lv_color_hex(0x00bc7d), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text_static(obj, "o");
                                }
                                {
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.obj59 = obj;
                                    lv_obj_set_pos(obj, 35, -5);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_obj_set_style_text_font(obj, &ui_font_robotomono_14, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_color(obj, lv_color_hex(0xffffff), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text_static(obj, "Filterwechselanzeige");
                                }
                                {
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.obj60 = obj;
                                    lv_obj_set_pos(obj, 35, 13);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_obj_set_style_text_font(obj, &ui_font_robotmono_12, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_color(obj, lv_color_hex(0x525f74), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text_static(obj, "Zuluft- und Abluftfilter");
                                }
                                {
                                    // btnFilterReset
                                    lv_obj_t *obj = lv_btn_create(parent_obj);
                                    objects.btn_filter_reset = obj;
                                    lv_obj_set_pos(obj, -5, 114);
                                    lv_obj_set_size(obj, 436, 50);
                                    lv_obj_set_style_bg_color(obj, lv_color_hex(0xec8000), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_border_color(obj, lv_color_hex(0x292c31), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_color(obj, lv_color_hex(0x020618), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_bg_color(obj, lv_color_hex(0xfcb700), LV_PART_MAIN | LV_STATE_CHECKED | LV_STATE_PRESSED);
                                    {
                                        lv_obj_t *parent_obj = obj;
                                        {
                                            lv_obj_t *obj = lv_label_create(parent_obj);
                                            lv_obj_set_pos(obj, 85, 2);
                                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                            lv_obj_set_style_text_font(obj, &ui_font_icon_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                                            lv_label_set_text_static(obj, "t");
                                        }
                                        {
                                            lv_obj_t *obj = lv_label_create(parent_obj);
                                            lv_obj_set_pos(obj, 18, 0);
                                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                            lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                                            lv_obj_set_style_text_font(obj, &ui_font_robotomono_14, LV_PART_MAIN | LV_STATE_DEFAULT);
                                            lv_label_set_text_static(obj, "Filterwechsel zurücksetzen");
                                        }
                                    }
                                }
                                {
                                    // barFilterLife
                                    lv_obj_t *obj = lv_bar_create(parent_obj);
                                    objects.bar_filter_life = obj;
                                    lv_obj_set_pos(obj, -4, 64);
                                    lv_obj_set_size(obj, 436, 10);
                                    lv_bar_set_value(obj, 25, LV_ANIM_OFF);
                                }
                                {
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    lv_obj_set_pos(obj, -4, 41);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_obj_set_style_text_font(obj, &ui_font_robotmono_12, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text_static(obj, "Restlaufzeit Filter:");
                                }
                                {
                                    // lblFilterLifeDays
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.lbl_filter_life_days = obj;
                                    lv_obj_set_pos(obj, -267, 41);
                                    lv_obj_set_size(obj, 23, LV_SIZE_CONTENT);
                                    lv_obj_set_style_text_font(obj, &ui_font_robotmono_12, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_align(obj, LV_ALIGN_TOP_RIGHT, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text(obj, "");
                                }
                                {
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    lv_obj_set_pos(obj, 161, 41);
                                    lv_obj_set_size(obj, 35, LV_SIZE_CONTENT);
                                    lv_obj_set_style_text_font(obj, &ui_font_robotmono_12, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text_static(obj, "Tage");
                                }
                                {
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    lv_obj_set_pos(obj, 419, 41);
                                    lv_obj_set_size(obj, 12, LV_SIZE_CONTENT);
                                    lv_obj_set_style_text_font(obj, &ui_font_robotmono_12, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text_static(obj, "%");
                                }
                                {
                                    // lblFilterLifePercent
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.lbl_filter_life_percent = obj;
                                    lv_obj_set_pos(obj, -8, 41);
                                    lv_obj_set_size(obj, 23, LV_SIZE_CONTENT);
                                    lv_obj_set_style_text_font(obj, &ui_font_robotmono_12, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_align(obj, LV_ALIGN_TOP_RIGHT, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text(obj, "");
                                }
                                {
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    lv_obj_set_pos(obj, -4, 81);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_obj_set_style_text_font(obj, &ui_font_robotmono_12, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text_static(obj, "Betrieb: ");
                                }
                                {
                                    // lblWorkingHours
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.lbl_working_hours = obj;
                                    lv_obj_set_pos(obj, 56, 81);
                                    lv_obj_set_size(obj, 82, LV_SIZE_CONTENT);
                                    lv_label_set_long_mode(obj, LV_LABEL_LONG_CLIP);
                                    lv_obj_set_style_text_font(obj, &ui_font_robotmono_12, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text(obj, "");
                                }
                                {
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    lv_obj_set_pos(obj, 138, 81);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_obj_set_style_text_font(obj, &ui_font_robotmono_12, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text_static(obj, "Std.");
                                }
                                {
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    lv_obj_set_pos(obj, 254, 81);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_obj_set_style_text_font(obj, &ui_font_robotmono_12, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text_static(obj, "Letzter Reset:");
                                }
                                {
                                    // lblLastFitlterReset
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.lbl_last_fitlter_reset = obj;
                                    lv_obj_set_pos(obj, 356, 81);
                                    lv_obj_set_size(obj, 75, LV_SIZE_CONTENT);
                                    lv_label_set_long_mode(obj, LV_LABEL_LONG_CLIP);
                                    lv_obj_set_style_text_font(obj, &ui_font_robotmono_12, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text(obj, "");
                                }
                            }
                        }
                    }
                }
                {
                    // EnergyTab
                    lv_obj_t *obj = lv_tabview_add_tab(parent_obj, "Energie");
                    objects.energy_tab = obj;
                    lv_obj_clear_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
                    {
                        lv_obj_t *parent_obj = obj;
                        {
                            lv_obj_t *obj = lv_obj_create(parent_obj);
                            objects.obj61 = obj;
                            lv_obj_set_pos(obj, -6, -5);
                            lv_obj_set_size(obj, 460, 75);
                            lv_obj_clear_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
                            lv_obj_set_style_bg_color(obj, lv_color_hex(0x0c1529), LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_border_color(obj, lv_color_hex(0x292c31), LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
                            {
                                lv_obj_t *parent_obj = obj;
                                {
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.obj62 = obj;
                                    lv_obj_set_pos(obj, 55, -5);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_obj_set_style_text_font(obj, &ui_font_robotmono_12, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_color(obj, lv_color_hex(0x7c8ba2), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text_static(obj, "Echtzeit-Leistungsaufnahme");
                                }
                                {
                                    // lblTotalPowerConsumption
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.lbl_total_power_consumption = obj;
                                    lv_obj_set_pos(obj, 45, 15);
                                    lv_obj_set_size(obj, 77, LV_SIZE_CONTENT);
                                    lv_label_set_long_mode(obj, LV_LABEL_LONG_CLIP);
                                    lv_obj_set_style_text_font(obj, &ui_font_robotomono_bold_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_color(obj, lv_color_hex(0xcf8f00), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text(obj, "");
                                }
                                {
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.obj63 = obj;
                                    lv_obj_set_pos(obj, 127, 15);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_obj_set_style_text_font(obj, &ui_font_robotomono_bold_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_color(obj, lv_color_hex(0xcf8f00), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text_static(obj, "W");
                                }
                                {
                                    lv_obj_t *obj = lv_obj_create(parent_obj);
                                    objects.obj64 = obj;
                                    lv_obj_set_pos(obj, 0, -3);
                                    lv_obj_set_size(obj, 45, 46);
                                    lv_obj_clear_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
                                    lv_obj_set_style_text_color(obj, lv_color_hex(0xfafafa), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_bg_color(obj, lv_color_hex(0x461901), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_border_color(obj, lv_color_hex(0x963c00), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    {
                                        lv_obj_t *parent_obj = obj;
                                        {
                                            lv_obj_t *obj = lv_label_create(parent_obj);
                                            objects.obj65 = obj;
                                            lv_obj_set_pos(obj, -6, -5);
                                            lv_obj_set_size(obj, 24, 24);
                                            lv_obj_set_style_text_font(obj, &ui_font_icon_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                                            lv_obj_set_style_text_color(obj, lv_color_hex(0xcf8f00), LV_PART_MAIN | LV_STATE_DEFAULT);
                                            lv_label_set_text_static(obj, "r");
                                        }
                                    }
                                }
                                {
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.obj66 = obj;
                                    lv_obj_set_pos(obj, 308, -3);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_obj_set_style_text_font(obj, &ui_font_robotmono_12, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_color(obj, lv_color_hex(0x7c8ba2), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text_static(obj, "Hochrechnung Tag:");
                                }
                                {
                                    // lblTotalPowerConsumptionPerDay
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.lbl_total_power_consumption_per_day = obj;
                                    lv_obj_set_pos(obj, -30, 16);
                                    lv_obj_set_size(obj, 87, LV_SIZE_CONTENT);
                                    lv_obj_set_style_text_font(obj, &ui_font_robotmono_12, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_color(obj, lv_color_hex(0xffffff), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_align(obj, LV_ALIGN_TOP_RIGHT, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text(obj, "");
                                }
                                {
                                    // lblTotalPowerConsumptionPerDay_1
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.lbl_total_power_consumption_per_day_1 = obj;
                                    lv_obj_set_pos(obj, 401, 16);
                                    lv_obj_set_size(obj, 26, LV_SIZE_CONTENT);
                                    lv_obj_set_style_text_font(obj, &ui_font_robotmono_12, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_color(obj, lv_color_hex(0xffffff), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text_static(obj, "kWh");
                                }
                            }
                        }
                        {
                            lv_obj_t *obj = lv_obj_create(parent_obj);
                            objects.obj67 = obj;
                            lv_obj_set_pos(obj, -6, 73);
                            lv_obj_set_size(obj, 460, 75);
                            lv_obj_clear_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
                            lv_obj_set_style_bg_color(obj, lv_color_hex(0x0c1529), LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_border_color(obj, lv_color_hex(0x292c31), LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
                            {
                                lv_obj_t *parent_obj = obj;
                                {
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.obj68 = obj;
                                    lv_obj_set_pos(obj, 55, -5);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_obj_set_style_text_font(obj, &ui_font_robotmono_12, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_color(obj, lv_color_hex(0x7c8ba2), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text_static(obj, "Ersparte Heizenergie (WRG)");
                                }
                                {
                                    // lblTotalPowerConsumption_1
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.lbl_total_power_consumption_1 = obj;
                                    lv_obj_set_pos(obj, 45, 15);
                                    lv_obj_set_size(obj, 77, LV_SIZE_CONTENT);
                                    lv_label_set_long_mode(obj, LV_LABEL_LONG_CLIP);
                                    lv_obj_set_style_text_font(obj, &ui_font_robotomono_bold_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_color(obj, lv_color_hex(0x5ee9b5), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text(obj, "");
                                }
                                {
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.obj69 = obj;
                                    lv_obj_set_pos(obj, 127, 15);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_obj_set_style_text_font(obj, &ui_font_robotomono_bold_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_color(obj, lv_color_hex(0x5ee9b5), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text_static(obj, "kWh/Tag");
                                }
                                {
                                    lv_obj_t *obj = lv_obj_create(parent_obj);
                                    objects.obj70 = obj;
                                    lv_obj_set_pos(obj, 0, -3);
                                    lv_obj_set_size(obj, 45, 46);
                                    lv_obj_clear_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
                                    lv_obj_set_style_text_color(obj, lv_color_hex(0xfafafa), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_bg_color(obj, lv_color_hex(0x013e30), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_border_color(obj, lv_color_hex(0x007652), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    {
                                        lv_obj_t *parent_obj = obj;
                                        {
                                            lv_obj_t *obj = lv_label_create(parent_obj);
                                            objects.obj71 = obj;
                                            lv_obj_set_pos(obj, -6, -5);
                                            lv_obj_set_size(obj, 24, 24);
                                            lv_obj_set_style_text_font(obj, &ui_font_icon_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                                            lv_obj_set_style_text_color(obj, lv_color_hex(0x5ee9b5), LV_PART_MAIN | LV_STATE_DEFAULT);
                                            lv_label_set_text_static(obj, "l");
                                        }
                                    }
                                }
                                {
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.obj72 = obj;
                                    lv_obj_set_pos(obj, 294, -2);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_obj_set_style_text_font(obj, &ui_font_robotmono_12, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_color(obj, lv_color_hex(0x7c8ba2), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text_static(obj, "Hochrechnung Monat:");
                                }
                                {
                                    // lblTotalPowerConsumptionPerDay_2
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.lbl_total_power_consumption_per_day_2 = obj;
                                    lv_obj_set_pos(obj, -30, 16);
                                    lv_obj_set_size(obj, 87, LV_SIZE_CONTENT);
                                    lv_obj_set_style_text_font(obj, &ui_font_robotmono_12, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_color(obj, lv_color_hex(0xffffff), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_align(obj, LV_ALIGN_TOP_RIGHT, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text(obj, "");
                                }
                                {
                                    // lblTotalPowerConsumptionPerDay_3
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.lbl_total_power_consumption_per_day_3 = obj;
                                    lv_obj_set_pos(obj, 401, 16);
                                    lv_obj_set_size(obj, 26, LV_SIZE_CONTENT);
                                    lv_obj_set_style_text_font(obj, &ui_font_robotmono_12, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_color(obj, lv_color_hex(0xffffff), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text_static(obj, "kWh");
                                }
                            }
                        }
                        {
                            lv_obj_t *obj = lv_obj_create(parent_obj);
                            objects.obj73 = obj;
                            lv_obj_set_pos(obj, -6, 152);
                            lv_obj_set_size(obj, 460, 160);
                            lv_obj_clear_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
                            lv_obj_set_style_bg_color(obj, lv_color_hex(0x0c1529), LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_border_color(obj, lv_color_hex(0x292c31), LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
                            {
                                lv_obj_t *parent_obj = obj;
                                {
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.obj74 = obj;
                                    lv_obj_set_pos(obj, 0, -10);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_obj_set_style_text_font(obj, &ui_font_icon_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_color(obj, lv_color_hex(0x01b2d1), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text_static(obj, "A");
                                }
                                {
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.obj75 = obj;
                                    lv_obj_set_pos(obj, 29, -6);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_obj_set_style_text_font(obj, &ui_font_robotmono_12, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_color(obj, lv_color_hex(0x7c8ba2), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text_static(obj, "Verlauf (Letzte 24 Std.)");
                                }
                                {
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.obj76 = obj;
                                    lv_obj_set_pos(obj, 338, -2);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_obj_set_style_text_font(obj, &ui_font_robotmono_12, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_color(obj, lv_color_hex(0x7c8ba2), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text_static(obj, "Max:");
                                }
                                {
                                    // lblTotalPowerConsumptionPerDayMax
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.lbl_total_power_consumption_per_day_max = obj;
                                    lv_obj_set_pos(obj, -15, -2);
                                    lv_obj_set_size(obj, 43, LV_SIZE_CONTENT);
                                    lv_obj_set_style_text_font(obj, &ui_font_robotmono_12, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_color(obj, lv_color_hex(0xffffff), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_align(obj, LV_ALIGN_TOP_RIGHT, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text(obj, "");
                                }
                                {
                                    // lblTotalPowerConsumptionPerDay_5
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.lbl_total_power_consumption_per_day_5 = obj;
                                    lv_obj_set_pos(obj, 414, -2);
                                    lv_obj_set_size(obj, 13, LV_SIZE_CONTENT);
                                    lv_obj_set_style_text_font(obj, &ui_font_robotmono_12, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_color(obj, lv_color_hex(0xffffff), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text_static(obj, "W");
                                }
                                {
                                    // chartPowerPowerConsumption
                                    lv_obj_t *obj = lv_chart_create(parent_obj);
                                    objects.chart_power_power_consumption = obj;
                                    lv_obj_set_pos(obj, -2, 25);
                                    lv_obj_set_size(obj, 429, 106);
                                }
                            }
                        }
                        {
                            lv_obj_t *obj = lv_obj_create(parent_obj);
                            objects.obj77 = obj;
                            lv_obj_set_pos(obj, -6, 316);
                            lv_obj_set_size(obj, 460, 37);
                            lv_obj_clear_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
                            lv_obj_set_style_bg_color(obj, lv_color_hex(0x0c1529), LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_border_color(obj, lv_color_hex(0x292c31), LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
                            {
                                lv_obj_t *parent_obj = obj;
                                {
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.obj78 = obj;
                                    lv_obj_set_pos(obj, 0, -7);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_obj_set_style_text_font(obj, &ui_font_robotmono_12, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_color(obj, lv_color_hex(0x7c8ba2), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text_static(obj, "Verbrauch/Monat:");
                                }
                                {
                                    // lblTotalPowerConsumptionPerDayMax_1
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.lbl_total_power_consumption_per_day_max_1 = obj;
                                    lv_obj_set_pos(obj, -240, -7);
                                    lv_obj_set_size(obj, 64, LV_SIZE_CONTENT);
                                    lv_obj_set_style_text_font(obj, &ui_font_robotmono_12, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_color(obj, lv_color_hex(0xffffff), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_align(obj, LV_ALIGN_TOP_RIGHT, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text(obj, "");
                                }
                                {
                                    // lblTotalPowerConsumptionPerDay_6
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.lbl_total_power_consumption_per_day_6 = obj;
                                    lv_obj_set_pos(obj, 191, -7);
                                    lv_obj_set_size(obj, 34, LV_SIZE_CONTENT);
                                    lv_obj_set_style_text_font(obj, &ui_font_robotmono_12, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_color(obj, lv_color_hex(0xffffff), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text_static(obj, "kWh");
                                }
                            }
                        }
                    }
                }
                {
                    // TimetableTab
                    lv_obj_t *obj = lv_tabview_add_tab(parent_obj, "Zeitplan");
                    objects.timetable_tab = obj;
                    lv_obj_clear_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
                    {
                        lv_obj_t *parent_obj = obj;
                        {
                            lv_obj_t *obj = lv_btnmatrix_create(parent_obj);
                            objects.obj79 = obj;
                            lv_obj_set_pos(obj, -9, -5);
                            lv_obj_set_size(obj, 463, 64);
                            static const char *map[8] = {
                                "Mo",
                                "Di",
                                "Mi",
                                "Do",
                                "Fr",
                                "Sa",
                                "So",
                                NULL,
                            };
                            lv_btnmatrix_set_map(obj, map);
                            lv_obj_set_style_border_color(obj, lv_color_hex(0x292c31), LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_pad_row(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_pad_column(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_bg_color(obj, lv_color_hex(0x0f172b), LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_bg_color(obj, lv_color_hex(0x0f172b), LV_PART_ITEMS | LV_STATE_DEFAULT);
                            lv_obj_set_style_bg_color(obj, lv_color_hex(0x008fb4), LV_PART_ITEMS | LV_STATE_PRESSED);
                        }
                        {
                            // lstTimeTable
                            lv_obj_t *obj = lv_list_create(parent_obj);
                            objects.lst_time_table = obj;
                            lv_obj_set_pos(obj, -9, 66);
                            lv_obj_set_size(obj, 463, 235);
                            lv_obj_set_style_width(obj, 44, LV_PART_SCROLLBAR | LV_STATE_DEFAULT);
                            lv_obj_set_style_min_height(obj, 44, LV_PART_SCROLLBAR | LV_STATE_DEFAULT);
                        }
                        {
                            // btnBypassAuto_3
                            lv_obj_t *obj = lv_btn_create(parent_obj);
                            objects.btn_bypass_auto_3 = obj;
                            lv_obj_set_pos(obj, 224, 309);
                            lv_obj_set_size(obj, 227, 42);
                            lv_obj_set_style_bg_color(obj, lv_color_hex(0x0c1529), LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_border_color(obj, lv_color_hex(0x292c31), LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_bg_color(obj, lv_color_hex(0x0092b8), LV_PART_MAIN | LV_STATE_PRESSED);
                            {
                                lv_obj_t *parent_obj = obj;
                                {
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.obj80 = obj;
                                    lv_obj_set_pos(obj, 11, -3);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_obj_set_style_text_font(obj, &ui_font_icon_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_color(obj, lv_color_hex(0x0092b8), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text_static(obj, "0");
                                }
                                {
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    lv_obj_set_pos(obj, 38, 0);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_obj_set_style_text_font(obj, &ui_font_robotomono_14, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text_static(obj, "Auf Woche kopieren");
                                }
                            }
                        }
                        {
                            // btnBypassAuto_2
                            lv_obj_t *obj = lv_btn_create(parent_obj);
                            objects.btn_bypass_auto_2 = obj;
                            lv_obj_set_pos(obj, -9, 309);
                            lv_obj_set_size(obj, 229, 42);
                            lv_obj_set_style_bg_color(obj, lv_color_hex(0x0c1529), LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_border_color(obj, lv_color_hex(0x292c31), LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_bg_color(obj, lv_color_hex(0x0092b8), LV_PART_MAIN | LV_STATE_PRESSED);
                            {
                                lv_obj_t *parent_obj = obj;
                                {
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.obj81 = obj;
                                    lv_obj_set_pos(obj, 28, -4);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_obj_set_style_text_font(obj, &ui_font_robotomono_bold_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_color(obj, lv_color_hex(0x0092b8), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text_static(obj, "+");
                                }
                                {
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    lv_obj_set_pos(obj, 56, 1);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_obj_set_style_text_font(obj, &ui_font_robotomono_14, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text_static(obj, "Zeitfenster + ");
                                }
                            }
                        }
                    }
                }
                {
                    // SettingTab
                    lv_obj_t *obj = lv_tabview_add_tab(parent_obj, "Einstellung");
                    objects.setting_tab = obj;
                    lv_obj_clear_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
                    {
                        lv_obj_t *parent_obj = obj;
                        {
                            // pnWlanPasswordInput
                            lv_obj_t *obj = lv_obj_create(parent_obj);
                            objects.pn_wlan_password_input = obj;
                            lv_obj_set_pos(obj, -6, -10);
                            lv_obj_set_size(obj, 463, 367);
                            lv_obj_clear_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
                            {
                                lv_obj_t *parent_obj = obj;
                                {
                                    lv_obj_t *obj = lv_keyboard_create(parent_obj);
                                    objects.obj87 = obj;
                                    lv_obj_set_pos(obj, -1, 49);
                                    lv_obj_set_size(obj, 432, 285);
                                    lv_obj_set_style_align(obj, LV_ALIGN_DEFAULT, LV_PART_MAIN | LV_STATE_DEFAULT);
                                }
                                {
                                    // taWlanPassword
                                    lv_obj_t *obj = lv_textarea_create(parent_obj);
                                    objects.ta_wlan_password = obj;
                                    lv_obj_set_pos(obj, -3, -10);
                                    lv_obj_set_size(obj, 351, 53);
                                    lv_textarea_set_max_length(obj, 128);
                                    lv_textarea_set_placeholder_text(obj, "Password");
                                    lv_textarea_set_one_line(obj, true);
                                    lv_textarea_set_password_mode(obj, true);
                                    lv_obj_add_event_cb(obj, event_handler_cb_main_ta_wlan_password, LV_EVENT_ALL, 0);
                                    lv_obj_set_style_bg_color(obj, lv_color_hex(0xffffff), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_color(obj, lv_color_hex(0x020202), LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_font(obj, &ui_font_robotomono_bold_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                                }
                                {
                                    lv_obj_t *obj = lv_btn_create(parent_obj);
                                    lv_obj_set_pos(obj, 358, -9);
                                    lv_obj_set_size(obj, 78, 50);
                                    {
                                        lv_obj_t *parent_obj = obj;
                                        {
                                            // btnCancelPasswordInput
                                            lv_obj_t *obj = lv_label_create(parent_obj);
                                            objects.btn_cancel_password_input = obj;
                                            lv_obj_set_pos(obj, 0, 0);
                                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                            lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                                            lv_obj_set_style_text_font(obj, &ui_font_icon_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                                            lv_obj_set_style_text_color(obj, lv_color_hex(0xec0000), LV_PART_MAIN | LV_STATE_DEFAULT);
                                            lv_label_set_text_static(obj, "u");
                                        }
                                    }
                                }
                            }
                        }
                        {
                            lv_obj_t *obj = lv_tabview_create(parent_obj, LV_DIR_TOP, 32);
                            lv_obj_set_pos(obj, -7, -10);
                            lv_obj_set_size(obj, 464, 373);
                            lv_tabview_set_act(obj, 1, LV_ANIM_OFF);
                            {
                                lv_obj_t *parent_obj = obj;
                                {
                                    lv_obj_t *obj = lv_tabview_add_tab(parent_obj, "WLAN");
                                    lv_obj_clear_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
                                    {
                                        lv_obj_t *parent_obj = obj;
                                        {
                                            lv_obj_t *obj = lv_obj_create(parent_obj);
                                            objects.obj82 = obj;
                                            lv_obj_set_pos(obj, -7, -10);
                                            lv_obj_set_size(obj, 464, 76);
                                            lv_obj_clear_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
                                            lv_obj_set_style_bg_color(obj, lv_color_hex(0x0c1529), LV_PART_MAIN | LV_STATE_DEFAULT);
                                            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
                                            {
                                                lv_obj_t *parent_obj = obj;
                                                {
                                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                                    objects.obj88 = obj;
                                                    lv_obj_set_pos(obj, 59, -5);
                                                    lv_obj_set_size(obj, 320, LV_SIZE_CONTENT);
                                                    lv_label_set_long_mode(obj, LV_LABEL_LONG_SCROLL);
                                                    lv_obj_set_style_text_font(obj, &ui_font_robotomono_bold_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                                                    lv_label_set_text(obj, "");
                                                }
                                                {
                                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                                    objects.obj83 = obj;
                                                    lv_obj_set_pos(obj, 57, 23);
                                                    lv_obj_set_size(obj, 320, LV_SIZE_CONTENT);
                                                    lv_label_set_long_mode(obj, LV_LABEL_LONG_SCROLL_CIRCULAR);
                                                    lv_obj_set_style_text_font(obj, &ui_font_robotmono_12, LV_PART_MAIN | LV_STATE_DEFAULT);
                                                    lv_obj_set_style_text_color(obj, lv_color_hex(0x626f86), LV_PART_MAIN | LV_STATE_DEFAULT);
                                                    lv_label_set_text(obj, "");
                                                }
                                                {
                                                    lv_obj_t *obj = lv_obj_create(parent_obj);
                                                    objects.obj84 = obj;
                                                    lv_obj_set_pos(obj, 0, -3);
                                                    lv_obj_set_size(obj, 45, 46);
                                                    lv_obj_clear_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
                                                    lv_obj_set_style_text_color(obj, lv_color_hex(0xfafafa), LV_PART_MAIN | LV_STATE_DEFAULT);
                                                    lv_obj_set_style_border_color(obj, lv_color_hex(0x006045), LV_PART_MAIN | LV_STATE_DEFAULT);
                                                    lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
                                                    lv_obj_set_style_bg_color(obj, lv_color_hex(0x002c22), LV_PART_MAIN | LV_STATE_DEFAULT);
                                                    {
                                                        lv_obj_t *parent_obj = obj;
                                                        {
                                                            lv_obj_t *obj = lv_label_create(parent_obj);
                                                            objects.obj85 = obj;
                                                            lv_obj_set_pos(obj, -7, -7);
                                                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                                            lv_obj_set_style_text_color(obj, lv_color_hex(0x00d492), LV_PART_MAIN | LV_STATE_DEFAULT);
                                                            lv_obj_set_style_text_font(obj, &ui_font_icon_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                                                            lv_obj_set_style_bg_color(obj, lv_color_hex(0x002c22), LV_PART_MAIN | LV_STATE_DEFAULT);
                                                            lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
                                                            lv_obj_set_style_radius(obj, 7, LV_PART_MAIN | LV_STATE_DEFAULT);
                                                            lv_obj_set_style_clip_corner(obj, false, LV_PART_MAIN | LV_STATE_DEFAULT);
                                                            lv_obj_set_style_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
                                                            lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN | LV_STATE_DEFAULT);
                                                            lv_label_set_text_static(obj, "R");
                                                        }
                                                    }
                                                }
                                                {
                                                    // btnRefreshCurrentConnection
                                                    lv_obj_t *obj = lv_btn_create(parent_obj);
                                                    objects.btn_refresh_current_connection = obj;
                                                    lv_obj_set_pos(obj, 381, -2);
                                                    lv_obj_set_size(obj, 44, 46);
                                                    lv_obj_set_style_text_color(obj, lv_color_hex(0x21d3f3), LV_PART_MAIN | LV_STATE_DEFAULT);
                                                    lv_obj_set_style_text_font(obj, &ui_font_robotomono_bold_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                                                    lv_obj_set_style_bg_color(obj, lv_color_hex(0x1d293d), LV_PART_MAIN | LV_STATE_DEFAULT);
                                                    lv_obj_set_style_border_color(obj, lv_color_hex(0x314158), LV_PART_MAIN | LV_STATE_DEFAULT);
                                                    lv_obj_set_style_border_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
                                                    lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
                                                    lv_obj_set_style_border_color(obj, lv_color_hex(0x314158), LV_PART_MAIN | LV_STATE_CHECKED | LV_STATE_PRESSED);
                                                    lv_obj_set_style_bg_color(obj, lv_color_hex(0x314158), LV_PART_MAIN | LV_STATE_CHECKED | LV_STATE_PRESSED);
                                                    {
                                                        lv_obj_t *parent_obj = obj;
                                                        {
                                                            lv_obj_t *obj = lv_label_create(parent_obj);
                                                            lv_obj_set_pos(obj, 0, 0);
                                                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                                            lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                                                            lv_obj_set_style_text_font(obj, &ui_font_icon_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                                                            lv_label_set_text_static(obj, "p");
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                        {
                                            lv_obj_t *obj = lv_label_create(parent_obj);
                                            lv_obj_set_pos(obj, -7, 70);
                                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                            lv_obj_set_style_text_font(obj, &ui_font_robotmono_12, LV_PART_MAIN | LV_STATE_DEFAULT);
                                            lv_label_set_text_static(obj, "Verfügbare WLAN-Netze (Scan)");
                                        }
                                        {
                                            // lstFoundWlanNetworks
                                            lv_obj_t *obj = lv_list_create(parent_obj);
                                            objects.lst_found_wlan_networks = obj;
                                            lv_obj_set_pos(obj, -6, 92);
                                            lv_obj_set_size(obj, 447, 223);
                                            lv_obj_set_style_width(obj, 44, LV_PART_SCROLLBAR | LV_STATE_DEFAULT);
                                            lv_obj_set_style_min_height(obj, 44, LV_PART_SCROLLBAR | LV_STATE_DEFAULT);
                                        }
                                    }
                                }
                                {
                                    lv_obj_t *obj = lv_tabview_add_tab(parent_obj, "Uhrzeit");
                                    lv_obj_clear_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
                                    {
                                        lv_obj_t *parent_obj = obj;
                                        {
                                            lv_obj_t *obj = lv_obj_create(parent_obj);
                                            lv_obj_set_pos(obj, -13, -6);
                                            lv_obj_set_size(obj, 226, 83);
                                            lv_obj_clear_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
                                            {
                                                lv_obj_t *parent_obj = obj;
                                                {
                                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                                    lv_obj_set_pos(obj, -7, -10);
                                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                                    lv_obj_set_style_text_font(obj, &ui_font_robotmono_12, LV_PART_MAIN | LV_STATE_DEFAULT);
                                                    lv_label_set_text_static(obj, "Stunde");
                                                }
                                                {
                                                    lv_obj_t *obj = lv_obj_create(parent_obj);
                                                    lv_obj_set_pos(obj, -7, 11);
                                                    lv_obj_set_size(obj, 49, 44);
                                                    lv_obj_clear_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
                                                    {
                                                        lv_obj_t *parent_obj = obj;
                                                        {
                                                            // ClockSettingHour
                                                            lv_obj_t *obj = lv_label_create(parent_obj);
                                                            objects.clock_setting_hour = obj;
                                                            lv_obj_set_pos(obj, -8, -9);
                                                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                                            lv_obj_set_style_text_font(obj, &ui_font_robotomono_bold_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                                                            lv_label_set_text_static(obj, "00");
                                                        }
                                                    }
                                                }
                                                {
                                                    // btnHourInc
                                                    lv_obj_t *obj = lv_btn_create(parent_obj);
                                                    objects.btn_hour_inc = obj;
                                                    lv_obj_set_pos(obj, 49, 11);
                                                    lv_obj_set_size(obj, 72, 44);
                                                    lv_obj_set_style_text_font(obj, &ui_font_robotomono_bold_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                                                    {
                                                        lv_obj_t *parent_obj = obj;
                                                        {
                                                            lv_obj_t *obj = lv_label_create(parent_obj);
                                                            lv_obj_set_pos(obj, 0, 0);
                                                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                                            lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                                                            lv_label_set_text_static(obj, "+");
                                                        }
                                                    }
                                                }
                                                {
                                                    // btnHourDec
                                                    lv_obj_t *obj = lv_btn_create(parent_obj);
                                                    objects.btn_hour_dec = obj;
                                                    lv_obj_set_pos(obj, 124, 11);
                                                    lv_obj_set_size(obj, 72, 44);
                                                    lv_obj_set_style_text_font(obj, &ui_font_robotomono_bold_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                                                    {
                                                        lv_obj_t *parent_obj = obj;
                                                        {
                                                            lv_obj_t *obj = lv_label_create(parent_obj);
                                                            lv_obj_set_pos(obj, 0, 0);
                                                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                                            lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                                                            lv_label_set_text_static(obj, "-");
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                        {
                                            lv_obj_t *obj = lv_obj_create(parent_obj);
                                            lv_obj_set_pos(obj, 218, -6);
                                            lv_obj_set_size(obj, 226, 83);
                                            lv_obj_clear_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
                                            {
                                                lv_obj_t *parent_obj = obj;
                                                {
                                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                                    lv_obj_set_pos(obj, -7, -10);
                                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                                    lv_obj_set_style_text_font(obj, &ui_font_robotmono_12, LV_PART_MAIN | LV_STATE_DEFAULT);
                                                    lv_label_set_text_static(obj, "Minute");
                                                }
                                                {
                                                    lv_obj_t *obj = lv_obj_create(parent_obj);
                                                    lv_obj_set_pos(obj, -7, 11);
                                                    lv_obj_set_size(obj, 49, 44);
                                                    lv_obj_clear_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
                                                    {
                                                        lv_obj_t *parent_obj = obj;
                                                        {
                                                            // ClockSettingMinute
                                                            lv_obj_t *obj = lv_label_create(parent_obj);
                                                            objects.clock_setting_minute = obj;
                                                            lv_obj_set_pos(obj, -8, -9);
                                                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                                            lv_obj_set_style_text_font(obj, &ui_font_robotomono_bold_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                                                            lv_label_set_text_static(obj, "00");
                                                        }
                                                    }
                                                }
                                                {
                                                    // btnMinuteInc
                                                    lv_obj_t *obj = lv_btn_create(parent_obj);
                                                    objects.btn_minute_inc = obj;
                                                    lv_obj_set_pos(obj, 48, 11);
                                                    lv_obj_set_size(obj, 72, 44);
                                                    lv_obj_set_style_text_font(obj, &ui_font_robotomono_bold_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                                                    {
                                                        lv_obj_t *parent_obj = obj;
                                                        {
                                                            lv_obj_t *obj = lv_label_create(parent_obj);
                                                            lv_obj_set_pos(obj, 0, 0);
                                                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                                            lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                                                            lv_label_set_text_static(obj, "+");
                                                        }
                                                    }
                                                }
                                                {
                                                    // btnMinuteDec
                                                    lv_obj_t *obj = lv_btn_create(parent_obj);
                                                    objects.btn_minute_dec = obj;
                                                    lv_obj_set_pos(obj, 123, 10);
                                                    lv_obj_set_size(obj, 72, 44);
                                                    lv_obj_set_style_text_font(obj, &ui_font_robotomono_bold_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                                                    {
                                                        lv_obj_t *parent_obj = obj;
                                                        {
                                                            lv_obj_t *obj = lv_label_create(parent_obj);
                                                            lv_obj_set_pos(obj, 0, 0);
                                                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                                            lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                                                            lv_label_set_text_static(obj, "-");
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                        {
                                            lv_obj_t *obj = lv_obj_create(parent_obj);
                                            lv_obj_set_pos(obj, -13, 87);
                                            lv_obj_set_size(obj, 454, 92);
                                            lv_obj_clear_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
                                            {
                                                lv_obj_t *parent_obj = obj;
                                                {
                                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                                    lv_obj_set_pos(obj, -7, -7);
                                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                                    lv_obj_set_style_text_font(obj, &ui_font_robotmono_12, LV_PART_MAIN | LV_STATE_DEFAULT);
                                                    lv_label_set_text_static(obj, "Zeitzone");
                                                }
                                                {
                                                    // TimezoneSelector
                                                    lv_obj_t *obj = lv_dropdown_create(parent_obj);
                                                    objects.timezone_selector = obj;
                                                    lv_obj_set_pos(obj, -7, 16);
                                                    lv_obj_set_size(obj, 433, LV_SIZE_CONTENT);
                                                    lv_dropdown_set_options_static(obj, "UTC-12:00 (Baker Island)\nUTC-11:00 (Samoa)\nUTC-10:00 (Hawaii)\nUTC-09:00 (Alaska)\nUTC-08:00 (Pacific Time)\nUTC-07:00 (Mountain Time)\nUTC-06:00 (Central Time)\nUTC-05:00 (Eastern Time)\nUTC-04:00 (Atlantic Time)\nUTC-03:00 (Buenos Aires)\nUTC-02:00 (Mid-Atlantic)\nUTC-01:00 (Azores)\nUTC+00:00 (London / GMT)\nUTC+01:00 (Berlin / Paris)\nUTC+02:00 (Eastern Europe)\nUTC+03:00 (Moscow / Nairobi)\nUTC+04:00 (Dubai)\nUTC+05:00 (Karachi)\nUTC+06:00 (Dhaka)\nUTC+07:00 (Bangkok / Jakarta)\nUTC+08:00 (Hong Kong / Beijing)\nUTC+09:00 (Tokyo / Seoul)\nUTC+10:00 (Sydney / Melbourne)\nUTC+11:00 (Solomon Islands)\nUTC+12:00 (Auckland)\nUTC+13:00 (Tonga)\nUTC+14:00 (Line Islands)\n");
                                                    lv_dropdown_set_selected(obj, 0);
                                                }
                                            }
                                        }
                                        {
                                            // swTimeSource
                                            lv_obj_t *obj = lv_switch_create(parent_obj);
                                            objects.sw_time_source = obj;
                                            lv_obj_set_pos(obj, -16, 196);
                                            lv_obj_set_size(obj, 92, 43);
                                        }
                                        {
                                            lv_obj_t *obj = lv_label_create(parent_obj);
                                            lv_obj_set_pos(obj, 90, 208);
                                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                            lv_obj_set_style_text_font(obj, &ui_font_robotomono_14, LV_PART_MAIN | LV_STATE_DEFAULT);
                                            lv_label_set_text_static(obj, "Manuell / Zeitserver");
                                        }
                                        {
                                            // swDaylightSavingTime
                                            lv_obj_t *obj = lv_switch_create(parent_obj);
                                            objects.sw_daylight_saving_time = obj;
                                            lv_obj_set_pos(obj, -16, 257);
                                            lv_obj_set_size(obj, 92, 43);
                                        }
                                        {
                                            lv_obj_t *obj = lv_label_create(parent_obj);
                                            lv_obj_set_pos(obj, 90, 269);
                                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                            lv_obj_set_style_text_font(obj, &ui_font_robotomono_14, LV_PART_MAIN | LV_STATE_DEFAULT);
                                            lv_label_set_text_static(obj, "Automatische Sommerzeit (EU-Regel)");
                                        }
                                    }
                                }
                                {
                                    lv_obj_t *obj = lv_tabview_add_tab(parent_obj, "Display");
                                    lv_obj_clear_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
                                    {
                                        lv_obj_t *parent_obj = obj;
                                        {
                                            lv_obj_t *obj = lv_label_create(parent_obj);
                                            lv_obj_set_pos(obj, -14, -2);
                                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                            lv_obj_set_style_text_font(obj, &ui_font_robotmono_12, LV_PART_MAIN | LV_STATE_DEFAULT);
                                            lv_label_set_text_static(obj, "Displayabdunkelung");
                                        }
                                        {
                                            lv_obj_t *obj = lv_label_create(parent_obj);
                                            lv_obj_set_pos(obj, -15, 127);
                                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                            lv_obj_set_style_text_font(obj, &ui_font_robotmono_12, LV_PART_MAIN | LV_STATE_DEFAULT);
                                            lv_label_set_text_static(obj, "Komplette Abdunkelung");
                                        }
                                        {
                                            lv_obj_t *obj = lv_obj_create(parent_obj);
                                            lv_obj_set_pos(obj, -14, 27);
                                            lv_obj_set_size(obj, 226, 83);
                                            lv_obj_clear_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
                                            {
                                                lv_obj_t *parent_obj = obj;
                                                {
                                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                                    lv_obj_set_pos(obj, -7, -10);
                                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                                    lv_obj_set_style_text_font(obj, &ui_font_robotmono_12, LV_PART_MAIN | LV_STATE_DEFAULT);
                                                    lv_label_set_text_static(obj, "Minuten");
                                                }
                                                {
                                                    lv_obj_t *obj = lv_obj_create(parent_obj);
                                                    lv_obj_set_pos(obj, -7, 11);
                                                    lv_obj_set_size(obj, 49, 44);
                                                    lv_obj_clear_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
                                                    {
                                                        lv_obj_t *parent_obj = obj;
                                                        {
                                                            // MinutesFadeOut
                                                            lv_obj_t *obj = lv_label_create(parent_obj);
                                                            objects.minutes_fade_out = obj;
                                                            lv_obj_set_pos(obj, -8, -9);
                                                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                                            lv_obj_set_style_text_font(obj, &ui_font_robotomono_bold_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                                                            lv_label_set_text_static(obj, "00");
                                                        }
                                                    }
                                                }
                                                {
                                                    // btnMinuteFadeoutInc
                                                    lv_obj_t *obj = lv_btn_create(parent_obj);
                                                    objects.btn_minute_fadeout_inc = obj;
                                                    lv_obj_set_pos(obj, 48, 11);
                                                    lv_obj_set_size(obj, 72, 44);
                                                    lv_obj_set_style_text_font(obj, &ui_font_robotomono_bold_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                                                    {
                                                        lv_obj_t *parent_obj = obj;
                                                        {
                                                            lv_obj_t *obj = lv_label_create(parent_obj);
                                                            lv_obj_set_pos(obj, 0, 0);
                                                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                                            lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                                                            lv_label_set_text_static(obj, "+");
                                                        }
                                                    }
                                                }
                                                {
                                                    // btnMinuteFadeoutDec
                                                    lv_obj_t *obj = lv_btn_create(parent_obj);
                                                    objects.btn_minute_fadeout_dec = obj;
                                                    lv_obj_set_pos(obj, 122, 11);
                                                    lv_obj_set_size(obj, 72, 44);
                                                    lv_obj_set_style_text_font(obj, &ui_font_robotomono_bold_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                                                    {
                                                        lv_obj_t *parent_obj = obj;
                                                        {
                                                            lv_obj_t *obj = lv_label_create(parent_obj);
                                                            lv_obj_set_pos(obj, 0, 0);
                                                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                                            lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                                                            lv_label_set_text_static(obj, "-");
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                        {
                                            lv_obj_t *obj = lv_obj_create(parent_obj);
                                            lv_obj_set_pos(obj, 217, 28);
                                            lv_obj_set_size(obj, 226, 83);
                                            lv_obj_clear_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
                                            {
                                                lv_obj_t *parent_obj = obj;
                                                {
                                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                                    lv_obj_set_pos(obj, -7, -10);
                                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                                    lv_obj_set_style_text_font(obj, &ui_font_robotmono_12, LV_PART_MAIN | LV_STATE_DEFAULT);
                                                    lv_label_set_text_static(obj, "Helligkeit");
                                                }
                                                {
                                                    // sliderDimmedSubstractValue
                                                    lv_obj_t *obj = lv_slider_create(parent_obj);
                                                    objects.slider_dimmed_substract_value = obj;
                                                    lv_obj_set_pos(obj, 9, 18);
                                                    lv_obj_set_size(obj, 173, 31);
                                                    lv_slider_set_range(obj, 1, 30);
                                                    lv_obj_add_event_cb(obj, event_handler_cb_main_slider_dimmed_substract_value, LV_EVENT_ALL, 0);
                                                }
                                            }
                                        }
                                        {
                                            // swDisplayTurnoffEnable
                                            lv_obj_t *obj = lv_switch_create(parent_obj);
                                            objects.sw_display_turnoff_enable = obj;
                                            lv_obj_set_pos(obj, -14, 154);
                                            lv_obj_set_size(obj, 92, 43);
                                        }
                                        {
                                            // selectDisplayTurnoffTimeStart
                                            lv_obj_t *obj = lv_dropdown_create(parent_obj);
                                            objects.select_display_turnoff_time_start = obj;
                                            lv_obj_set_pos(obj, 101, 155);
                                            lv_obj_set_size(obj, 150, LV_SIZE_CONTENT);
                                            lv_dropdown_set_options_static(obj, "");
                                            lv_dropdown_set_selected(obj, 0);
                                        }
                                        {
                                            lv_obj_t *obj = lv_label_create(parent_obj);
                                            lv_obj_set_pos(obj, 261, 168);
                                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                            lv_obj_set_style_text_font(obj, &ui_font_robotmono_12, LV_PART_MAIN | LV_STATE_DEFAULT);
                                            lv_label_set_text_static(obj, "bis");
                                        }
                                        {
                                            // selectDisplayTurnoffTimeEnd
                                            lv_obj_t *obj = lv_dropdown_create(parent_obj);
                                            objects.select_display_turnoff_time_end = obj;
                                            lv_obj_set_pos(obj, 293, 154);
                                            lv_obj_set_size(obj, 150, LV_SIZE_CONTENT);
                                            lv_dropdown_set_options_static(obj, "");
                                            lv_dropdown_set_selected(obj, 0);
                                        }
                                    }
                                }
                                {
                                    lv_obj_t *obj = lv_tabview_add_tab(parent_obj, "Auto");
                                    lv_obj_clear_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
                                    {
                                        lv_obj_t *parent_obj = obj;
                                        {
                                            // swModbusEnable
                                            lv_obj_t *obj = lv_switch_create(parent_obj);
                                            objects.sw_modbus_enable = obj;
                                            lv_obj_set_pos(obj, -6, 5);
                                            lv_obj_set_size(obj, 92, 43);
                                        }
                                        {
                                            lv_obj_t *obj = lv_label_create(parent_obj);
                                            lv_obj_set_pos(obj, 110, 17);
                                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                            lv_obj_set_style_text_font(obj, &ui_font_robotomono_14, LV_PART_MAIN | LV_STATE_DEFAULT);
                                            lv_label_set_text_static(obj, "MODBUS-Server aktivieren");
                                        }
                                        {
                                            // txtModbusPort
                                            lv_obj_t *obj = lv_textarea_create(parent_obj);
                                            objects.txt_modbus_port = obj;
                                            lv_obj_set_pos(obj, -4, 59);
                                            lv_obj_set_size(obj, 90, 48);
                                            lv_textarea_set_accepted_chars(obj, "0123456789");
                                            lv_textarea_set_max_length(obj, 128);
                                            lv_textarea_set_placeholder_text(obj, "406");
                                            lv_textarea_set_one_line(obj, true);
                                            lv_textarea_set_password_mode(obj, false);
                                            lv_obj_clear_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
                                            lv_obj_set_style_text_font(obj, &ui_font_robotomono_bold_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                                            lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                                        }
                                        {
                                            lv_obj_t *obj = lv_label_create(parent_obj);
                                            lv_obj_set_pos(obj, 110, 74);
                                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                            lv_obj_set_style_text_font(obj, &ui_font_robotomono_14, LV_PART_MAIN | LV_STATE_DEFAULT);
                                            lv_label_set_text_static(obj, "MODBUS-Port");
                                        }
                                        {
                                            // kbModbusPort
                                            lv_obj_t *obj = lv_keyboard_create(parent_obj);
                                            objects.kb_modbus_port = obj;
                                            lv_obj_set_pos(obj, -6, 114);
                                            lv_obj_set_size(obj, 439, 187);
                                            lv_keyboard_set_mode(obj, LV_KEYBOARD_MODE_NUMBER);
                                            lv_obj_set_style_align(obj, LV_ALIGN_DEFAULT, LV_PART_MAIN | LV_STATE_DEFAULT);
                                        }
                                    }
                                }
                                {
                                    lv_obj_t *obj = lv_tabview_add_tab(parent_obj, "Log");
                                    lv_obj_clear_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
                                    {
                                        lv_obj_t *parent_obj = obj;
                                        {
                                            // txtLogView
                                            lv_obj_t *obj = lv_textarea_create(parent_obj);
                                            objects.txt_log_view = obj;
                                            lv_obj_set_pos(obj, -9, -7);
                                            lv_obj_set_size(obj, 450, 325);
                                            lv_textarea_set_max_length(obj, 128);
                                            lv_textarea_set_one_line(obj, false);
                                            lv_textarea_set_password_mode(obj, false);
                                            lv_obj_set_style_text_font(obj, &ui_font_robotomono_14, LV_PART_MAIN | LV_STATE_DEFAULT);
                                        }
                                    }
                                }
                                {
                                    lv_obj_t *obj = lv_tabview_add_tab(parent_obj, "Ext");
                                    {
                                        lv_obj_t *parent_obj = obj;
                                        {
                                            // swSensorAvailableTemperatureSupplyAir
                                            lv_obj_t *obj = lv_switch_create(parent_obj);
                                            objects.sw_sensor_available_temperature_supply_air = obj;
                                            lv_obj_set_pos(obj, -5, 2);
                                            lv_obj_set_size(obj, 50, 25);
                                        }
                                        {
                                            lv_obj_t *obj = lv_label_create(parent_obj);
                                            lv_obj_set_pos(obj, 61, 6);
                                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                            lv_obj_set_style_text_font(obj, &ui_font_robotomono_14, LV_PART_MAIN | LV_STATE_DEFAULT);
                                            lv_label_set_text_static(obj, "Temperatursensor Zuluft vorhanden");
                                        }
                                        {
                                            // swSensorAvailableHumidity
                                            lv_obj_t *obj = lv_switch_create(parent_obj);
                                            objects.sw_sensor_available_humidity = obj;
                                            lv_obj_set_pos(obj, -4, 43);
                                            lv_obj_set_size(obj, 50, 25);
                                        }
                                        {
                                            // swSensorAvailableCO2
                                            lv_obj_t *obj = lv_switch_create(parent_obj);
                                            objects.sw_sensor_available_co2 = obj;
                                            lv_obj_set_pos(obj, -5, 84);
                                            lv_obj_set_size(obj, 50, 25);
                                        }
                                        {
                                            lv_obj_t *obj = lv_label_create(parent_obj);
                                            lv_obj_set_pos(obj, 64, 47);
                                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                            lv_obj_set_style_text_font(obj, &ui_font_robotomono_14, LV_PART_MAIN | LV_STATE_DEFAULT);
                                            lv_label_set_text_static(obj, "Feuchtigkeitsensor vorhanden");
                                        }
                                        {
                                            lv_obj_t *obj = lv_label_create(parent_obj);
                                            lv_obj_set_pos(obj, 64, 87);
                                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                            lv_obj_set_style_text_font(obj, &ui_font_robotomono_14, LV_PART_MAIN | LV_STATE_DEFAULT);
                                            lv_label_set_text_static(obj, "CO2 Sensor vorhanden");
                                        }
                                        {
                                            // swActivateSummerSwitchoff
                                            lv_obj_t *obj = lv_switch_create(parent_obj);
                                            objects.sw_activate_summer_switchoff = obj;
                                            lv_obj_set_pos(obj, -5, 125);
                                            lv_obj_set_size(obj, 50, 25);
                                            lv_obj_add_state(obj, LV_STATE_CHECKED);
                                        }
                                        {
                                            lv_obj_t *obj = lv_label_create(parent_obj);
                                            lv_obj_set_pos(obj, 65, 127);
                                            lv_obj_set_size(obj, 368, LV_SIZE_CONTENT);
                                            lv_obj_add_state(obj, LV_STATE_CHECKED);
                                            lv_obj_set_style_text_font(obj, &ui_font_robotomono_14, LV_PART_MAIN | LV_STATE_DEFAULT);
                                            lv_label_set_text_static(obj, "Sommerbetrieb: Lüftung AUS bei hohen Aussentemperaturen");
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        {
            // TabButtonsPanel
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.tab_buttons_panel = obj;
            lv_obj_set_pos(obj, 0, 420);
            lv_obj_set_size(obj, 480, 60);
            lv_obj_clear_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0x0c1529), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0x192438), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // btnChangeViewVentilation
                    lv_obj_t *obj = lv_btn_create(parent_obj);
                    objects.btn_change_view_ventilation = obj;
                    lv_obj_set_pos(obj, -8, -11);
                    lv_obj_set_size(obj, 73, 48);
                    lv_obj_add_event_cb(obj, action_action_ventilation_clicked, LV_EVENT_CLICKED, (void *)0);
                    lv_obj_add_flag(obj, LV_OBJ_FLAG_CHECKABLE);
                    lv_obj_clear_flag(obj, LV_OBJ_FLAG_PRESS_LOCK);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0x0c1529), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0x0092b8), LV_PART_MAIN | LV_STATE_FOCUSED);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0x0b1327), LV_PART_MAIN | LV_STATE_HOVERED);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0x0092b8), LV_PART_MAIN | LV_STATE_CHECKED | LV_STATE_PRESSED);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0x0092b8), LV_PART_MAIN | LV_STATE_CHECKED);
                    {
                        lv_obj_t *parent_obj = obj;
                        {
                            lv_obj_t *obj = lv_label_create(parent_obj);
                            lv_obj_set_pos(obj, 0, -8);
                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                            lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_text_font(obj, &ui_font_icon_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_label_set_text_static(obj, "c");
                        }
                        {
                            lv_obj_t *obj = lv_label_create(parent_obj);
                            lv_obj_set_pos(obj, 0, 10);
                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                            lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_text_font(obj, &ui_font_norm_12, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_label_set_text_static(obj, "Lüftung");
                        }
                    }
                }
                {
                    // btnChangeViewTemperature
                    lv_obj_t *obj = lv_btn_create(parent_obj);
                    objects.btn_change_view_temperature = obj;
                    lv_obj_set_pos(obj, 70, -11);
                    lv_obj_set_size(obj, 73, 48);
                    lv_obj_add_event_cb(obj, action_action_temperature_clicked, LV_EVENT_CLICKED, (void *)1);
                    lv_obj_add_flag(obj, LV_OBJ_FLAG_CHECKABLE);
                    lv_obj_clear_flag(obj, LV_OBJ_FLAG_PRESS_LOCK);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0x0c1529), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0x0092b8), LV_PART_MAIN | LV_STATE_FOCUSED);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0x0b1327), LV_PART_MAIN | LV_STATE_HOVERED);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0x0092b8), LV_PART_MAIN | LV_STATE_CHECKED | LV_STATE_PRESSED);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0x0092b8), LV_PART_MAIN | LV_STATE_CHECKED);
                    {
                        lv_obj_t *parent_obj = obj;
                        {
                            lv_obj_t *obj = lv_label_create(parent_obj);
                            lv_obj_set_pos(obj, 0, -8);
                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                            lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_text_font(obj, &ui_font_icon_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_label_set_text_static(obj, "a");
                        }
                        {
                            lv_obj_t *obj = lv_label_create(parent_obj);
                            lv_obj_set_pos(obj, 0, 10);
                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                            lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_text_font(obj, &ui_font_norm_12, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_label_set_text_static(obj, "Temperatur");
                        }
                    }
                }
                {
                    // btnChangeViewBypassFilter
                    lv_obj_t *obj = lv_btn_create(parent_obj);
                    objects.btn_change_view_bypass_filter = obj;
                    lv_obj_set_pos(obj, 148, -11);
                    lv_obj_set_size(obj, 73, 48);
                    lv_obj_add_event_cb(obj, action_action_bypass_filter_clicked, LV_EVENT_CLICKED, (void *)2);
                    lv_obj_add_flag(obj, LV_OBJ_FLAG_CHECKABLE);
                    lv_obj_clear_flag(obj, LV_OBJ_FLAG_PRESS_LOCK);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0x0c1529), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0x0092b8), LV_PART_MAIN | LV_STATE_FOCUSED);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0x0b1327), LV_PART_MAIN | LV_STATE_HOVERED);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0x0092b8), LV_PART_MAIN | LV_STATE_CHECKED | LV_STATE_PRESSED);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0x0092b8), LV_PART_MAIN | LV_STATE_CHECKED);
                    {
                        lv_obj_t *parent_obj = obj;
                        {
                            lv_obj_t *obj = lv_label_create(parent_obj);
                            lv_obj_set_pos(obj, 0, -8);
                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                            lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_text_font(obj, &ui_font_icon_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_label_set_text_static(obj, "o");
                        }
                        {
                            lv_obj_t *obj = lv_label_create(parent_obj);
                            lv_obj_set_pos(obj, 0, 10);
                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                            lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_text_font(obj, &ui_font_norm_12, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_label_set_text_static(obj, "Bypass/Filter");
                        }
                    }
                }
                {
                    // btnChangeViewEnergy
                    lv_obj_t *obj = lv_btn_create(parent_obj);
                    objects.btn_change_view_energy = obj;
                    lv_obj_set_pos(obj, 226, -11);
                    lv_obj_set_size(obj, 73, 48);
                    lv_obj_add_event_cb(obj, action_action_energy_clicked, LV_EVENT_CLICKED, (void *)3);
                    lv_obj_add_flag(obj, LV_OBJ_FLAG_CHECKABLE);
                    lv_obj_clear_flag(obj, LV_OBJ_FLAG_PRESS_LOCK);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0x0c1529), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0x0092b8), LV_PART_MAIN | LV_STATE_FOCUSED);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0x0b1327), LV_PART_MAIN | LV_STATE_HOVERED);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0x0092b8), LV_PART_MAIN | LV_STATE_CHECKED | LV_STATE_PRESSED);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0x0092b8), LV_PART_MAIN | LV_STATE_CHECKED);
                    {
                        lv_obj_t *parent_obj = obj;
                        {
                            lv_obj_t *obj = lv_label_create(parent_obj);
                            lv_obj_set_pos(obj, 0, -8);
                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                            lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_text_font(obj, &ui_font_icon_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_label_set_text_static(obj, "r");
                        }
                        {
                            lv_obj_t *obj = lv_label_create(parent_obj);
                            lv_obj_set_pos(obj, 0, 10);
                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                            lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_text_font(obj, &ui_font_norm_12, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_label_set_text_static(obj, "Energie");
                        }
                    }
                }
                {
                    // btnChangeViewSchedule
                    lv_obj_t *obj = lv_btn_create(parent_obj);
                    objects.btn_change_view_schedule = obj;
                    lv_obj_set_pos(obj, 304, -11);
                    lv_obj_set_size(obj, 73, 48);
                    lv_obj_add_event_cb(obj, action_action_timetable_clicked, LV_EVENT_CLICKED, (void *)4);
                    lv_obj_add_flag(obj, LV_OBJ_FLAG_CHECKABLE);
                    lv_obj_clear_flag(obj, LV_OBJ_FLAG_PRESS_LOCK);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0x0c1529), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0x0092b8), LV_PART_MAIN | LV_STATE_FOCUSED);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0x0b1327), LV_PART_MAIN | LV_STATE_HOVERED);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0x0092b8), LV_PART_MAIN | LV_STATE_CHECKED | LV_STATE_PRESSED);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0x0092b8), LV_PART_MAIN | LV_STATE_CHECKED);
                    {
                        lv_obj_t *parent_obj = obj;
                        {
                            lv_obj_t *obj = lv_label_create(parent_obj);
                            lv_obj_set_pos(obj, 0, -8);
                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                            lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_text_font(obj, &ui_font_icon_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_label_set_text_static(obj, "a");
                        }
                        {
                            lv_obj_t *obj = lv_label_create(parent_obj);
                            lv_obj_set_pos(obj, 0, 10);
                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                            lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_text_font(obj, &ui_font_norm_12, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_label_set_text_static(obj, "Zeitplan");
                        }
                    }
                }
                {
                    // btnChangeViewSettings
                    lv_obj_t *obj = lv_btn_create(parent_obj);
                    objects.btn_change_view_settings = obj;
                    lv_obj_set_pos(obj, 382, -11);
                    lv_obj_set_size(obj, 73, 48);
                    lv_obj_add_event_cb(obj, action_action_settings_clicked, LV_EVENT_CLICKED, (void *)5);
                    lv_obj_add_flag(obj, LV_OBJ_FLAG_CHECKABLE);
                    lv_obj_clear_flag(obj, LV_OBJ_FLAG_PRESS_LOCK);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0x0c1529), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0x0092b8), LV_PART_MAIN | LV_STATE_FOCUSED);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0x0b1327), LV_PART_MAIN | LV_STATE_HOVERED);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0x0092b8), LV_PART_MAIN | LV_STATE_CHECKED | LV_STATE_PRESSED);
                    lv_obj_set_style_bg_color(obj, lv_color_hex(0x0092b8), LV_PART_MAIN | LV_STATE_CHECKED);
                    {
                        lv_obj_t *parent_obj = obj;
                        {
                            lv_obj_t *obj = lv_label_create(parent_obj);
                            lv_obj_set_pos(obj, 0, -8);
                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                            lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_text_font(obj, &ui_font_icon_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_label_set_text_static(obj, "s");
                        }
                        {
                            lv_obj_t *obj = lv_label_create(parent_obj);
                            lv_obj_set_pos(obj, 0, 10);
                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                            lv_obj_add_event_cb(obj, action_action_settings_clicked, LV_EVENT_PRESSED, (void *)5);
                            lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_text_font(obj, &ui_font_norm_12, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_label_set_text_static(obj, "Einstellung");
                        }
                    }
                }
            }
        }
        {
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.obj86 = obj;
            lv_obj_set_pos(obj, 0, 0);
            lv_obj_set_size(obj, 480, 41);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0x070f23), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0x1a2539), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // lbl_TimeDisplay
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.lbl_time_display = obj;
                    lv_obj_set_pos(obj, 9, 8);
                    lv_obj_set_size(obj, 72, 26);
                    lv_label_set_long_mode(obj, LV_LABEL_LONG_CLIP);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0x01b9d8), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &ui_font_robotomono_bold_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "");
                }
                {
                    // lblSystemNameDisplay
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.lbl_system_name_display = obj;
                    lv_obj_set_pos(obj, 93, 14);
                    lv_obj_set_size(obj, 146, 15);
                    lv_label_set_long_mode(obj, LV_LABEL_LONG_CLIP);
                    lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &ui_font_robotomono_14, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0x7c8ba2), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "");
                }
                {
                    // SystemNameDisplay_Spacer
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.system_name_display_spacer = obj;
                    lv_obj_set_pos(obj, 82, 14);
                    lv_obj_set_size(obj, 12, 15);
                    lv_label_set_long_mode(obj, LV_LABEL_LONG_CLIP);
                    lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &ui_font_robotomono_14, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0x7c8ba2), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "|");
                }
                {
                    // IndicatorFreeze
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.indicator_freeze = obj;
                    lv_obj_set_pos(obj, 398, 8);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_text_font(obj, &ui_font_icon_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0x21d3f3), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0x252424), LV_PART_MAIN | LV_STATE_DISABLED);
                    lv_label_set_text_static(obj, "j");
                }
                {
                    // IndicatorConnection
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.indicator_connection = obj;
                    lv_obj_set_pos(obj, 445, 8);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_text_font(obj, &ui_font_icon_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0x00d492), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0x252424), LV_PART_MAIN | LV_STATE_DISABLED);
                    lv_label_set_text_static(obj, "R");
                }
                {
                    // IndicatorFilter
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.indicator_filter = obj;
                    lv_obj_set_pos(obj, 421, 8);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_text_font(obj, &ui_font_icon_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0xffb900), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0x252424), LV_PART_MAIN | LV_STATE_DISABLED);
                    lv_label_set_text_static(obj, "o");
                }
                {
                    // IndicatorSystemError
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.indicator_system_error = obj;
                    lv_obj_set_pos(obj, 327, 8);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_text_font(obj, &ui_font_icon_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0xff0000), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0x252424), LV_PART_MAIN | LV_STATE_DISABLED);
                    lv_label_set_text_static(obj, "o");
                }
                {
                    // IndicatorCommunicationError
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.indicator_communication_error = obj;
                    lv_obj_set_pos(obj, 351, 8);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_text_font(obj, &ui_font_icon_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0xf32121), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0x252424), LV_PART_MAIN | LV_STATE_DISABLED);
                    lv_label_set_text_static(obj, "s");
                }
                {
                    // lblTemperatureUnit
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.lbl_temperature_unit = obj;
                    lv_obj_set_pos(obj, 299, 8);
                    lv_obj_set_size(obj, 33, 26);
                    lv_label_set_long_mode(obj, LV_LABEL_LONG_CLIP);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0x00d492), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &ui_font_robotomono_bold_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "");
                }
                {
                    // lblVentilationTempExtractAir
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.lbl_ventilation_temp_extract_air = obj;
                    lv_obj_set_pos(obj, 234, 8);
                    lv_obj_set_size(obj, 69, 26);
                    lv_label_set_long_mode(obj, LV_LABEL_LONG_CLIP);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0x00d492), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &ui_font_robotomono_bold_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "");
                }
                {
                    // IndicatorHeat
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.indicator_heat = obj;
                    lv_obj_set_pos(obj, 375, 8);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_text_font(obj, &ui_font_icon_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0xf32121), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0x252424), LV_PART_MAIN | LV_STATE_DISABLED);
                    lv_label_set_text_static(obj, "V");
                }
            }
        }
    }
    lv_keyboard_set_textarea(objects.obj87, objects.ta_wlan_password);
    
    tick_screen_main();
}

void tick_screen_main() {
    {
        const char *new_val = get_var_txt_efficiency();
        const char *cur_val = lv_label_get_text(objects.lbl_current_efficiency);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.lbl_current_efficiency;
            lv_label_set_text(objects.lbl_current_efficiency, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_txt_ventilation_level_name();
        const char *cur_val = lv_label_get_text(objects.lbl_current_level_name);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.lbl_current_level_name;
            lv_label_set_text(objects.lbl_current_level_name, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_txt_air_flow_percent();
        const char *cur_val = lv_label_get_text(objects.lbl_current_flow_percent);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.lbl_current_flow_percent;
            lv_label_set_text(objects.lbl_current_flow_percent, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_txt_fan_power_consumption();
        const char *cur_val = lv_label_get_text(objects.lbl_current_power_consumption);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.lbl_current_power_consumption;
            lv_label_set_text(objects.lbl_current_power_consumption, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_txt_air_flow();
        const char *cur_val = lv_label_get_text(objects.lbl_current_flow);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.lbl_current_flow;
            lv_label_set_text(objects.lbl_current_flow, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_txt_air_flow_unit();
        const char *cur_val = lv_label_get_text(objects.lbl_current_flow_unit);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.lbl_current_flow_unit;
            lv_label_set_text(objects.lbl_current_flow_unit, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_txt_temperature_outside_air();
        const char *cur_val = lv_label_get_text(objects.lbl_ventilation_temp_outside_air);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.lbl_ventilation_temp_outside_air;
            lv_label_set_text(objects.lbl_ventilation_temp_outside_air, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_txt_temperature_unit();
        const char *cur_val = lv_label_get_text(objects.lbl_temperature_unit_1);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.lbl_temperature_unit_1;
            lv_label_set_text(objects.lbl_temperature_unit_1, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_txt_temperature_supply_air();
        const char *cur_val = lv_label_get_text(objects.lbl_ventilation_temp_supply_air);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.lbl_ventilation_temp_supply_air;
            lv_label_set_text(objects.lbl_ventilation_temp_supply_air, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_txt_temperature_unit();
        const char *cur_val = lv_label_get_text(objects.lbl_temperature_unit_2);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.lbl_temperature_unit_2;
            lv_label_set_text(objects.lbl_temperature_unit_2, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_txt_room_temp_target();
        const char *cur_val = lv_label_get_text(objects.lbl_room_temp_target);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.lbl_room_temp_target;
            lv_label_set_text(objects.lbl_room_temp_target, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_txt_temperature_unit();
        const char *cur_val = lv_label_get_text(objects.lbl_temperature_unit_3);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.lbl_temperature_unit_3;
            lv_label_set_text(objects.lbl_temperature_unit_3, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_txt_temperature_outside_air();
        const char *cur_val = lv_label_get_text(objects.lbl_room_temp_target_1);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.lbl_room_temp_target_1;
            lv_label_set_text(objects.lbl_room_temp_target_1, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_txt_temperature_unit();
        const char *cur_val = lv_label_get_text(objects.lbl_temperature_unit_4);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.lbl_temperature_unit_4;
            lv_label_set_text(objects.lbl_temperature_unit_4, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_txt_temperature_supply_air();
        const char *cur_val = lv_label_get_text(objects.lbl_room_temp_target_2);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.lbl_room_temp_target_2;
            lv_label_set_text(objects.lbl_room_temp_target_2, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_txt_temperature_unit();
        const char *cur_val = lv_label_get_text(objects.lbl_temperature_unit_5);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.lbl_temperature_unit_5;
            lv_label_set_text(objects.lbl_temperature_unit_5, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_txt_temperature_extract_air();
        const char *cur_val = lv_label_get_text(objects.lbl_room_temp_target_3);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.lbl_room_temp_target_3;
            lv_label_set_text(objects.lbl_room_temp_target_3, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_txt_temperature_unit();
        const char *cur_val = lv_label_get_text(objects.lbl_temperature_unit_6);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.lbl_temperature_unit_6;
            lv_label_set_text(objects.lbl_temperature_unit_6, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_txt_temperature_exhaust_air();
        const char *cur_val = lv_label_get_text(objects.lbl_room_temp_target_4);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.lbl_room_temp_target_4;
            lv_label_set_text(objects.lbl_room_temp_target_4, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_txt_temperature_unit();
        const char *cur_val = lv_label_get_text(objects.lbl_temperature_unit_7);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.lbl_temperature_unit_7;
            lv_label_set_text(objects.lbl_temperature_unit_7, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_txt_efficiency();
        const char *cur_val = lv_label_get_text(objects.lbl_current_efficiency_1);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.lbl_current_efficiency_1;
            lv_label_set_text(objects.lbl_current_efficiency_1, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_txt_moisture();
        const char *cur_val = lv_label_get_text(objects.lbl_moisture);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.lbl_moisture;
            lv_label_set_text(objects.lbl_moisture, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_txt_co2();
        const char *cur_val = lv_label_get_text(objects.lbl_moisture_1);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.lbl_moisture_1;
            lv_label_set_text(objects.lbl_moisture_1, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_txt_status_bypass();
        const char *cur_val = lv_label_get_text(objects.lbl_current_bypass_state);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.lbl_current_bypass_state;
            lv_label_set_text(objects.lbl_current_bypass_state, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_txt_filter_life_days();
        const char *cur_val = lv_label_get_text(objects.lbl_filter_life_days);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.lbl_filter_life_days;
            lv_label_set_text(objects.lbl_filter_life_days, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_txt_filter_life_percent();
        const char *cur_val = lv_label_get_text(objects.lbl_filter_life_percent);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.lbl_filter_life_percent;
            lv_label_set_text(objects.lbl_filter_life_percent, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_txt_working_hours();
        const char *cur_val = lv_label_get_text(objects.lbl_working_hours);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.lbl_working_hours;
            lv_label_set_text(objects.lbl_working_hours, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_txt_last_filter_reset();
        const char *cur_val = lv_label_get_text(objects.lbl_last_fitlter_reset);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.lbl_last_fitlter_reset;
            lv_label_set_text(objects.lbl_last_fitlter_reset, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_txt_total_power_consumption();
        const char *cur_val = lv_label_get_text(objects.lbl_total_power_consumption);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.lbl_total_power_consumption;
            lv_label_set_text(objects.lbl_total_power_consumption, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_txt_total_power_consumption_per_day();
        const char *cur_val = lv_label_get_text(objects.lbl_total_power_consumption_per_day);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.lbl_total_power_consumption_per_day;
            lv_label_set_text(objects.lbl_total_power_consumption_per_day, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_txt_power_savings_per_day();
        const char *cur_val = lv_label_get_text(objects.lbl_total_power_consumption_1);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.lbl_total_power_consumption_1;
            lv_label_set_text(objects.lbl_total_power_consumption_1, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_txt_power_savings_per_month();
        const char *cur_val = lv_label_get_text(objects.lbl_total_power_consumption_per_day_2);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.lbl_total_power_consumption_per_day_2;
            lv_label_set_text(objects.lbl_total_power_consumption_per_day_2, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_txt_total_power_consumption_per_day_max();
        const char *cur_val = lv_label_get_text(objects.lbl_total_power_consumption_per_day_max);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.lbl_total_power_consumption_per_day_max;
            lv_label_set_text(objects.lbl_total_power_consumption_per_day_max, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_txt_total_power_consumption_per_month();
        const char *cur_val = lv_label_get_text(objects.lbl_total_power_consumption_per_day_max_1);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.lbl_total_power_consumption_per_day_max_1;
            lv_label_set_text(objects.lbl_total_power_consumption_per_day_max_1, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = get_var_hide_password_input();
        bool cur_val = lv_obj_has_flag(objects.pn_wlan_password_input, LV_OBJ_FLAG_HIDDEN);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.pn_wlan_password_input;
            if (new_val) {
                lv_obj_add_flag(objects.pn_wlan_password_input, LV_OBJ_FLAG_HIDDEN);
            } else {
                lv_obj_clear_flag(objects.pn_wlan_password_input, LV_OBJ_FLAG_HIDDEN);
            }
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_txt_wlan_password();
        const char *cur_val = lv_textarea_get_text(objects.ta_wlan_password);
        uint32_t max_length = lv_textarea_get_max_length(objects.ta_wlan_password);
        if (strncmp(new_val, cur_val, max_length) != 0) {
            tick_value_change_obj = objects.ta_wlan_password;
            lv_textarea_set_text(objects.ta_wlan_password, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_txt_connected_ssid();
        const char *cur_val = lv_label_get_text(objects.obj88);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.obj88;
            lv_label_set_text(objects.obj88, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_txt_connected_info();
        const char *cur_val = lv_label_get_text(objects.obj83);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.obj83;
            lv_label_set_text(objects.obj83, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        int32_t new_val = get_var_int_dim_value();
        int32_t cur_val = lv_slider_get_value(objects.slider_dimmed_substract_value);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.slider_dimmed_substract_value;
            lv_slider_set_value(objects.slider_dimmed_substract_value, new_val, LV_ANIM_OFF);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_txt_time();
        const char *cur_val = lv_label_get_text(objects.lbl_time_display);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.lbl_time_display;
            lv_label_set_text(objects.lbl_time_display, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_txt_system_name();
        const char *cur_val = lv_label_get_text(objects.lbl_system_name_display);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.lbl_system_name_display;
            lv_label_set_text(objects.lbl_system_name_display, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_txt_temperature_unit();
        const char *cur_val = lv_label_get_text(objects.lbl_temperature_unit);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.lbl_temperature_unit;
            lv_label_set_text(objects.lbl_temperature_unit, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_txt_temperature_extract_air();
        const char *cur_val = lv_label_get_text(objects.lbl_ventilation_temp_extract_air);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.lbl_ventilation_temp_extract_air;
            lv_label_set_text(objects.lbl_ventilation_temp_extract_air, new_val);
            tick_value_change_obj = NULL;
        }
    }
}

typedef void (*tick_screen_func_t)();
tick_screen_func_t tick_screen_funcs[] = {
    tick_screen_main,
};
void tick_screen(int screen_index) {
    if (screen_index >= 0 && screen_index < 1) {
        tick_screen_funcs[screen_index]();
    }
}
void tick_screen_by_id(enum ScreensEnum screenId) {
    tick_screen(screenId - 1);
}

//
// Fonts
//

ext_font_desc_t fonts[] = {
    { "ROBOTOMONO_14", &ui_font_robotomono_14 },
    { "ROBOTOMONO_BOLD_24", &ui_font_robotomono_bold_24 },
    { "ICON_14", &ui_font_icon_14 },
    { "ICON_24", &ui_font_icon_24 },
    { "ROBOTMONO_12", &ui_font_robotmono_12 },
    { "NORM_12", &ui_font_norm_12 },
#if LV_FONT_MONTSERRAT_8
    { "MONTSERRAT_8", &lv_font_montserrat_8 },
#endif
#if LV_FONT_MONTSERRAT_10
    { "MONTSERRAT_10", &lv_font_montserrat_10 },
#endif
#if LV_FONT_MONTSERRAT_12
    { "MONTSERRAT_12", &lv_font_montserrat_12 },
#endif
#if LV_FONT_MONTSERRAT_14
    { "MONTSERRAT_14", &lv_font_montserrat_14 },
#endif
#if LV_FONT_MONTSERRAT_16
    { "MONTSERRAT_16", &lv_font_montserrat_16 },
#endif
#if LV_FONT_MONTSERRAT_18
    { "MONTSERRAT_18", &lv_font_montserrat_18 },
#endif
#if LV_FONT_MONTSERRAT_20
    { "MONTSERRAT_20", &lv_font_montserrat_20 },
#endif
#if LV_FONT_MONTSERRAT_22
    { "MONTSERRAT_22", &lv_font_montserrat_22 },
#endif
#if LV_FONT_MONTSERRAT_24
    { "MONTSERRAT_24", &lv_font_montserrat_24 },
#endif
#if LV_FONT_MONTSERRAT_26
    { "MONTSERRAT_26", &lv_font_montserrat_26 },
#endif
#if LV_FONT_MONTSERRAT_28
    { "MONTSERRAT_28", &lv_font_montserrat_28 },
#endif
#if LV_FONT_MONTSERRAT_30
    { "MONTSERRAT_30", &lv_font_montserrat_30 },
#endif
#if LV_FONT_MONTSERRAT_32
    { "MONTSERRAT_32", &lv_font_montserrat_32 },
#endif
#if LV_FONT_MONTSERRAT_34
    { "MONTSERRAT_34", &lv_font_montserrat_34 },
#endif
#if LV_FONT_MONTSERRAT_36
    { "MONTSERRAT_36", &lv_font_montserrat_36 },
#endif
#if LV_FONT_MONTSERRAT_38
    { "MONTSERRAT_38", &lv_font_montserrat_38 },
#endif
#if LV_FONT_MONTSERRAT_40
    { "MONTSERRAT_40", &lv_font_montserrat_40 },
#endif
#if LV_FONT_MONTSERRAT_42
    { "MONTSERRAT_42", &lv_font_montserrat_42 },
#endif
#if LV_FONT_MONTSERRAT_44
    { "MONTSERRAT_44", &lv_font_montserrat_44 },
#endif
#if LV_FONT_MONTSERRAT_46
    { "MONTSERRAT_46", &lv_font_montserrat_46 },
#endif
#if LV_FONT_MONTSERRAT_48
    { "MONTSERRAT_48", &lv_font_montserrat_48 },
#endif
};

//
// Color themes
//

uint32_t active_theme_index = 0;

//
//
//

void create_screens() {

// Set default LVGL theme
    lv_disp_t *dispp = lv_disp_get_default();
    lv_theme_t *theme = lv_theme_default_init(dispp, lv_palette_main(LV_PALETTE_BLUE), lv_palette_main(LV_PALETTE_RED), true, LV_FONT_DEFAULT);
    lv_disp_set_theme(dispp, theme);
    
    // Initialize screens
    // Create screens
    create_screen_main();
}