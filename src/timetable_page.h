#ifndef TIMETABLE_PAGE_H
#define TIMETABLE_PAGE_H

#include <stdint.h>
#include <stdbool.h>

void timetable_page_init();
void timetable_page_tick(uint32_t now_ms);
void timetable_page_flush_pending_save();
bool timetable_page_get_active_level(uint8_t &level);
bool timetable_page_get_active_window(uint8_t &level, uint32_t &window_id);

#endif