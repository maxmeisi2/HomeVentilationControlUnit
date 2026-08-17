#ifndef AUTO_VENTILATION_MODULE_H
#define AUTO_VENTILATION_MODULE_H

#include "temperature_page.h"

int auto_ventilation_module_compute_percent(const TemperaturePageSensorValues &values);

#endif
