#include "config.h"

system_config_t g_config;
//function to initialize EEPROM and load the values saved in the EEPROM
void Config_Load(system_config_t *config){
	EEPROM_Init();
	EEPROM_Read(0x0000,(uint8_t *)config,sizeof(system_config_t));
}

//function to save default value in EEPROM, if you are using only this function in the main then call EEPROM_Init() function before
void Config_Save_Default(system_config_t *config){
	EEPROM_Init();
	config->alarm_threshold=ALARM_DEFAULT;
	config->sampling_time=SAMPLINE_THRESHOLD;
	EEPROM_Write(0x0000,(uint8_t *)config,sizeof(system_config_t));
}

//this function writes the value to EEPROM , can be used when we need to update the config values
void Config_Save(system_config_t *config){

	EEPROM_Write(0x0000,(uint8_t *)config,sizeof(system_config_t));
}
