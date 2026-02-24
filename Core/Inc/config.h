#ifndef CONFIG_H
#define CONFIG_H

#include "eeprom.h"
#include <stdint.h>

#define ALARM_DEFAULT      400
#define SAMPLINE_THRESHOLD 112

typedef struct
{

    uint16_t alarm_threshold;
    uint16_t sampling_time;

} system_config_t;

extern system_config_t g_config;

void Config_Load(system_config_t *config);
void Config_Save_Default(system_config_t *config);
void Config_Save(system_config_t *config);

#endif
