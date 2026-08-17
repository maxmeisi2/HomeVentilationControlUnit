#ifndef INTERCOM_SENSOR_MODULE_H
#define INTERCOM_SENSOR_MODULE_H

#include <stdint.h>

#include "intercom_module.h"

void intercom_sensor_module_init();
void intercom_sensor_module_tick(IntercomModule &intercom, uint32_t now_ms);
bool intercom_sensor_module_is_error_active(uint32_t now_ms);
const char *intercom_sensor_module_get_last_error();

#endif
