#include "canutils.h"
#include <cstdint>




    //void can_receive(CanRxMsg *rx_msg);


void CanUtilsParseData_hmi(CanRxMsg data)
{

    char msgId = data.Data[7];
    char temp = 0;
    uint16_t index = 0;
    uint16_t stmp = 0;
    uint32_t utmp = 0;


    switch (msgId)
    {

    case CAN_MSG_RCV_0:
    // temp = data.Data[0];

    // if(0x0001 & temp){ctrl_status.flags.switched_on = 1;}
    // if(0x0002 & temp){ctrl_status.flags.enable_voltage = 1;}
    // if(0x0004 & temp){ctrl_status.flags.quick_stop = 1;}
    // if(0x0008 & temp){ctrl_status.flags.operation_on_req = 1; }
    // if(0x0010 & temp){ctrl_status.flags.operation_off_req = 1;}

    // if(0x0020 & temp){ctrl_status.flags.fault_reset = 1;}
    // if(0x0040 & temp){ctrl_status.flags.reset_mode_req = 1;}
    // if(0x0080 & temp){ctrl_status.flags.control_word_req = 1;}

    break;

    case SOFTPOS_PARM_RCV_1:
         // nominal_current
        // config_params.nominal_current ;

        // switch (index)
        // {
        // case CAN_PAYLOAD_IDX_55:
        //     stmp = data.BYTE5 << 8 | data.BYTE4;
        //     set_point_1 = stmp * 1678L;
        //     CanUtils_SaveDataToMemory(set_point_1, MEM_ADDR_SETPOINT_1);
        //     break;
        // case CAN_PAYLOAD_IDX_56:
        //     stmp = data.BYTE5 << 8 | data.BYTE4;
        //     set_point_2 = stmp * 1678L;
        //     CanUtils_SaveDataToMemory(set_point_2, MEM_ADDR_SETPOINT_2);
        //     break;
        // case CAN_PAYLOAD_IDX_57:
        //     stmp = data.BYTE5 << 8 | data.BYTE4;
        //     set_point_3 = stmp * 1678L;
        //     CanUtils_SaveDataToMemory(set_point_3, MEM_ADDR_SETPOINT_3);
        //     break;
        // default:
        //     break;
        // }
        break;

    case M_P_V_PARM_RCV_2:
    //motor_torque_constant
    //config_params.motor_torque_constant ;
    
    break;
    case M_M_S_PARM_RCV_3:
    // //max motor speed
    // utmp = 0;
    // utmp =  data.Data[0]<<24|
    //         data.Data[1]<<16|
    //         data.Data[2]<<8 |
    //         data.Data[3];
    // if(config_params.max_motor_speed!=utmp){
    //     config_params.max_motor_speed = (uint32_t)utmp/100;
    // }
    // std::cout<<"max_motor_speed = "<<  config_params.max_motor_speed<<std::endl;
    break;

    case M_G_I_PARM_RCV_4:
    // //max gear input speed
    // utmp = 0;
    // utmp =  data.Data[0]<<24|
    //         data.Data[1]<<16|
    //         data.Data[2]<<8 |
    //         data.Data[3];
    // if(config_params.max_gear_input_speed!=utmp){
    //     config_params.max_gear_input_speed = (uint32_t)utmp/100;
    // }
    // std::cout<<"max_gear_input_speed = "<<  config_params.max_gear_input_speed<<std::endl;

    break;

    case Q_S_D_PARM_RCV_5:
    //Current_control_set
    //config_params.Current_control_set ;
    // utmp = 0;
    // utmp =  data.Data[0]<<24|
    //         data.Data[1]<<16|
    //         data.Data[2]<<8 |
    //         data.Data[3];
    // if(config_params.quick_stop_deceleration!=utmp){
    //     config_params.quick_stop_deceleration = (uint32_t)utmp/100;
    // }
    // std::cout<<"quick_stop_deceleration = "<<  config_params.quick_stop_deceleration<<std::endl;
    break;

    case M_A_PARM_RCV_6:
    //quick_stop_deceleration
    //config_params.quick_stop_deceleration ;
    break;

    case D_I_PARM_RCV_7:

    break;

    case N_C_PARM_RCV_8:

    // utmp = 0;
    // utmp =  data.Data[0]<<24|
    //         data.Data[1]<<16|
    //         data.Data[2]<<8 |
    //         data.Data[3];

    // if(config_params.nominal_current!=utmp){
    //     config_params.nominal_current = (uint32_t)utmp/100;
    // }
    // std::cout<<"nominal_current = "<<  config_params.nominal_current<<std::endl;
    break;

    case M_T_C_PARM_RCV_9:
    // utmp = 0;
    // utmp =  data.Data[0]<<24|
    //         data.Data[1]<<16|
    //         data.Data[2]<<8 |
    //         data.Data[3];

    // if(config_params.motor_torque_constant!=utmp){
    //     config_params.motor_torque_constant = (uint32_t)utmp/100;
    // }
    // std::cout<<"motor_torque_constant = "<<  config_params.motor_torque_constant<<std::endl;
    break;

    case C_C_P_PARM_RCV_10:
    // utmp = 0;
    // utmp =  data.Data[0]<<24|
    //         data.Data[1]<<16|
    //         data.Data[2]<<8 |
    //         data.Data[3];

    // if(config_params.Current_control_set_1!=utmp){
    //     config_params.Current_control_set_1 = (uint32_t)utmp/100;
    // }
    // std::cout<<"Current_control_set = "<<  config_params.Current_control_set_1<<std::endl;
    break;

    case P_D_PARM_RCV_11:
    // utmp = 0;
    // utmp =  data.Data[0]<<24|
    //         data.Data[1]<<16|
    //         data.Data[2]<<8 |
    //         data.Data[3];
    // if(config_params.profile_deceleration!=utmp){
    //     config_params.profile_deceleration = (uint32_t)utmp/100;
    // }
    // std::cout<<"profile_deceleration = "<<  config_params.profile_deceleration<<std::endl;
    break;

    case F_E_W_PARM_RCV_12:

        break;

    case M_R_T_PARM_RCV_13:
    // utmp = 0;
    // utmp =  data.Data[0]<<24|
    //         data.Data[1]<<16|
    //         data.Data[2]<<8 |
    //         data.Data[3];

    // if(config_params.motor_rated_torque!=utmp){
    //     config_params.motor_rated_torque = (uint32_t)utmp/100;
    // }
    // std::cout<<"motor_rated_torque = "<<  config_params.motor_rated_torque<<std::endl;

     break;

    case V_C_P_PARM_RCV_14: break;
    case P_C_P_PARM_RCV_15: break;
    case M_d_PARM_RCV_16: break;
    case T_P_CMD_RCV_17: break;
    case P_V_CMD_RCV_18: break;
    case P_A_CMD_RCV_19: break;
    case P_D_CMD_RCV_20: break;
    case M_P_T_CMD_RCV_21: break;

    case T_V_CMD_RCV_22: break;
    case H_M_CMD_RCV_23: break;
    case H_S_CMD_RCV_24: break;
    case H_A_CMD_RCV_25: break;
    case H_O_CMD_RCV_26: break;
    case H_P_CMD_RCV_27: break;
    case C_T_H_CMD_RCV_28: break;
    case T_P_CMD_RCV_29: break;
    case P_O_CMD_RCV_30: break;
    case T_O_CMD_RCV_31:
        //     stmp = data.BYTE5 << 8 | data.BYTE4;
        //     set_point_1 = stmp * 1678L;
        //     CanUtils_SaveDataToMemory(set_point_1, MEM_ADDR_SETPOINT_1);

    // stmp = 0;
    // stmp = data.Data[0]<<8|data.Data[1];
    // if(command_params.target_torque!=stmp){
    //     command_params.target_torque = (int16_t)stmp/100;
    //  //   std::cout<<"target_torque = "<<  command_params.target_torque<<std::endl;
    // }

    // stmp = 0;
    // stmp = data.Data[2]<<8|data.Data[3];
    // if(command_params.torque_offset!=stmp){
    //     command_params.torque_offset = (int16_t)stmp/100;
    //   //  std::cout<<"torque_offset ="<<  command_params.torque_offset<<std::endl;
    // }
    // CANSEND_TX_COBID_1();
    break;                            
    case T_V_CMD_RCV_32: break;                          



    default:
        break;
    }
}


/*void can_tx_gui(void) {

    static Uint16 msg_id = 0;
    Uint16 var1 = 0;
    Uint16 var2 = 0;
    Uint16 var3 = 0;
    Uint16 var4 = 0;
    Uint16 var5 = 0;
    Uint16 var6 = 0;
    Uint16 var7 = 0;
    switch (msg_id) {
    case 0:
        var1 = _IQ24mpy(set_point_1, V_IQ_TO_INT100);
        var2 = _IQ24mpy(set_point_2, V_IQ_TO_INT100);

        var5 = 0;
        var5 |= flags1.bit.start_thermo;
        var5 |= (conf_params.bit.room_temperature_selector) << 1;
        var5 |= (get_suct_solenoid()) << 2;
        var5 |= (get_eco_sln_valve()) << 3;
        var5 |= (get_liquid_sln_vlv1()) << 4;
//        var5 |= (get_liquid_sln_vlv2()) << 5;
        var5 |= flags1.bit.defrost_manual_req << 5;
//        var5 |= inverter_flags1.bit.heater_status << 5;//da verificare
//        var5 |= (get_condenser_sln_vlv()) << 6;
        var5 |= flags1.bit.fan_manual_mode<< 6;
        var5 |= (get_room_light()) << 7;

        var4 = 0;
        var4 |= (get_compressor_onoff()) << 0;
        var4 |= (get_acoustic_alarm()) << 1;
        var4 |= (get_light_1()) << 2;
        var4 |= (get_light_2()) << 3;
        var4 |= (get_liquid_sln_vlv3()) << 4;
//        var4 |= (get_rem_onoff()) << 5;
        var4 |= inverter_flags1.bit.heater_status << 5;
        var4 |= (add_fan_thermal_prt_filter.out) << 6;
        var4 |= (get_evap_fan1_1_thermal_prt()) << 7;

        var3 = 0;
        var3 |= (get_evap_fan1_2_thermal_prt()) << 0;
        var3 |= (get_ref_hi_press_sw()) << 1;
        var3 |= (get_defrost_request_1()) << 2;
        var3 |= (get_defrost_request_2()) << 3;
        var3 |= (get_defrost_request_3()) << 4;
        var3 |= (get_door_switch_1()) << 5;
        var3 |= (get_door_switch_2()) << 6;
        var3 |= (get_encl_uswitch()) << 7;

        ECanaMboxes.MBOX16.MDH.byte.BYTE7 = CAN_MSG_GUI_TX_0;
        ECanaMboxes.MBOX16.MDH.byte.BYTE6 = ((var1 & 0xFF00) >> 8);
        ECanaMboxes.MBOX16.MDH.byte.BYTE5 = (var1 & 0x00FF);
        ECanaMboxes.MBOX16.MDH.byte.BYTE4 = ((var2 & 0xFF00) >> 8);
        ECanaMboxes.MBOX16.MDL.byte.BYTE3 = (var2 & 0x00FF);
        ECanaMboxes.MBOX16.MDL.byte.BYTE2 = (var3 & 0x00FF);
        ECanaMboxes.MBOX16.MDL.byte.BYTE1 = (var4 & 0x00FF);
        ECanaMboxes.MBOX16.MDL.byte.BYTE0 = (var5 & 0x00FF);
        ECanaRegs.CANTRS.all = 0x10000;
        break;

    case 1:
        var1 = _IQ24mpy(off_heating_delta_t, T_IQ_TO_INT100);
        var2 = _IQ24mpy(off_mod_delta_t_1, T_IQ_TO_INT100);
        var3 = _IQ24mpy(off_mod_delta_t_2, T_IQ_TO_INT100);

        var4 = 0;
        var4 |= (get_digit_in_sp1()) << 0;
        var4 |= (get_evap_fan3_thermal_prt()) << 1;
        var4 |= (get_evap_fan2_thermal_prt()) << 2;
        var4 |= (get_cond_fan1_thermal_prt()) << 3;
        var4 |= (get_cond_fan2_thermal_prt()) << 4;
        var4 |= (get_cond_fan3_thermal_prt()) << 5;
        var4 |= (get_cond_fan4_thermal_prt()) << 6;
        var4 |= (get_shunt_c1()) << 7;

        ECanaMboxes.MBOX16.MDH.byte.BYTE7 = CAN_MSG_GUI_TX_5;
        ECanaMboxes.MBOX16.MDH.byte.BYTE6 = ((var1 & 0xFF00) >> 8);
        ECanaMboxes.MBOX16.MDH.byte.BYTE5 = (var1 & 0x00FF);
        ECanaMboxes.MBOX16.MDH.byte.BYTE4 = ((var2 & 0xFF00) >> 8);
        ECanaMboxes.MBOX16.MDL.byte.BYTE3 = (var2 & 0x00FF);
        ECanaMboxes.MBOX16.MDL.byte.BYTE2 = ((var3 & 0xFF00) >> 8);
        ECanaMboxes.MBOX16.MDL.byte.BYTE1 = (var3 & 0x00FF);
        ECanaMboxes.MBOX16.MDL.byte.BYTE0 = (var4 & 0x00FF);
        ECanaRegs.CANTRS.all = 0x10000;
        break;

    case 2:
        var1 = _IQ24mpy(mod_cool_delta_t, T_IQ_TO_INT100);
        var2 = mod_off_time;
        var3 = off_heat_time;

        var4 = 0;
        var4 |= (get_shunt_c2()) << 0;
        var4 |= (get_shunt_c3()) << 1;
        var4 |= (get_shunt_c4()) << 2;
        var4 |= (get_shunt_ev1()) << 3;
        var4 |= (get_shunt_ev2()) << 4;
        var4 |= flags1.bit.defrost_running << 5;
//        var4 |= (get_shunt_ev3()) << 5;
        var4 |= (get_shunt_ev4()) << 6;
        var4 |= conf_params.bit.enable_suction_pressure_control << 7;

        ECanaMboxes.MBOX16.MDH.byte.BYTE7 = CAN_MSG_GUI_TX_6;
        ECanaMboxes.MBOX16.MDH.byte.BYTE6 = ((var1 & 0xFF00) >> 8);
        ECanaMboxes.MBOX16.MDH.byte.BYTE5 = (var1 & 0x00FF);
        ECanaMboxes.MBOX16.MDH.byte.BYTE4 = ((var2 & 0xFF00) >> 8);
        ECanaMboxes.MBOX16.MDL.byte.BYTE3 = (var2 & 0x00FF);
        ECanaMboxes.MBOX16.MDL.byte.BYTE2 = ((var3 & 0xFF00) >> 8);
        ECanaMboxes.MBOX16.MDL.byte.BYTE1 = (var3 & 0x00FF);
        ECanaMboxes.MBOX16.MDL.byte.BYTE0 = (var4 & 0x00FF);
        ECanaRegs.CANTRS.all = 0x10000;
        break;

    case 3:
        var1 = power_comp_max;
        var2 = _IQ24mpy(filt_var_ptr->i_shunt_c1, I_IQ_TO_INT100);
        var3 = _IQ24mpy(filt_var_ptr->i_shunt_c2, I_IQ_TO_INT100);
        var4 = tev1_delay;
        ECanaMboxes.MBOX16.MDH.byte.BYTE7 = CAN_MSG_GUI_TX_8;
        ECanaMboxes.MBOX16.MDH.byte.BYTE6 = ((var1 & 0xFF00) >> 8);
        ECanaMboxes.MBOX16.MDH.byte.BYTE5 = (var1 & 0x00FF);
        ECanaMboxes.MBOX16.MDH.byte.BYTE4 = ((var2 & 0xFF00) >> 8);
        ECanaMboxes.MBOX16.MDL.byte.BYTE3 = (var2 & 0x00FF);
        ECanaMboxes.MBOX16.MDL.byte.BYTE2 = ((var3 & 0xFF00) >> 8);
        ECanaMboxes.MBOX16.MDL.byte.BYTE1 = (var3 & 0x00FF);
        ECanaMboxes.MBOX16.MDL.byte.BYTE0 = (var4 & 0x00FF);
        ECanaRegs.CANTRS.all = 0x10000;
        break;

    case 4:
        var1 = _IQ24mpy(filt_var_ptr->i_shunt_c3, I_IQ_TO_INT100);
        var2 = _IQ24mpy(filt_var_ptr->i_shunt_c4, I_IQ_TO_INT100);
        var3 = _IQ24mpy(filt_var_ptr->i_shunt_ev1, I_IQ_TO_INT100);
        var4 = compressor_low_discharge_superheat_alarm_time;
        ECanaMboxes.MBOX16.MDH.byte.BYTE7 = CAN_MSG_GUI_TX_10;
        ECanaMboxes.MBOX16.MDH.byte.BYTE6 = ((var1 & 0xFF00) >> 8);
        ECanaMboxes.MBOX16.MDH.byte.BYTE5 = (var1 & 0x00FF);
        ECanaMboxes.MBOX16.MDH.byte.BYTE4 = (var2 & 0xFF00) >> 8;
        ECanaMboxes.MBOX16.MDL.byte.BYTE3 = (var2 & 0x00FF);
        ECanaMboxes.MBOX16.MDL.byte.BYTE2 = (var3 & 0xFF00) >> 8;
        ECanaMboxes.MBOX16.MDL.byte.BYTE1 = (var3 & 0x00FF);
        ECanaMboxes.MBOX16.MDL.byte.BYTE0 = (var4 & 0x00FF);
        ECanaRegs.CANTRS.all = 0x10000;
        break;

    case 5:
        var1 = _IQ24mpy(filt_var_ptr->i_shunt_ev2, P_IQ_TO_INT100);
        var2 = heater_proportional;
        var3 = heater_integral;
        var4 = compressor_ref_speed;
        ECanaMboxes.MBOX16.MDH.byte.BYTE7 = CAN_MSG_GUI_TX_11;
        ECanaMboxes.MBOX16.MDH.byte.BYTE6 = ((var1 & 0xFF00) >> 8);
        ECanaMboxes.MBOX16.MDH.byte.BYTE5 = (var1 & 0x00FF);
        ECanaMboxes.MBOX16.MDH.byte.BYTE4 = (var2 & 0xFF00) >> 8;
        ECanaMboxes.MBOX16.MDL.byte.BYTE3 = (var2 & 0x00FF);
        ECanaMboxes.MBOX16.MDL.byte.BYTE2 = (var3 & 0xFF00) >> 8;
        ECanaMboxes.MBOX16.MDL.byte.BYTE1 = (var3 & 0x00FF);
        ECanaMboxes.MBOX16.MDL.byte.BYTE0 = (var4 & 0x00FF);
        ECanaRegs.CANTRS.all = 0x10000;
        break;

    case 6:
//        var1 = _IQ24mpy(lett_110v, V_IQ_TO_INT100);
//        var2 = _IQ24mpy(lett_24v, V_IQ_TO_INT100);
        var1 = compressor_fsm_status * 100;
        var2 = thermoregulation_status * 100;
        var3 = _IQ24mpy(filt_var_ptr->hi_press, P_IQ_TO_INT100);
        var4 = 0;
        ECanaMboxes.MBOX16.MDH.byte.BYTE7 = CAN_MSG_GUI_TX_12;
        ECanaMboxes.MBOX16.MDH.byte.BYTE6 = ((var1 & 0xFF00) >> 8);
        ECanaMboxes.MBOX16.MDH.byte.BYTE5 = (var1 & 0x00FF);
        ECanaMboxes.MBOX16.MDH.byte.BYTE4 = (var2 & 0xFF00) >> 8;
        ECanaMboxes.MBOX16.MDL.byte.BYTE3 = (var2 & 0x00FF);
        ECanaMboxes.MBOX16.MDL.byte.BYTE2 = (var3 & 0xFF00) >> 8;
        ECanaMboxes.MBOX16.MDL.byte.BYTE1 = (var3 & 0x00FF);

        ECanaMboxes.MBOX16.MDL.byte.BYTE0 = (var4 & 0x00FF);
        ECanaRegs.CANTRS.all = 0x10000;
        break;

    case 7:
        var1 = _IQ24mpy(dixell_lptr, P_IQ_TO_INT100);
        var2 = _IQ24mpy(filt_var_ptr->spare_temp, T_IQ_TO_INT100);
        var3 = _IQ24mpy(filt_var_ptr->outdoor_temp, T_IQ_TO_INT100);
        var4 = 0;
        ECanaMboxes.MBOX16.MDH.byte.BYTE7 = CAN_MSG_GUI_TX_13;
        ECanaMboxes.MBOX16.MDH.byte.BYTE6 = ((var1 & 0xFF00) >> 8);
        ECanaMboxes.MBOX16.MDH.byte.BYTE5 = (var1 & 0x00FF);
        ECanaMboxes.MBOX16.MDH.byte.BYTE4 = (var2 & 0xFF00) >> 8;
        ECanaMboxes.MBOX16.MDL.byte.BYTE3 = (var2 & 0x00FF);
        ECanaMboxes.MBOX16.MDL.byte.BYTE2 = (var3 & 0xFF00) >> 8;
        ECanaMboxes.MBOX16.MDL.byte.BYTE1 = (var3 & 0x00FF);

        ECanaMboxes.MBOX16.MDL.byte.BYTE0 = (var4 & 0x00FF);
        ECanaRegs.CANTRS.all = 0x10000;
        break;

    case 8:
        var1 =  _IQ24mpy(filt_var_ptr->eco_out_temp, T_IQ_TO_INT100);
        var2 =  _IQ24mpy(filt_var_ptr->liquid_temp, T_IQ_TO_INT100);
        var3 =  _IQ24mpy(filt_var_ptr->coil_ev1_temp, T_IQ_TO_INT100);
        var4 = 0;
        ECanaMboxes.MBOX16.MDH.byte.BYTE7 = CAN_MSG_GUI_TX_14;
        ECanaMboxes.MBOX16.MDH.byte.BYTE6 = ((var1 & 0xFF00) >> 8);
        ECanaMboxes.MBOX16.MDH.byte.BYTE5 = (var1 & 0x00FF);
        ECanaMboxes.MBOX16.MDH.byte.BYTE4 = (var2 & 0xFF00) >> 8;
        ECanaMboxes.MBOX16.MDL.byte.BYTE3 = (var2 & 0x00FF);
        ECanaMboxes.MBOX16.MDL.byte.BYTE2 = (var3 & 0xFF00) >> 8;
        ECanaMboxes.MBOX16.MDL.byte.BYTE1 = (var3 & 0x00FF);

        ECanaMboxes.MBOX16.MDL.byte.BYTE0 = (var4 & 0x00FF);
        ECanaRegs.CANTRS.all = 0x10000;
        break;

    case 9:
        var1 = heater_derivative;
        var2 = heater_total;
        var3 = _IQ24mpy(filt_var_ptr->air_in_ev1_temp, T_IQ_TO_INT100);
        var4 = 0;
        ECanaMboxes.MBOX16.MDH.byte.BYTE7 = CAN_MSG_GUI_TX_15;
        ECanaMboxes.MBOX16.MDH.byte.BYTE6 = ((var1 & 0xFF00) >> 8);
        ECanaMboxes.MBOX16.MDH.byte.BYTE5 = (var1 & 0x00FF);
        ECanaMboxes.MBOX16.MDH.byte.BYTE4 = (var2 & 0xFF00) >> 8;
        ECanaMboxes.MBOX16.MDL.byte.BYTE3 = (var2 & 0x00FF);
        ECanaMboxes.MBOX16.MDL.byte.BYTE2 = (var3 & 0xFF00) >> 8;
        ECanaMboxes.MBOX16.MDL.byte.BYTE1 = (var3 & 0x00FF);

        ECanaMboxes.MBOX16.MDL.byte.BYTE0 = (var4 & 0x00FF);
        ECanaRegs.CANTRS.all = 0x10000;
        break;

    case 10:
        var1 = _IQ24mpy(max_converter_temperature, T_IQ_TO_INT100);
        var2 = _IQ24mpy(filt_var_ptr->air_in_ev3_temp, T_IQ_TO_INT100);
        var3 = _IQ24mpy(filt_var_ptr->air_out_ev1_temp, T_IQ_TO_INT100);
        var4 = 0;
        ECanaMboxes.MBOX16.MDH.byte.BYTE7 = CAN_MSG_GUI_TX_16;
        ECanaMboxes.MBOX16.MDH.byte.BYTE6 = ((var1 & 0xFF00) >> 8);
        ECanaMboxes.MBOX16.MDH.byte.BYTE5 = (var1 & 0x00FF);
        ECanaMboxes.MBOX16.MDH.byte.BYTE4 = (var2 & 0xFF00) >> 8;
        ECanaMboxes.MBOX16.MDL.byte.BYTE3 = (var2 & 0x00FF);
        ECanaMboxes.MBOX16.MDL.byte.BYTE2 = (var3 & 0xFF00) >> 8;
        ECanaMboxes.MBOX16.MDL.byte.BYTE1 = (var3 & 0x00FF);

        ECanaMboxes.MBOX16.MDL.byte.BYTE0 = (var4 & 0x00FF);
        ECanaRegs.CANTRS.all = 0x10000;
        break;

    case 11:
        var1 = _IQ24mpy(Temp_mot_term, T_IQ_TO_INT100); //_IQ24mpy(filt_var_ptr->air_out_ev2_temp, T_IQ_TO_INT100);
        var2 = mainFsm * 100;//_IQ24mpy(filt_var_ptr->air_out_ev3_temp, T_IQ_TO_INT100);
        var3 = get_fan_speed(FAN_C1);
        var4 = get_fan_speed(FAN_C2);
        var5 = get_fan_speed(FAN_C3);

        ECanaMboxes.MBOX16.MDH.byte.BYTE7 = CAN_MSG_GUI_TX_17;
        ECanaMboxes.MBOX16.MDH.byte.BYTE6 = ((var1 & 0xFF00) >> 8);
        ECanaMboxes.MBOX16.MDH.byte.BYTE5 = (var1 & 0x00FF);
        ECanaMboxes.MBOX16.MDH.byte.BYTE4 = ((var2 & 0xFF00) >> 8);
        ECanaMboxes.MBOX16.MDL.byte.BYTE3 = (var2 & 0x00FF);
        ECanaMboxes.MBOX16.MDL.byte.BYTE2 = (var3 & 0x00FF);
        ECanaMboxes.MBOX16.MDL.byte.BYTE1 = (var4 & 0x00FF);
        ECanaMboxes.MBOX16.MDL.byte.BYTE0 = (var5 & 0x00FF);
        ECanaRegs.CANTRS.all = 0x10000;
        break;

    case 12:
        var1 = get_fan_speed(FAN_C4);
        var2 = get_fan_speed(FAN_EV1);
        var3 = get_fan_speed(FAN_EV2);
        var4 = get_fan_speed(FAN_EV3);
        var5 = get_fan_speed(FAN_EV4);
        var6 = 0;
        var7 = 0;
        ECanaMboxes.MBOX16.MDH.byte.BYTE7 = CAN_MSG_GUI_TX_18;
        ECanaMboxes.MBOX16.MDH.byte.BYTE6 = (var1 & 0x00FF);
        ECanaMboxes.MBOX16.MDH.byte.BYTE5 = (var2 & 0x00FF);
        ECanaMboxes.MBOX16.MDH.byte.BYTE4 = (var3 & 0x00FF);
        ECanaMboxes.MBOX16.MDL.byte.BYTE3 = (var4 & 0x00FF);
        ECanaMboxes.MBOX16.MDL.byte.BYTE2 = (var5 & 0x00FF);
        ECanaMboxes.MBOX16.MDL.byte.BYTE1 = (var6 & 0x00FF);
        ECanaMboxes.MBOX16.MDL.byte.BYTE0 = (var7 & 0x00FF);
        ECanaRegs.CANTRS.all = 0x10000;
        break;

    case 13:

        var1 = thermo_proportional + 127;
        var2 = thermo_integral + 127;
        var3 = thermo_derivative + 127;
        var4 = defrost_ctrl_status;
        var5 = check_bad_conditions();
        var6 = flags1.bit.thermo_mode;

        var7 = 0;
        ECanaMboxes.MBOX16.MDH.byte.BYTE7 = CAN_MSG_GUI_TX_19;
        ECanaMboxes.MBOX16.MDH.byte.BYTE6 = (var1 & 0x00FF);
        ECanaMboxes.MBOX16.MDH.byte.BYTE5 = (var2 & 0x00FF);
        ECanaMboxes.MBOX16.MDH.byte.BYTE4 = (var3 & 0x00FF);
        ECanaMboxes.MBOX16.MDL.byte.BYTE3 = (var4 & 0x00FF);
        ECanaMboxes.MBOX16.MDL.byte.BYTE2 = (var5 & 0x00FF);
        ECanaMboxes.MBOX16.MDL.byte.BYTE1 = (var6 & 0x00FF);
        ECanaMboxes.MBOX16.MDL.byte.BYTE0 = (var7 & 0x00FF);
        ECanaRegs.CANTRS.all = 0x10000;
        break;

    case 14:
        ECanaMboxes.MBOX16.MDH.byte.BYTE7 = CAN_MSG_GUI_TX_28;

        var1 = 0;
        var1 |= alarms[COMPRESSOR_NOT_PUMPING_ALM].alarm << 0;
        var1 |= alarms[HDP_COMPRESSOR_SPEED_INC_DISABLE_WARN].alarm << 1;
        var1 |= alarms[HDP_COMPRESSOR_SPEED_FORCE_DECREASE_WARN].alarm << 2;
        var1 |= alarms[HDP_TRANSDUCER_ALM].alarm << 3;
        var1 |= alarms[LSP_COMPRESSOR_SPEED_INC_DISABLE_WARN].alarm << 4;
        var1 |= alarms[LSP_COMPRESSOR_SPEED_FORCE_DECREASE_WARN].alarm << 5;
        var1 |= alarms[LSP_TRANSDUCER_ALM].alarm << 6;
        var1 |= alarms[LBV_COMPRESSOR_SPEED_INC_DISABLE_WARN].alarm << 7;
        ECanaMboxes.MBOX16.MDH.byte.BYTE6 = var1;

        var1 = 0;
        var1 |= alarms[LBV_COMPRESSOR_SPEED_FORCE_DECREASE_WARN].alarm << 0;
        var1 |= alarms[LBV_LOW_BUS_VOLTAGE_ALM].alarm << 1;
        var1 |= alarms[LBV_HEATING_INCREASE_DISABLED_WARN].alarm << 2;
        var1 |= alarms[LBV_HEATING_FORCE_DECREASE_WARN].alarm << 3;
        var1 |= alarms[HCT_COMPRESSOR_SPEED_INC_DISABLE_WARN].alarm << 4;
        var1 |= alarms[HCT_COMPRESSOR_SPEED_FORCE_DECREASE_WARN].alarm << 5;
        var1 |= alarms[HCT_CONVERTER_TEMPERATURE_ALM].alarm << 6;
        var1 |= alarms[HCT_HEATING_INCREASE_DISABLED_WARN].alarm << 7;
        ECanaMboxes.MBOX16.MDH.byte.BYTE5 = var1;

        var1 = 0;
        var1 |= alarms[HCT_HEATING_FORCE_DECREASE_WARN].alarm << 0;
        var1 |= alarms[HGT_COMPRESSOR_SPEED_INC_DISABLE_WARN].alarm << 1;
        var1 |= alarms[HGT_COMPRESSOR_SPEED_FORCE_DECREASE_WARN].alarm << 2;
        var1 |= alarms[HGT_ALM].alarm << 3;
        var1 |= alarms[HDCDCT_COMPRESSOR_SPEED_INC_DISABLE_WARN].alarm << 4;
        var1 |= alarms[HDCDCT_COMPRESSOR_SPEED_FORCE_DECREASE_WARN].alarm << 5;
        var1 |= alarms[HDCDCT_ALM].alarm << 6;
        var1 |= alarms[OIL_RETURN_WARN].alarm << 7;
        ECanaMboxes.MBOX16.MDH.byte.BYTE4 = var1;

        var1 = 0;
        var1 |= alarms[HI_DISCHARGE_TEMPERATURE_ALM].alarm << 0;
        var1 |= alarms[COMPRESSOR_LOW_DISCHARGE_SUPERHEAT_WARNING_WARN].alarm << 1;
        var1 |= alarms[COMPRESSOR_LOW_DISCHARGE_SUPERHEAT_ALM].alarm << 2;
        var1 |= alarms[HI_PRESS_SWITCH_ALARM].alarm << 3;
        var1 |= alarms[EVAP_FAN1_1_THERM_PRTC_WARN].alarm << 4;
        var1 |= alarms[EVAP_FAN1_2_THERM_PRTC_WARN].alarm << 5;
        var1 |= alarms[EVAP_FAN3_THERM_PRTC_WARN].alarm << 6;
        var1 |= alarms[EVAP_FAN2_THERM_PRTC_WARN].alarm << 7;
        ECanaMboxes.MBOX16.MDL.byte.BYTE3 = var1;

        var1 = 0;
        var1 |= alarms[COND_FAN1_THERM_PRTC_WARN].alarm << 0;
        var1 |= alarms[COND_FAN2_THERM_PRTC_WARN].alarm << 1;
        var1 |= alarms[COND_FAN3_THERM_PRTC_WARN].alarm << 2;
        var1 |= alarms[COND_FAN4_THERM_PRTC_WARN].alarm << 3;
        var1 |= alarms[SHNT_C1_CPLD_WARN].alarm << 4;
        var1 |= alarms[SHNT_C2_CPLD_WARN].alarm << 5;
        var1 |= alarms[SHNT_C3_CPLD_WARN].alarm << 6;
        var1 |= alarms[SHNT_C4_CPLD_WARN].alarm << 7;
        ECanaMboxes.MBOX16.MDL.byte.BYTE2 = var1;

        var1 = 0;
        var1 |= alarms[SHNT_EV1_CPLD_WARN].alarm << 0;
        var1 |= alarms[SHNT_EV2_CPLD_WARN].alarm << 1;
        var1 |= alarms[SHNT_EV3_CPLD_WARN].alarm << 2;
        var1 |= alarms[SHNT_EV4_CPLD_WARN].alarm << 3;
        var1 |= alarms[DOOR_SWITCH1_ALARM].alarm << 4;
        var1 |= alarms[DOOR_SWITCH2_ALARM].alarm << 5;
        var1 |= alarms[ENCL_uSWITCH_ALARM].alarm << 6;
        var1 |= alarms[START_THERMO_TIMEOUT_ALARM].alarm << 7;
        ECanaMboxes.MBOX16.MDL.byte.BYTE1 = var1;

        var1 = 0;
        var1 |= alarms[EV1_FAN_SHUNT_WARNING].alarm << 0;
        var1 |= alarms[EV2_FAN_SHUNT_WARNING].alarm << 1;
        var1 |= alarms[EV3_FAN_SHUNT_WARNING].alarm << 2;
        var1 |= alarms[EV4_FAN_SHUNT_WARNING].alarm << 3;
        var1 |= alarms[C1_FAN_SHUNT_WARNING].alarm << 4;
        var1 |= alarms[C2_FAN_SHUNT_WARNING].alarm << 5;
        var1 |= alarms[C3_FAN_SHUNT_WARNING].alarm << 6;
        var1 |= alarms[C4_FAN_SHUNT_WARNING].alarm << 7;
        ECanaMboxes.MBOX16.MDL.byte.BYTE0 = var1;
        ECanaRegs.CANTRS.all = 0x10000;
        break;

    case 15:
//        var1 = _IQ24mpy(temperature_1, T_IQ_TO_INT100);
    	var1 = data_row_modbus;
        var2 = eev_open_ratio_tev_eco;
        var3 = General_Timer;
        var4 = 0;
        ECanaMboxes.MBOX16.MDH.byte.BYTE7 = CAN_MSG_GUI_TX_32;
        ECanaMboxes.MBOX16.MDH.byte.BYTE6 = ((var1 & 0xFF00) >> 8);
        ECanaMboxes.MBOX16.MDH.byte.BYTE5 = (var1 & 0x00FF);
        ECanaMboxes.MBOX16.MDH.byte.BYTE4 = (var2 & 0xFF00) >> 8;
        ECanaMboxes.MBOX16.MDL.byte.BYTE3 = (var2 & 0x00FF);
        ECanaMboxes.MBOX16.MDL.byte.BYTE2 = (var3 & 0xFF00) >> 8;
        ECanaMboxes.MBOX16.MDL.byte.BYTE1 = (var3 & 0x00FF);

        ECanaMboxes.MBOX16.MDL.byte.BYTE0 = (var4 & 0x00FF);
        ECanaRegs.CANTRS.all = 0x10000;
        break;

    case 16:
        var1 = eev_open_ratio_tev1;
//        var1 = Debug_var;
        var2 = _IQ24mpy(temperature_tev1, T_IQ_TO_INT100);
        var3 = _IQ24mpy(saturation_temperature_tev1, T_IQ_TO_INT100);
        var4 = 0;
        ECanaMboxes.MBOX16.MDH.byte.BYTE7 = CAN_MSG_GUI_TX_33;
        ECanaMboxes.MBOX16.MDH.byte.BYTE6 = ((var1 & 0xFF00) >> 8);
        ECanaMboxes.MBOX16.MDH.byte.BYTE5 = (var1 & 0x00FF);
        ECanaMboxes.MBOX16.MDH.byte.BYTE4 = (var2 & 0xFF00) >> 8;
        ECanaMboxes.MBOX16.MDL.byte.BYTE3 = (var2 & 0x00FF);
        ECanaMboxes.MBOX16.MDL.byte.BYTE2 = (var3 & 0xFF00) >> 8;
        ECanaMboxes.MBOX16.MDL.byte.BYTE1 = (var3 & 0x00FF);

        ECanaMboxes.MBOX16.MDL.byte.BYTE0 = (var4 & 0x00FF);
        ECanaRegs.CANTRS.all = 0x10000;
        break;

    case 17:
        var1 = _IQ24mpy(pressure_tev_eco, P_IQ_TO_INT100);
        var2 = _IQ24mpy(temperature_tev_eco, T_IQ_TO_INT100);
        var3 = _IQ24mpy(saturation_temperature_tev_eco, T_IQ_TO_INT100);
        var4 = 0;
        ECanaMboxes.MBOX16.MDH.byte.BYTE7 = CAN_MSG_GUI_TX_34;
        ECanaMboxes.MBOX16.MDH.byte.BYTE6 = ((var1 & 0xFF00) >> 8);
        ECanaMboxes.MBOX16.MDH.byte.BYTE5 = (var1 & 0x00FF);
        ECanaMboxes.MBOX16.MDH.byte.BYTE4 = (var2 & 0xFF00) >> 8;
        ECanaMboxes.MBOX16.MDL.byte.BYTE3 = (var2 & 0x00FF);
        ECanaMboxes.MBOX16.MDL.byte.BYTE2 = (var3 & 0xFF00) >> 8;
        ECanaMboxes.MBOX16.MDL.byte.BYTE1 = (var3 & 0x00FF);

        ECanaMboxes.MBOX16.MDL.byte.BYTE0 = (var4 & 0x00FF);
        ECanaRegs.CANTRS.all = 0x10000;
        break;

    case 18:
        ECanaMboxes.MBOX16.MDH.byte.BYTE7 = CAN_MSG_GUI_TX_35;

        var1 = 0;
        var1 |= alarms[ENGINE_NOT_RESPONDING_ALARM].alarm 			<< 0;
        var1 |= alarms[INVERTER_NOT_RESPONDING_ALARM].alarm 		<< 1;
        var1 |= alarms[SUCT_SOLENOID_ALARM].alarm 					<< 2;
        var1 |= alarms[ECO_SLN_VALVE_ALARM].alarm 					<< 3;
        var1 |= alarms[LIQUID_SLN_VALV1_ALARM].alarm 				<< 4;
        var1 |= alarms[LIQUID_SLN_VALV2_ALARM].alarm 				<< 5;
        var1 |= alarms[LIQUID_SLN_VALV3_ALARM].alarm 				<< 6;
        var1 |= alarms[CONDENSER_SLN_VLV_ALARM].alarm 				<< 7;
        ECanaMboxes.MBOX16.MDH.byte.BYTE6 = var1;

        var1 = 0;
        var1 |= alarms[ROOM_LIGHT_ALARM].alarm 						<< 0;
        var1 |= alarms[COMPRESSOR_ONOFF_ALARM].alarm 				<< 1;
        var1 |= alarms[ACOUSTIC_ALARM].alarm 						<< 2;
        var1 |= alarms[LIGHT_1_ALARM].alarm 						<< 3;
        var1 |= alarms[LIGHT_2_ALARM].alarm 						<< 4;
        var1 |= alarms[DISCHARGE_TEMP_ALARM].alarm                  << 5;
        var1 |= alarms[OUTDOOR_TEMP_WARNING].alarm                  << 6;
        var1 |= alarms[ECO_OUT_TEMP_WARNING].alarm                  << 7;
        ECanaMboxes.MBOX16.MDH.byte.BYTE5 = var1;

        var1 = 0;
        var1 |= alarms[LIQUID_TEMP_ALARM].alarm                     << 0;
        var1 |= alarms[COIL_TEMP_EVP1_ALARM].alarm                  << 1;
        var1 |= alarms[COIL_TEMP_EVP2_ALARM].alarm                  << 2;
        var1 |= alarms[COIL_TEMP_EVP3_ALARM].alarm                  << 3;
        var1 |= alarms[AIR_IN_EVP1_ALARM].alarm                     << 4;
        var1 |= alarms[AIR_IN_EVP2_ALARM].alarm                     << 5;
        var1 |= alarms[AIR_IN_EVP3_ALARM].alarm                     << 6;
        var1 |= alarms[AIR_OUT_EVP1_ALARM].alarm                    << 7;
        ECanaMboxes.MBOX16.MDH.byte.BYTE4 = var1;

        var1 = 0;
        var1 |= alarms[AIR_OUT_EVP2_ALARM].alarm                    << 0;
        var1 |= alarms[AIR_OUT_EVP3_ALARM].alarm                    << 1;
        var1 |= alarms[HEATERS_ALARM].alarm                         << 2;
        var1 |= alarms[HEATER_2_WARN].alarm                         << 3;
        var1 |= alarms[HEATER_3_WARN].alarm                         << 4;
        var1 |= alarms[HEATER_4_WARN].alarm                         << 5;
        var1 |= alarms[HEATER_5_WARN].alarm                         << 6;
        var1 |= alarms[HEATER_6_WARN].alarm                         << 7;
        ECanaMboxes.MBOX16.MDL.byte.BYTE3 = var1;

        var1 = 0;
        var1 |= alarms[MIN_PRESSURE_SWITCH_ALARM].alarm				<< 0;
        var1 |= alarms[DCDC_NOT_RESPONDING_ALARM].alarm				<< 1;
        var1 |= alarms[MAX_PRESSURE_PROBE_ALARM].alarm				<< 2;
        var1 |= alarms[MIN_PRESSURE_PROBE_ALARM].alarm				<< 3;
        ECanaMboxes.MBOX16.MDL.byte.BYTE2 = var1;

        var1 = 0;
        ECanaMboxes.MBOX16.MDL.byte.BYTE1 = var1;

        var1 = 0;
        ECanaMboxes.MBOX16.MDL.byte.BYTE0 = var1;

        ECanaRegs.CANTRS.all = 0x10000;
        break;

    case 19:

        var1 = fw_version_byte2;
        var2 = fw_version_byte1;
        var3 = fw_version_byte0;
        var4 = 0;
        var5 = 0;
        var6 = 0;

        var7 = 0;

        ECanaMboxes.MBOX16.MDH.byte.BYTE7 = CAN_MSG_GUI_TX_37;
        ECanaMboxes.MBOX16.MDH.byte.BYTE6 = (var1 & 0x00FF);
        ECanaMboxes.MBOX16.MDH.byte.BYTE5 = (var2 & 0x00FF);
        ECanaMboxes.MBOX16.MDH.byte.BYTE4 = (var3 & 0x00FF);
        ECanaMboxes.MBOX16.MDL.byte.BYTE3 = (var4 & 0x00FF);
        ECanaMboxes.MBOX16.MDL.byte.BYTE2 = (var5 & 0x00FF);
        ECanaMboxes.MBOX16.MDL.byte.BYTE1 = (var6 & 0x00FF);
        ECanaMboxes.MBOX16.MDL.byte.BYTE0 = (var7 & 0x00FF);
        ECanaRegs.CANTRS.all = 0x10000;
        break;

    default:
        break;
    }

    msg_id++;
    if (msg_id > MAX_TX_GUI_MSG) {
        msg_id = 0;
    }

}

void can_tx_gui_parameters(void) {

    static Uint16 msg_id = 0;
    Uint16 var1 = 0;
    Uint16 var2 = 0;
    Uint16 var3 = 0;
    Uint16 var4 = 0;
    Uint16 var5 = 0;
    Uint16 var6 = 0;
    Uint16 var7 = 0;
    switch (msg_id) {

    case 0:
        var1 = _IQ24mpy(high_discharge_pressure_limit, P_IQ_TO_INT100);
        var2 = _IQ24mpy(high_discharge_pressure_limit_delta1, P_IQ_TO_INT100);
        var3 = _IQ24mpy(high_discharge_pressure_limit_delta2, P_IQ_TO_INT100);
        var4 = compressor_max_acceleration;
        ECanaMboxes.MBOX16.MDH.byte.BYTE7 = CAN_MSG_GUI_TX_1;
        ECanaMboxes.MBOX16.MDH.byte.BYTE6 = ((var1 & 0xFF00) >> 8);
        ECanaMboxes.MBOX16.MDH.byte.BYTE5 = (var1 & 0x00FF);
        ECanaMboxes.MBOX16.MDH.byte.BYTE4 = ((var2 & 0xFF00) >> 8);
        ECanaMboxes.MBOX16.MDL.byte.BYTE3 = (var2 & 0x00FF);
        ECanaMboxes.MBOX16.MDL.byte.BYTE2 = ((var3 & 0xFF00) >> 8);
        ECanaMboxes.MBOX16.MDL.byte.BYTE1 = (var3 & 0x00FF);
        ECanaMboxes.MBOX16.MDL.byte.BYTE0 = (var4 & 0x00FF);
        ECanaRegs.CANTRS.all = 0x10000;
        break;

    case 1:
        var1 = _IQ24mpy(low_suction_pressure_limit, P_IQ_TO_INT100);
        var2 = _IQ24mpy(low_suction_pressure_delta1, P_IQ_TO_INT100);
        var3 = _IQ24mpy(low_suction_pressure_delta2, P_IQ_TO_INT100);
        var4 = compressor_max_deceleration;
        ECanaMboxes.MBOX16.MDH.byte.BYTE7 = CAN_MSG_GUI_TX_2;
        ECanaMboxes.MBOX16.MDH.byte.BYTE6 = ((var1 & 0xFF00) >> 8);
        ECanaMboxes.MBOX16.MDH.byte.BYTE5 = (var1 & 0x00FF);
        ECanaMboxes.MBOX16.MDH.byte.BYTE4 = ((var2 & 0xFF00) >> 8);
        ECanaMboxes.MBOX16.MDL.byte.BYTE3 = (var2 & 0x00FF);
        ECanaMboxes.MBOX16.MDL.byte.BYTE2 = ((var3 & 0xFF00) >> 8);
        ECanaMboxes.MBOX16.MDL.byte.BYTE1 = (var3 & 0x00FF);
        ECanaMboxes.MBOX16.MDL.byte.BYTE0 = (var4 & 0x00FF);
        ECanaRegs.CANTRS.all = 0x10000;
        break;

    case 2:
        var1 = _IQ24mpy(min_pressure_difference_1, P_IQ_TO_INT100);
        var2 = _IQ24mpy(min_pressure_difference_2, P_IQ_TO_INT100);
        var3 = _IQ24mpy(operation_mode_selector, T_IQ_TO_INT100);
        var4 = compressor_max_speed;

        ECanaMboxes.MBOX16.MDH.byte.BYTE7 = CAN_MSG_GUI_TX_3;
        ECanaMboxes.MBOX16.MDH.byte.BYTE6 = ((var1 & 0xFF00) >> 8);
        ECanaMboxes.MBOX16.MDH.byte.BYTE5 = (var1 & 0x00FF);
        ECanaMboxes.MBOX16.MDH.byte.BYTE4 = ((var2 & 0xFF00) >> 8);
        ECanaMboxes.MBOX16.MDL.byte.BYTE3 = (var2 & 0x00FF);
        ECanaMboxes.MBOX16.MDL.byte.BYTE2 = ((var3 & 0xFF00) >> 8);
        ECanaMboxes.MBOX16.MDL.byte.BYTE1 = (var3 & 0x00FF);
        ECanaMboxes.MBOX16.MDL.byte.BYTE0 = (var4 & 0x00FF);
        ECanaRegs.CANTRS.all = 0x10000;
        break;

    case 3:
        var1 = compressor_50_rps_speed; //1byte
        var2 = compressor_speed_stepup; //1byte
        var3 = compressor_speed_stepdown; //1byte
        var4 = _IQ24mpy(cool_mod_delta_t, T_IQ_TO_INT100);
        var5 = _IQ24mpy(mod_off_delta_t, T_IQ_TO_INT100);

        ECanaMboxes.MBOX16.MDH.byte.BYTE7 = CAN_MSG_GUI_TX_4;
        ECanaMboxes.MBOX16.MDH.byte.BYTE6 = (var1 & 0x00FF);
        ECanaMboxes.MBOX16.MDH.byte.BYTE5 = (var2 & 0x00FF);
        ECanaMboxes.MBOX16.MDH.byte.BYTE4 = (var3 & 0x00FF);
        ECanaMboxes.MBOX16.MDL.byte.BYTE3 = ((var4 & 0xFF00) >> 8);
        ECanaMboxes.MBOX16.MDL.byte.BYTE2 = (var4 & 0x00FF);
        ECanaMboxes.MBOX16.MDL.byte.BYTE1 = ((var5 & 0xFF00) >> 8);
        ECanaMboxes.MBOX16.MDL.byte.BYTE0 = (var5 & 0x00FF);
        ECanaRegs.CANTRS.all = 0x10000;
        break;
    case 4:
        var1 = fan_cond_max_speed_down;
        var2 = fan_cond_max_speed_up;
        var3 = (off_mod_time);
        var4 = eco_valve_delay;
        ECanaMboxes.MBOX16.MDH.byte.BYTE7 = CAN_MSG_GUI_TX_7;
        ECanaMboxes.MBOX16.MDH.byte.BYTE6 = ((var1 & 0xFF00) >> 8);
        ECanaMboxes.MBOX16.MDH.byte.BYTE5 = (var1 & 0x00FF);
        ECanaMboxes.MBOX16.MDH.byte.BYTE4 = ((var2 & 0xFF00) >> 8);
        ECanaMboxes.MBOX16.MDL.byte.BYTE3 = (var2 & 0x00FF);
        ECanaMboxes.MBOX16.MDL.byte.BYTE2 = ((var3 & 0xFF00) >> 8);
        ECanaMboxes.MBOX16.MDL.byte.BYTE1 = (var3 & 0x00FF);
        ECanaMboxes.MBOX16.MDL.byte.BYTE0 = (var4 & 0x00FF);
        ECanaRegs.CANTRS.all = 0x10000;
        break;

    case 5:
        var1 = _IQ24mpy(kp_thermo_modulation, _IQ24(0.000011920928955078125F));
        var2 = _IQ24mpy(ki_thermo_modulation, _IQ24(0.000011920928955078125F));
        var3 = _IQ24mpy(kd_thermo_modulation, _IQ24(0.000011920928955078125F));
        var4 = compressor_low_discharge_superheat_warning_time;
        ECanaMboxes.MBOX16.MDH.byte.BYTE7 = CAN_MSG_GUI_TX_9;
        ECanaMboxes.MBOX16.MDH.byte.BYTE6 = ((var1 & 0xFF00) >> 8);
        ECanaMboxes.MBOX16.MDH.byte.BYTE5 = (var1 & 0x00FF);
        ECanaMboxes.MBOX16.MDH.byte.BYTE4 = (var2 & 0xFF00) >> 8;
        ECanaMboxes.MBOX16.MDL.byte.BYTE3 = (var2 & 0x00FF);
        ECanaMboxes.MBOX16.MDL.byte.BYTE2 = (var3 & 0xFF00) >> 8;
        ECanaMboxes.MBOX16.MDL.byte.BYTE1 = (var3 & 0x00FF);
        ECanaMboxes.MBOX16.MDL.byte.BYTE0 = (var4 & 0x00FF);
        ECanaRegs.CANTRS.all = 0x10000;
        break;

    case 6:
        var1 = _IQ24mpy(converter_temperature_thr0, T_IQ_TO_INT100);
        var2 = _IQ24mpy(converter_temperature_thr1, T_IQ_TO_INT100);
        var3 = _IQ24mpy(converter_temperature_thr2, T_IQ_TO_INT100);
        var4 = minimum_speed_for_oil_check;
        ECanaMboxes.MBOX16.MDH.byte.BYTE7 = CAN_MSG_GUI_TX_20;
        ECanaMboxes.MBOX16.MDH.byte.BYTE6 = ((var1 & 0xFF00) >> 8);
        ECanaMboxes.MBOX16.MDH.byte.BYTE5 = (var1 & 0x00FF);
        ECanaMboxes.MBOX16.MDH.byte.BYTE4 = (var2 & 0xFF00) >> 8;
        ECanaMboxes.MBOX16.MDL.byte.BYTE3 = (var2 & 0x00FF);
        ECanaMboxes.MBOX16.MDL.byte.BYTE2 = (var3 & 0xFF00) >> 8;
        ECanaMboxes.MBOX16.MDL.byte.BYTE1 = (var3 & 0x00FF);
        ECanaMboxes.MBOX16.MDL.byte.BYTE0 = (var4 & 0x00FF);
        ECanaRegs.CANTRS.all = 0x10000;
        break;

    case 7:
        var1 = _IQ24mpy(kp_heater_modulation, _IQ(0.0059604644775390625)); // 2^24 *0.01\B0C*1kW * 0.01(risoluzione) --> 1 bit uguale a 0.1 kW/\B0C
        var2 = _IQ24mpy(ki_heater_modulation, _IQ(0.0059604644775390625));
        var3 = _IQ24mpy(kd_heater_modulation, _IQ(0.0059604644775390625));
        var4 = forced_speed_for_oil_check;
        ECanaMboxes.MBOX16.MDH.byte.BYTE7 = CAN_MSG_GUI_TX_21;
        ECanaMboxes.MBOX16.MDH.byte.BYTE6 = ((var1 & 0xFF00) >> 8);
        ECanaMboxes.MBOX16.MDH.byte.BYTE5 = (var1 & 0x00FF);
        ECanaMboxes.MBOX16.MDH.byte.BYTE4 = (var2 & 0xFF00) >> 8;
        ECanaMboxes.MBOX16.MDL.byte.BYTE3 = (var2 & 0x00FF);
        ECanaMboxes.MBOX16.MDL.byte.BYTE2 = (var3 & 0xFF00) >> 8;
        ECanaMboxes.MBOX16.MDL.byte.BYTE1 = (var3 & 0x00FF);
        ECanaMboxes.MBOX16.MDL.byte.BYTE0 = (var4 & 0x00FF);
        ECanaRegs.CANTRS.all = 0x10000;
        break;

    case 8:
        var1 = defrost_time_off;
        var2 = _IQ24mpy(heating_off_delta_t, T_IQ_TO_INT100);
        var3 = _IQ24mpy(dcdc_temperature_thr2, T_IQ_TO_INT100);
        var4 = time_under_speed_for_oil_check;
        ECanaMboxes.MBOX16.MDH.byte.BYTE7 = CAN_MSG_GUI_TX_22;
        ECanaMboxes.MBOX16.MDH.byte.BYTE6 = ((var1 & 0xFF00) >> 8);
        ECanaMboxes.MBOX16.MDH.byte.BYTE5 = (var1 & 0x00FF);
        ECanaMboxes.MBOX16.MDH.byte.BYTE4 = (var2 & 0xFF00) >> 8;
        ECanaMboxes.MBOX16.MDL.byte.BYTE3 = (var2 & 0x00FF);
        ECanaMboxes.MBOX16.MDL.byte.BYTE2 = (var3 & 0xFF00) >> 8;
        ECanaMboxes.MBOX16.MDL.byte.BYTE1 = (var3 & 0x00FF);
        ECanaMboxes.MBOX16.MDL.byte.BYTE0 = (var4 & 0x00FF);
        ECanaRegs.CANTRS.all = 0x10000;
        break;

    case 9:
        var1 = _IQ24mpy(discharge_temperature_thr0, T_IQ_TO_INT100);
        var2 = _IQ24mpy(discharge_temperature_thr1, T_IQ_TO_INT100);
        var3 = _IQ24mpy(discharge_temperature_thr2, T_IQ_TO_INT100);
        var4 = time_forced_speed_for_oil_check;
        ECanaMboxes.MBOX16.MDH.byte.BYTE7 = CAN_MSG_GUI_TX_23;
        ECanaMboxes.MBOX16.MDH.byte.BYTE6 = ((var1 & 0xFF00) >> 8);
        ECanaMboxes.MBOX16.MDH.byte.BYTE5 = (var1 & 0x00FF);
        ECanaMboxes.MBOX16.MDH.byte.BYTE4 = (var2 & 0xFF00) >> 8;
        ECanaMboxes.MBOX16.MDL.byte.BYTE3 = (var2 & 0x00FF);
        ECanaMboxes.MBOX16.MDL.byte.BYTE2 = (var3 & 0xFF00) >> 8;
        ECanaMboxes.MBOX16.MDL.byte.BYTE1 = (var3 & 0x00FF);
        ECanaMboxes.MBOX16.MDL.byte.BYTE0 = (var4 & 0x00FF);
        ECanaRegs.CANTRS.all = 0x10000;
        break;

    case 10:

        var1 = evap_fans_delay;
        var2 = tev1_modbus_slave_address;
        var3 = tev_eco_modbus_slave_address;
        var4 = suct_press_ctrl_startup_percent;
        var5 = suct_press_ctrl_startup_time;
        var6 = suct_press_ctrl_open_rate;
        var7 = suct_press_ctrl_close_rate;

        ECanaMboxes.MBOX16.MDH.byte.BYTE7 = CAN_MSG_GUI_TX_24;
        ECanaMboxes.MBOX16.MDH.byte.BYTE6 = (var1 & 0x00FF);
        ECanaMboxes.MBOX16.MDH.byte.BYTE5 = (var2 & 0x00FF);
        ECanaMboxes.MBOX16.MDH.byte.BYTE4 = (var3 & 0x00FF);
        ECanaMboxes.MBOX16.MDL.byte.BYTE3 = (var4 & 0x00FF);
        ECanaMboxes.MBOX16.MDL.byte.BYTE2 = (var5 & 0x00FF);
        ECanaMboxes.MBOX16.MDL.byte.BYTE1 = (var6 & 0x00FF);
        ECanaMboxes.MBOX16.MDL.byte.BYTE0 = (var7 & 0x00FF);
        ECanaRegs.CANTRS.all = 0x10000;
        break;

    case 11:
        var1 = _IQ24mpy(suct_press_ctrl_thr0, P_IQ_TO_INT100);
        var2 = _IQ24mpy(suct_press_ctrl_thr1, P_IQ_TO_INT100);
        var3 = _IQ24mpy(compressor_low_discharge_superheat_max_temp, T_IQ_TO_INT100);
        var4 = defrost_max_time;
        ECanaMboxes.MBOX16.MDH.byte.BYTE7 = CAN_MSG_GUI_TX_25;
        ECanaMboxes.MBOX16.MDH.byte.BYTE6 = ((var1 & 0xFF00) >> 8);
        ECanaMboxes.MBOX16.MDH.byte.BYTE5 = (var1 & 0x00FF);
        ECanaMboxes.MBOX16.MDH.byte.BYTE4 = (var2 & 0xFF00) >> 8;
        ECanaMboxes.MBOX16.MDL.byte.BYTE3 = (var2 & 0x00FF);
        ECanaMboxes.MBOX16.MDL.byte.BYTE2 = (var3 & 0xFF00) >> 8;
        ECanaMboxes.MBOX16.MDL.byte.BYTE1 = (var3 & 0x00FF);
        ECanaMboxes.MBOX16.MDL.byte.BYTE0 = (var4 & 0x00FF);
        ECanaRegs.CANTRS.all = 0x10000;
        break;

     case 12:
        var1 = _IQ24mpy(half_condenser_control_temp, T_IQ_TO_INT100);
        var2 = _IQ24mpy(half_condenser_control_suct_press_low, P_IQ_TO_INT100);
        var3 = _IQ24mpy(half_condenser_control_suct_press_high, P_IQ_TO_INT100);
        var4 = defrost_min_time;
        ECanaMboxes.MBOX16.MDH.byte.BYTE7 = CAN_MSG_GUI_TX_26;
        ECanaMboxes.MBOX16.MDH.byte.BYTE6 = ((var1 & 0xFF00) >> 8);
        ECanaMboxes.MBOX16.MDH.byte.BYTE5 = (var1 & 0x00FF);
        ECanaMboxes.MBOX16.MDH.byte.BYTE4 = (var2 & 0xFF00) >> 8;
        ECanaMboxes.MBOX16.MDL.byte.BYTE3 = (var2 & 0x00FF);
        ECanaMboxes.MBOX16.MDL.byte.BYTE2 = (var3 & 0xFF00) >> 8;
        ECanaMboxes.MBOX16.MDL.byte.BYTE1 = (var3 & 0x00FF);
        ECanaMboxes.MBOX16.MDL.byte.BYTE0 = (var4 & 0x00FF);
        ECanaRegs.CANTRS.all = 0x10000;
        break;

     case 13:
         var1 = _IQ24mpy(half_condenser_control_discharge_press_low, P_IQ_TO_INT100);
         var2 = _IQ24mpy(half_condenser_control_discharge_press_high, P_IQ_TO_INT100);
         var3 = _IQ24mpy(half_condenser_control_discharge_press_thr, P_IQ_TO_INT100);
         ECanaMboxes.MBOX16.MDH.byte.BYTE7 = CAN_MSG_GUI_TX_27;
         ECanaMboxes.MBOX16.MDH.byte.BYTE6 = ((var1 & 0xFF00) >> 8);
         ECanaMboxes.MBOX16.MDH.byte.BYTE5 = (var1 & 0x00FF);
         ECanaMboxes.MBOX16.MDH.byte.BYTE4 = (var2 & 0xFF00) >> 8;
         ECanaMboxes.MBOX16.MDL.byte.BYTE3 = (var2 & 0x00FF);
         ECanaMboxes.MBOX16.MDL.byte.BYTE2 = (var3 & 0xFF00) >> 8;
         ECanaMboxes.MBOX16.MDL.byte.BYTE1 = (var3 & 0x00FF);

         var4 = 0;
         var4 |= conf_params.bit.defrost_mode_selector<<0;
         ECanaMboxes.MBOX16.MDL.byte.BYTE0 = (var4 & 0x00FF);
         ECanaRegs.CANTRS.all = 0x10000;
         break;


     case 14:
         var1 = _IQ24mpy(min_tco, T_IQ_TO_INT100);
         var2 = _IQ24mpy(max_tco, T_IQ_TO_INT100);
         var3 = _IQ24mpy(t_env_min, T_IQ_TO_INT100);
         var4 = inc_cond_min;

         ECanaMboxes.MBOX16.MDH.byte.BYTE7 = CAN_MSG_GUI_TX_29;
         ECanaMboxes.MBOX16.MDH.byte.BYTE6 = ((var1 & 0xFF00) >> 8);
         ECanaMboxes.MBOX16.MDH.byte.BYTE5 = (var1 & 0x00FF);
         ECanaMboxes.MBOX16.MDH.byte.BYTE4 = (var2 & 0xFF00) >> 8;
         ECanaMboxes.MBOX16.MDL.byte.BYTE3 = (var2 & 0x00FF);
         ECanaMboxes.MBOX16.MDL.byte.BYTE2 = (var3 & 0xFF00) >> 8;
         ECanaMboxes.MBOX16.MDL.byte.BYTE1 = (var3 & 0x00FF);

         ECanaMboxes.MBOX16.MDL.byte.BYTE0 = (var4 & 0x00FF);
         ECanaRegs.CANTRS.all = 0x10000;
         break;

     case 15:
         var1 = _IQ24mpy(t_env_max, T_IQ_TO_INT100);
         var2 = _IQ24mpy(t_cond_min, T_IQ_TO_INT100);
         var3 = _IQ24mpy(best_cop, T_IQ_TO_INT100);
         var4 = inc_cond_max;

         ECanaMboxes.MBOX16.MDH.byte.BYTE7 = CAN_MSG_GUI_TX_30;
         ECanaMboxes.MBOX16.MDH.byte.BYTE6 = ((var1 & 0xFF00) >> 8);
         ECanaMboxes.MBOX16.MDH.byte.BYTE5 = (var1 & 0x00FF);
         ECanaMboxes.MBOX16.MDH.byte.BYTE4 = (var2 & 0xFF00) >> 8;
         ECanaMboxes.MBOX16.MDL.byte.BYTE3 = (var2 & 0x00FF);
         ECanaMboxes.MBOX16.MDL.byte.BYTE2 = (var3 & 0xFF00) >> 8;
         ECanaMboxes.MBOX16.MDL.byte.BYTE1 = (var3 & 0x00FF);

         ECanaMboxes.MBOX16.MDL.byte.BYTE0 = (var4 & 0x00FF);
         ECanaRegs.CANTRS.all = 0x10000;
         break;

     case 16:
         var1 = _IQ24mpy(t_mot_max, T_IQ_TO_INT100);
         var2 = _IQ24mpy(t_mot_min, T_IQ_TO_INT100);
         var3 = _IQ24mpy(defrost_coil_fin_temp, T_IQ_TO_INT100);
         var4 = condenser_manage_delay;

         ECanaMboxes.MBOX16.MDH.byte.BYTE7 = CAN_MSG_GUI_TX_31;
         ECanaMboxes.MBOX16.MDH.byte.BYTE6 = ((var1 & 0xFF00) >> 8);
         ECanaMboxes.MBOX16.MDH.byte.BYTE5 = (var1 & 0x00FF);
         ECanaMboxes.MBOX16.MDH.byte.BYTE4 = (var2 & 0xFF00) >> 8;
         ECanaMboxes.MBOX16.MDL.byte.BYTE3 = (var2 & 0x00FF);
         ECanaMboxes.MBOX16.MDL.byte.BYTE2 = (var3 & 0xFF00) >> 8;
         ECanaMboxes.MBOX16.MDL.byte.BYTE1 = (var3 & 0x00FF);

         ECanaMboxes.MBOX16.MDL.byte.BYTE0 = (var4 & 0x00FF);
         ECanaRegs.CANTRS.all = 0x10000;
         break;

     case 17:
         var1 = defrost_force_time; //1byte
         var2 = minimum_no_of_start_1hr; //1byte
         var3 = _IQ24mpy(press_condintion_start_comp, P_IQ_TO_INT100); //2byte
         var4 = 0;
         var5 = 0;
         var6 = 0;

         ECanaMboxes.MBOX16.MDH.byte.BYTE7 = CAN_MSG_GUI_TX_36;
         ECanaMboxes.MBOX16.MDH.byte.BYTE6 = (var1 & 0x00FF);
         ECanaMboxes.MBOX16.MDH.byte.BYTE5 = (var2 & 0x00FF);
         ECanaMboxes.MBOX16.MDH.byte.BYTE4 = (var3 & 0xFF00) >> 8;
         ECanaMboxes.MBOX16.MDL.byte.BYTE3 = (var3 & 0x00FF);
         ECanaMboxes.MBOX16.MDL.byte.BYTE2 = (var4 & 0x00FF);
         ECanaMboxes.MBOX16.MDL.byte.BYTE1 = (var5 & 0x00FF);
         ECanaMboxes.MBOX16.MDL.byte.BYTE0 = (var5 & 0x00FF);
         ECanaRegs.CANTRS.all = 0x10000;
         break;

     case 18:
         var1 = heater_2_counter_ref;
         var2 = heater_3_counter_ref;
         var3 = _IQ24mpy(delta_heater_temp, T_IQ_TO_INT100);
         var4 = 0;
         var5 = 0;
         var6 = 0;

         ECanaMboxes.MBOX16.MDH.byte.BYTE7 = CAN_MSG_GUI_TX_40;
         ECanaMboxes.MBOX16.MDH.byte.BYTE6 = (var1 & 0x00FF);
         ECanaMboxes.MBOX16.MDH.byte.BYTE5 = (var2 & 0x00FF);
         ECanaMboxes.MBOX16.MDH.byte.BYTE4 = (var3 & 0xFF00) >> 8;
         ECanaMboxes.MBOX16.MDL.byte.BYTE3 = (var3 & 0x00FF);
         ECanaMboxes.MBOX16.MDL.byte.BYTE2 = (var4 & 0x00FF);
         ECanaMboxes.MBOX16.MDL.byte.BYTE1 = (var5 & 0x00FF);
         ECanaMboxes.MBOX16.MDL.byte.BYTE0 = (var5 & 0x00FF);
         ECanaRegs.CANTRS.all = 0x10000;
         break;


    default:
        break;
    }

    msg_id++;
    if (msg_id > MAX_TX_GUI_PARAMETERS_MSG) {
        msg_id = 0;
    }

}

void can_tx_system(void) {

	static Uint16 msg_id = 0;
    Uint16 utmp = 0;

    switch (msg_id) {
    case 0:

        ECanaMboxes.MBOX17.MDH.byte.BYTE7 = 0;

        ECanaMboxes.MBOX17.MDH.byte.BYTE6 = (compressor_ref_speed & 0x00FF);

        utmp = power_comp_max;
        ECanaMboxes.MBOX17.MDH.byte.BYTE5 = (utmp & 0x00FF);
		ECanaMboxes.MBOX17.MDH.byte.BYTE4 = (utmp & 0xFF00) >> 8;

        utmp = 0;
        ECanaMboxes.MBOX17.MDL.byte.BYTE3 = utmp;

        utmp = 0;
        ECanaMboxes.MBOX17.MDL.byte.BYTE2 = utmp;

        utmp = 0;
        ECanaMboxes.MBOX17.MDL.byte.BYTE1 = utmp;

        utmp = 0;
        if(flags1.bit.req_system_on){
        	utmp |= (1<<0);
        }
        if(flags1.bit.heaters_on){
            utmp |= (1<<1);
        }
        if(alarms[GENERAL_ALARM].alarm != 0){
        	utmp |= (1<<2);
        }
        if(flags1.bit.enable_dcdc24v){
            utmp |= (1<<3);
        }
        if(flags1.bit.enable_dcdc110v){
            utmp |= (1<<4);
        }
        if(flags1.bit.heater_1_on){
			utmp |= (1<<5);
		}
        if(flags1.bit.heater_2_on){
			utmp |= (1<<6);
		}
        if(flags1.bit.heater_3_on){
			utmp |= (1<<7);
		}

        ECanaMboxes.MBOX17.MDL.byte.BYTE0 = utmp;
        ECanaRegs.CANTRS.all = 0x00020000;
        break;

    default:
        break;
    }

    msg_id++;
    if (msg_id > MAX_TX_SYSTEM_MSG) {
        msg_id = 0;
    }
}

void can_tx_hmi_msg_0(void) {
    Uint16 var1 = 0;

    var1 = get_fan_ref(FAN_EV1);
    ECanaMboxes.MBOX18.MDH.byte.BYTE7 = (var1 & 0x00FF);

    var1 = get_fan_ref(FAN_C1);
    ECanaMboxes.MBOX18.MDH.byte.BYTE6 = (var1 & 0x00FF);

    var1 = get_fan_ref(FAN_C2);
    ECanaMboxes.MBOX18.MDH.byte.BYTE5 = (var1 & 0x00FF);

    var1 = get_fan_ref(FAN_C3);
    ECanaMboxes.MBOX18.MDH.byte.BYTE4 = (var1 & 0x00FF);

    var1 = get_fan_ref(FAN_C4);
    ECanaMboxes.MBOX18.MDL.byte.BYTE3 = (var1 & 0x00FF);

    var1 = actual_compressor_speed;
    ECanaMboxes.MBOX18.MDL.byte.BYTE2 = (var1 & 0x00FF);

    var1 = _IQ24mpy(filt_var_ptr->air_in_ev1_temp, T_IQ_TO_INT100);
    ECanaMboxes.MBOX18.MDL.byte.BYTE1 = ((var1 & 0xFF00) >> 8);
    ECanaMboxes.MBOX18.MDL.byte.BYTE0 = (var1 & 0x00FF);
    ECanaRegs.CANTRS.all = 0x00040000;
}

void CanUtils_SaveDataToMemory(Uint32 data, Uint16 address){
	memoryDataBuf[memoryDataIndex] = data;
	memoryAddressBuf[memoryDataIndex] = address;
	memoryDataIndex++;
	if(memoryDataIndex == MAX_MEM_DATA_BUF){
		memoryDataIndex = 0;
	}
}
*/

/**
 * modifica l'ID della MBOX
 * carica i valori da inviare nel buffer della MBOX
 */
/*bool Send_Canmsg_Id(int16_t* pMsg, const uint32_t nbox, const uint16_t newPGN)
{
    volatile struct MBOX* pMBOX = 0;
    bool sent;
    uint32_t mask;
    uint32_t dummy;

    sent = false;
    if ((32 > nbox) && (0 != pMsg))
    {
        pMBOX = &(ECanaMboxes.MBOX0) + nbox;
        mask = (1UL << nbox) & 0xFFFFFFFF;
        dummy = ECanaRegs.CANTRS.all;
        if ((dummy & mask) != mask)                 // if (ECanaRegs.CANTRS.bit.TRSx != 1)
        {
            dummy = ECanaRegs.CANME.all;
            ECanaRegs.CANME.all = dummy & ~mask;    // Disable MBOX -> ECanaRegs.CANME.bit.MEx = 0
            pMBOX->MSGID.all = (((uint32_t)newPGN) << 8) | J1939_PRIORITY_3;
            pMBOX->MSGID.bit.IDE = 1U;              // Enable Extended ID mode (29 bit)
            ECanaRegs.CANME.all = dummy;            // Enable MBOX -> ECanaRegs.CANME.bit.MEx = 1

            pMBOX->MDL.word.HI_WORD = ((*pMsg &  0xFF00) >> 8 | (*pMsg &  0x00FF) << 8);
            pMBOX->MDL.word.LOW_WORD  = ((*(pMsg+1) &  0xFF00) >> 8 | ((*(pMsg+1) &  0x00FF) << 8));
            pMBOX->MDH.word.HI_WORD = ((*(pMsg+2) &  0xFF00) >> 8 | ((*(pMsg+2) &  0x00FF) << 8));
            pMBOX->MDH.word.LOW_WORD  = ((*(pMsg+3) &  0xFF00) >> 8 | ((*(pMsg+3) &  0x00FF) << 8));

            ECanaRegs.CANTRS.all = mask;
            sent = true;
        }
    }

    return sent;
}*/



