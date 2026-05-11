#if !defined(ALARMS_H_)
#define ALARMS_H_

#include "project.h"
#include "DSP2803x_Device.h"

#define NALARMS                 94

#define ALARM_TYPE_WARNING       0
#define ALARM_TYPE_AUTOMATIC     1
#define ALARM_TYPE_MANUAL        2

#define ALARM_MODE_BOTH          0
#define ALARM_MODE_DIESEL        1
#define ALARM_MODE_ELECTRIC      2

#define NOT_BLOCKING             0
#define BLOCKING                 1

#define COMPRESSOR_NOT_PUMPING_ALM                       	(0)
#define HDP_COMPRESSOR_SPEED_INC_DISABLE_WARN            	(1)
#define HDP_COMPRESSOR_SPEED_FORCE_DECREASE_WARN         	(2)
#define HDP_TRANSDUCER_ALM                               	(3)
#define LSP_COMPRESSOR_SPEED_INC_DISABLE_WARN            	(4) //WARNING
#define LSP_COMPRESSOR_SPEED_FORCE_DECREASE_WARN         	(5) //WARNING
#define LSP_TRANSDUCER_ALM                               	(6) //ALARM
#define LBV_COMPRESSOR_SPEED_INC_DISABLE_WARN            	(7) //WARNING
#define LBV_COMPRESSOR_SPEED_FORCE_DECREASE_WARN         	(8) //WARNING
#define LBV_LOW_BUS_VOLTAGE_ALM                          	(9) //ALARM
#define LBV_HEATING_INCREASE_DISABLED_WARN               	(10) //WARNING
#define LBV_HEATING_FORCE_DECREASE_WARN                  	(11) //WARNING
#define HCT_COMPRESSOR_SPEED_INC_DISABLE_WARN            	(12) //WARNING
#define HCT_COMPRESSOR_SPEED_FORCE_DECREASE_WARN         	(13) //WARNING
#define HCT_CONVERTER_TEMPERATURE_ALM                    	(14) //ALARM
#define HCT_HEATING_INCREASE_DISABLED_WARN               	(15) //WARNING
#define HCT_HEATING_FORCE_DECREASE_WARN                  	(16) //WARNING
#define HGT_COMPRESSOR_SPEED_INC_DISABLE_WARN           	(17) //WARNING
#define HGT_COMPRESSOR_SPEED_FORCE_DECREASE_WARN        	(18) //WARNING
#define HGT_ALM                                         	(19) //ALARM
#define HDCDCT_COMPRESSOR_SPEED_INC_DISABLE_WARN         	(20) //WARNING
#define HDCDCT_COMPRESSOR_SPEED_FORCE_DECREASE_WARN      	(21) //WARNING
#define HDCDCT_ALM                                       	(22) //ALARM
#define OIL_RETURN_WARN                                  	(23) //WARNING
#define HI_DISCHARGE_TEMPERATURE_ALM                     	(24) //ALARM
#define COMPRESSOR_LOW_DISCHARGE_SUPERHEAT_WARNING_WARN  	(25) //WARNING
#define COMPRESSOR_LOW_DISCHARGE_SUPERHEAT_ALM           	(26) //ALARM
#define GENERAL_ALARM                                    	(27) //ALARM --> OR di tutti gli allarmi bloccanti della FRIGO
#define HI_PRESS_SWITCH_ALARM                            	(28) // ALARM
#define EVAP_FAN1_1_THERM_PRTC_WARN                    		(29) //WARNING
#define EVAP_FAN1_2_THERM_PRTC_WARN                    		(30) //WARNING
#define EVAP_FAN3_THERM_PRTC_WARN                      		(31) //WARNING
#define EVAP_FAN2_THERM_PRTC_WARN                      		(32) //WARNING
#define COND_FAN1_THERM_PRTC_WARN                      		(33) //WARNING
#define COND_FAN2_THERM_PRTC_WARN                      		(34) //WARNING
#define COND_FAN3_THERM_PRTC_WARN                      		(35) //WARNING
#define COND_FAN4_THERM_PRTC_WARN                      		(36) //WARNING
#define SHNT_C1_CPLD_WARN                              		(37) //WARNING
#define SHNT_C2_CPLD_WARN                              		(38) //WARNING
#define SHNT_C3_CPLD_WARN                              		(39) //WARNING
#define SHNT_C4_CPLD_WARN                              		(40) //WARNING
#define SHNT_EV1_CPLD_WARN                             		(41) //WARNING
#define SHNT_EV2_CPLD_WARN                             		(42) //WARNING
#define SHNT_EV3_CPLD_WARN                             		(43) //WARNING
#define SHNT_EV4_CPLD_WARN                             		(44) //WARNING
#define DOOR_SWITCH1_ALARM                             		(45) //alarm
#define DOOR_SWITCH2_ALARM                             		(46) //alarm
#define ENCL_uSWITCH_ALARM                             		(47) //alarm
#define START_THERMO_TIMEOUT_ALARM                     		(48) //alarm
#define EV1_FAN_SHUNT_WARNING                          		(49) // warning
#define EV2_FAN_SHUNT_WARNING                          		(50) // warning
#define EV3_FAN_SHUNT_WARNING                          		(51) // warning
#define EV4_FAN_SHUNT_WARNING                          		(52) // warning
#define C1_FAN_SHUNT_WARNING                           		(53) // warning
#define C2_FAN_SHUNT_WARNING                           		(54) // warning
#define C3_FAN_SHUNT_WARNING                           		(55) // warning
#define C4_FAN_SHUNT_WARNING                           		(56) // warning
#define ENGINE_NOT_RESPONDING_ALARM					  		(57) // alarm
#define INVERTER_NOT_RESPONDING_ALARM				   		(58) // alarm
#define SUCT_SOLENOID_ALARM							   		(59) // alarm
#define ECO_SLN_VALVE_ALARM							   		(60) // alarm
#define LIQUID_SLN_VALV1_ALARM						   		(61) // alarm
#define LIQUID_SLN_VALV2_ALARM						   		(62) // alarm
#define LIQUID_SLN_VALV3_ALARM						   		(63) // alarm
#define CONDENSER_SLN_VLV_ALARM							   	(64) // alarm
#define ROOM_LIGHT_ALARM                               		(65) // warning
#define COMPRESSOR_ONOFF_ALARM						   		(66) // alarm
#define ACOUSTIC_ALARM								   		(67) // alarm
#define LIGHT_1_ALARM								   		(68) // warning
#define LIGHT_2_ALARM								   		(69) // warning
#define DISCHARGE_TEMP_ALARM                                (70) // alarm
#define OUTDOOR_TEMP_WARNING                                (71)// warning
#define ECO_OUT_TEMP_WARNING                                (72)// warning
#define LIQUID_TEMP_ALARM                                   (73)// alarm
#define COIL_TEMP_EVP1_ALARM                                (74)// alarm
#define COIL_TEMP_EVP2_ALARM                                (75)// alarm
#define COIL_TEMP_EVP3_ALARM                                (76)// alarm
#define AIR_IN_EVP1_ALARM                                   (77)// alarm
#define AIR_IN_EVP2_ALARM                                   (78)// alarm
#define AIR_IN_EVP3_ALARM                                   (79)// alarm
#define AIR_OUT_EVP1_ALARM                                  (81)// alarm
#define AIR_OUT_EVP2_ALARM                                  (82)// alarm
#define AIR_OUT_EVP3_ALARM                                  (83)// alarm
#define HEATERS_ALARM                                        (84)// alarm
#define HEATER_2_WARN                                       (85)// WARNING
#define HEATER_3_WARN                                       (86)// WARNING
#define HEATER_4_WARN                                       (87)// WARNING
#define HEATER_5_WARN                                       (88)// WARNING
#define HEATER_6_WARN                                       (89)// WARNING
#define MIN_PRESSURE_SWITCH_ALARM							(90)// alarm
#define DCDC_NOT_RESPONDING_ALARM				   			(91) // alarm
#define MAX_PRESSURE_PROBE_ALARM							(92)	// alarm
#define MIN_PRESSURE_PROBE_ALARM							(93)	// alarm

typedef struct ALARMS
{
    Uint16 alarm:1;
    Uint16 reset:1;
    Uint16 alarmType:2;
    Uint16 mode:2;
    Uint16 startBlocking:1;
    Uint16 spare:9;
}ALARMS_VARS;

struct CHECK_ALARM {
	Uint32 suct_solenoid:1;
	Uint32 eco_sln_valve:1;
	Uint32 liquid_sln_vlv1:1;
	Uint32 liquid_sln_vlv2:1;
	Uint32 liquid_sln_vlv3:1;
	Uint32 condenser_sln_vlv:1;
	Uint32 room_light:1;
	Uint32 compressor_onoff:1;
	Uint32 acoustic_alarm:1;
	Uint32 light_1:1;
	Uint32 light_2:1;
	Uint32 spare:21;
};

typedef union {
	Uint32 all;
	struct CHECK_ALARM bit;
} CHECK_ALARM_UNION;

extern ALARMS_VARS alarms[NALARMS];
extern CHECK_ALARM_UNION check_alarm;

void Alarms_Initialize(Uint16 index, Uint16 mode, Uint16 type, bool startBlocking);
void Alarms_Init(void);
void alarms_check_general(void);
void alarms_check_general_0(void);
void alarms_check_general_1(void);
void alarms_check_compressor_not_pumping(void);
void alarms_check_hdp_compressor_speed_inc_disable(void);
void alarms_check_hdp_compressor_speed_force_decrease(void);
void alarms_check_hdp_transducer(void);
void alarms_lsp_compressor_speed_inc_disable(void);
void alarms_lsp_compressor_speed_force_decrease(void);
void alarms_lsp_transducer(void);
void alarms_lbv_compressor_speed_inc_disable(void);
void alarms_lbv_compressor_speed_force_decrease(void);
void alarms_lbv_low_bus_voltage(void);
void alarms_lbv_heating_increase_disabled(void);
void alarms_lbv_heating_force_decrease(void);
void alarms_hct_compressor_speed_inc_disable(void);
void alarms_hct_compressor_speed_force_decrease(void);
void alarms_hct_converter_temperature(void);
void alarms_hct_heating_increase_disabled(void);
void alarms_hct_heating_force_decrease(void);
void alarms_hcit_compressor_speed_inc_disable(void);
void alarms_hcit_compressor_speed_force_decrease(void);
void alarms_hcit(void);
void alarms_hdcdct_compressor_speed_inc_disable(void);
void alarms_hdcdct_compressor_speed_force_decrease(void);
void alarms_hdcdct(void);
void alarms_oil_return(void);
void alarms_hi_discharge_temperature(void);
void alarms_compressor_low_discharge_superheating(void);
void alarms_compressor_low_discharge_superheat(void);
void alarms_check_hi_pressure_switch(void);
void alarms_fan_therm_prtc(Uint16 fan);
void alarms_shnt_fan_cpld_warn(Uint16 fan);
void alarms_door_switch1_alm(void);
void alarms_door_switch2_alm(void);
void alarms_encl_uswitch_alm(void);
void alarms_start_thermo_timeout(void);
void alarms_fan_check(Uint16 fan);
void alarms_check_engine_not_responding(void);
void alarms_check_inverter_not_responding(void);
void alarms_check_dcdc_not_responding(void);
void counter_check_alarms(void);
void alarms_check_suct_solenoid(void);
void alarms_check_eco_sln_valve(void);
void alarms_check_liquid_sln_vlv1(void);
void alarms_check_liquid_sln_vlv2(void);
void alarms_check_liquid_sln_vlv3(void);
void alarms_check_condenser_sln_vlv(void);
void alarms_check_room_light(void);
void alarms_check_compressor_onoff(void);
//void alarms_check_acoustic(void);
void alarms_check_light_1(void);
void alarms_check_light_2(void);
void alarms_check_discharge_temp(void);
void alarms_check_outdoor_temp(void);
void alarms_check_eco_out_temp(void);
void alarms_check_liquid_temp(void);
void alarms_check_coil_temp_evp1(void);
void alarms_check_coil_temp_evp2(void);
void alarms_check_coil_temp_evp3(void);
void alarms_check_air_in_evp1(void);
void alarms_check_air_in_evp2(void);
void alarms_check_air_in_evp3(void);
void alarms_check_air_out_evp1(void);
void alarms_check_air_out_evp2(void);
void alarms_check_air_out_evp3(void);
void alarms_check_heaters(void);
void alarms_check_heater_2(void);
void alarms_check_heater_3(void);
void alarms_check_heater_4(void);
void alarms_check_heater_5(void);
void alarms_check_heater_6(void);
void alarms_check_min_press_switch(void);
void alarms_check_max_pressure_probe_alarm(void);
void alarms_check_min_pressure_probe_alarm(void);

#endif /*ALARMS_H_*/
