#include "Alarms.h"
#include "variables.h"
#include "struct.h"
#include "CpldDrv.h"
#include "AdcDrv.h"
#include "ClaCode.h"
#include "EvaporatorFans.h"
#include "IQmathLib.h"

//#define TESTSW  (1)

#define NOK_TEMP_PROBE_THR_LO           _IQ(-0.42)          // -42 �C
#define NOK_TEMP_PROBE_THR_HI           _IQ(1.25)           // 125 �C
#define MIN_FAN_EV_CURRENT              (_IQ24(0.005F))     // 0.5A
#define MIN_FAN_CND_CURRENT             (_IQ24(0.005F))     // 0.5A

#define TIMOUT_50MS_AT_1MS				(50)				// 50ms@1ms

#define MAX_PRESSURE_PROBE_THR			(_IQ24(0.3F))
#define MIN_PRESSURE_PROBE_THR			(_IQ24(0.003F))

ALARMS_VARS alarms[NALARMS];
CHECK_ALARM_UNION check_alarm;
Uint16 counter_suct_solenoid = 0;
Uint16 counter_eco_sln_valve = 0;
Uint16 counter_liquid_sln_vlv1 = 0;
Uint16 counter_liquid_sln_vlv2 = 0;
Uint16 counter_liquid_sln_vlv3 = 0;
Uint16 counter_condenser_sln_vlv = 0;
Uint16 counter_room_light = 0;
Uint16 counter_compressor_onoff = 0;
Uint16 counter_acoustic_alarm = 0;
Uint16 counter_light_1 = 0;
Uint16 counter_light_2 = 0;

void Alarms_Initialize(Uint16 index, Uint16 mode, Uint16 type, bool startBlocking){
    alarms[index].alarm = 0;
    alarms[index].reset = 0;
    alarms[index].mode = mode;
    alarms[index].alarmType = type;
    alarms[index].startBlocking = startBlocking;
}

void Alarms_Init(void){
	check_alarm.all = 0;
	counter_suct_solenoid = 0;
	counter_eco_sln_valve = 0;
	counter_liquid_sln_vlv1 = 0;
	counter_liquid_sln_vlv2 = 0;
	counter_liquid_sln_vlv3 = 0;
	counter_condenser_sln_vlv = 0;
	counter_room_light = 0;
	counter_compressor_onoff = 0;
	counter_acoustic_alarm = 0;
	counter_light_1 = 0;
	counter_light_2 = 0;

    Alarms_Initialize(COMPRESSOR_NOT_PUMPING_ALM, ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, BLOCKING);
    Alarms_Initialize(HDP_COMPRESSOR_SPEED_INC_DISABLE_WARN, ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, NOT_BLOCKING);
    Alarms_Initialize(HDP_COMPRESSOR_SPEED_FORCE_DECREASE_WARN, ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, NOT_BLOCKING);
    Alarms_Initialize(HDP_TRANSDUCER_ALM, ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, BLOCKING);
    Alarms_Initialize(LSP_COMPRESSOR_SPEED_INC_DISABLE_WARN, ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, NOT_BLOCKING);
    Alarms_Initialize(LSP_COMPRESSOR_SPEED_FORCE_DECREASE_WARN, ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, NOT_BLOCKING);
    Alarms_Initialize(LSP_TRANSDUCER_ALM, ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, BLOCKING);
    Alarms_Initialize(LBV_COMPRESSOR_SPEED_INC_DISABLE_WARN, ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, NOT_BLOCKING);
    Alarms_Initialize(LBV_COMPRESSOR_SPEED_FORCE_DECREASE_WARN, ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, NOT_BLOCKING);
    Alarms_Initialize(LBV_LOW_BUS_VOLTAGE_ALM, ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, BLOCKING);
    Alarms_Initialize(LBV_HEATING_INCREASE_DISABLED_WARN, ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, NOT_BLOCKING);
    Alarms_Initialize(LBV_HEATING_FORCE_DECREASE_WARN, ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, NOT_BLOCKING);
    Alarms_Initialize(HCT_COMPRESSOR_SPEED_INC_DISABLE_WARN, ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, NOT_BLOCKING);
    Alarms_Initialize(HCT_COMPRESSOR_SPEED_FORCE_DECREASE_WARN, ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, NOT_BLOCKING);
    Alarms_Initialize(HCT_CONVERTER_TEMPERATURE_ALM, ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, BLOCKING);
    Alarms_Initialize(HCT_HEATING_INCREASE_DISABLED_WARN, ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, NOT_BLOCKING);
    Alarms_Initialize(HCT_HEATING_FORCE_DECREASE_WARN, ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, NOT_BLOCKING);
    Alarms_Initialize(HGT_COMPRESSOR_SPEED_INC_DISABLE_WARN, ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, NOT_BLOCKING);
    Alarms_Initialize(HGT_COMPRESSOR_SPEED_FORCE_DECREASE_WARN, ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, NOT_BLOCKING);
    Alarms_Initialize(HGT_ALM, ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, BLOCKING);
    Alarms_Initialize(HDCDCT_COMPRESSOR_SPEED_INC_DISABLE_WARN, ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, NOT_BLOCKING);
    Alarms_Initialize(HDCDCT_COMPRESSOR_SPEED_FORCE_DECREASE_WARN, ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, NOT_BLOCKING);
    Alarms_Initialize(HDCDCT_ALM, ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, BLOCKING);
    Alarms_Initialize(OIL_RETURN_WARN, ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, NOT_BLOCKING);
    Alarms_Initialize(HI_DISCHARGE_TEMPERATURE_ALM, ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, BLOCKING);
    Alarms_Initialize(COMPRESSOR_LOW_DISCHARGE_SUPERHEAT_WARNING_WARN, ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, NOT_BLOCKING);
    Alarms_Initialize(COMPRESSOR_LOW_DISCHARGE_SUPERHEAT_ALM, ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, BLOCKING);
    Alarms_Initialize(GENERAL_ALARM, ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, BLOCKING);
    Alarms_Initialize(HI_PRESS_SWITCH_ALARM, ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, BLOCKING);
    Alarms_Initialize(EVAP_FAN1_1_THERM_PRTC_WARN, ALARM_MODE_BOTH, ALARM_TYPE_MANUAL,NOT_BLOCKING);
    Alarms_Initialize(EVAP_FAN1_2_THERM_PRTC_WARN, ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, NOT_BLOCKING);
    Alarms_Initialize(EVAP_FAN3_THERM_PRTC_WARN, ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, NOT_BLOCKING);
    Alarms_Initialize(EVAP_FAN2_THERM_PRTC_WARN, ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, NOT_BLOCKING);
    Alarms_Initialize(COND_FAN1_THERM_PRTC_WARN, ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, NOT_BLOCKING);
    Alarms_Initialize(COND_FAN2_THERM_PRTC_WARN, ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, NOT_BLOCKING);
    Alarms_Initialize(COND_FAN3_THERM_PRTC_WARN, ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, NOT_BLOCKING);
    Alarms_Initialize(COND_FAN4_THERM_PRTC_WARN, ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, NOT_BLOCKING);
    Alarms_Initialize(SHNT_C1_CPLD_WARN, ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, NOT_BLOCKING);
    Alarms_Initialize(SHNT_C2_CPLD_WARN, ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, NOT_BLOCKING);
    Alarms_Initialize(SHNT_C3_CPLD_WARN, ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, NOT_BLOCKING);
    Alarms_Initialize(SHNT_C4_CPLD_WARN, ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, NOT_BLOCKING);
    Alarms_Initialize(SHNT_EV1_CPLD_WARN, ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, NOT_BLOCKING);
    Alarms_Initialize(SHNT_EV2_CPLD_WARN, ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, NOT_BLOCKING);
    Alarms_Initialize(SHNT_EV3_CPLD_WARN, ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, NOT_BLOCKING);
    Alarms_Initialize(SHNT_EV4_CPLD_WARN, ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, NOT_BLOCKING);
    Alarms_Initialize(DOOR_SWITCH1_ALARM, ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, NOT_BLOCKING);
    Alarms_Initialize(DOOR_SWITCH2_ALARM, ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, NOT_BLOCKING);
    Alarms_Initialize(ENCL_uSWITCH_ALARM , ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, BLOCKING);
    Alarms_Initialize(START_THERMO_TIMEOUT_ALARM , ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, BLOCKING);
    Alarms_Initialize(EV1_FAN_SHUNT_WARNING, ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, NOT_BLOCKING);
    Alarms_Initialize(EV2_FAN_SHUNT_WARNING, ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, NOT_BLOCKING);
    Alarms_Initialize(EV3_FAN_SHUNT_WARNING, ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, NOT_BLOCKING);
    Alarms_Initialize(EV4_FAN_SHUNT_WARNING, ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, NOT_BLOCKING);
    Alarms_Initialize(C1_FAN_SHUNT_WARNING, ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, NOT_BLOCKING);
    Alarms_Initialize(C2_FAN_SHUNT_WARNING, ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, NOT_BLOCKING);
    Alarms_Initialize(C3_FAN_SHUNT_WARNING, ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, NOT_BLOCKING);
    Alarms_Initialize(C4_FAN_SHUNT_WARNING, ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, NOT_BLOCKING);
    Alarms_Initialize(SUCT_SOLENOID_ALARM , ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, BLOCKING);
    Alarms_Initialize(ECO_SLN_VALVE_ALARM , ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, BLOCKING);
    Alarms_Initialize(LIQUID_SLN_VALV1_ALARM , ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, BLOCKING);
    Alarms_Initialize(LIQUID_SLN_VALV2_ALARM , ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, BLOCKING);
    Alarms_Initialize(LIQUID_SLN_VALV3_ALARM , ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, BLOCKING);
    Alarms_Initialize(CONDENSER_SLN_VLV_ALARM , ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, BLOCKING);
    Alarms_Initialize(ROOM_LIGHT_ALARM , ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, NOT_BLOCKING);
    Alarms_Initialize(COMPRESSOR_ONOFF_ALARM , ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, BLOCKING);
    Alarms_Initialize(ACOUSTIC_ALARM , ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, BLOCKING);
    Alarms_Initialize(LIGHT_1_ALARM , ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, NOT_BLOCKING);
    Alarms_Initialize(LIGHT_2_ALARM , ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, NOT_BLOCKING);
    Alarms_Initialize(DISCHARGE_TEMP_ALARM, ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, BLOCKING);
    Alarms_Initialize(OUTDOOR_TEMP_WARNING , ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, NOT_BLOCKING);
    Alarms_Initialize(ECO_OUT_TEMP_WARNING , ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, NOT_BLOCKING);
    Alarms_Initialize(LIQUID_TEMP_ALARM, ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, BLOCKING);
    Alarms_Initialize(COIL_TEMP_EVP1_ALARM, ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, BLOCKING);
    Alarms_Initialize(COIL_TEMP_EVP2_ALARM, ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, BLOCKING);
    Alarms_Initialize(COIL_TEMP_EVP3_ALARM, ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, BLOCKING);
    Alarms_Initialize(AIR_IN_EVP1_ALARM, ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, BLOCKING);
    Alarms_Initialize(AIR_IN_EVP2_ALARM, ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, BLOCKING);
    Alarms_Initialize(AIR_IN_EVP3_ALARM, ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, BLOCKING);
    Alarms_Initialize(AIR_OUT_EVP1_ALARM, ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, BLOCKING);
    Alarms_Initialize(AIR_OUT_EVP2_ALARM, ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, BLOCKING);
    Alarms_Initialize(AIR_OUT_EVP3_ALARM, ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, BLOCKING);
    Alarms_Initialize(HEATERS_ALARM, ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, BLOCKING);
    Alarms_Initialize(HEATER_2_WARN, ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, NOT_BLOCKING);
    Alarms_Initialize(HEATER_3_WARN, ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, NOT_BLOCKING);
    Alarms_Initialize(HEATER_4_WARN, ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, NOT_BLOCKING);
    Alarms_Initialize(HEATER_5_WARN, ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, NOT_BLOCKING);
    Alarms_Initialize(HEATER_6_WARN, ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, NOT_BLOCKING);
    Alarms_Initialize(MIN_PRESSURE_SWITCH_ALARM, ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, BLOCKING);
    Alarms_Initialize(ENGINE_NOT_RESPONDING_ALARM, ALARM_MODE_DIESEL, ALARM_TYPE_MANUAL, BLOCKING);
    Alarms_Initialize(INVERTER_NOT_RESPONDING_ALARM, ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, BLOCKING);
    Alarms_Initialize(DCDC_NOT_RESPONDING_ALARM, ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, BLOCKING);
    Alarms_Initialize(MAX_PRESSURE_PROBE_ALARM, ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, BLOCKING);
    Alarms_Initialize(MIN_PRESSURE_PROBE_ALARM, ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, BLOCKING);

    //Per test
    Alarms_Initialize(HCT_CONVERTER_TEMPERATURE_ALM, ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, NOT_BLOCKING);
    Alarms_Initialize(HGT_ALM, ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, NOT_BLOCKING);

#ifdef TESTSW
    Alarms_Initialize(COMPRESSOR_NOT_PUMPING_ALM, ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, NOT_BLOCKING);
    Alarms_Initialize(GENERAL_ALARM, ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, NOT_BLOCKING);
    Alarms_Initialize(HI_PRESS_SWITCH_ALARM, ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, NOT_BLOCKING);
    Alarms_Initialize(ENCL_uSWITCH_ALARM , ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, NOT_BLOCKING);
    Alarms_Initialize(MIN_PRESSURE_SWITCH_ALARM, ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, NOT_BLOCKING);
    Alarms_Initialize(HCT_CONVERTER_TEMPERATURE_ALM, ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, NOT_BLOCKING);
    Alarms_Initialize(LSP_TRANSDUCER_ALM, ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, NOT_BLOCKING);
    Alarms_Initialize(HEATERS_ALARM, ALARM_MODE_BOTH, ALARM_TYPE_MANUAL, NOT_BLOCKING);
#endif
}

void alarms_check_general(void){
    int i = 0;

    if(alarms[GENERAL_ALARM].alarm == 0){
        for(i=0; i<NALARMS;i++){
            if(alarms[i].startBlocking == BLOCKING){
                if(alarms[i].alarm != 0){
                    alarms[GENERAL_ALARM].alarm = 1;
                    alarms[GENERAL_ALARM].reset = 1;
                    flags1.bit.start_thermo = 0;
                    set_acoustic_alarm(1);
                    break;
                }
            }
        }
    }

}

void alarms_check_general_0(void){
    int i = 0;

    if(alarms[GENERAL_ALARM].alarm == 0){
        for(i=0; i<(NALARMS>>1);i++){
            if(alarms[i].startBlocking == BLOCKING){
                if(alarms[i].alarm != 0){
                    alarms[GENERAL_ALARM].alarm = 1;
                    alarms[GENERAL_ALARM].reset = 1;
                    flags1.bit.start_thermo = 0;
                    set_acoustic_alarm(1);
                    break;
                }
            }
        }
    }

}

void alarms_check_general_1(void){
    int i = NALARMS>>1;

    if(alarms[GENERAL_ALARM].alarm == 0){
        for(i=(NALARMS>>1); i<NALARMS;i++){
            if(alarms[i].startBlocking == BLOCKING){
                if(alarms[i].alarm != 0){
                    alarms[GENERAL_ALARM].alarm = 1;
                    alarms[GENERAL_ALARM].reset = 1;
                    flags1.bit.start_thermo = 0;
                    set_acoustic_alarm(1);
                    break;
                }
            }
        }
    }

}
void alarms_check_compressor_not_pumping(void){

    if(alarms[COMPRESSOR_NOT_PUMPING_ALM].alarm == 0){
        if(alm_flags.bit.compressor_not_pumpimg_alm != 0){
            alarms[COMPRESSOR_NOT_PUMPING_ALM].alarm = 1;
            alarms[COMPRESSOR_NOT_PUMPING_ALM].reset = 1;
            flags1.bit.start_thermo = 0;
            set_acoustic_alarm(1);
        }
    }

}

void alarms_check_hdp_compressor_speed_inc_disable(void){

    if(alarms[HDP_COMPRESSOR_SPEED_INC_DISABLE_WARN].alarm == 0){
        if(alm_flags.bit.hdp_compressor_speed_inc_disable != 0){
            alarms[HDP_COMPRESSOR_SPEED_INC_DISABLE_WARN].alarm = 1;
            alarms[HDP_COMPRESSOR_SPEED_INC_DISABLE_WARN].reset = 1;
            set_acoustic_alarm(1);
        }
    }

}



void alarms_check_hdp_compressor_speed_force_decrease(void){

    if(alarms[HDP_COMPRESSOR_SPEED_FORCE_DECREASE_WARN].alarm == 0){
        if(alm_flags.bit.hdp_compressor_speed_force_decrease != 0){
            alarms[HDP_COMPRESSOR_SPEED_FORCE_DECREASE_WARN].alarm = 1;
            alarms[HDP_COMPRESSOR_SPEED_FORCE_DECREASE_WARN].reset = 1;
            set_acoustic_alarm(1);
        }
    }

}

void alarms_check_hdp_transducer(void){

    if(alarms[HDP_TRANSDUCER_ALM].alarm == 0){
        if(alm_flags.bit.hdp_transducer_alarm != 0){
            alarms[HDP_TRANSDUCER_ALM].alarm = 1;
            alarms[HDP_TRANSDUCER_ALM].reset = 1;
            flags1.bit.start_thermo = 0;
            set_acoustic_alarm(1);
        }
    }

}

void alarms_lsp_compressor_speed_inc_disable(void){

    if(alarms[LSP_COMPRESSOR_SPEED_INC_DISABLE_WARN].alarm == 0){
        if(alm_flags.bit.lsp_compressor_speed_inc_disable != 0){
            alarms[LSP_COMPRESSOR_SPEED_INC_DISABLE_WARN].alarm = 1;
            alarms[LSP_COMPRESSOR_SPEED_INC_DISABLE_WARN].reset = 1;
            set_acoustic_alarm(1);
        }
    }
}

void alarms_lsp_compressor_speed_force_decrease(void){

    if(alarms[LSP_COMPRESSOR_SPEED_FORCE_DECREASE_WARN].alarm == 0){
        if(alm_flags.bit.lsp_compressor_speed_force_decrease != 0){
            alarms[LSP_COMPRESSOR_SPEED_FORCE_DECREASE_WARN].alarm = 1;
            alarms[LSP_COMPRESSOR_SPEED_FORCE_DECREASE_WARN].reset = 1;
            set_acoustic_alarm(1);
        }
    }
}

void alarms_lsp_transducer(void){

    if(alarms[LSP_TRANSDUCER_ALM].alarm == 0){
        if(alm_flags.bit.lsp_transducer_alarm != 0){
            alarms[LSP_TRANSDUCER_ALM].alarm = 1;
            alarms[LSP_TRANSDUCER_ALM].reset = 1;
            flags1.bit.start_thermo = 0;
            set_acoustic_alarm(1);
        }
    }

}


void alarms_lbv_compressor_speed_inc_disable(void){

    if(alarms[LBV_COMPRESSOR_SPEED_INC_DISABLE_WARN].alarm == 0){
        if(alm_flags.bit.lbv_compressor_speed_inc_disable != 0){
            alarms[LBV_COMPRESSOR_SPEED_INC_DISABLE_WARN].alarm = 1;
            alarms[LBV_COMPRESSOR_SPEED_INC_DISABLE_WARN].reset = 1;
            set_acoustic_alarm(1);
        }
    }
}

void alarms_lbv_compressor_speed_force_decrease(void){

    if(alarms[LBV_COMPRESSOR_SPEED_FORCE_DECREASE_WARN].alarm == 0){
        if(alm_flags.bit.lbv_compressor_speed_force_decrease != 0){
            alarms[LBV_COMPRESSOR_SPEED_FORCE_DECREASE_WARN].alarm = 1;
            alarms[LBV_COMPRESSOR_SPEED_FORCE_DECREASE_WARN].reset = 1;
            set_acoustic_alarm(1);
        }
    }
}

void alarms_lbv_low_bus_voltage(void){

    if(alarms[LBV_LOW_BUS_VOLTAGE_ALM].alarm == 0){
        if(alm_flags.bit.lbv_low_bus_voltage_alarm != 0){
            alarms[LBV_LOW_BUS_VOLTAGE_ALM].alarm = 1;
            alarms[LBV_LOW_BUS_VOLTAGE_ALM].reset = 1;
            flags1.bit.start_thermo = 0;
            set_acoustic_alarm(1);
        }
    }

}

void alarms_lbv_heating_increase_disabled(void){

    if(alarms[LBV_HEATING_INCREASE_DISABLED_WARN].alarm == 0){
        if(alm_flags.bit.lbv_heating_increase_disabled != 0){
            alarms[LBV_HEATING_INCREASE_DISABLED_WARN].alarm = 1;
            alarms[LBV_HEATING_INCREASE_DISABLED_WARN].reset = 1;
            set_acoustic_alarm(1);
        }
    }
}

void alarms_lbv_heating_force_decrease(void){

    if(alarms[LBV_HEATING_FORCE_DECREASE_WARN].alarm == 0){
        if(alm_flags.bit.lbv_heating_force_decrease != 0){
            alarms[LBV_HEATING_FORCE_DECREASE_WARN].alarm = 1;
            alarms[LBV_HEATING_FORCE_DECREASE_WARN].reset = 1;
            set_acoustic_alarm(1);
        }
    }
}

void alarms_hct_compressor_speed_inc_disable(void){

    if(alarms[HCT_COMPRESSOR_SPEED_INC_DISABLE_WARN].alarm == 0){
        if(alm_flags.bit.hct_compressor_speed_inc_disable != 0){
            alarms[HCT_COMPRESSOR_SPEED_INC_DISABLE_WARN].alarm = 1;
            alarms[HCT_COMPRESSOR_SPEED_INC_DISABLE_WARN].reset = 1;
            set_acoustic_alarm(1);
        }
    }
}

void alarms_hct_compressor_speed_force_decrease(void){

    if(alarms[HCT_COMPRESSOR_SPEED_FORCE_DECREASE_WARN].alarm == 0){
        if(alm_flags.bit.hct_compressor_speed_force_decrease != 0){
            alarms[HCT_COMPRESSOR_SPEED_FORCE_DECREASE_WARN].alarm = 1;
            alarms[HCT_COMPRESSOR_SPEED_FORCE_DECREASE_WARN].reset = 1;
            set_acoustic_alarm(1);
        }
    }
}

void alarms_hct_converter_temperature(void){

    if(alarms[HCT_CONVERTER_TEMPERATURE_ALM].alarm == 0){
        if(alm_flags.bit.hct_converter_temperature_alarm != 0){
            alarms[HCT_CONVERTER_TEMPERATURE_ALM].alarm = 1;
            alarms[HCT_CONVERTER_TEMPERATURE_ALM].reset = 1;
            flags1.bit.start_thermo = 0;
            set_acoustic_alarm(1);
        }
    }

}

void alarms_hct_heating_increase_disabled(void){

    if(alarms[HCT_HEATING_INCREASE_DISABLED_WARN].alarm == 0){
        if(alm_flags.bit.hct_heating_increase_disabled != 0){
            alarms[HCT_HEATING_INCREASE_DISABLED_WARN].alarm = 1;
            alarms[HCT_HEATING_INCREASE_DISABLED_WARN].reset = 1;
            set_acoustic_alarm(1);
        }
    }
}

void alarms_hct_heating_force_decrease(void){

    if(alarms[HCT_HEATING_FORCE_DECREASE_WARN].alarm == 0){
        if(alm_flags.bit.hct_heating_force_decrease != 0){
            alarms[HCT_HEATING_FORCE_DECREASE_WARN].alarm = 1;
            alarms[HCT_HEATING_FORCE_DECREASE_WARN].reset = 1;
            set_acoustic_alarm(1);
        }
    }
}

void alarms_hcit_compressor_speed_inc_disable(void){

    if(alarms[HGT_COMPRESSOR_SPEED_INC_DISABLE_WARN].alarm == 0){
        if(alm_flags.bit.hgt_compressor_speed_inc_disable != 0){
            alarms[HGT_COMPRESSOR_SPEED_INC_DISABLE_WARN].alarm = 1;
            alarms[HGT_COMPRESSOR_SPEED_INC_DISABLE_WARN].reset = 1;
            set_acoustic_alarm(1);
        }
    }
}

void alarms_hcit_compressor_speed_force_decrease(void){

    if(alarms[HGT_COMPRESSOR_SPEED_FORCE_DECREASE_WARN].alarm == 0){
        if(alm_flags.bit.hgt_compressor_speed_force_decrease != 0){
            alarms[HGT_COMPRESSOR_SPEED_FORCE_DECREASE_WARN].alarm = 1;
            alarms[HGT_COMPRESSOR_SPEED_FORCE_DECREASE_WARN].reset = 1;
            set_acoustic_alarm(1);
        }
    }
}

void alarms_hcit(void){

    if(alarms[HGT_ALM].alarm == 0){
        if(alm_flags.bit.hgt_alarm != 0){
            alarms[HGT_ALM].alarm = 1;
            alarms[HGT_ALM].reset = 1;
            flags1.bit.start_thermo = 0;
            set_acoustic_alarm(1);
        }
    }

}

void alarms_hdcdct_compressor_speed_inc_disable(void){

    if(alarms[HDCDCT_COMPRESSOR_SPEED_INC_DISABLE_WARN].alarm == 0){
        if(alm_flags.bit.hdcdct_compressor_speed_inc_disable != 0){
            alarms[HDCDCT_COMPRESSOR_SPEED_INC_DISABLE_WARN].alarm = 1;
            alarms[HDCDCT_COMPRESSOR_SPEED_INC_DISABLE_WARN].reset = 1;
            set_acoustic_alarm(1);
        }
    }
}

void alarms_hdcdct_compressor_speed_force_decrease(void){

    if(alarms[HDCDCT_COMPRESSOR_SPEED_FORCE_DECREASE_WARN].alarm == 0){
        if(alm_flags.bit.hdcdct_compressor_speed_force_decrease != 0){
            alarms[HDCDCT_COMPRESSOR_SPEED_FORCE_DECREASE_WARN].alarm = 1;
            alarms[HDCDCT_COMPRESSOR_SPEED_FORCE_DECREASE_WARN].reset = 1;
            set_acoustic_alarm(1);
        }
    }
}

void alarms_hdcdct(void){

    if(alarms[HDCDCT_ALM].alarm == 0){
        if(alm_flags.bit.hdcdct_alarm != 0){
            alarms[HDCDCT_ALM].alarm = 1;
            alarms[HDCDCT_ALM].reset = 1;
            flags1.bit.start_thermo = 0;
            set_acoustic_alarm(1);
        }
    }

}

void alarms_oil_return(void){

    if(alarms[OIL_RETURN_WARN].alarm == 0){
        if(alm_flags.bit.oil_return != 0){
            alarms[OIL_RETURN_WARN].alarm = 1;
            alarms[OIL_RETURN_WARN].reset = 1;
            set_acoustic_alarm(1);
        }
    }
}

void alarms_hi_discharge_temperature(void){

    if(alarms[HI_DISCHARGE_TEMPERATURE_ALM].alarm == 0){
        if(alm_flags.bit.hi_discharge_temperature != 0){
            alarms[HI_DISCHARGE_TEMPERATURE_ALM].alarm = 1;
            alarms[HI_DISCHARGE_TEMPERATURE_ALM].reset = 1;
            flags1.bit.start_thermo = 0;
            set_acoustic_alarm(1);
        }
    }

}

void alarms_compressor_low_discharge_superheating(void){

    if(alarms[COMPRESSOR_LOW_DISCHARGE_SUPERHEAT_WARNING_WARN].alarm == 0){
        if(alm_flags.bit.compressor_low_discharge_superheat_warning != 0){
            alarms[COMPRESSOR_LOW_DISCHARGE_SUPERHEAT_WARNING_WARN].alarm = 1;
            alarms[COMPRESSOR_LOW_DISCHARGE_SUPERHEAT_WARNING_WARN].reset = 1;
            set_acoustic_alarm(1);
        }
    }
}

void alarms_compressor_low_discharge_superheat(void){

    if(alarms[COMPRESSOR_LOW_DISCHARGE_SUPERHEAT_ALM].alarm == 0){
        if(alm_flags.bit.compressor_low_discharge_superheat_alarm != 0){
            alarms[COMPRESSOR_LOW_DISCHARGE_SUPERHEAT_ALM].alarm = 1;
            alarms[COMPRESSOR_LOW_DISCHARGE_SUPERHEAT_ALM].reset = 1;
            flags1.bit.start_thermo = 0;
            set_acoustic_alarm(1);
        }
    }

}

void alarms_check_hi_pressure_switch(void){

	// ref_hi_press_sw_filter.out == 0: alarm condition
	// ref_hi_press_sw_filter.out == 1: no alarm condition

    if(alarms[HI_PRESS_SWITCH_ALARM].alarm == 0){
        if(ref_hi_press_sw_filter.out == 0){
            alarms[HI_PRESS_SWITCH_ALARM].alarm = 1;
            alarms[HI_PRESS_SWITCH_ALARM].reset = 1;
            flags1.bit.start_thermo = 0;
            set_acoustic_alarm(1);
        }
    }
}

void alarms_fan_therm_prtc(Uint16 fan){

    Uint16 alm_idx = 0;
    Uint16 alm_tmp = 0;

    switch (fan) {
        case FAN_C1:
            alm_idx = COND_FAN1_THERM_PRTC_WARN;
            alm_tmp = cond_fan1_thermal_prt_filter.out;
            break;
        case FAN_C2:
            alm_idx = COND_FAN2_THERM_PRTC_WARN;
            alm_tmp = cond_fan2_thermal_prt_filter.out;
            break;
        case FAN_C3:
            alm_idx = COND_FAN3_THERM_PRTC_WARN;
            alm_tmp = cond_fan3_thermal_prt_filter.out;
            break;
        case FAN_C4:
            alm_idx = COND_FAN4_THERM_PRTC_WARN;
            alm_tmp = cond_fan4_thermal_prt_filter.out;
            break;
        case FAN_EV1:
            alm_idx = EVAP_FAN1_1_THERM_PRTC_WARN;
            alm_tmp = evap_fan1_1_thermal_prt_filter.out;
            break;
        case FAN_EV2:
            alm_idx = EVAP_FAN1_2_THERM_PRTC_WARN;
            alm_tmp = evap_fan1_2_thermal_prt_filter.out;
            break;
        case FAN_EV3:
            alm_idx = EVAP_FAN3_THERM_PRTC_WARN;
            alm_tmp = evap_fan3_thermal_prt_filter.out;
            break;
        case FAN_EV4:
            alm_idx = EVAP_FAN2_THERM_PRTC_WARN;
            alm_tmp = evap_fan2_thermal_prt_filter.out;
            break;
        default:
            break;
    }

    if(alarms[alm_idx].alarm == 0){
        if(alm_tmp == 0){
            alarms[alm_idx].alarm = 1;
            alarms[alm_idx].reset = 1;
            set_fan_ref(fan, 0);
            fan_stop(fan);
            set_acoustic_alarm(1);
        }
    }
}

void alarms_shnt_fan_cpld_warn(Uint16 fan){

    Uint16 alm_idx = 0;
    Uint16 shunt_alm_tmp = 0;

    switch (fan) {
        case FAN_C1:
            alm_idx = SHNT_C1_CPLD_WARN;
            shunt_alm_tmp = shunt_c1_filter.out;
            break;
        case FAN_C2:
            alm_idx = SHNT_C2_CPLD_WARN;
            shunt_alm_tmp = shunt_c2_filter.out;
            break;
        case FAN_C3:
            alm_idx = SHNT_C3_CPLD_WARN;
            shunt_alm_tmp = shunt_c3_filter.out;
            break;
        case FAN_C4:
            alm_idx = SHNT_C4_CPLD_WARN;
            shunt_alm_tmp = shunt_c4_filter.out;
            break;
        case FAN_EV1:
            alm_idx = SHNT_EV1_CPLD_WARN;
            shunt_alm_tmp = shunt_ev1_filter.out;
            break;
        case FAN_EV2:
            alm_idx = SHNT_EV2_CPLD_WARN;
            shunt_alm_tmp = shunt_ev2_filter.out;
            break;
        case FAN_EV3:
            alm_idx = SHNT_EV3_CPLD_WARN;
            shunt_alm_tmp = shunt_ev3_filter.out;
            break;
        case FAN_EV4:
            alm_idx = SHNT_EV4_CPLD_WARN;
            shunt_alm_tmp = shunt_ev4_filter.out;
            break;
        default:
            break;
    }

    if(alarms[alm_idx].alarm == 0){
        if(shunt_alm_tmp == 0){
            alarms[alm_idx].alarm = 1;
            alarms[alm_idx].reset = 1;
            set_fan_ref(fan, 0);
            fan_stop(fan);
            set_acoustic_alarm(1);
        }
    }
}

void alarms_door_switch1_alm(void){

    if(alarms[DOOR_SWITCH1_ALARM].alarm == 0){
        if(door_switch_1_filter.out != 0){
            alarms[DOOR_SWITCH1_ALARM].alarm = 1;
            alarms[DOOR_SWITCH1_ALARM].reset = 1;
            flags1.bit.start_thermo = 0;
            set_acoustic_alarm(1);
        }
    }
}

void alarms_door_switch2_alm(void){

    if(alarms[DOOR_SWITCH2_ALARM].alarm == 0){
        if(door_switch_2_filter.out != 0){
            alarms[DOOR_SWITCH2_ALARM].alarm = 1;
            alarms[DOOR_SWITCH2_ALARM].reset = 1;
            flags1.bit.start_thermo = 0;
            set_acoustic_alarm(1);
        }
    }
}

void alarms_encl_uswitch_alm(void){

    if(alarms[ENCL_uSWITCH_ALARM].alarm == 0){
        if(encl_uswitch_filter.out != 0){
            alarms[ENCL_uSWITCH_ALARM].alarm = 1;
            alarms[ENCL_uSWITCH_ALARM].reset = 1;
            flags1.bit.start_thermo = 0;
            set_acoustic_alarm(1);
        }
    }
}

void alarms_start_thermo_timeout(void){

    if(alarms[START_THERMO_TIMEOUT_ALARM].alarm == 0){
        if(alm_flags.bit.start_thermo_timeout != 0  ){
            alarms[START_THERMO_TIMEOUT_ALARM].alarm = 1;
            alarms[START_THERMO_TIMEOUT_ALARM].reset = 1;
            flags1.bit.start_thermo = 0;
            set_acoustic_alarm(1);
        }
    }

}

void alarms_fan_check(Uint16 fan){

    static Uint16 alm_count_e1 = 0;
    static Uint16 alm_count_e2 = 0;
    static Uint16 alm_count_e3 = 0;
    static Uint16 alm_count_e4 = 0;
    static Uint16 alm_count_c1 = 0;
    static Uint16 alm_count_c2 = 0;
    static Uint16 alm_count_c3 = 0;
    static Uint16 alm_count_c4 = 0;
    Uint16 alm_count_tmp = 0;
    Uint16 alm_idx = 0;
    Uint16 ovr_current_alm = 0;
    _iq24 i_shunt_tmp = 0;
    _iq24 min_current_tmp = 0;

    switch (fan) {
        case FAN_EV1:
            alm_count_tmp = alm_count_e1;
            alm_idx = EV1_FAN_SHUNT_WARNING;
            ovr_current_alm = alm_flags2.bit.ev1_ovr_current;
            i_shunt_tmp = filt_var_ptr->i_shunt_ev1;
            min_current_tmp = MIN_FAN_EV_CURRENT;
            break;
        case FAN_EV2:
            alm_count_tmp = alm_count_e2;
            alm_idx = EV2_FAN_SHUNT_WARNING;
            ovr_current_alm = alm_flags2.bit.ev2_ovr_current;
            i_shunt_tmp = filt_var_ptr->i_shunt_ev2;
            min_current_tmp = MIN_FAN_EV_CURRENT;
            break;
        case FAN_EV3:
            alm_count_tmp = alm_count_e3;
            alm_idx = EV3_FAN_SHUNT_WARNING;
            ovr_current_alm = alm_flags2.bit.ev3_ovr_current;
            i_shunt_tmp = filt_var_ptr->i_shunt_ev3;
            min_current_tmp = MIN_FAN_EV_CURRENT;
            break;
        case FAN_EV4:
            alm_count_tmp = alm_count_e4;
            alm_idx = EV4_FAN_SHUNT_WARNING;
            ovr_current_alm = alm_flags2.bit.ev4_ovr_current;
            i_shunt_tmp = filt_var_ptr->i_shunt_ev4;
            min_current_tmp = MIN_FAN_EV_CURRENT;
            break;
        case FAN_C1:
            alm_count_tmp = alm_count_c1;
            alm_idx = C1_FAN_SHUNT_WARNING;
            ovr_current_alm = alm_flags2.bit.c1_ovr_current;
            i_shunt_tmp = filt_var_ptr->i_shunt_c1;
            min_current_tmp = MIN_FAN_CND_CURRENT;
            break;
        case FAN_C2:
            alm_count_tmp = alm_count_c2;
            alm_idx = C2_FAN_SHUNT_WARNING;
            ovr_current_alm = alm_flags2.bit.c2_ovr_current;
            i_shunt_tmp = filt_var_ptr->i_shunt_c2;
            min_current_tmp = MIN_FAN_CND_CURRENT;
            break;
        case FAN_C3:
            alm_count_tmp = alm_count_c3;
            alm_idx = C3_FAN_SHUNT_WARNING;
            ovr_current_alm = alm_flags2.bit.c3_ovr_current;
            i_shunt_tmp = filt_var_ptr->i_shunt_c3;
            min_current_tmp = MIN_FAN_CND_CURRENT;
            break;
        case FAN_C4:
            alm_count_tmp = alm_count_c4;
            alm_idx = C4_FAN_SHUNT_WARNING;
            ovr_current_alm = alm_flags2.bit.c4_ovr_current;
            i_shunt_tmp = filt_var_ptr->i_shunt_c4;
            min_current_tmp = MIN_FAN_CND_CURRENT;
            break;
        default:
            break;
    }

    if(fan_status[fan].fan.running != 0){
        if(alarms[alm_idx].alarm == 0){
            if(
                    ovr_current_alm != 0                                        ||
                    ((get_fan_speed(fan) > 70) && i_shunt_tmp < min_current_tmp)
               ){
                alm_count_tmp++;
                if(alm_count_tmp > 10){
                    alm_count_tmp = 0;
                    alarms[alm_idx].alarm = 1;
                    alarms[alm_idx].reset = 1;
                    set_fan_ref(fan, 0);
                    set_acoustic_alarm(1);
                }
            } else {
                alm_count_tmp = 0;
            }
        } else {
            alm_count_tmp = 0;
        }
    } else {
        alm_count_tmp = 0;
    }

    switch (fan) {
        case FAN_EV1:
            alm_count_e1 = alm_count_tmp;
            break;
        case FAN_EV2:
            alm_count_e2 = alm_count_tmp;
            break;
        case FAN_EV3:
            alm_count_e3 = alm_count_tmp;
            break;
        case FAN_EV4:
            alm_count_e4 = alm_count_tmp;
            break;
        case FAN_C1:
            alm_count_c1 = alm_count_tmp;
            break;
        case FAN_C2:
            alm_count_c2 = alm_count_tmp;
            break;
        case FAN_C3:
            alm_count_c3 = alm_count_tmp;
            break;
        case FAN_C4:
            alm_count_c4 = alm_count_tmp;
            break;
        default:
            break;
    }

}

void alarms_check_engine_not_responding(void){
	if(alm_flags.bit.engine_not_responding != 0){
		if(alarms[ENGINE_NOT_RESPONDING_ALARM].alarm == 0){
			alarms[ENGINE_NOT_RESPONDING_ALARM].alarm = 1;
			alarms[ENGINE_NOT_RESPONDING_ALARM].reset = 1;
			flags1.bit.start_thermo = 0;
			set_acoustic_alarm(1);
		}
	}
}

void alarms_check_inverter_not_responding(void){
	if(alm_flags.bit.inverter_not_responding != 0){
		if(alarms[INVERTER_NOT_RESPONDING_ALARM].alarm == 0){
			alarms[INVERTER_NOT_RESPONDING_ALARM].alarm = 1;
			alarms[INVERTER_NOT_RESPONDING_ALARM].reset = 1;
			flags1.bit.start_thermo = 0;
			set_acoustic_alarm(1);
		}
	}
}

void alarms_check_dcdc_not_responding(void){
	if(alm_flags.bit.dcdc_not_responding != 0){
		if(alarms[DCDC_NOT_RESPONDING_ALARM].alarm == 0){
			alarms[DCDC_NOT_RESPONDING_ALARM].alarm = 1;
			alarms[DCDC_NOT_RESPONDING_ALARM].reset = 1;
			flags1.bit.start_thermo = 0;
			set_acoustic_alarm(1);
		}
	}
}

void counter_check_alarms(void) {

	if(check_alarm.bit.suct_solenoid != 0){
		counter_suct_solenoid++;
		if(counter_suct_solenoid > TIMOUT_50MS_AT_1MS){
			counter_suct_solenoid = 0;
			check_alarm.bit.suct_solenoid = 0;
		}
	} else {
		counter_suct_solenoid = 0;
	}

	if(check_alarm.bit.eco_sln_valve != 0){
		counter_eco_sln_valve++;
		if(counter_eco_sln_valve > TIMOUT_50MS_AT_1MS){
			counter_eco_sln_valve = 0;
			check_alarm.bit.eco_sln_valve = 0;
		}
	} else {
		counter_eco_sln_valve = 0;
	}

	if(check_alarm.bit.liquid_sln_vlv1 != 0){
		counter_liquid_sln_vlv1++;
		if(counter_liquid_sln_vlv1 > TIMOUT_50MS_AT_1MS){
			counter_liquid_sln_vlv1 = 0;
			check_alarm.bit.liquid_sln_vlv1 = 0;
		}
	} else {
		counter_liquid_sln_vlv1 = 0;
	}

	if(check_alarm.bit.liquid_sln_vlv2 != 0){
		counter_liquid_sln_vlv2++;
		if(counter_liquid_sln_vlv2 > TIMOUT_50MS_AT_1MS){
			counter_liquid_sln_vlv2 = 0;
			check_alarm.bit.liquid_sln_vlv2 = 0;
		}
	} else {
		counter_liquid_sln_vlv2 = 0;
	}

	if(check_alarm.bit.liquid_sln_vlv3 != 0){
		counter_liquid_sln_vlv2++;
		if(counter_liquid_sln_vlv2 > TIMOUT_50MS_AT_1MS){
			counter_liquid_sln_vlv2 = 0;
			check_alarm.bit.liquid_sln_vlv3 = 0;
		}
	} else {
		counter_liquid_sln_vlv2 = 0;
	}

	if(check_alarm.bit.condenser_sln_vlv != 0){
		counter_condenser_sln_vlv++;
		if(counter_condenser_sln_vlv > TIMOUT_50MS_AT_1MS){
			counter_condenser_sln_vlv = 0;
			check_alarm.bit.condenser_sln_vlv = 0;
		}
	} else {
		counter_condenser_sln_vlv = 0;
	}

	if(check_alarm.bit.room_light != 0){
		counter_room_light++;
		if(counter_room_light > TIMOUT_50MS_AT_1MS){
			counter_room_light = 0;
			check_alarm.bit.room_light = 0;
		}
	} else {
		counter_room_light = 0;
	}

	if(check_alarm.bit.compressor_onoff != 0){
		counter_compressor_onoff++;
		if(counter_compressor_onoff > TIMOUT_50MS_AT_1MS){
			counter_compressor_onoff = 0;
			check_alarm.bit.compressor_onoff = 0;
		}
	} else {
		counter_compressor_onoff = 0;
	}

	if(check_alarm.bit.acoustic_alarm != 0){
		counter_acoustic_alarm++;
		if(counter_acoustic_alarm > TIMOUT_50MS_AT_1MS){
			counter_acoustic_alarm = 0;
			check_alarm.bit.acoustic_alarm = 0;
		}
	} else {
		counter_acoustic_alarm = 0;
	}

	if(check_alarm.bit.light_1 != 0){
		counter_light_1++;
		if(counter_light_1 > TIMOUT_50MS_AT_1MS){
			counter_light_1 = 0;
			check_alarm.bit.light_1 = 0;
		}
	} else {
		counter_light_1 = 0;
	}

	if(check_alarm.bit.light_2 != 0){
		counter_light_2++;
		if(counter_light_2 > TIMOUT_50MS_AT_1MS){
			counter_light_2 = 0;
			check_alarm.bit.light_2 = 0;
		}
	} else {
		counter_light_2 = 0;
	}

}

void alarms_check_suct_solenoid(void){
	if(check_alarm.bit.suct_solenoid == 0){
		if((get_cmd_suct_solenoid() != 0 && suct_solenoid_filter.out == 0) ||
				(get_cmd_suct_solenoid == 0 && suct_solenoid_filter.out != 0)){
			if(alarms[SUCT_SOLENOID_ALARM].alarm == 0){
				alarms[SUCT_SOLENOID_ALARM].alarm = 1;
				alarms[SUCT_SOLENOID_ALARM].reset = 1;
				set_suct_solenoid(0);
				flags1.bit.start_thermo = 0;
				set_acoustic_alarm(1);
			}
		}
	}
}

void alarms_check_eco_sln_valve(void){
	if(check_alarm.bit.eco_sln_valve == 0){
		if((get_cmd_eco_sln_valve() != 0 && eco_sln_valve_filter.out == 0) ||
				(get_cmd_eco_sln_valve == 0 && eco_sln_valve_filter.out != 0)){
			if(alarms[ECO_SLN_VALVE_ALARM].alarm == 0){
				alarms[ECO_SLN_VALVE_ALARM].alarm = 1;
				alarms[ECO_SLN_VALVE_ALARM].reset = 1;
				set_eco_sln_valve(0);
				flags1.bit.start_thermo = 0;
				set_acoustic_alarm(1);
			}
		}
	}
}

void alarms_check_liquid_sln_vlv1(void){
	if(check_alarm.bit.liquid_sln_vlv1 == 0){
		if((get_cmd_liquid_sln_vlv1() != 0 && liquid_sln_vlv1_filter.out == 0) ||
				(get_cmd_liquid_sln_vlv1 == 0 && liquid_sln_vlv1_filter.out != 0)){
			if(alarms[LIQUID_SLN_VALV1_ALARM].alarm == 0){
				alarms[LIQUID_SLN_VALV1_ALARM].alarm = 1;
				alarms[LIQUID_SLN_VALV1_ALARM].reset = 1;
				set_liquid_sln_vlv1(0);
				flags1.bit.start_thermo = 0;
				set_acoustic_alarm(1);
			}
		}
	}
}

void alarms_check_liquid_sln_vlv2(void){
	if(check_alarm.bit.liquid_sln_vlv2 == 0){
		if((get_cmd_liquid_sln_vlv2() != 0 && liquid_sln_vlv2_filter.out == 0) ||
				(get_cmd_liquid_sln_vlv2 == 0 && liquid_sln_vlv2_filter.out != 0)){
			if(alarms[LIQUID_SLN_VALV2_ALARM].alarm == 0){
				alarms[LIQUID_SLN_VALV2_ALARM].alarm = 1;
				alarms[LIQUID_SLN_VALV2_ALARM].reset = 1;
				set_liquid_sln_vlv2(0);
				flags1.bit.start_thermo = 0;
				set_acoustic_alarm(1);
			}
		}
	}
}

void alarms_check_liquid_sln_vlv3(void){
	if(check_alarm.bit.liquid_sln_vlv3 == 0){
		if((get_cmd_liquid_sln_vlv3() != 0 && liquid_sln_vlv3_filter.out == 0) ||
				(get_cmd_liquid_sln_vlv3 == 0 && liquid_sln_vlv3_filter.out != 0)){
			if(alarms[LIQUID_SLN_VALV3_ALARM].alarm == 0){
				alarms[LIQUID_SLN_VALV3_ALARM].alarm = 1;
				alarms[LIQUID_SLN_VALV3_ALARM].reset = 1;
				set_liquid_sln_vlv3(0);
				flags1.bit.start_thermo = 0;
				set_acoustic_alarm(1);
			}
		}
	}
}

void alarms_check_condenser_sln_vlv(void){
	if(check_alarm.bit.condenser_sln_vlv == 0){
		if((get_cmd_condenser_sln_vlv() != 0 && condenser_sln_vlv_filter.out == 0) ||
				(get_cmd_condenser_sln_vlv == 0 && condenser_sln_vlv_filter.out != 0)){
			if(alarms[CONDENSER_SLN_VLV_ALARM].alarm == 0){
				alarms[CONDENSER_SLN_VLV_ALARM].alarm = 1;
				alarms[CONDENSER_SLN_VLV_ALARM].reset = 1;
				set_condenser_sln_vlv(0);
				flags1.bit.start_thermo = 0;
				set_acoustic_alarm(1);
			}
		}
	}
}

void alarms_check_room_light(void){
	if(check_alarm.bit.room_light == 0){
		if((get_cmd_room_light() != 0 && room_light_filter.out == 0) ||
				(get_cmd_room_light == 0 && room_light_filter.out != 0)){
			if(alarms[ROOM_LIGHT_ALARM].alarm == 0){
				alarms[ROOM_LIGHT_ALARM].alarm = 1;
				alarms[ROOM_LIGHT_ALARM].reset = 1;
				set_room_light(0);
				set_acoustic_alarm(1);
			}
		}
	}
}

void alarms_check_compressor_onoff(void){
	if(check_alarm.bit.compressor_onoff == 0){
		if((get_cmd_compressor_onoff() != 0 && compressor_onoff_filter.out == 0) ||
				(get_cmd_compressor_onoff == 0 && compressor_onoff_filter.out != 0)){
			if(alarms[COMPRESSOR_ONOFF_ALARM].alarm == 0){
				alarms[COMPRESSOR_ONOFF_ALARM].alarm = 1;
				alarms[COMPRESSOR_ONOFF_ALARM].reset = 1;
				set_compressor_onoff(0);
				flags1.bit.start_thermo = 0;
				set_acoustic_alarm(1);
			}
		}
	}
}

//void alarms_check_acoustic(void){
//	if(check_alarm.bit.acoustic_alarm == 0){
//		if((get_cmd_acoustic_alarm() != 0 && acoustic_alarm_filter.out == 0) ||
//				(get_cmd_acoustic_alarm == 0 && acoustic_alarm_filter.out != 0)){
//			if(alarms[ACOUSTIC_ALARM].alarm == 0){
//				alarms[ACOUSTIC_ALARM].alarm = 1;
//				alarms[ACOUSTIC_ALARM].reset = 1;
//				set_acoustic_alarm(0);
//				flags1.bit.start_thermo = 0;
//			}
//		}
//	}
//}

void alarms_check_light_1(void){
	if(check_alarm.bit.light_1 == 0){
		if((get_cmd_light_1() != 0 && light_1_filter.out == 0) ||
				(get_cmd_light_1() == 0 && light_1_filter.out != 0)){
			if(alarms[LIGHT_1_ALARM].alarm == 0){
				alarms[LIGHT_1_ALARM].alarm = 1;
				alarms[LIGHT_1_ALARM].reset = 1;
				set_light_1(0);
				set_acoustic_alarm(1);
			}
		}
	}
}

void alarms_check_light_2(void){
	if(check_alarm.bit.light_2 == 0){
		if((get_cmd_light_2() != 0 && light_2_filter.out == 0) ||
				(get_cmd_light_2() == 0 && light_2_filter.out != 0)){
			if(alarms[LIGHT_2_ALARM].alarm == 0){
				alarms[LIGHT_2_ALARM].alarm = 1;
				alarms[LIGHT_2_ALARM].reset = 1;
				set_light_2(0);
				set_acoustic_alarm(1);
			}
		}
	}
}

void alarms_check_discharge_temp(void){
    if(alarms[DISCHARGE_TEMP_ALARM].alarm == 0){
        if (discharge_temp < NOK_TEMP_PROBE_THR_LO || discharge_temp > NOK_TEMP_PROBE_THR_HI) {
            alarms[DISCHARGE_TEMP_ALARM].alarm = 1;
            alarms[DISCHARGE_TEMP_ALARM].reset = 1;
            set_acoustic_alarm(1);
            flags1.bit.start_thermo = 0;
        }
    }
}

void alarms_check_outdoor_temp(void){
    if(alarms[OUTDOOR_TEMP_WARNING].alarm == 0){
        if (outdoor_temp < NOK_TEMP_PROBE_THR_LO || outdoor_temp > NOK_TEMP_PROBE_THR_HI) {
            alarms[OUTDOOR_TEMP_WARNING].alarm = 1;
            alarms[OUTDOOR_TEMP_WARNING].reset = 1;
            set_acoustic_alarm(1);

        }
    }
}

void alarms_check_eco_out_temp(void){
    if(alarms[ECO_OUT_TEMP_WARNING ].alarm == 0){
        if (eco_out_temp < NOK_TEMP_PROBE_THR_LO || eco_out_temp > NOK_TEMP_PROBE_THR_HI) {
            alarms[ECO_OUT_TEMP_WARNING ].alarm = 1;
            alarms[ECO_OUT_TEMP_WARNING ].reset = 1;
            set_acoustic_alarm(1);

        }
    }
}

void alarms_check_liquid_temp(void){
    if(alarms[LIQUID_TEMP_ALARM ].alarm == 0){
        if (liquid_temp < NOK_TEMP_PROBE_THR_LO || liquid_temp > NOK_TEMP_PROBE_THR_HI) {
            alarms[LIQUID_TEMP_ALARM ].alarm = 1;
            alarms[LIQUID_TEMP_ALARM ].reset = 1;
            set_acoustic_alarm(1);
            flags1.bit.start_thermo = 0;
        }
    }
}

void alarms_check_coil_temp_evp1(void){
    if(alarms[COIL_TEMP_EVP1_ALARM ].alarm == 0){
        if (coil_ev1_temp < NOK_TEMP_PROBE_THR_LO || coil_ev1_temp > NOK_TEMP_PROBE_THR_HI) {
            alarms[COIL_TEMP_EVP1_ALARM ].alarm = 1;
            alarms[COIL_TEMP_EVP1_ALARM ].reset = 1;
            set_acoustic_alarm(1);
            flags1.bit.start_thermo = 0;
        }
    }
}

void alarms_check_coil_temp_evp2(void){
    if(alarms[COIL_TEMP_EVP2_ALARM ].alarm == 0){
        if (coil_ev2_temp < NOK_TEMP_PROBE_THR_LO || coil_ev2_temp > NOK_TEMP_PROBE_THR_HI) {
            alarms[COIL_TEMP_EVP2_ALARM ].alarm = 1;
            alarms[COIL_TEMP_EVP2_ALARM ].reset = 1;
            set_acoustic_alarm(1);
            flags1.bit.start_thermo = 0;
        }
    }
}

void alarms_check_coil_temp_evp3(void){
    if(alarms[COIL_TEMP_EVP3_ALARM ].alarm == 0){
        if (coil_ev3_temp < NOK_TEMP_PROBE_THR_LO || coil_ev3_temp > NOK_TEMP_PROBE_THR_HI) {
            alarms[COIL_TEMP_EVP3_ALARM ].alarm = 1;
            alarms[COIL_TEMP_EVP3_ALARM ].reset = 1;
            set_acoustic_alarm(1);
            flags1.bit.start_thermo = 0;
        }
    }
}

void alarms_check_air_in_evp1(void){
    if(alarms[AIR_IN_EVP1_ALARM ].alarm == 0){
        if (air_in_ev1_temp < NOK_TEMP_PROBE_THR_LO || air_in_ev1_temp > NOK_TEMP_PROBE_THR_HI) {
            alarms[AIR_IN_EVP1_ALARM ].alarm = 1;
            alarms[AIR_IN_EVP1_ALARM ].reset = 1;
            set_acoustic_alarm(1);
            flags1.bit.start_thermo = 0;
        }
    }
}

void alarms_check_air_in_evp2(void){
    if(alarms[AIR_IN_EVP2_ALARM ].alarm == 0){
        if (air_in_ev2_temp < NOK_TEMP_PROBE_THR_LO || air_in_ev2_temp > NOK_TEMP_PROBE_THR_HI) {
            alarms[AIR_IN_EVP2_ALARM ].alarm = 1;
            alarms[AIR_IN_EVP2_ALARM ].reset = 1;
            set_acoustic_alarm(1);
            flags1.bit.start_thermo = 0;
        }
    }
}

void alarms_check_air_in_evp3(void){
    if(alarms[AIR_IN_EVP3_ALARM ].alarm == 0){
        if (air_in_ev3_temp < NOK_TEMP_PROBE_THR_LO || air_in_ev3_temp > NOK_TEMP_PROBE_THR_HI) {
            alarms[AIR_IN_EVP3_ALARM ].alarm = 1;
            alarms[AIR_IN_EVP3_ALARM ].reset = 1;
            set_acoustic_alarm(1);
            flags1.bit.start_thermo = 0;
        }
    }
}

void alarms_check_air_out_evp1(void){
    if(alarms[AIR_OUT_EVP1_ALARM ].alarm == 0){
        if (air_out_ev1_temp < NOK_TEMP_PROBE_THR_LO || air_out_ev1_temp > NOK_TEMP_PROBE_THR_HI) {
            alarms[AIR_OUT_EVP1_ALARM ].alarm = 1;
            alarms[AIR_OUT_EVP1_ALARM ].reset = 1;
            set_acoustic_alarm(1);
            flags1.bit.start_thermo = 0;
        }
    }
}

void alarms_check_air_out_evp2(void){
    if(alarms[AIR_OUT_EVP2_ALARM ].alarm == 0){
        if (air_out_ev2_temp < NOK_TEMP_PROBE_THR_LO || air_out_ev2_temp > NOK_TEMP_PROBE_THR_HI) {
            alarms[AIR_OUT_EVP2_ALARM ].alarm = 1;
            alarms[AIR_OUT_EVP2_ALARM ].reset = 1;
            set_acoustic_alarm(1);
            flags1.bit.start_thermo = 0;
        }
    }
}

void alarms_check_air_out_evp3(void){
    if(alarms[AIR_OUT_EVP3_ALARM ].alarm == 0){
        if (air_out_ev3_temp < NOK_TEMP_PROBE_THR_LO || air_out_ev3_temp > NOK_TEMP_PROBE_THR_HI) {
            alarms[AIR_OUT_EVP3_ALARM ].alarm = 1;
            alarms[AIR_OUT_EVP3_ALARM ].reset = 1;
            set_acoustic_alarm(1);
            flags1.bit.start_thermo = 0;
        }
    }
}

void alarms_check_heaters(void){

    if(alarms[HEATERS_ALARM].alarm == 0){
        if(get_digit_in_sp1() != 0){
            alarms[HEATERS_ALARM].alarm = 1;
            alarms[HEATERS_ALARM].reset = 1;

            set_acoustic_alarm(1);
        }
    }
}

void alarms_check_heater_2(void){

    if(alarms[HEATER_2_WARN].alarm == 0){
        if(alm_flags2.bit.heater2 != 0){
            alarms[HEATER_2_WARN].alarm = 1;
            alarms[HEATER_2_WARN].reset = 1;

            set_acoustic_alarm(1);
        }
    }
}

void alarms_check_heater_3(void){

    if(alarms[HEATER_3_WARN].alarm == 0){
        if(alm_flags2.bit.heater3 != 0){
            alarms[HEATER_3_WARN].alarm = 1;
            alarms[HEATER_3_WARN].reset = 1;

            set_acoustic_alarm(1);
        }
    }
}

void alarms_check_heater_4(void){

    if(alarms[HEATER_4_WARN].alarm == 0){
        if(alm_flags2.bit.heater4 != 0){
            alarms[HEATER_4_WARN].alarm = 1;
            alarms[HEATER_4_WARN].reset = 1;

            set_acoustic_alarm(1);
        }
    }
}

void alarms_check_heater_5(void){

    if(alarms[HEATER_5_WARN].alarm == 0){
        if(alm_flags2.bit.heater5 != 0){
            alarms[HEATER_5_WARN].alarm = 1;
            alarms[HEATER_5_WARN].reset = 1;

            set_acoustic_alarm(1);
        }
    }
}

void alarms_check_heater_6(void){

    if(alarms[HEATER_6_WARN].alarm == 0){
        if(alm_flags2.bit.heater6 != 0){
            alarms[HEATER_6_WARN].alarm = 1;
            alarms[HEATER_6_WARN].reset = 1;

            set_acoustic_alarm(1);
        }
    }
}

void alarms_check_min_press_switch(void){

	// add_fan_thermal_prt_filter.out == 0: alarm condition
	// add_fan_thermal_prt_filter.out == 1: no alarm condition

    if(alarms[MIN_PRESSURE_SWITCH_ALARM].alarm == 0){
        if(add_fan_thermal_prt_filter.out == 0){
            alarms[MIN_PRESSURE_SWITCH_ALARM].alarm = 1;
            alarms[MIN_PRESSURE_SWITCH_ALARM].reset = 1;
            flags1.bit.start_thermo = 0;
            set_acoustic_alarm(1);
        }
    }
}

void alarms_check_max_pressure_probe_alarm(void){

    if(alarms[MAX_PRESSURE_PROBE_ALARM].alarm == 0){
        if(filt_var_ptr->hi_press > MAX_PRESSURE_PROBE_THR){
            alarms[MAX_PRESSURE_PROBE_ALARM].alarm = 1;
            alarms[MAX_PRESSURE_PROBE_ALARM].reset = 1;
            flags1.bit.start_thermo = 0;
            set_acoustic_alarm(1);
        }
    }

}

void alarms_check_min_pressure_probe_alarm(void){

// TODO: riabilitare il controllo di questo allarme
//    if(alarms[MIN_PRESSURE_PROBE_ALARM].alarm == 0){
//        if(dixell_lptr < MIN_PRESSURE_PROBE_THR){
//            alarms[MIN_PRESSURE_PROBE_ALARM].alarm = 1;
//            alarms[MIN_PRESSURE_PROBE_ALARM].reset = 1;
//            flags1.bit.start_thermo = 0;
//            set_acoustic_alarm(1);
//        }
//    }

}
