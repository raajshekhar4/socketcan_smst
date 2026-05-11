#include "Parameters.h"
#include "ClaCode.h"

_iq24 example_1;
Uint16 example_2;

_iq24 high_discharge_pressure_limit = DEFAULT_HIGH_PRESSURE_LIMIT;
_iq24 high_discharge_pressure_limit_delta1 = DEFAULT_HIGH_PRESSURE_LIMIT_DELTA1;
_iq24 high_discharge_pressure_limit_delta2 = DEFAULT_HIGH_PRESSURE_LIMIT_DELTA2;

_iq24 low_suction_pressure_limit = DEFAULT_LOW_SUCTION_PRESSURE_LIMIT;
_iq24 low_suction_pressure_delta1 = DEFAULT_LOW_SUCTION_PRESSURE_DELTA1;
_iq24 low_suction_pressure_delta2 = DEFAULT_LOW_SUCTION_PRESSURE_DELTA2;

_iq24 min_pressure_difference_1 = DEFAULT_MIN_PRESSURE_DIFFERENCE_1;
_iq24 min_pressure_difference_2 = DEFAULT_MIN_PRESSURE_DIFFERENCE_2;

Uint16 compressor_max_speed = DEFAULT_COMPRESSOR_MAX_SPEED;
Uint16 compressor_50_rps_speed = DEFAULT_COMPRESSOR_50_RPS_SPEED;
Uint16 compressor_speed_stepup = DEFAULT_COMPRESSOR_SPEED_STEPUP;
Uint16 compressor_speed_stepdown = DEFAULT_COMPRESSOR_SPEED_STEPDOWN;

_iq24 operation_mode_selector = DEFAULT_OPERATION_MODE_SELECTOR;
//_iq24 cool_mod_delta_t = DEFAULT_cool_mod_delta_t; //passaggio da modulation a suspend
_iq24 cool_mod_delta_t = DEFAULT_cool_mod_delta_t; //
//_iq24 mod_off_delta_t = DEFAULT_mod_off_delta_t; //passaggio da OFF a Heating
_iq24 mod_off_delta_t = DEFAULT_mod_off_delta_t; //

//_iq24 off_heating_delta_t = DEFAULT_off_heating_delta_t;
_iq24 off_heating_delta_t = DEFAULT_off_heating_delta_t;
//_iq24 off_mod_delta_t_1 = DEFAULT_off_mod_delta_t_1;
_iq24 off_mod_delta_t_1 = DEFAULT_off_mod_delta_t_1;
//_iq24 off_mod_delta_t_2 = DEFAULT_off_mod_delta_t_2;
_iq24 off_mod_delta_t_2 = DEFAULT_off_mod_delta_t_2;

//_iq24 mod_cool_delta_t = DEFAULT_mod_cool_delta_t; //passaggio da modulation a suspend
_iq24 mod_cool_delta_t = DEFAULT_mod_cool_delta_t;
Uint16 mod_off_time = DEFAULT_MOD_OFF_TIME;
Uint16 off_heat_time = DEFAULT_OFF_HEAT_TIME;

//_iq24 vbus_limit_0 = DEFAULT_VBUS_LIMIT_0;
//_iq24 vbus_limit_1 = DEFAULT_VBUS_LIMIT_1;
Uint16 fan_cond_max_speed_down = DEFAULT_FAN_COND_MAX_SPEED_DOWN;
Uint16 fan_cond_max_speed_up = DEFAULT_FAN_COND_MAX_SPEED_UP;

Uint16 off_mod_time = DEFAULT_OFF_MOD_TIME;
Uint16 power_comp_max = DEFAULT_POWER_COMP_MAX;

Uint16 compressor_max_acceleration = DEFAULT_COMPRESSOR_MAX_ACCELERATION;
Uint16 compressor_max_deceleration = DEFAULT_COMPRESSOR_MAX_DECELERATION;
_iq24 kp_thermo_modulation = DEFAULT_KP_THERMO_REGULATION;
_iq24 ki_thermo_modulation = DEFAULT_KI_THERMO_REGULATION;
_iq24 kd_thermo_modulation = DEFAULT_KD_THERMO_REGULATION;
_iq24 kp_heater_modulation = DEFAULT_KP_HEATER_MODULATION;
_iq24 ki_heater_modulation = DEFAULT_KI_HEATER_MODULATION;
_iq24 kd_heater_modulation = DEFAULT_KD_HEATER_MODULATION;
_iq24 converter_temperature_thr0 = DEFAULT_CONVERTER_TEMPERATURE_THR0;
_iq24 converter_temperature_thr1 = DEFAULT_CONVERTER_TEMPERATURE_THR1;
_iq24 converter_temperature_thr2 = DEFAULT_CONVERTER_TEMPERATURE_THR2;
Uint16 defrost_time_off = DEFAULT_DEFROST_TIME_OFF;
_iq24 heating_off_delta_t = DEFAULT_HEAT_OFF_DELTA_T;
_iq24 dcdc_temperature_thr2 = DEFAULT_DCDC_TEMPERATURE_THR2;
Uint16 minimum_speed_for_oil_check = DEFAULT_MINIMUM_SPEED_FOR_OIL_CHECK;
Uint16 forced_speed_for_oil_check = DEFAULT_FORCED_SPEED_FOR_OIL_CHECK;
Uint16 time_under_speed_for_oil_check = DEFAULT_TIME_UNDER_SPEED_FOR_OIL_CHECK;
Uint16 time_forced_speed_for_oil_check = DEFAULT_TIME_FORCED_SPEED_FOR_OIL_CHECK;
_iq24 discharge_temperature_thr0 = DEFAULT_DISCHARGE_TEMPERATURE_THR0;
_iq24 discharge_temperature_thr1 = DEFAULT_DISCHARGE_TEMPERATURE_THR1;
_iq24 discharge_temperature_thr2 = DEFAULT_DISCHARGE_TEMPERATURE_THR2;
Uint16 evap_fans_delay = DEFAULT_EVAP_FANS_DELAY;
Uint16 tev1_modbus_slave_address = DEFAULT_TEV1_MODBUS_SLAVE_ADDR;
Uint16 tev_eco_modbus_slave_address = DEFAULT_TEV_ECO_MODBUS_SLAVE_ADDR;
Uint16 suct_press_ctrl_startup_percent = DEFAULT_SUCT_PRESS_CTRL_STARTUP_PERCENT;
Uint16 suct_press_ctrl_startup_time = DEFAULT_SUCT_PRESS_CTRL_STARTUP_TIME;
_iq24 suct_press_ctrl_thr0 = DEFAULT_SUCT_PRESS_CTRL_THR0;
_iq24 suct_press_ctrl_thr1 = DEFAULT_SUCT_PRESS_CTRL_THR1;
Uint16 suct_press_ctrl_open_rate = DEFAULT_SUCT_PRESS_CTRL_OPEN_RATE;
Uint16 suct_press_ctrl_close_rate = DEFAULT_SUCT_PRESS_CTRL_CLOSE_RATE;
Uint16 eco_valve_delay = DEFAULT_ECO_VALVE_DELAY;
Uint16 tev1_delay = DEFAULT_TEV1_DELAY;
Uint16 compressor_low_discharge_superheat_warning_time = DEFAULT_COMPRESSOR_LOW_DISCHARGE_SUPERHEAT_WARNING_TIME;
Uint16 compressor_low_discharge_superheat_alarm_time = DEFAULT_COMPRESSOR_LOW_DISCHARGE_SUPERHEAT_ALARM_TIME;
_iq24 compressor_low_discharge_superheat_max_temp = DEFAULT_COMPRESSOR_LOW_DISCHARGE_SUPERHEAT_MAX_TEMP;
_iq24 half_condenser_control_temp = DEFAULT_HALF_CONDENSER_SOLENOID_CONTROL_TEMP;
_iq24 half_condenser_control_suct_press_low = DEFAULT_CONDENSER_CONTROL_SUCT_PRESS_LOW;
_iq24 half_condenser_control_suct_press_high = DEFAULT_CONDENSER_CONTROL_SUCT_PRESS_HIGH;
_iq24 half_condenser_control_discharge_press_low = DEFAULT_CONDENSER_CONTROL_DISCHARGE_PRESS_LOW;
_iq24 half_condenser_control_discharge_press_high = DEFAULT_CONDENSER_CONTROL_DISCHARGE_PRESS_HIGH;
_iq24 half_condenser_control_discharge_press_thr = DEFAULT_CONDENSER_CONTROL_DISCHARGE_PRESS_THR;
_iq24 min_tco = DEFAULT_MIN_TCO;
_iq24 max_tco = DEFAULT_MAX_TCO;
Uint16 inc_cond_min = DEFAULT_INC_COND_MIN;
Uint16 inc_cond_max = DEFAULT_INC_COND_MAX;
_iq24 t_env_min = DEFAULT_TENV_MIN;
_iq24 t_env_max = DEFAULT_TENV_MAX;
_iq24 t_cond_min = DEFAULT_TCOND_MIN;
_iq24 best_cop = DEFAULT_BEST_COP;
_iq24 t_mot_max = DEFAULT_TMOTMAX;
_iq24 t_mot_min = DEFAULT_TMOTMIN;
Uint16 condenser_manage_delay = DEFAULT_CONDENSER_MANAGE_DELAY;
Uint16 defrost_force_time = DEFAULT_DEFROST_FORCE_TIME;
Uint16 minimum_no_of_start_1hr = DEFAULT_MINIMUM_NO_OF_START_1HR;
 _iq24 defrost_coil_fin_temp = DEFAULT_DEFROST_COIL_FIN_TEMP;
 _iq24 press_condintion_start_comp = DEFAULT_PRESS_CONDINTION_START_COMP;
 Uint16 defrost_min_time = DEFAULT_DEFROST_MIN_TIME;
 Uint16 defrost_max_time = DEFAULT_DEFROST_MAX_TIME;
 Uint16 heater_2_counter_ref = DEFAULT_HEATER_2_COUNTER_REF;;
 Uint16 heater_3_counter_ref = DEFAULT_HEATER_3_COUNTER_REF;;
 _iq24 delta_heater_temp = DEFAULT_DELTA_HEATER_TEMP;

void parameters_init(void){
	example_1 = DEFAULT_EXAMPLE_1;
	example_2 = DEFAULT_EXAMPLE_2;
	conf_params.all = 0xFFFFFFFF;
    high_discharge_pressure_limit = DEFAULT_HIGH_PRESSURE_LIMIT;
    high_discharge_pressure_limit_delta1 = DEFAULT_HIGH_PRESSURE_LIMIT_DELTA1;
    high_discharge_pressure_limit_delta2 = DEFAULT_HIGH_PRESSURE_LIMIT_DELTA2;
    low_suction_pressure_limit = DEFAULT_LOW_SUCTION_PRESSURE_LIMIT;
    low_suction_pressure_delta1 = DEFAULT_LOW_SUCTION_PRESSURE_DELTA1;
    low_suction_pressure_delta2 = DEFAULT_LOW_SUCTION_PRESSURE_DELTA2;
    min_pressure_difference_1 = DEFAULT_MIN_PRESSURE_DIFFERENCE_1;
    min_pressure_difference_2 = DEFAULT_MIN_PRESSURE_DIFFERENCE_2;
    compressor_max_speed = DEFAULT_COMPRESSOR_MAX_SPEED;
    compressor_50_rps_speed = DEFAULT_COMPRESSOR_50_RPS_SPEED;
    compressor_speed_stepup = DEFAULT_COMPRESSOR_SPEED_STEPUP;
    compressor_speed_stepdown = DEFAULT_COMPRESSOR_SPEED_STEPDOWN;
    operation_mode_selector = DEFAULT_OPERATION_MODE_SELECTOR;
    cool_mod_delta_t = DEFAULT_cool_mod_delta_t;
    mod_off_delta_t = DEFAULT_mod_off_delta_t;
    off_heating_delta_t  = DEFAULT_off_heating_delta_t;
    off_mod_delta_t_1  = DEFAULT_off_mod_delta_t_1;
    off_mod_delta_t_2  = DEFAULT_off_mod_delta_t_2;
    mod_cool_delta_t  = DEFAULT_mod_cool_delta_t;
    mod_off_time   = DEFAULT_MOD_OFF_TIME;
    off_heat_time   = DEFAULT_OFF_HEAT_TIME;
    fan_cond_max_speed_down = DEFAULT_FAN_COND_MAX_SPEED_DOWN;
    fan_cond_max_speed_up = DEFAULT_FAN_COND_MAX_SPEED_UP;
    off_mod_time = DEFAULT_OFF_MOD_TIME;
    power_comp_max = DEFAULT_POWER_COMP_MAX;
    compressor_max_acceleration = DEFAULT_COMPRESSOR_MAX_ACCELERATION;
    compressor_max_deceleration = DEFAULT_COMPRESSOR_MAX_DECELERATION;
    kp_thermo_modulation = DEFAULT_KP_THERMO_REGULATION;
    ki_thermo_modulation = DEFAULT_KI_THERMO_REGULATION;
    kd_thermo_modulation = DEFAULT_KD_THERMO_REGULATION;
    converter_temperature_thr0 = DEFAULT_CONVERTER_TEMPERATURE_THR0;
    converter_temperature_thr1 = DEFAULT_CONVERTER_TEMPERATURE_THR1;
    converter_temperature_thr2 = DEFAULT_CONVERTER_TEMPERATURE_THR2;
    kp_heater_modulation = DEFAULT_KP_HEATER_MODULATION;
    ki_heater_modulation = DEFAULT_KI_HEATER_MODULATION;
    kd_heater_modulation = DEFAULT_KD_HEATER_MODULATION;
    defrost_time_off = DEFAULT_DEFROST_TIME_OFF;
    heating_off_delta_t = DEFAULT_HEAT_OFF_DELTA_T;
    dcdc_temperature_thr2 = DEFAULT_DCDC_TEMPERATURE_THR2;
    minimum_speed_for_oil_check = DEFAULT_MINIMUM_SPEED_FOR_OIL_CHECK;
    forced_speed_for_oil_check = DEFAULT_FORCED_SPEED_FOR_OIL_CHECK;
    time_under_speed_for_oil_check = DEFAULT_TIME_UNDER_SPEED_FOR_OIL_CHECK;
    time_forced_speed_for_oil_check = DEFAULT_TIME_FORCED_SPEED_FOR_OIL_CHECK;
    discharge_temperature_thr0 = DEFAULT_DISCHARGE_TEMPERATURE_THR0;
    discharge_temperature_thr1 = DEFAULT_DISCHARGE_TEMPERATURE_THR1;
    discharge_temperature_thr2 = DEFAULT_DISCHARGE_TEMPERATURE_THR2;
    evap_fans_delay = DEFAULT_EVAP_FANS_DELAY;
    tev1_modbus_slave_address = DEFAULT_TEV1_MODBUS_SLAVE_ADDR;
    tev_eco_modbus_slave_address = DEFAULT_TEV_ECO_MODBUS_SLAVE_ADDR;
    suct_press_ctrl_startup_percent = DEFAULT_SUCT_PRESS_CTRL_STARTUP_PERCENT;
    suct_press_ctrl_startup_time = DEFAULT_SUCT_PRESS_CTRL_STARTUP_TIME;
    suct_press_ctrl_thr0 = DEFAULT_SUCT_PRESS_CTRL_THR0;
    suct_press_ctrl_thr1 = DEFAULT_SUCT_PRESS_CTRL_THR1;
    suct_press_ctrl_open_rate = DEFAULT_SUCT_PRESS_CTRL_OPEN_RATE;
    suct_press_ctrl_close_rate = DEFAULT_SUCT_PRESS_CTRL_CLOSE_RATE;
    eco_valve_delay = DEFAULT_ECO_VALVE_DELAY;
    tev1_delay = DEFAULT_TEV1_DELAY;
    compressor_low_discharge_superheat_warning_time = DEFAULT_COMPRESSOR_LOW_DISCHARGE_SUPERHEAT_WARNING_TIME;
    compressor_low_discharge_superheat_alarm_time = DEFAULT_COMPRESSOR_LOW_DISCHARGE_SUPERHEAT_ALARM_TIME;
    compressor_low_discharge_superheat_max_temp = DEFAULT_COMPRESSOR_LOW_DISCHARGE_SUPERHEAT_MAX_TEMP;
    half_condenser_control_temp = DEFAULT_HALF_CONDENSER_SOLENOID_CONTROL_TEMP;
    half_condenser_control_suct_press_low = DEFAULT_CONDENSER_CONTROL_SUCT_PRESS_LOW;
    half_condenser_control_suct_press_high = DEFAULT_CONDENSER_CONTROL_SUCT_PRESS_HIGH;
    half_condenser_control_discharge_press_low = DEFAULT_CONDENSER_CONTROL_DISCHARGE_PRESS_LOW;
    half_condenser_control_discharge_press_high = DEFAULT_CONDENSER_CONTROL_DISCHARGE_PRESS_HIGH;
    half_condenser_control_discharge_press_thr = DEFAULT_CONDENSER_CONTROL_DISCHARGE_PRESS_THR;
    min_tco = DEFAULT_MIN_TCO;
    max_tco = DEFAULT_MAX_TCO;
    inc_cond_min = DEFAULT_INC_COND_MIN;
    inc_cond_max = DEFAULT_INC_COND_MAX;
    t_env_min = DEFAULT_TENV_MIN;
    t_env_max = DEFAULT_TENV_MAX;
    t_cond_min = DEFAULT_TCOND_MIN;
    best_cop = DEFAULT_BEST_COP;
    t_mot_max = DEFAULT_TMOTMAX;
    t_mot_min = DEFAULT_TMOTMIN;
    condenser_manage_delay = DEFAULT_CONDENSER_MANAGE_DELAY;
    defrost_coil_fin_temp = DEFAULT_DEFROST_COIL_FIN_TEMP;
    defrost_min_time = DEFAULT_DEFROST_MIN_TIME;
    defrost_max_time = DEFAULT_DEFROST_MAX_TIME;
    defrost_force_time = DEFAULT_DEFROST_FORCE_TIME;
    minimum_no_of_start_1hr = DEFAULT_MINIMUM_NO_OF_START_1HR;
    press_condintion_start_comp = DEFAULT_PRESS_CONDINTION_START_COMP;
    heater_2_counter_ref = DEFAULT_HEATER_2_COUNTER_REF;
    heater_3_counter_ref = DEFAULT_HEATER_2_COUNTER_REF;
    delta_heater_temp = DEFAULT_DELTA_HEATER_TEMP;

}

