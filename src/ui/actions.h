#ifndef EEZ_LVGL_UI_EVENTS_H
#define EEZ_LVGL_UI_EVENTS_H

#include <lvgl/lvgl.h>

#ifdef __cplusplus
extern "C" {
#endif

extern void action_action_ventilation_clicked(lv_event_t * e);
extern void action_action_temperature_clicked(lv_event_t * e);
extern void action_action_bypass_filter_clicked(lv_event_t * e);
extern void action_action_energy_clicked(lv_event_t * e);
extern void action_action_timetable_clicked(lv_event_t * e);
extern void action_action_settings_clicked(lv_event_t * e);
extern void action_action_ventilation_level_changed(lv_event_t * e);

#ifdef __cplusplus
}
#endif

#endif /*EEZ_LVGL_UI_EVENTS_H*/