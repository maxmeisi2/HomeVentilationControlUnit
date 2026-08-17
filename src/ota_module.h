#ifndef OTA_MODULE_H
#define OTA_MODULE_H

#include <stdint.h>

// Drahtloses Firmware-Update (ArduinoOTA ueber WLAN). Noetig, weil das verbaute
// Geraet die UART ausschliesslich fuer die Lueftungskommunikation nutzt und daher
// nicht verkabelt geflasht werden kann.
void ota_module_init();
void ota_module_tick(uint32_t now_ms);

#endif
