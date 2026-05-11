//==============================================================================
//
// Title:       Fridge.c
// Purpose:     A short description of the implementation.
//
// Created on:  19/10/2018 at 10:06:48 by Nessuno.
// Copyright:   . All Rights Reserved.
//
//==============================================================================

//==============================================================================
// Include files

#include <userint.h>
#include "Fridge.h"
#include "Params.h"
#include "pan_cancon.h"
#include "inverter.h"
#include "Utils.h"

#define CMD_RESET  0
#define SND_MODBUS_CMD 1 
#define SND_PARAMETERS_FLAG_CMD 2 
#define RESET_PARAMETERS_CMD 3
#define ACOUSTIC_ALARM_CMD  4
//==============================================================================
// Constants

//==============================================================================
// Types

//==============================================================================
// Static global variables

//==============================================================================
// Static functions

//==============================================================================
// Global variables
int fridgeHandle, alarmsHandle,inverterhandle;  

//==============================================================================
// Global functions

 /*---------------------------------------------CAN_RECEIVE_MESSAGES---------------------------------------------*/ 

void rx_fridge_0_msg(UINT8 data[8]) {
	
	 short sVal = 0;
	 double dVal = 0.0;
	 unsigned char ucVal = 0;
	 
	 sVal = data[6] << 8 | data[5];
	 dVal = sVal / 100.0;
	 SetCtrlVal (fridgeHandle, FRIDGE_SET_POINT1_VAL, dVal);   
	 
	 sVal = data[4] << 8 | data[3];
	 dVal = sVal / 100.0;
	 SetCtrlVal (fridgeHandle, FRIDGE_SET_POINT2_VAL, dVal);
	 
	 ucVal = data[0];
	 SetCtrlVal (fridgeHandle, FRIDGE_START_THERMO,         (ucVal & 0x0001) >> 0);
	 SetCtrlVal (paramsHandle, PARAMS_ROOM_TEMP_SEL,        (ucVal & 0x0002) >> 1);
	 
	 SetCtrlVal (fridgeHandle, FRIDGE_G_SS_IN_CMD,          (ucVal & 0x0004) >> 2);
	 SetCtrlVal (fridgeHandle, FRIDGE_G_SS_IN_VAL,          (ucVal & 0x0004) >> 2);
	 
	 SetCtrlVal (fridgeHandle, FRIDGE_G_ESV_IN_CMD,         (ucVal & 0x0008) >> 3);
	 SetCtrlVal (fridgeHandle, FRIDGE_G_ESV_IN_VAL,         (ucVal & 0x0008) >> 3);
	 
	 SetCtrlVal (fridgeHandle, FRIDGE_G_LSV1_IN_CMD,        (ucVal & 0x0010) >> 4); 
	 SetCtrlVal (fridgeHandle, FRIDGE_G_LSV1_IN_VAL,        (ucVal & 0x0010) >> 4);
	 
	 SetCtrlVal (fridgeHandle, FRIDGE_MANUAL_DEFROST_CMD,   (ucVal & 0x0020) >> 5);
	 SetCtrlVal (fridgeHandle, FRIDGE_MANUAL_DEFROST_VAL,   (ucVal & 0x0020) >> 5);
	 
	 SetCtrlVal (fridgeHandle, FRIDGE_G_CISV_IN_CMD,       (ucVal & 0x0040) >> 6);
	 SetCtrlVal (fridgeHandle, FRIDGE_G_CISV_IN_VAL,       (ucVal & 0x0040) >> 6);
	 
	 SetCtrlVal (fridgeHandle, FRIDGE_ROOM_LIGHT_CMD,      (ucVal & 0x0080) >> 7);
	 SetCtrlVal (fridgeHandle, FRIDGE_ROOM_LIGHT_VAL,      (ucVal & 0x0080) >> 7);
	 
	 ucVal = data[1]; 
	 SetCtrlVal (fridgeHandle, FRIDGE_G_CMPRSS_ONOFF_CMD,            (ucVal & 0x0001) >> 0);
	 SetCtrlVal (fridgeHandle, FRIDGE_G_CMPRSS_ONOFF_VAL,            (ucVal & 0x0001) >> 0);
	 
	 SetCtrlVal (fridgeHandle, FRIDGE_G_ACOUS_ALARM_CMD,             (ucVal & 0x0002) >> 1);
	 SetCtrlVal (fridgeHandle, FRIDGE_G_ACOUS_ALARM_VAL,             (ucVal & 0x0002) >> 1);
	 
	 SetCtrlVal (fridgeHandle, FRIDGE_G_LIGHT1_IN_CMD,               (ucVal & 0x0004) >> 2);
	 SetCtrlVal (fridgeHandle, FRIDGE_G_LIGHT1_IN_VAL,               (ucVal & 0x0004) >> 2);
	 
	 SetCtrlVal (fridgeHandle, FRIDGE_G_LIGHT2_IN_CMD,               (ucVal & 0x0008) >> 3); 
	 SetCtrlVal (fridgeHandle, FRIDGE_G_LIGHT2_IN_VAL,               (ucVal & 0x0008) >> 3);
	 
	 SetCtrlVal (fridgeHandle, FRIDGE_G_LSV3_IN_CMD,                 (ucVal & 0x0010) >> 4);
	 SetCtrlVal (fridgeHandle, FRIDGE_G_LSV3_IN_VAL,                 (ucVal & 0x0010) >> 4);
	 
	 SetCtrlVal (fridgeHandle, FRIDGE_HEATER_STATUS_VAL,                (ucVal & 0x0020) >> 5);
	 SetCtrlVal (fridgeHandle, FRIDGE_ADD_FAN_THERM_PRT_VAL,         (ucVal & 0x0040) >> 6);
	 SetCtrlVal (fridgeHandle, FRIDGE_EVAP_FAN1_1THER_VAL,           (ucVal & 0x0080) >> 7);
	 
	 ucVal = data[2];
	 SetCtrlVal (fridgeHandle, FRIDGE_EVAP_FAN1_2THER_VAL,           (ucVal & 0x0001) >> 0); 
	 SetCtrlVal (fridgeHandle, FRIDGE_REF_HI_PRESS_SW_VAL,           (ucVal & 0x0002) >> 1); 
	 SetCtrlVal (fridgeHandle, FRIDGE_DEF_REQ1_VAL,                  (ucVal & 0x0004) >> 2); 
	 SetCtrlVal (fridgeHandle, FRIDGE_DEF_REQ2_VAL,                  (ucVal & 0x0008) >> 3); 
	 SetCtrlVal (fridgeHandle, FRIDGE_DEF_REQ3_VAL,                  (ucVal & 0x0010) >> 4); 
	 SetCtrlVal (fridgeHandle, FRIDGE_DOOR_SWITCH_1_VAL,             (~(ucVal) & 0x0020) >> 5);
	 SetCtrlVal (fridgeHandle, FRIDGE_DOOR_SWITCH_2_VAL,             (~(ucVal) & 0x0040) >> 6);
	 SetCtrlVal (fridgeHandle, FRIDGE_ENCLU_uSSWITCH_VAL,            (~(ucVal) & 0x0080) >> 7); 
}

void rx_fridge_1_msg(UINT8 data[8]) {  
	 short sVal = 0;
	 double dVal = 0.0;
	 unsigned char ucVal = 0;
	 
	 sVal = data[6] << 8 | data[5];
	 dVal = sVal / 100.0;
	 SetCtrlVal (paramsHandle, PARAMS_HI_DIS_PRESS_LIMIT_VA, dVal);  
	 
	 sVal = data[4] << 8 | data[3];
	 dVal = sVal / 100.0;
	 SetCtrlVal (paramsHandle, PARAMS_H_DIS_PRE_THR1_VAL, dVal);  	    
	 
	 sVal = data[2] << 8 | data[1];
	 dVal = sVal / 100.0;
	 SetCtrlVal (paramsHandle, PARAMS_H_DIS_PRE_THR2_VAL, dVal); 
	 
	 ucVal = data[0]; 
	 dVal = ucVal / 1.0;
	 SetCtrlVal (paramsHandle, PARAMS_MAX_ACCELERATION_VAL, dVal); 
}

void rx_fridge_2_msg(UINT8 data[8]) { 
	 short sVal = 0;
	 double dVal = 0.0;
	 unsigned char ucVal = 0;
	 
	 sVal = data[6] << 8 | data[5];
	 dVal = sVal / 100.0;
	 SetCtrlVal (paramsHandle, PARAMS_LO_SUCT_PRESS_LT_VAL, dVal);  
	 
	 sVal = data[4] << 8 | data[3];
	 dVal = sVal / 100.0;
	 SetCtrlVal (paramsHandle, PARAMS_LO_SUC_PRESS_THR1_VAL,dVal);  	    
	 
	 sVal = data[2] << 8 | data[1];
	 dVal = sVal / 100.0;
	 SetCtrlVal (paramsHandle, PARAMS_LO_SUC_PRES_THR2_VAL, dVal); 		
	 
	 ucVal = data[0]; 
	 dVal = ucVal / 1.0;
	 SetCtrlVal (paramsHandle, PARAMS_MAX_DECELERATION_VAL, dVal); 
}   

void rx_fridge_3_msg(UINT8 data[8]) { 
	 short sVal = 0;
	 double dVal = 0.0;
	 unsigned char ucVal = 0;
	 
	 sVal = data[6] << 8 | data[5];
	 dVal = sVal / 100.0;
	 SetCtrlVal (paramsHandle, PARAMS_MIN_PRESS_DIFF_1_VAL, dVal);  
	 
	 sVal = data[4] << 8 | data[3];
	 dVal = sVal / 100.0;
	 SetCtrlVal (paramsHandle, PARAMS_MIN_PRESS_DIFF_2_VAL, dVal);  	    
	 
	 sVal = data[2] << 8 | data[1];
	 dVal = sVal / 100.0;
	 SetCtrlVal (paramsHandle, PARAMS_OPERA_MD_SELECT_VAL, dVal);  
	 
	 ucVal = data[0];
	 dVal = ucVal / 1.0;
	 SetCtrlVal (paramsHandle, PARAMS_COMPRES_MAX_SPEED_VAL,dVal) ;
}   

void rx_fridge_4_msg(UINT8 data[8]) { 
	 short sVal = 0;
	 double dVal = 0.0;
	 unsigned char ucVal = 0;
	 
	 ucVal = data[6];
	 dVal = ucVal / 1.0;
	 SetCtrlVal (paramsHandle, PARAMS_COMP_50_RPS_SPEED_VAL,dVal) ;
	 
	 ucVal = data[5];
	 dVal = ucVal / 1.0;
	 SetCtrlVal (paramsHandle, PARAMS_COMPRES_SPED_STUP_VAL,dVal) ;
	
	 ucVal = data[4];
	 dVal = ucVal / 1.0;
	 SetCtrlVal (paramsHandle, PARAMS_CPRES_SPED_STEPDWN_VA,dVal) ;
	 
	 sVal = data[3] << 8 | data[2];
	 dVal = sVal / 100.0;
	 SetCtrlVal (paramsHandle,PARAMS_MOD_CHIL_FAL_DL_1_VAL , dVal);  	    
	 
	 sVal = data[1] << 8 | data[0];
	 dVal = sVal / 100.0;
	 SetCtrlVal (paramsHandle,PARAMS_MOD_CHIL_FAL_DL_2_VAL , dVal); 
	 
	 
} 
  							
void rx_fridge_5_msg(UINT8 data[8]) { 
	 short sVal = 0;
	 double dVal = 0.0;
	 unsigned char ucVal = 0;
	 
	 sVal = data[6] << 8 | data[5];
	 dVal = sVal / 100.0;
	 SetCtrlVal (paramsHandle, PARAMS_MD_CHIL_RISE_DL_1_VL, dVal);  
	 
	 sVal = data[4] << 8 | data[3];
	 dVal = sVal / 100.0;
	 SetCtrlVal (paramsHandle, PARAMS_MOD_CHIL_RISE_DL_2_VL, dVal);  	    
	 
	 sVal = data[2] << 8 | data[1];
	 dVal = sVal / 100.0;
	 SetCtrlVal (paramsHandle, PARAMS_MOD_CHIL_RISE_DL_3_VL, dVal);  
	 
	 ucVal = data[0]; 
	 SetCtrlVal (fridgeHandle, FRIDGE_DIGIT_IN_SP1_VAL,                  !(ucVal & 0x0001) >> 0); 
	 SetCtrlVal (fridgeHandle, FRIDGE_EVAP_FAN3_THER_VAL,                (ucVal & 0x0002) >> 1); 
	 SetCtrlVal (fridgeHandle, FRIDGE_EVAP_FAN2_THER_VAL,                (ucVal & 0x0004) >> 2); 
	 SetCtrlVal (fridgeHandle, FRIDGE_COND_FAN1_THER_VAL,                (ucVal & 0x0008) >> 3); 
	 SetCtrlVal (fridgeHandle, FRIDGE_COND_FAN2_THER_VAL,                (ucVal & 0x0010) >> 4);	 
	 SetCtrlVal (fridgeHandle, FRIDGE_COND_FAN3_THER_VAL,                (ucVal & 0x0020) >> 5);
	 SetCtrlVal (fridgeHandle, FRIDGE_COND_FAN4_THER_VAL,                (ucVal & 0x0040) >> 6);
	 SetCtrlVal (fridgeHandle, FRIDGE_SHNT_C1_CPLD_VAL,                  (ucVal & 0x0080) >> 7);
	 
}
	
void rx_fridge_6_msg(UINT8 data[8]) { 
	 short sVal = 0;
	 double dVal = 0.0;
	 unsigned char ucVal = 0;
	 
	 sVal = data[6] << 8 | data[5];
	 dVal = sVal / 100.0;
	 SetCtrlVal (paramsHandle, PARAMS_MD_FROZ_FALL_DL_1_VAL, dVal);  		  
	 
	 sVal = data[4] << 8 | data[3];
	 dVal = sVal ;
	 SetCtrlVal (paramsHandle, PARAMS_MOD_OFF_TIME_VAL, dVal);  	    
	 
	 sVal = data[2] << 8 | data[1];
	 dVal = sVal ;
	 SetCtrlVal (paramsHandle, PARAMS_OFF_HEAT_TIME_VAL, dVal); 
	 
	 ucVal = data[0];
	
	 SetCtrlVal (fridgeHandle, FRIDGE_SHNT_C2_CPLD_VAL,                  (ucVal & 0x0001) >> 0); 
	 SetCtrlVal (fridgeHandle, FRIDGE_SHNT_C3_CPLD_VAL,                  (ucVal & 0x0002) >> 1); 
	 SetCtrlVal (fridgeHandle, FRIDGE_SHNT_C4_CPLD_VAL,                  (ucVal & 0x0004) >> 2); 
	 SetCtrlVal (fridgeHandle, FRIDGE_SHNT_EV1_CPLD_VAL,                 (ucVal & 0x0008) >> 3); 
	 SetCtrlVal (fridgeHandle, FRIDGE_SHNT_EV2_CPLD_VAL,                 (ucVal & 0x0010) >> 4);
	 SetCtrlVal (fridgeHandle, FRIDGE_DEFROST_RUNNING,                   (ucVal & 0x0020) >> 5); 
	 //SetCtrlVal (fridgeHandle, FRIDGE_SHNT_EV3_CPLD_VAL,                 (ucVal & 0x0020) >> 5);
	 SetCtrlVal (fridgeHandle, FRIDGE_SHNT_EV4_CPLD_VAL,                 (ucVal & 0x0040) >> 6);
	 SetCtrlVal (paramsHandle, PARAMS_SUCT_PRESS_CTRL_ENA,               (ucVal & 0x0080) >> 7);
	 
}

void rx_fridge_7_msg(UINT8 data[8]) { 
	 unsigned short usVal = 0;
	 double dVal = 0.0;
	 unsigned char ucVal = 0;
	 
	 usVal = data[6] << 8 | data[5];
	 dVal = usVal ;
	 SetCtrlVal (paramsHandle, PARAMS_V_BUS_LIMIT_0_VAL, dVal);  
	 
	 usVal = data[4] << 8 | data[3];
	 dVal = usVal ;
	 SetCtrlVal (paramsHandle, PARAMS_V_BUS_LIMIT_1_VAL, dVal);  	    
	 
	 usVal = data[2] << 8 | data[1];
	 dVal = usVal ;
	 SetCtrlVal (paramsHandle, PARAMS_OFF_MOD_TIME_VAL, dVal);  

	 ucVal = data[0];
	 dVal = ucVal / 1.0;
	 SetCtrlVal (paramsHandle, PARAMS_ECO_VALVE_DELAY_VAL,dVal) ;
	 
}


void rx_fridge_8_msg(UINT8 data[8]) { 
	 short sVal = 0;
	 double dVal = 0.0;
	 unsigned char ucVal = 0;
	 unsigned short usVal = 0;    
	 
	 usVal = data[6] << 8 | data[5];
	 dVal = usVal / 1000.0;
	 SetCtrlVal (paramsHandle, PARAMS_V_BUS_LIMIT_MAX_VAL, dVal);  
	 
	 sVal = data[4] << 8 | data[3];
	 dVal = sVal / 100.0;
	 SetCtrlVal (fridgeHandle, FRIDGE_I_SHUNT_C1_VAL, dVal);  
	
	 sVal = data[2] << 8 | data[1];
	 dVal = sVal / 100.0;
	 SetCtrlVal (fridgeHandle, FRIDGE_I_SHUNT_C2_VAL, dVal); 
	 
	 ucVal = data[0];
	 dVal = ucVal / 1.0;
	 SetCtrlVal (paramsHandle, PARAMS_TEV1_DELAY_VAL,dVal) ;
}




void rx_fridge_9_msg(UINT8 data[8]) { 
	 short sVal = 0;
	 double dVal = 0.0;
	 unsigned char ucVal = 0;
	 
	 sVal = data[6] << 8 | data[5];
	 dVal = sVal / 10.0;
	 SetCtrlVal (paramsHandle, PARAMS_KP_THERMO_MOD_VAL, dVal);  
	 
	 sVal = data[4] << 8 | data[3];
	 dVal = sVal / 10.0;
	 SetCtrlVal (paramsHandle, PARAMS_KI_THERMO_MOD_VAL, dVal);  
	
	 sVal = data[2] << 8 | data[1];
	 dVal = sVal / 10.0;
	 SetCtrlVal (paramsHandle, PARAMS_KD_THERMO_MOD_VAL, dVal); 
	 
	 ucVal = data[0];
	 dVal = ucVal / 1.0;
	 SetCtrlVal (paramsHandle, PARAMS_CP_LO_DS_SP_WR_TIME_V,dVal) ;
}	 

void rx_fridge_10_msg(UINT8 data[8]) { 
	 short sVal = 0;
	 double dVal = 0.0;
	 unsigned char ucVal = 0;
	 
	 sVal = data[6] << 8 | data[5];
	 dVal = sVal / 100.0;
	 SetCtrlVal (fridgeHandle, FRIDGE_I_SHUNT_C3_VAL, dVal);  
	 
	 sVal = data[4] << 8 | data[3];
	 dVal = sVal / 100.0;
	 SetCtrlVal (fridgeHandle, FRIDGE_I_SHUNT_C4_VAL, dVal);  
	
	 sVal = data[2] << 8 | data[1];
	 dVal = sVal / 100.0;
	 SetCtrlVal (fridgeHandle, FRIDGE_I_SHUNT_EV1_VAL, dVal);
	 
	 ucVal = data[0];
	 dVal = ucVal / 1.0;
	 SetCtrlVal (paramsHandle, PARAMS_CP_LO_DIS_SP_A_TIM_VA,dVal) ;
	 
}

void rx_fridge_11_msg(UINT8 data[8]) { 
	 short sVal = 0;
	 double dVal = 0.0;
	 unsigned char ucVal = 0;
	 
	 sVal = data[6] << 8 | data[5];
	 dVal = sVal / 100.0;
	 SetCtrlVal (fridgeHandle, FRIDGE_I_SHUNT_EV2_VAL, dVal);  
	 
	 sVal = data[4] << 8 | data[3];
	 dVal = sVal;
	 SetCtrlVal (fridgeHandle, FRIDGE_HEAT_KP_CONT_VAL, dVal);  
	
	 sVal = data[2] << 8 | data[1];
	 dVal = sVal;
	 SetCtrlVal (fridgeHandle, FRIDGE_HEAT_KI_CONT_VAL, dVal); 
	 
     ucVal = data[0];
	 dVal = ucVal / 1.0;
	 SetCtrlVal (fridgeHandle, FRIDGE_COMP_REF_SPEED_VAL,dVal) ;	 
	 
}

void rx_fridge_12_msg(UINT8 data[8]) { 
	 unsigned short usVal = 0;
	 short sVal = 0;
	 double dVal = 0.0;
	 unsigned char ucVal = 0;
	 char str[50]; 
	 
	 usVal = data[6] << 8 | data[5];
	 dVal = usVal / 100.0;
	 SetCtrlVal (fridgeHandle, FRIDGE_VOLTAGE_110V_VAL, dVal);  
	 
	 sVal = data[4] << 8 | data[3];
	 dVal = sVal / 100.0;
	 SetCtrlVal (fridgeHandle, FRIDGE_TERMOREGULATION_FSM, dVal);
	 
	 ucVal = (unsigned char) dVal;
	 switch(ucVal){
		case 0:
			sprintf(str, "THERMOREG_IDLE\0");   
			break;
		case 1:
			sprintf(str, "THERMOREG_COMPRESSOR_STARTUP\0");   
			break;
		case 2:
			sprintf(str, "THERMOREG_CHILLED_PULL_DOWN\0");   
			break;
		case 3:
			sprintf(str, "THERMOREG_CHILLED_MODULATION\0");   
			break;
		case 4:
			sprintf(str, "THERMOREG_CHILLED_SUSPEND\0");   
			break;
		case 5:
			sprintf(str, "THERMOREG_CHILLED_HEATING\0");   
			break;
		case 6:
			sprintf(str, "THERMOREG_FROZEN_PULL_DOWN\0");   
			break;
		case 7:
			sprintf(str, "THERMOREG_FROZEN_MODULATION\0");   
			break;
		case 8:
			sprintf(str, "THERMOREG_FROZEN_SUSPEND\0");   
			break;
		case 9:
			sprintf(str, "THERMOREG_OFF\0");   
			break;
		case 10:
			sprintf(str, "THERMOREG_PRESTART\0");   
			break;
		case 11:
			sprintf(str, "THERMOREG_SUSPEND\0");   
			break;
		case 12:
			sprintf(str, "THERMOREG_OFF_DEFROST\0");   
			break;
		default:
			sprintf(str, "UNKNOWN: %d\0", ucVal);
			break;
}
	ResetTextBox (fridgeHandle, FRIDGE_TERM_FSM_LIST, ""); 
	SetCtrlVal(fridgeHandle, FRIDGE_TERM_FSM_LIST, str);		
	
	 sVal = data[2] << 8 | data[1];
	 dVal = sVal / 100.0;
	 SetCtrlVal (fridgeHandle, FRIDGE_DISCHARGE_PRESSURE_VA, dVal); 
} 
 
void rx_fridge_13_msg(UINT8 data[8]) { 
	 short sVal = 0;
	 int iVal = 0;
	 double dVal = 0.0;
	 unsigned char ucVal = 0;
	 
	 sVal = ((data[6] & 0xFF) << 8) | (data[5] & 0xFF);
	 dVal = sVal / 100.0;
	 SetCtrlVal (fridgeHandle, FRIDGE_SUCTION_PRESSURE_VAL, dVal);  
	 
	 sVal = data[4] << 8 | data[3];
	 dVal = sVal/100;
	 SetCtrlVal (fridgeHandle, FRIDGE_DISCHARGE_TMP_VAL, dVal);  
	
	 sVal = data[2] << 8 | data[1];
	 dVal = sVal / 100.0;
	 SetCtrlVal (fridgeHandle, FRIDGE_OUTDOOR_TMP_VAL, dVal); 
}

void rx_fridge_14_msg(UINT8 data[8]) { 
	 short sVal = 0;
	 double dVal = 0.0;
	 unsigned char ucVal = 0;
	 
	 sVal = data[6] << 8 | data[5];
	 dVal = sVal / 100.0;
	 SetCtrlVal (fridgeHandle, FRIDGE_ECO_OUT_TMP_VAL, dVal);  
	 
	 sVal = data[4] << 8 | data[3];
	 dVal = sVal / 100.0;
	 SetCtrlVal (fridgeHandle, FRIDGE_LIQUID_TMP_VAL, dVal);  
	
	 sVal = data[2] << 8 | data[1];
	 dVal = sVal / 100.0;
	 SetCtrlVal (fridgeHandle, FRIDGE_COIL_TMP_EVP1_VAL, dVal); 
}

void rx_fridge_15_msg(UINT8 data[8]) { 
	 short sVal = 0;
	 double dVal = 0.0;
	 unsigned char ucVal = 0;
	 
	 sVal = data[6] << 8 | data[5];
	 dVal = sVal ;
	 SetCtrlVal (fridgeHandle, FRIDGE_HEAT_KD_CONT_VAL, dVal);  
	 
	 sVal = data[4] << 8 | data[3];
	 dVal = sVal ;
	 SetCtrlVal (fridgeHandle, FRIDGE_HEAT_TOTAL_VAL, dVal);  
	
	 sVal = data[2] << 8 | data[1];
	 dVal = sVal / 100.0;
	 SetCtrlVal (fridgeHandle, FRIDGE_AIR_IN_EVP1_VAL, dVal); 
}

void rx_fridge_16_msg(UINT8 data[8]) { 
	 short sVal = 0;
	 double dVal = 0.0;
	 unsigned char ucVal = 0;
	 
	 sVal = data[6] << 8 | data[5];
	 dVal = sVal / 100.0;
	 SetCtrlVal (fridgeHandle, FRIDGE_MAX_COV_TEMP_VAL, dVal);  
	 
	 sVal = data[4] << 8 | data[3];
	 dVal = sVal / 100.0;
	 SetCtrlVal (fridgeHandle, FRIDGE_AIR_IN_EVP3_VAL, dVal);  
	
	 sVal = data[2] << 8 | data[1];
	 dVal = sVal / 100.0;
	 SetCtrlVal (fridgeHandle, FRIDGE_AIR_OUT_EVP1_VAL, dVal); 
}

void rx_fridge_17_msg(UINT8 data[8]) { 
	 short sVal = 0;
	 double dVal = 0.0;
	 unsigned char ucVal = 0;
	 
	 sVal = data[6] << 8 | data[5];
	 dVal = sVal / 100.0;
	 SetCtrlVal (fridgeHandle, FRIDGE_AIR_OUT_EVP2_VAL, dVal);  
	 
	 sVal = data[4] << 8 | data[3];
	 dVal = sVal / 100.0;
	 SetCtrlVal (fridgeHandle, FRIDGE_AIR_OUT_EVP3_VAL, dVal);  
	
	 ucVal = data[2];
	 dVal = ucVal / 1.0;
	 SetCtrlVal (fridgeHandle, FRIDGE_PWM_FAN_C1_DSP_VAL,dVal) ;
	 
	 ucVal = data[1];
	 dVal = ucVal / 1.0;
	 SetCtrlVal (fridgeHandle, FRIDGE_PWM_FAN_C2_DSP_VAL,dVal) ;
	
	 ucVal = data[0];
	 dVal = ucVal / 1.0;
	 SetCtrlVal (fridgeHandle, FRIDGE_PWM_FAN_C3_DSP_VAL,dVal) ;
}

void rx_fridge_18_msg(UINT8 data[8]) { 
	 short sVal = 0;
	 double dVal = 0.0;
	 unsigned char ucVal = 0;
	 
	 ucVal = data[6];
	 dVal = ucVal / 1.0;
	 SetCtrlVal (fridgeHandle, FRIDGE_PWM_FAN_C4_DSP_VAL,dVal) ;
	 
	 ucVal = data[5];
	 dVal = ucVal / 1.0;
	 SetCtrlVal (fridgeHandle, FRIDGE_PWM_FAN_E1_DSP_VAL,dVal) ;
	
	 ucVal = data[4];
	 dVal = ucVal / 1.0;
	 SetCtrlVal (fridgeHandle, FRIDGE_PWM_FAN_E2_DSP_VAL,dVal) ;
	 
	 ucVal = data[3];
	 dVal = ucVal / 1.0;
	 SetCtrlVal (fridgeHandle, FRIDGE_PWM_FAN_E3_DSP_VAL,dVal) ;
	 
	 ucVal = data[2];
	 dVal = ucVal / 1.0;
	 SetCtrlVal (fridgeHandle, FRIDGE_PWM_FAN_E4_DSP_VAL,dVal) ; 
}

void rx_fridge_19_msg(UINT8 data[8]) { 
	 short sVal = 0;
	 double dVal = 0.0;
	 unsigned char ucVal = 0;
	 
	 ucVal = data[6];
	 dVal = ucVal / 1.0 - 127;
	 SetCtrlVal (fridgeHandle, FRIDGE_KP_CONTRIBUTION,dVal) ;
	 
	 ucVal = data[5];
	 dVal = ucVal / 1.0 - 127;
	 SetCtrlVal (fridgeHandle, FRIDGE_KI_CONTRIBUTION,dVal) ;

	 ucVal = data[4];
	 dVal = ucVal / 1.0 - 127;
	 SetCtrlVal (fridgeHandle, FRIDGE_KD_CONTRIBUTION,dVal) ;
	 
	 ucVal = data[3];
	 dVal = ucVal / 1.0;
	 SetCtrlVal (fridgeHandle, FRIDGE_DEFROST_FSM_VAL,dVal) ;
	
	 ucVal = data[2];
	 dVal = ucVal / 1.0;
	 SetCtrlVal (fridgeHandle, FRIDGE_TOTAL_ALARM_VAL,dVal) ;
	 
	 if (ucVal & 0x0001) {
	 	SetCtrlVal (fridgeHandle, FRIDGE_FRIDGE_STATUS, 0);
	 } else {
		SetCtrlVal (fridgeHandle, FRIDGE_FRIDGE_STATUS, 1);
	 }
	 
	 if (ucVal & 0x0002) {
	 	SetCtrlVal (fridgeHandle, FRIDGE_INVERTER_STATUS, 0);
	 } else {
		SetCtrlVal (fridgeHandle, FRIDGE_INVERTER_STATUS, 1);
	 }
	 
	 if (ucVal & 0x0004) {
	 	SetCtrlVal (fridgeHandle, FRIDGE_ENGINE_STATUS, 0);
	 } else {
		SetCtrlVal (fridgeHandle, FRIDGE_ENGINE_STATUS, 1);
	 }
	  
	 if (ucVal & 0x0008) {
	 	SetCtrlVal (fridgeHandle, FRIDGE_DCDC_STATUS, 0);
	 } else {
		SetCtrlVal (fridgeHandle, FRIDGE_DCDC_STATUS, 1);
	 }
	 
	 ucVal = data[1];
	 dVal = ucVal / 1.0;
	 SetCtrlVal (fridgeHandle, FRIDGE_THERMO_MODE_VAL,dVal) ;
}


void rx_fridge_20_msg(UINT8 data[8]) { 
	 short sVal = 0;
	 double dVal = 0.0;
	 unsigned char ucVal = 0;
	 
	 sVal = data[6] << 8 | data[5];
	 dVal = sVal / 100.0;
	 SetCtrlVal (paramsHandle, PARAMS_CONVERT_TEMP_THR0_VAL, dVal);  
	 
	 sVal = data[4] << 8 | data[3];
	 dVal = sVal / 100.0;
	 SetCtrlVal (paramsHandle, PARAMS_CONVERT_TEMP_THR1_VAL, dVal);  
	
	 sVal = data[2] << 8 | data[1];
	 dVal = sVal / 100.0;
	 SetCtrlVal (paramsHandle, PARAMS_CONVERT_TEMP_THR2_VAL, dVal);
	 
	 ucVal = data[0];
	 dVal = ucVal / 1.0;
	 SetCtrlVal (paramsHandle, PARAMS_MIN_SPEED_OIL_CHK_VAL,dVal) ;	 
	 
}

void rx_fridge_21_msg(UINT8 data[8]) { 
	 short sVal = 0;
	 double dVal = 0.0;
	 unsigned char ucVal = 0;
	 
	 sVal = data[6] << 8 | data[5];
	 dVal = sVal / 10.0;
	 SetCtrlVal (paramsHandle, PARAMS_KP_HEATER_MODUL_VAL, dVal);  
	 
	 sVal = data[4] << 8 | data[3];
	 dVal = sVal / 10.0;
	 SetCtrlVal (paramsHandle, PARAMS_KI_HEATER_MODUL_VAL, dVal);  
	
	 sVal = data[2] << 8 | data[1];
	 dVal = sVal / 10.0;
	 SetCtrlVal (paramsHandle, PARAMS_KD_HEATER_MODUL_VAL, dVal); 
	 
	 ucVal = data[0];
	 dVal = ucVal / 1.0;
	 SetCtrlVal (paramsHandle, PARAMS_FORCE_SPED_OIL_CHK_VA,dVal) ;	 
	 	 
}


void rx_fridge_22_msg(UINT8 data[8]) { 
	 short sVal = 0;
	 double dVal = 0.0;
	 unsigned char ucVal = 0;
	 
	 sVal = data[6] << 8 | data[5];
	 dVal = sVal;
	 SetCtrlVal (paramsHandle, PARAMS_DEFROST_TIME_OFF_VAL, dVal);  
	 
	 sVal = data[4] << 8 | data[3];
	 dVal = sVal / 100.0;
	 SetCtrlVal (paramsHandle, PARAMS_HEAT_OFF_DELTA_VAL, dVal);  
	
	 sVal = data[2] << 8 | data[1];
	 dVal = sVal / 100.0;
	 SetCtrlVal (paramsHandle, PARAMS_DCDC_TEMP_THR2_VAL, dVal); 
	 
	 ucVal = data[0];
	 dVal = ucVal / 1.0;
	 SetCtrlVal (paramsHandle, PARAMS_T_SPEED_U_OL_CHCK_VAL,dVal) ;	 
	 	 
}

void rx_fridge_23_msg(UINT8 data[8]) { 
	 short sVal = 0;
	 double dVal = 0.0;
	 unsigned char ucVal = 0;
	 
	 sVal = data[6] << 8 | data[5];
	 dVal = sVal / 100.0;
	 SetCtrlVal (paramsHandle, PARAMS_DIS_TEMP_THR0_VAL, dVal);  
	 
	 sVal = data[4] << 8 | data[3];
	 dVal = sVal / 100.0;
	 SetCtrlVal (paramsHandle, PARAMS_DIS_TEMP_THR1_VAL, dVal);  
	
	 sVal = data[2] << 8 | data[1];
	 dVal = sVal / 100.0;
	 SetCtrlVal (paramsHandle, PARAMS_DIS_TEMP_THR2_VAL, dVal); 

	 ucVal = data[0];
	 dVal = ucVal / 1.0;
	 SetCtrlVal (paramsHandle, PARAMS_T_F_SPEED_OIL_CHK_VAL,dVal) ;	 
	 
	 
}


void rx_fridge_24_msg(UINT8 data[8]) { 
	 short sVal = 0;
	 double dVal = 0.0;
	 unsigned char ucVal = 0;
	 
	 ucVal = data[6];
	 dVal = ucVal / 1.0;
	 SetCtrlVal (paramsHandle, PARAMS_EVAP_FANS_DELAY_VAL,dVal) ;

	 ucVal = data[5];
	 dVal = ucVal / 1.0;
	 SetCtrlVal (paramsHandle, PARAMS_TEV1_MOD_SLAVE_ADR_VA,dVal) ;

	 ucVal = data[4];
	 dVal = ucVal / 1.0;
	 SetCtrlVal (paramsHandle, PARAMS_TEVECO_MOD_SLAVE_ADD_,dVal) ;
	 
	 ucVal = data[3];
	 dVal = ucVal / 1.0;
	 SetCtrlVal (paramsHandle, PARAMS_SUC_CTR_STATUP_PER_VA,dVal) ;
	 
	 ucVal = data[2];
	 dVal = ucVal / 1.0;
	 SetCtrlVal (paramsHandle, PARAMS_SUC_PRS_CTL_STRT_T_VA,dVal) ;
	 
	 ucVal = data[1];
	 dVal = ucVal / 1.0;
	 SetCtrlVal (paramsHandle, PARAMS_SUC_PRS_OPEN_RAT_VA,dVal) ;
	 
	 ucVal = data[0];
	 dVal = ucVal / 1.0;
	 SetCtrlVal (paramsHandle, PARAMS_SUC_PRS_CLOSE_RAT_VA,dVal) ;
}

void rx_fridge_25_msg(UINT8 data[8]) { 
	 short sVal = 0;
	 double dVal = 0.0; 
	 unsigned char ucVal = 0;
	  
	 sVal = data[6] << 8 | data[5];
	 dVal = sVal / 100.0;
	 SetCtrlVal (paramsHandle, PARAMS_SUCT_PRES_CTL_THR0_VA, dVal);  
	 
	 sVal = data[4] << 8 | data[3];
	 dVal = sVal / 100.0;
	 SetCtrlVal (paramsHandle, PARAMS_SUCT_PRS_CTRL_THR1_VA, dVal);  
	 
	 sVal = data[2] << 8 | data[1];
	 dVal = sVal / 100.0;
	 SetCtrlVal (paramsHandle, PARAMS_CP_LO_D_SP_HT_MAX_T_V, dVal); 
	 
	 ucVal = data[0];
	 dVal = ucVal / 1.0;
	 SetCtrlVal (paramsHandle, PARAMS_DEFROST_TIME_MAX_VAL,dVal) ;
	

}


void rx_fridge_26_msg(UINT8 data[8]) { 
	 short sVal = 0;
	 double dVal = 0.0;
	 unsigned char ucVal = 0;
	 
	 sVal = data[6] << 8 | data[5];
	 dVal = sVal / 100.0;
	 SetCtrlVal (paramsHandle, PARAMS_HF_CON_SOLCONT_TEMP_V, dVal);  
	 
	 sVal = data[4] << 8 | data[3];
	 dVal = sVal / 100.0;
	 SetCtrlVal (paramsHandle, PARAMS_COND_CON_SUC_PRES_L_V, dVal);  
	 
	 sVal = data[2] << 8 | data[1];
	 dVal = sVal / 100.0;
	 SetCtrlVal (paramsHandle, PARAMS_COND_CON_SUC_PRES_H_V, dVal); 
	 
	 ucVal = data[0];
	 dVal = ucVal / 1.0;
	 SetCtrlVal (paramsHandle, PARAMS_DEFROST_TIME_MIN_VAL,dVal) ;
	

}

void rx_fridge_27_msg(UINT8 data[8]) { 
	 short sVal = 0;
	 double dVal = 0.0; 
	  unsigned char ucVal = 0;
	  
	 sVal = data[6] << 8 | data[5];
	 dVal = sVal / 100.0;
	 SetCtrlVal (paramsHandle, PARAMS_COND_CON_DIS_PRS_LO_V, dVal);  
	 
	 sVal = data[4] << 8 | data[3];
	 dVal = sVal / 100.0;
	 SetCtrlVal (paramsHandle, PARAMS_COND_CON_DIS_PRES_H_V, dVal);  
	 
	 sVal = data[2] << 8 | data[1];
	 dVal = sVal / 100.0;
	 SetCtrlVal (paramsHandle, PARAMS_COND_CON_DIS_PRS_TR_V, dVal);  
	
	 ucVal = data[0];
	 SetCtrlVal (paramsHandle, PARAMS_DEFROST_MODE_SELECT,(ucVal & 0x0001) >> 0); 

}

void rx_fridge_28_msg(UINT8 data[8]) { 
	 short sVal = 0;
	 double dVal = 0.0;
	 unsigned char ucVal = 0; 
	 
	 
	 ucVal = data[6];
	 SetCtrlVal (alarmsHandle, ALARMS_COMP_NOT_PUMP_ALM,                      (ucVal & 0x0001) >> 0); 
	 SetCtrlVal (alarmsHandle, ALARMS_HDP_COMP_SP_INC_DIS,                    (ucVal & 0x0002) >> 1); 
	 SetCtrlVal (alarmsHandle, ALARMS_HDP_COMP_SP_FORC_DE_W,                  (ucVal & 0x0004) >> 2); 
	 SetCtrlVal (alarmsHandle, ALARMS_HDP_TRANSDUCER_ALM,                     (ucVal & 0x0008) >> 3); 
	 SetCtrlVal (alarmsHandle, ALARMS_LSP_COMP_SP_INC_DIS_W,                  (ucVal & 0x0010) >> 4); 
	 SetCtrlVal (alarmsHandle, ALARMS_LSP_COM_SP_FORCE_DEC,                   (ucVal & 0x0020) >> 5);
	 SetCtrlVal (alarmsHandle, ALARMS_LSP_TRANSDUCER_ALM,                     (ucVal & 0x0040) >> 6);
	 SetCtrlVal (alarmsHandle, ALARMS_LBV_COMP_SP_INC_DIS_W,                  (ucVal & 0x0080) >> 7);
	 
	 ucVal = data[5];
	 SetCtrlVal (alarmsHandle, ALARMS_LBV_COMP_SP_FORCE_DEC,                 (ucVal & 0x0001) >> 0); 
	 SetCtrlVal (alarmsHandle, ALARMS_LBV_LOW_BUS_VOLT_ALM,                  (ucVal & 0x0002) >> 1); 
	 SetCtrlVal (alarmsHandle, ALARMS_LBV_HEAT_INC_DISBLE_W,                 (ucVal & 0x0004) >> 2); 
	 SetCtrlVal (alarmsHandle, ALARMS_LBV_HEAT_FORCE_DEC_W,                  (ucVal & 0x0008) >> 3); 
	 SetCtrlVal (alarmsHandle, ALARMS_HCT_COMP_SP_INC_DIS_W,                 (ucVal & 0x0010) >> 4); 
	 SetCtrlVal (alarmsHandle, ALARMS_HCT_COMP_SP_FORCE_DEC,                 (ucVal & 0x0020) >> 5);
	 SetCtrlVal (alarmsHandle, ALARMS_HCT_CONV_TEMP_ALM,                     (ucVal & 0x0040) >> 6);
	 SetCtrlVal (alarmsHandle, ALARMS_HCT_HEAT_INC_DIS_WARN,                 (ucVal & 0x0080) >> 7);
	 
	 ucVal = data[4];
	 SetCtrlVal (alarmsHandle, ALARMS_HCT_HEAT_FORCE_DEC_WA,                 (ucVal & 0x0001) >> 0); 
	 SetCtrlVal (alarmsHandle, ALARMS_HGT_COMP_SP_INC_DIS_,                  (ucVal & 0x0002) >> 1); 
	 SetCtrlVal (alarmsHandle, ALARMS_HGT_COMP_SP_FR_DE_W,                   (ucVal & 0x0004) >> 2); 
	 SetCtrlVal (alarmsHandle, ALARMS_HGT_ALM,                               (ucVal & 0x0008) >> 3); 
	 SetCtrlVal (alarmsHandle, ALARMS_HDCDCT_COM_SP_INC_DIW,                 (ucVal & 0x0010) >> 4); 
	 SetCtrlVal (alarmsHandle, ALARMS_HDCDCT_COM_SP_FOR_D_W,                 (ucVal & 0x0020) >> 5);
	 SetCtrlVal (alarmsHandle, ALARMS_HDCDCT_ALM,                            (ucVal & 0x0040) >> 6);
	 SetCtrlVal (alarmsHandle, ALARMS_OIL_RETURN_WARN,                       (ucVal & 0x0080) >> 7);
	 
	 ucVal = data[3];
	 SetCtrlVal (alarmsHandle, ALARMS_HI_DIS_TEMP_ALM,                       (ucVal & 0x0001) >> 0); 
	 SetCtrlVal (alarmsHandle, ALARMS_COMP_LO_DIS_SPHT_W,                    (ucVal & 0x0002) >> 1); 
	 SetCtrlVal (alarmsHandle, ALARMS_COMP_LOW_DIS_SPHT_ALM,                 (ucVal & 0x0004) >> 2); 
	 SetCtrlVal (alarmsHandle, ALARMS_HI_PRESS_SW_ALM,                 		 (ucVal & 0x0008) >> 3); 
	 SetCtrlVal (alarmsHandle, ALARMS_EVAP_FAN1_1_THRM_PRT,                  (ucVal & 0x0010) >> 4); 
	 SetCtrlVal (alarmsHandle, ALARMS_EVAP_FAN1_2_THRM_PRTC,                 (ucVal & 0x0020) >> 5);
	 SetCtrlVal (alarmsHandle, ALARMS_EVAP_FAN3_THERM_PRTC,                  (ucVal & 0x0040) >> 6);
	 SetCtrlVal (alarmsHandle, ALARMS_EVAP_FAN2_THERM_PRTC,                  (ucVal & 0x0080) >> 7);
	 
	 ucVal = data[2];
	 SetCtrlVal (alarmsHandle, ALARMS_COND_FAN1_THERM_PRTC,                  (ucVal & 0x0001) >> 0); 
	 SetCtrlVal (alarmsHandle, ALARMS_COND_FAN2_THERM_PRTC,                  (ucVal & 0x0002) >> 1); 
	 SetCtrlVal (alarmsHandle, ALARMS_COND_FAN3_THERM_PRTC,                  (ucVal & 0x0004) >> 2); 
	 SetCtrlVal (alarmsHandle, ALARMS_COND_FAN4_THERM_PRTC,                  (ucVal & 0x0008) >> 3);
	 SetCtrlVal (alarmsHandle, ALARMS_SHNT_C1_CPLD_WARN_VAL,                 (ucVal & 0x0010) >> 4); 
	 SetCtrlVal (alarmsHandle, ALARMS_SHNT_C2_CPLD_WARN_VAL,                 (ucVal & 0x0020) >> 5);
	 SetCtrlVal (alarmsHandle, ALARMS_SHNT_C3_CPLD_WARN_VAL,                 (ucVal & 0x0040) >> 6);
	 SetCtrlVal (alarmsHandle, ALARMS_SHNT_C4_CPLD_WARN_VAL,                 (ucVal & 0x0080) >> 7);
	 	 

     ucVal = data[1];
	 SetCtrlVal (alarmsHandle, ALARMS_SHNT_EV1_CPLD_WARN_VA,                 (ucVal & 0x0001) >> 0); 
	 SetCtrlVal (alarmsHandle, ALARMS_SHNT_EV2_CPLD_WARN_VA,                 (ucVal & 0x0002) >> 1); 
	 SetCtrlVal (alarmsHandle, ALARMS_SHNT_EV3_CPLD_WARN_VA,                 (ucVal & 0x0004) >> 2); 
	 SetCtrlVal (alarmsHandle, ALARMS_SHNT_EV4_CPLD_WARN_VA,                 (ucVal & 0x0008) >> 3);
	 SetCtrlVal (alarmsHandle, ALARMS_DOOR_SWITCH1_ALARM_VA,                 (ucVal & 0x0010) >> 4); 
	 SetCtrlVal (alarmsHandle, ALARMS_DOOR_SWITCH2_ALARM_VA,                 (ucVal & 0x0020) >> 5);
	 SetCtrlVal (alarmsHandle, ALARMS_ENCL_uSWITCH_ALARM_VA,                 (ucVal & 0x0040) >> 6);
	 SetCtrlVal (alarmsHandle, ALARMS_START_THER_TIMEOUT_V,                  (ucVal & 0x0080) >> 7);
	 
	 ucVal = data[0];
	 SetCtrlVal (alarmsHandle, ALARMS_EV1_FAN_SHUNT_WARN_V,                  (ucVal & 0x0001) >> 0); 
	 SetCtrlVal (alarmsHandle, ALARMS_EV2_FAN_SHUNT_WARN_V,                  (ucVal & 0x0002) >> 1); 
	 SetCtrlVal (alarmsHandle, ALARMS_EV3_FAN_SHUNT_WARN_V,                  (ucVal & 0x0004) >> 2); 
	 SetCtrlVal (alarmsHandle, ALARMS_EV4_FAN_SHUNT_WARN_V,                  (ucVal & 0x0008) >> 3);
	 SetCtrlVal (alarmsHandle, ALARMS_C1_FAN_SHUNT_WARN_V,                   (ucVal & 0x0010) >> 4); 
	 SetCtrlVal (alarmsHandle, ALARMS_C2_FAN_SHUNT_WARN_V,                   (ucVal & 0x0020) >> 5);
	 SetCtrlVal (alarmsHandle, ALARMS_C3_FAN_SHUNT_WARN_V,                   (ucVal & 0x0040) >> 6);
	 SetCtrlVal (alarmsHandle, ALARMS_C4_FAN_SHUNT_WARN_V,                   (ucVal & 0x0080) >> 7);
	 	 
	 	 
	 
}


void rx_fridge_29_msg(UINT8 data[8]) { 
	 short sVal = 0;
	 double dVal = 0.0; 
	 unsigned char ucVal = 0;
	 
	 sVal = data[6] << 8 | data[5];
	 dVal = sVal / 100.0;
	 SetCtrlVal (paramsHandle, PARAMS_TCO_MIN_VAL, dVal);  
	 
	 sVal = data[4] << 8 | data[3];
	 dVal = sVal / 100.0;
	 SetCtrlVal (paramsHandle, PARAMS_TCO_MAX_VAL, dVal);  
	 
	 sVal = data[2] << 8 | data[1];
	 dVal = sVal / 100.0;
	 SetCtrlVal (paramsHandle, PARAMS_T_ENV_MIN_VAL, dVal);  
	
	 ucVal = data[0];
	 dVal = ucVal / 1.0;
	 SetCtrlVal (paramsHandle, PARAMS_INC_COND_MIN_VAL,dVal) ;
}

void rx_fridge_30_msg(UINT8 data[8]) { 
	 short sVal = 0;
	 double dVal = 0.0; 
	 unsigned char ucVal = 0;
	 
	  sVal = data[6] << 8 | data[5];
	 dVal = sVal / 100.0;
	 SetCtrlVal (paramsHandle, PARAMS_T_ENV_MAX_VAL, dVal);  
	 
	 sVal = data[4] << 8 | data[3];
	 dVal = sVal / 100.0;
	 SetCtrlVal (paramsHandle, PARAMS_T_COND_MIN_VAL, dVal);  
	 
	 sVal = data[2] << 8 | data[1];
	 dVal = sVal / 100.0;
	 SetCtrlVal (paramsHandle, PARAMS_BEST_COP_VAL, dVal);  
	
	 ucVal = data[0];
	 dVal = ucVal / 1.0;
	 SetCtrlVal (paramsHandle, PARAMS_INC_COND_MAX_VAL,dVal) ;
}


void rx_fridge_31_msg(UINT8 data[8]) { 
	 short sVal = 0;
	 double dVal = 0.0; 
	 unsigned char ucVal = 0;
	 
	 sVal = data[6] << 8 | data[5];
	 dVal = sVal / 100.0;
	 SetCtrlVal (paramsHandle, PARAMS_T_MOT_MAX_VAL, dVal);  
	 
	 sVal = data[4] << 8 | data[3];
	 dVal = sVal / 100.0;
	 SetCtrlVal (paramsHandle, PARAMS_T_MOT_MIN_VAL, dVal);  
	 
	 sVal = data[2] << 8 | data[1];
	 dVal = sVal / 100.0;
	 SetCtrlVal (paramsHandle, PARAMS_DEFROST_SET_TEMP_VAL, dVal); 
	
	 ucVal = data[0];
	 dVal = ucVal / 1.0;
	 SetCtrlVal (paramsHandle, PARAMS_COND_MANAGE_DLY_VAL,dVal) ;
}


void rx_fridge_32_msg(UINT8 data[8]) { 
	 short sVal = 0;
	 double dVal = 0.0; 
	 unsigned char ucVal = 0;
	 
	 sVal = data[6] << 8 | data[5];
	 dVal = sVal ;
	 SetCtrlVal (fridgeHandle, FRIDGE_DATO_MODBUS, dVal);  
	 
	 sVal = data[4] << 8 | data[3];
	 dVal = sVal / 10;
	 SetCtrlVal (fridgeHandle, FRIDGE_EEV_OPEN_RATIO_TEVECO, dVal);    
	
	 sVal = data[2] << 8 | data[1];
	 dVal = sVal;
	 SetCtrlVal (fridgeHandle, FRIDGE_SPARE_TMP_VAL, dVal); 
	 
	 sVal = data[0];
	 dVal = 0; 

}

void rx_fridge_33_msg(UINT8 data[8]) { 
	 short sVal = 0;
	 double dVal = 0.0; 
	 unsigned char ucVal = 0;
	 
	 sVal = data[6] << 8 | data[5];
	 dVal = sVal / 10.0;
	 SetCtrlVal (fridgeHandle, FRIDGE_EEV_OPEN_RATIO_TEV1, dVal);  
	 
	 sVal = data[4] << 8 | data[3];
	 dVal = sVal / 100.0;
	 SetCtrlVal (fridgeHandle, FRIDGE_TEV1_TEMP_VAL, dVal);  
	 
	 sVal = data[2] << 8 | data[1];
	 dVal = sVal / 100.0;
	 SetCtrlVal (fridgeHandle, FRIDGE_TEV1_SAT_TEMP_VAL, dVal);   
	 
	 sVal = data[0];
	 dVal = 0; 

}


void rx_fridge_34_msg(UINT8 data[8]) { 
	 short sVal = 0;
	 double dVal = 0.0; 
	 unsigned char ucVal = 0;
	 
	 sVal = data[6] << 8 | data[5];
	 dVal = sVal / 100.0;
	 SetCtrlVal (fridgeHandle, FRIDGE_TEV2_SUCT_PRES_VAL, dVal);  
	 
	 sVal = data[4] << 8 | data[3];
	 dVal = sVal / 100.0;
	 SetCtrlVal (fridgeHandle, FRIDGE_TEV2_TEMP_VAL, dVal);  
	 
	 sVal = data[2] << 8 | data[1];
	 dVal = sVal / 100.0;
	 SetCtrlVal (fridgeHandle, FRIDGE_TEVECO_SAT_TEMP_VAL, dVal);   
	 
	 sVal = data[0];
	 dVal = 0; 

}


void rx_fridge_35_msg(UINT8 data[8]) { 
	 short sVal = 0;
	 double dVal = 0.0;
	 unsigned char ucVal = 0; 
	 
	 
	 ucVal = data[6];
	 SetCtrlVal (alarmsHandle, ALARMS_ENGINE_NOT_RESP_ALM,                      (ucVal & 0x0001) >> 0); 
	 SetCtrlVal (alarmsHandle, ALARMS_INVERTER_NOT_RESP_ALM,                    (ucVal & 0x0002) >> 1); 
	 SetCtrlVal (alarmsHandle, ALARMS_SUCT_SOLENOID_ALM,                        (ucVal & 0x0004) >> 2); 
	 SetCtrlVal (alarmsHandle, ALARMS_ECO_SLN_VALVE_ALM,                        (ucVal & 0x0008) >> 3); 
	 SetCtrlVal (alarmsHandle, ALARMS_LIQUID_SLN_VLV1_ALM,                      (ucVal & 0x0010) >> 4); 
	 SetCtrlVal (alarmsHandle, ALARMS_LIQUID_SLN_VLV2_ALM,                      (ucVal & 0x0020) >> 5);
	 SetCtrlVal (alarmsHandle, ALARMS_LIQUID_SLN_VLV3_ALM,                      (ucVal & 0x0040) >> 6);
	 SetCtrlVal (alarmsHandle, ALARMS_COND_SLN_VLV_ALM,                         (ucVal & 0x0080) >> 7);
	 
	 ucVal = data[5];
	 SetCtrlVal (alarmsHandle, ALARMS_ROOM_LIGHT_ALM,                           (ucVal & 0x0001) >> 0); 
	 SetCtrlVal (alarmsHandle, ALARMS_COMPRES_ONOFF_ALM,                        (ucVal & 0x0002) >> 1); 
	 SetCtrlVal (alarmsHandle, ALARMS_ACOUSTIC_ALM,                             (ucVal & 0x0004) >> 2); 
	 SetCtrlVal (alarmsHandle, ALARMS_LIGHT_1_ALM,                              (ucVal & 0x0008) >> 3); 
	 SetCtrlVal (alarmsHandle, ALARMS_LIGHT_2_ALM,                              (ucVal & 0x0010) >> 4); 
	 SetCtrlVal (alarmsHandle, ALARMS_DISCHARGE_TEMP_ALM,                       (ucVal & 0x0020) >> 5);
	 SetCtrlVal (alarmsHandle, ALARMS_OUTDOOR_TEMP_WARN,                        (ucVal & 0x0040) >> 6);
	 SetCtrlVal (alarmsHandle, ALARMS_ECO_OUT_TEMP_WARN,                        (ucVal & 0x0080) >> 7);
	 
	 ucVal = data[4];
	 SetCtrlVal (alarmsHandle, ALARMS_LIQUID_TEMP_ALM,                          (ucVal & 0x0001) >> 0); 
	 SetCtrlVal (alarmsHandle, ALARMS_COIL_TEMP_EVP1_ALM,                       (ucVal & 0x0002) >> 1); 
	 SetCtrlVal (alarmsHandle, ALARMS_COIL_TEMP_EVP2_ALM,                       (ucVal & 0x0004) >> 2); 
	 SetCtrlVal (alarmsHandle, ALARMS_COIL_TEMP_EVP3_ALM,                       (ucVal & 0x0008) >> 3); 
	 SetCtrlVal (alarmsHandle, ALARMS_AIR_IN_EVP1_ALM,                          (ucVal & 0x0010) >> 4); 
	 SetCtrlVal (alarmsHandle, ALARMS_AIR_IN_EVP2_ALM,                          (ucVal & 0x0020) >> 5);
	 SetCtrlVal (alarmsHandle, ALARMS_AIR_IN_EVP3_ALM,                          (ucVal & 0x0040) >> 6);
	 SetCtrlVal (alarmsHandle, ALARMS_AIR_OUT_EVP1_ALM,                         (ucVal & 0x0080) >> 7);
	 
	 ucVal = data[3];
	 SetCtrlVal (alarmsHandle, ALARMS_AIR_OUT_EVP2_ALM,                         (ucVal & 0x0001) >> 0); 
	 SetCtrlVal (alarmsHandle, ALARMS_AIR_OUT_EVP3_ALM,                         (ucVal & 0x0002) >> 1); 
	 SetCtrlVal (alarmsHandle, ALARMS_HEATERS_ALM,                             (ucVal & 0x0004) >> 2); 
	 SetCtrlVal (alarmsHandle, ALARMS_HEATER_2_ALM,                             (ucVal & 0x0008) >> 3); 
	 SetCtrlVal (alarmsHandle, ALARMS_HEATER_3_ALM,                             (ucVal & 0x0010) >> 4); 
	 SetCtrlVal (alarmsHandle, ALARMS_HEATER_4_ALM,                             (ucVal & 0x0020) >> 5);
	 SetCtrlVal (alarmsHandle, ALARMS_HEATER_5_ALM,                             (ucVal & 0x0040) >> 6);
	 SetCtrlVal (alarmsHandle, ALARMS_HEATER_6_ALM,                             (ucVal & 0x0080) >> 7);
	 
	 ucVal = data[2];
	 SetCtrlVal (alarmsHandle, ALARMS_MIN_PRESS_SW_ALM,                         (ucVal & 0x0001) >> 0); 
}


void rx_fridge_36_msg(UINT8 data[8]) { 
	 short sVal = 0;
	 double dVal = 0.0;
	 unsigned char ucVal = 0;
	 
	 ucVal = data[6];
	 dVal = ucVal * 2.0;
	 SetCtrlVal (paramsHandle, PARAMS_DEFROST_FORCE_TIME_V,dVal);

	 ucVal = data[5];
	 dVal = ucVal / 1.0;
	 SetCtrlVal (paramsHandle, PARAMS_NO_START_COMP_1HR_VAL,dVal);


	 sVal = data[4] << 8 | data[3];
	 dVal = sVal / 100.0;
	 SetCtrlVal (paramsHandle, PARAMS_PRESS_CON_STRT_COM_V, dVal); 
	 
	 
	 ucVal = data[2];
	 dVal = ucVal / 1.0;
	 SetCtrlVal (paramsHandle, PARAMS_HDP_COMP_SPEED_INC_V,dVal);

	 ucVal = data[1];
	 dVal = ucVal / 1.0;
	 SetCtrlVal (paramsHandle, PARAMS_LSP_COMP_SPEED_INC_V,dVal);


     ucVal = data[0];
	 dVal = ucVal / 1.0;
	 SetCtrlVal (paramsHandle, PARAMS_LBV_COMP_SPEED_INC_V,dVal);
}
						  

void rx_fridge_37_msg(UINT8 data[8]) { 
	 short sVal = 0;
	 double dVal = 0.0;
	 unsigned char ucVal = 0;
	  
	 
	unsigned char str[32];
	
	 
	sprintf(str,"%d.%d.%d\0", data[6],data[5],data[4]);
	SetCtrlVal (fridgeHandle, FRIDGE_FW_VERSION,str) ;
	 
}
						  

void rx_fridge_38_msg(UINT8 data[8]) { 
	 short sVal = 0;
	 double dVal = 0.0;
	 unsigned char ucVal = 0;
	 
	 ucVal = data[6];
	 dVal = ucVal / 1.0;
	 SetCtrlVal (paramsHandle, PARAMS_LBV_HEAT_SPEED_INC_V,dVal) ;

	 ucVal = data[5];
	 dVal = ucVal / 1.0;
	 SetCtrlVal (paramsHandle, PARAMS_HCT_COMP_SPEED_INC_V,dVal) ;


	 ucVal = data[4];
	 dVal = ucVal / 1.0;
	 SetCtrlVal (paramsHandle, PARAMS_HCT_HT_INC_DISABLE_V,dVal); 
	 
	 
	 ucVal = data[3];
	 dVal = ucVal / 1.0;
	 SetCtrlVal (paramsHandle, PARAMS_HCIT_COMP_SPEED_INC_V,dVal) ;

	 ucVal = data[2];
	 dVal = ucVal / 1.0;
	 SetCtrlVal (paramsHandle, PARAMS_DCDC_COMP_SPEED_INC_V,dVal) ;


     ucVal = data[1];
	 dVal = ucVal / 1.0;
	 SetCtrlVal (paramsHandle, PARAMS_HGT_COMP_SPEED_INC_V,dVal) ;
}

void rx_fridge_39_msg(UINT8 data[8]) { 
	 short sVal = 0;
	 double dVal = 0.0;
	 unsigned char ucVal = 0;
	 
	 sVal = data[6] << 8 | data[5];
	 dVal = sVal / 100.0;
	 SetCtrlVal (paramsHandle, PARAMS_HI_GEN_TEMP_THR0_VAL, dVal);  
	 
	 sVal = data[4] << 8 | data[3];
	 dVal = sVal / 100.0;
	 SetCtrlVal (paramsHandle, PARAMS_HI_GEN_TEMP_THR1_VAL, dVal);  
	
	 sVal = data[2] << 8 | data[1];
	 dVal = sVal / 100.0;
	 SetCtrlVal (paramsHandle, PARAMS_HI_GEN_TEMP_THR2_VAL, dVal); 
}

void rx_fridge_40_msg(UINT8 data[8]) { 
	 short sVal = 0;
	 double dVal = 0.0;
	 unsigned char ucVal = 0;
	 
	 ucVal = data[6];
	 dVal = ucVal / 1.0;
	 SetCtrlVal (paramsHandle, PARAMS_DEFROST_RES_2_VAL,dVal) ;
	 
	 ucVal = data[5];
	 dVal = ucVal / 1.0;
	 SetCtrlVal (paramsHandle, PARAMS_DEFROST_RES_3_VAL,dVal) ;
	 
	 sVal = data[4] << 8 | data[3];
	 dVal = sVal / 100.0;
	 SetCtrlVal (paramsHandle, PARAMS_DEF_TEMP_STOP_RES_VAL, dVal); 
	 
/*	 sVal = data[2] << 8 | data[1];
	 dVal = sVal / 100.0;
	 SetCtrlVal (paramsHandle, INVERTER_HI_GEN_TEMP_THR2_VAL, dVal); */
}



void tx_fridge_0_msg(int control){
	
	unsigned char data[8];
	unsigned short usVal = 0;
	
	data[7] = CAN_TX_FRIDGE_0_MSG;
	
	switch(control){  

		case PARAMS_ROOM_TEMP_SEL:
			GetCtrlVal(paramsHandle,PARAMS_ROOM_TEMP_SEL,&usVal); 
			data[6] = 2;
			data[5] = 0;
			data[5] |= usVal;  
			break;
		case PARAMS_SUCT_PRESS_CTRL_ENA:
			GetCtrlVal (paramsHandle,PARAMS_SUCT_PRESS_CTRL_ENA,&usVal); 
			data[6] = 3;
			data[5] = 0;
			data[5] |= usVal;
			break; 
		case PARAMS_DEFROST_MODE_SELECT:
			GetCtrlVal (paramsHandle,PARAMS_DEFROST_MODE_SELECT,&usVal); 
			data[6] = 4;
			data[5] = 0;
			data[5] |= usVal;
			break;
      case PARAMS_CHECK_SYS_CARDS:
			GetCtrlVal (paramsHandle,PARAMS_CHECK_SYS_CARDS,&usVal); 
			data[6] = 5;
			data[5] = 0;
			data[5] |= usVal;
			break;	
			
			
	}
				
	TransmitData_id(CAN_MSG_FRIDGE_TX_ID, data, 0);	  
	
}

void tx_fridge_1_msg(int control){ 
	
	unsigned char data[8]; 
	double dVal = 0.0;
	unsigned short usVal = 0;
	
	data[7] = CAN_TX_FRIDGE_1_MSG; 
		switch(control){  
		case FRIDGE_SET_POINT1:
			GetCtrlVal (fridgeHandle,FRIDGE_SET_POINT1,&dVal); 
			usVal = dVal * 100.0;
			data[6] = 55;
			data[5] = (usVal & 0xFF00) >> 8;
			data[4] = (usVal & 0x00FF) >> 0;
			break;   
		case FRIDGE_SET_POINT2:
			GetCtrlVal (fridgeHandle,FRIDGE_SET_POINT2,&dVal); 
			usVal = dVal * 100.0;
			data[6] = 56;
			data[5] = (usVal & 0xFF00) >> 8;
			data[4] = (usVal & 0x00FF) >> 0;
			break; 
	
	}
	TransmitData_id(CAN_MSG_FRIDGE_TX_ID, data, 0);	 
	
}

void tx_fridge_2_msg(int control){
	
    unsigned char data[8]; 
	double dVal = 0.0;
	unsigned short usVal = 0;
	
	data[7] = CAN_TX_FRIDGE_2_MSG; 
		switch(control){  
		case PARAMS_HI_DIS_PRESS_LIMIT:
			GetCtrlVal (paramsHandle,PARAMS_HI_DIS_PRESS_LIMIT,&dVal); 
			usVal = dVal * 100.0;
			data[6] = 55;
			data[5] = (usVal & 0xFF00) >> 8;
			data[4] = (usVal & 0x00FF) >> 0;
			break;   
		case PARAMS_HI_DIS_PRE_THR1:
			GetCtrlVal (paramsHandle,PARAMS_HI_DIS_PRE_THR1,&dVal); 
			usVal = dVal * 100.0;
			data[6] = 56;
			data[5] = (usVal & 0xFF00) >> 8;
			data[4] = (usVal & 0x00FF) >> 0;
			break; 
		case PARAMS_HI_DIS_PRE_THR2:
			GetCtrlVal (paramsHandle,PARAMS_HI_DIS_PRE_THR2,&dVal); 
			usVal = dVal * 100.0;
			data[6] = 57;
			data[5] = (usVal & 0xFF00) >> 8;
			data[4] = (usVal & 0x00FF) >> 0;
			break;
	
	}
	TransmitData_id(CAN_MSG_FRIDGE_TX_ID, data, 0);	
	
}
void tx_fridge_3_msg(int control){
	
    unsigned char data[8]; 
	double dVal = 0.0;
	unsigned short usVal = 0;
	
	data[7] = CAN_TX_FRIDGE_3_MSG; 
		switch(control){  
		case PARAMS_LO_SUCTION_PRESS_LT:
			GetCtrlVal (paramsHandle,PARAMS_LO_SUCTION_PRESS_LT,&dVal); 
			usVal = dVal * 100.0;
			data[6] = 55;
			data[5] = (usVal & 0xFF00) >> 8;
			data[4] = (usVal & 0x00FF) >> 0;
			break;   
		case PARAMS_LO_SUC_PRESS_THR1:
			GetCtrlVal (paramsHandle,PARAMS_LO_SUC_PRESS_THR1,&dVal); 
			usVal = dVal * 100.0;
			data[6] = 56;
			data[5] = (usVal & 0xFF00) >> 8;
			data[4] = (usVal & 0x00FF) >> 0;
			break; 
		case PARAMS_LO_SUCTION_PRESS_THR2:
			GetCtrlVal (paramsHandle,PARAMS_LO_SUCTION_PRESS_THR2,&dVal); 
			usVal = dVal * 100.0;
			data[6] = 57;
			data[5] = (usVal & 0xFF00) >> 8;
			data[4] = (usVal & 0x00FF) >> 0;
			break;
	
	}
	TransmitData_id(CAN_MSG_FRIDGE_TX_ID, data, 0);	
	
}

void tx_fridge_4_msg(int control){
	
    unsigned char data[8]; 
	double dVal = 0.0;
	unsigned short usVal = 0;
	
	data[7] = CAN_TX_FRIDGE_4_MSG; 
		switch(control){  
		case PARAMS_MIN_PRESS_DIFF_1:
			GetCtrlVal (paramsHandle,PARAMS_MIN_PRESS_DIFF_1,&dVal); 
			usVal = dVal * 100.0;
			data[6] = 55;
			data[5] = (usVal & 0xFF00) >> 8;
			data[4] = (usVal & 0x00FF) >> 0;
			break;   
		case PARAMS_MIN_PRESS_DIFF_2:
			GetCtrlVal (paramsHandle,PARAMS_MIN_PRESS_DIFF_2,&dVal); 
			usVal = dVal * 100.0;
			data[6] = 56;
			data[5] = (usVal & 0xFF00) >> 8;
			data[4] = (usVal & 0x00FF) >> 0;
			break; 
		case PARAMS_V_BUS_LIMIT_MAX:
			GetCtrlVal (paramsHandle,PARAMS_V_BUS_LIMIT_MAX,&dVal); 
			usVal = dVal * 1000.0;
			data[6] = 57;
			data[5] = (usVal & 0xFF00) >> 8;
			data[4] = (usVal & 0x00FF) >> 0;
			break;
	
	}
	TransmitData_id(CAN_MSG_FRIDGE_TX_ID, data, 0);	
	
}
void tx_fridge_5_msg(int control){
	
    unsigned char data[8]; 
	double dVal = 0.0;
	
	data[7] = CAN_TX_FRIDGE_5_MSG; 
		switch(control){  
		case PARAMS_COMPRESSOR_MAX_SPEED:		
            GetCtrlVal (paramsHandle,PARAMS_COMPRESSOR_MAX_SPEED,&dVal); 
			data[6] = 49;
			data[5] = 0;
			data[5] |= (unsigned char) dVal;
			break; 
		case PARAMS_COMPRES_50_RPS_SPEED:
            GetCtrlVal (paramsHandle,PARAMS_COMPRES_50_RPS_SPEED,&dVal); 
			data[6] = 50;
			data[5] = 0;
			data[5] |= (unsigned char) dVal;
			break;; 
		case PARAMS_COMPRES_SPED_STEPUP:
            GetCtrlVal (paramsHandle,PARAMS_COMPRES_SPED_STEPUP,&dVal); 
			data[6] = 51;
			data[5] = 0;
			data[5] |= (unsigned char) dVal;
			break;
		case PARAMS_COMPRES_SPED_STEPDOWN:
            GetCtrlVal (paramsHandle,PARAMS_COMPRES_SPED_STEPDOWN,&dVal); 
			data[6] = 52;
			data[5] = 0;
			data[5] |= (unsigned char) dVal;
			break; 			
		case PARAMS_MAX_ACCELERATION:
            GetCtrlVal (paramsHandle,PARAMS_MAX_ACCELERATION,&dVal); 
			data[6] = 53;
			data[5] = 0;
			data[5] |= (unsigned char) dVal;
			break;
		case PARAMS_MAX_DECELERATION:
            GetCtrlVal (paramsHandle,PARAMS_MAX_DECELERATION,&dVal); 
			data[6] = 54;
			data[5] = 0;
			data[5] |= (unsigned char) dVal;
			break; 				
	
	}
	TransmitData_id(CAN_MSG_FRIDGE_TX_ID, data, 0);	
	
}


void tx_fridge_6_msg(int control){
	
    unsigned char data[8]; 
	double dVal = 0.0;
	unsigned short usVal = 0;
	
	data[7] = CAN_TX_FRIDGE_6_MSG; 
		switch(control){  
		case PARAMS_OPERATION_FLOW_SELECT:
			GetCtrlVal (paramsHandle,PARAMS_OPERATION_FLOW_SELECT,&dVal); 
			usVal = dVal * 100.0;
			data[6] = 55;
			data[5] = (usVal & 0xFF00) >> 8;
			data[4] = (usVal & 0x00FF) >> 0;
			break;   
		case PARAMS_MODE_CHILL_FALL_DEL_1:
			GetCtrlVal (paramsHandle,PARAMS_MODE_CHILL_FALL_DEL_1,&dVal); 
			usVal = dVal * 100.0;
			data[6] = 56;
			data[5] = (usVal & 0xFF00) >> 8;
			data[4] = (usVal & 0x00FF) >> 0;
			break; 
		case PARAMS_MODE_CHILL_FALL_DEL_2:
			GetCtrlVal (paramsHandle,PARAMS_MODE_CHILL_FALL_DEL_2,&dVal); 
			usVal = dVal * 100.0;
			data[6] = 57;
			data[5] = (usVal & 0xFF00) >> 8;
			data[4] = (usVal & 0x00FF) >> 0;
			break;
	
	}
	TransmitData_id(CAN_MSG_FRIDGE_TX_ID, data, 0);	
	
}


void tx_fridge_7_msg(int control){
	
    unsigned char data[8]; 
	double dVal = 0.0;
	unsigned short usVal = 0;
	
	data[7] = CAN_TX_FRIDGE_7_MSG; 
		switch(control){  
		case PARAMS_MOD_CHILL_RISE_DEL_1:
			GetCtrlVal (paramsHandle,PARAMS_MOD_CHILL_RISE_DEL_1,&dVal); 
			usVal = dVal * 100.0;
			data[6] = 55;
			data[5] = (usVal & 0xFF00) >> 8;
			data[4] = (usVal & 0x00FF) >> 0;
			break;   
		case PARAMS_MODE_CHILL_RISE_DEL_2:
			GetCtrlVal (paramsHandle,PARAMS_MODE_CHILL_RISE_DEL_2,&dVal); 
			usVal = dVal * 100.0;
			data[6] = 56;
			data[5] = (usVal & 0xFF00) >> 8;
			data[4] = (usVal & 0x00FF) >> 0;
			break; 
		case PARAMS_MODE_CHILL_RISE_DEL_3:
			GetCtrlVal (paramsHandle,PARAMS_MODE_CHILL_RISE_DEL_3,&dVal); 
			usVal = dVal * 100.0;
			data[6] = 57;
			data[5] = (usVal & 0xFF00) >> 8;
			data[4] = (usVal & 0x00FF) >> 0;
			break;
	
	}
	TransmitData_id(CAN_MSG_FRIDGE_TX_ID, data, 0);	
	
}



void tx_fridge_8_msg(int control){
	
    unsigned char data[8]; 
	double dVal = 0.0;
	unsigned short usVal = 0;
	
	data[7] = CAN_TX_FRIDGE_8_MSG; 
		switch(control){  
		case PARAMS_MODE_FROZ_FAL_DEL_1:
			GetCtrlVal (paramsHandle,PARAMS_MODE_FROZ_FAL_DEL_1,&dVal); 
			usVal = dVal * 100;
			data[6] = 55;
			data[5] = (usVal & 0xFF00) >> 8;
			data[4] = (usVal & 0x00FF) >> 0;
			break;   
		case PARAMS_MOD_OFF_TIME:
			GetCtrlVal (paramsHandle,PARAMS_MOD_OFF_TIME,&dVal); 
			usVal = dVal;
			data[6] = 56;
			data[5] = (usVal & 0xFF00) >> 8;
			data[4] = (usVal & 0x00FF) >> 0;
			break; 
		case PARAMS_OFF_HEAT_TIME:
			GetCtrlVal (paramsHandle,PARAMS_OFF_HEAT_TIME,&dVal); 
			usVal = dVal ;
			data[6] = 57;
			data[5] = (usVal & 0xFF00) >> 8;
			data[4] = (usVal & 0x00FF) >> 0;
			break;
	
	}
	TransmitData_id(CAN_MSG_FRIDGE_TX_ID, data, 0);	
	
}


void tx_fridge_9_msg(int control){
	
    unsigned char data[8]; 
	double dVal = 0.0;
	unsigned short usVal = 0;
	
	data[7] = CAN_TX_FRIDGE_9_MSG; 
		switch(control){  
		case PARAMS_V_BUS_LIMIT_0:
			GetCtrlVal (paramsHandle,PARAMS_V_BUS_LIMIT_0,&dVal); 
			usVal = dVal;
			data[6] = 55;
			data[5] = (usVal & 0xFF00) >> 8;
			data[4] = (usVal & 0x00FF) >> 0;
			break;   
		case PARAMS_V_BUS_LIMIT_1:
			GetCtrlVal (paramsHandle,PARAMS_V_BUS_LIMIT_1,&dVal); 
			usVal = dVal ;
			data[6] = 56;
			data[5] = (usVal & 0xFF00) >> 8;
			data[4] = (usVal & 0x00FF) >> 0;
			break; 
		case PARAMS_OFF_MOD_TIME:
			GetCtrlVal (paramsHandle,PARAMS_OFF_MOD_TIME,&dVal); 
			usVal = dVal ;
			data[6] = 57;
			data[5] = (usVal & 0xFF00) >> 8;
			data[4] = (usVal & 0x00FF) >> 0;
			break;
	
	}
	TransmitData_id(CAN_MSG_FRIDGE_TX_ID, data, 0);	
	
}

void tx_fridge_10_msg(int control){
	
    unsigned char data[8]; 
	double dVal = 0.0;
	unsigned short usVal = 0;
	
	data[7] = CAN_TX_FRIDGE_10_MSG; 
		switch(control){  
		case PARAMS_KP_THERMO_MODULATION:
			GetCtrlVal (paramsHandle,PARAMS_KP_THERMO_MODULATION,&dVal); 
			usVal = dVal * 10.0;
			data[6] = 55;
			data[5] = (usVal & 0xFF00) >> 8;
			data[4] = (usVal & 0x00FF) >> 0;
			break;   
		case PARAMS_KI_THERMO_MODULATION:
			GetCtrlVal (paramsHandle,PARAMS_KI_THERMO_MODULATION,&dVal); 
			usVal = dVal * 10.0;
			data[6] = 56;
			data[5] = (usVal & 0xFF00) >> 8;
			data[4] = (usVal & 0x00FF) >> 0;
			break; 
		case PARAMS_KD_THERMO_MODULATION:
			GetCtrlVal (paramsHandle,PARAMS_KD_THERMO_MODULATION,&dVal); 
			usVal = dVal * 10.0;
			data[6] = 57;
			data[5] = (usVal & 0xFF00) >> 8;
			data[4] = (usVal & 0x00FF) >> 0;
			break;
	
	}
	TransmitData_id(CAN_MSG_FRIDGE_TX_ID, data, 0);	
	
}

void tx_fridge_11_msg(int control){
	
    unsigned char data[8]; 
	double dVal = 0.0;
	
	data[7] = CAN_TX_FRIDGE_11_MSG; 
		switch(control){  
		case FRIDGE_G_HEATER_1:		
            GetCtrlVal (fridgeHandle,FRIDGE_G_HEATER_1,&dVal); 
			data[6] = 49;
			data[5] = (unsigned char) dVal;
			break; 
		case FRIDGE_G_HEATER_2:
            GetCtrlVal (fridgeHandle,FRIDGE_G_HEATER_2,&dVal); 
			data[6] = 50;
			data[5] = (unsigned char) dVal;
			break; 
		case FRIDGE_G_HEATER_3:
            GetCtrlVal (fridgeHandle,FRIDGE_G_HEATER_3,&dVal); 
			data[6] = 51;
			data[5] = (unsigned char) dVal;
			break;
		case FRIDGE_G_HEATER_4:
            GetCtrlVal (fridgeHandle,FRIDGE_G_HEATER_4,&dVal); 
			data[6] = 52;
			data[5] = (unsigned char) dVal;
			break; 			
		case FRIDGE_G_HEATER_5:
            GetCtrlVal (fridgeHandle,FRIDGE_G_HEATER_5,&dVal); 
			data[6] = 53;
			data[5] = (unsigned char) dVal;
			break;
		case FRIDGE_G_HEATER_6:
            GetCtrlVal (fridgeHandle,FRIDGE_G_HEATER_6,&dVal); 
			data[6] = 54;
			data[5] = (unsigned char) dVal;
			break; 				
	
	}
	TransmitData_id(CAN_MSG_FRIDGE_TX_ID, data, 0);	
	
}

void tx_fridge_12_msg(int control){
	
    unsigned char data[8]; 
	double dVal = 0.0;
	
	data[7] = CAN_TX_FRIDGE_12_MSG; 
		switch(control){  
		case FRIDGE_PWM_FAN_C1_DSP:		
            GetCtrlVal (fridgeHandle,FRIDGE_PWM_FAN_C1_DSP,&dVal); 
			data[6] = 49;
			data[5] = (unsigned char) dVal;
			break; 
		case FRIDGE_PWM_FAN_C2_DSP:
            GetCtrlVal (fridgeHandle,FRIDGE_PWM_FAN_C2_DSP,&dVal); 
			data[6] = 50;
			data[5] = (unsigned char) dVal;
			break;; 
		case FRIDGE_PWM_FAN_C3_DSP:
            GetCtrlVal (fridgeHandle,FRIDGE_PWM_FAN_C3_DSP,&dVal); 
			data[6] = 51;
			data[5] = (unsigned char) dVal;
			break;
		case FRIDGE_PWM_FAN_C4_DSP:
            GetCtrlVal (fridgeHandle,FRIDGE_PWM_FAN_C4_DSP,&dVal); 
			data[6] = 52;
			data[5] = (unsigned char) dVal;
			break;
		case PARAMS_SUC_PRS_CLOSE_RAT:
			GetCtrlVal (paramsHandle,PARAMS_SUC_PRS_CLOSE_RAT,&dVal); 
			data[6] = 53;
            data[5] = (unsigned char) dVal; 
			break;	
			

			
			}
		
	TransmitData_id(CAN_MSG_FRIDGE_TX_ID, data, 0);		
}
		
void tx_fridge_13_msg(int control){
	
    unsigned char data[8]; 
	double dVal = 0.0;
	
	data[7] = CAN_TX_FRIDGE_13_MSG; 
		switch(control){  
		case FRIDGE_PWM_FAN_E1_DSP:		
            GetCtrlVal (fridgeHandle,FRIDGE_PWM_FAN_E1_DSP,&dVal); 
			data[6] = 49;
			data[5] = (unsigned char) dVal;
			break; 
		case FRIDGE_PWM_FAN_E2_DSP:
            GetCtrlVal (fridgeHandle,FRIDGE_PWM_FAN_E2_DSP,&dVal); 
			data[6] = 50;
			data[5] = (unsigned char) dVal;
			break;; 
		case FRIDGE_PWM_FAN_E3_DSP:
            GetCtrlVal (fridgeHandle,FRIDGE_PWM_FAN_E3_DSP,&dVal); 
			data[6] = 51;
			data[5] = (unsigned char) dVal;
			break;
		case FRIDGE_PWM_FAN_E4_DSP:
            GetCtrlVal (fridgeHandle,FRIDGE_PWM_FAN_E4_DSP,&dVal); 
			data[6] = 52;
			data[5] = (unsigned char) dVal;
			break;
			
	   case FRIDGE_COMPRES_REF_SPEED:
			GetCtrlVal (fridgeHandle,FRIDGE_COMPRES_REF_SPEED,&dVal);  
			data[6] = 53;
	        data[5] = (unsigned char) dVal; 
			break;			
			
			
			}
	TransmitData_id(CAN_MSG_FRIDGE_TX_ID, data, 0);		
}


void tx_fridge_14_msg(int control){
	
    unsigned char data[8]; 
	double dVal = 0.0;
	unsigned short usVal = 0;
	
	data[7] = CAN_TX_FRIDGE_14_MSG; 
		switch(control){
			
       case FRIDGE_START_THERMO:
			GetCtrlVal (fridgeHandle,FRIDGE_START_THERMO,&usVal); 
			data[6] = 1;
			data[5] = 0;
			data[5] |= usVal;
			break;   
		case FRIDGE_START_THERMO_2:
			GetCtrlVal(fridgeHandle,FRIDGE_START_THERMO_2,&usVal); 
			data[6] = 2;
			data[5] = 0;
			data[5] |= usVal;  
			break;
			
		case FRIDGE_G_SS_IN_CMD:
			GetCtrlVal (fridgeHandle,FRIDGE_G_SS_IN_CMD  ,&usVal);    
			data[6] = 3;
			data[5] = 0;
			data[5] |= usVal;
			break; 
	   	case FRIDGE_G_ESV_IN_CMD:
			GetCtrlVal (fridgeHandle,FRIDGE_G_ESV_IN_CMD,&usVal); 
			data[6] = 4;
			data[5] = 0;
			data[5] |= usVal;
			break; 
	    case FRIDGE_G_LSV1_IN_CMD:
			GetCtrlVal (fridgeHandle,FRIDGE_G_LSV1_IN_CMD,&usVal); 
			data[6] = 5;
			data[5] = 0;
			data[5] |= usVal;
			break; 
	   case FRIDGE_MANUAL_DEFROST_CMD:
			GetCtrlVal (fridgeHandle,FRIDGE_MANUAL_DEFROST_CMD,&usVal); 
			data[6] = 6;
			data[5] = 0;
			data[5] |= usVal;
			break; 
	   case FRIDGE_G_CISV_IN_CMD:
			GetCtrlVal (fridgeHandle,FRIDGE_G_CISV_IN_CMD,&usVal); 
			data[6] = 7;
			data[5] = 0;
			data[5] |= usVal;
			break; 
	   case FRIDGE_ROOM_LIGHT_CMD:
			GetCtrlVal (fridgeHandle,FRIDGE_ROOM_LIGHT_CMD,&usVal); 
			data[6] = 8;
			data[5] = 0;
			data[5] |= usVal;
			break;
	   case FRIDGE_G_CMPRSS_ONOFF_CMD:
			GetCtrlVal (fridgeHandle,FRIDGE_G_CMPRSS_ONOFF_CMD,&usVal); 
			data[6] = 9;
			data[5] = 0;
			data[5] |= usVal;
			break;	
	   case FRIDGE_G_ACOUS_ALARM_CMD:
			GetCtrlVal (fridgeHandle,FRIDGE_G_ACOUS_ALARM_CMD,&usVal); 
			data[6] = 10;
			data[5] = 0;
			data[5] |= usVal;
			break;	
	   case FRIDGE_G_LIGHT1_IN_CMD:
			GetCtrlVal (fridgeHandle,FRIDGE_G_LIGHT1_IN_CMD,&usVal); 
			data[6] = 11;
			data[5] = 0;
			data[5] |= usVal;
			break; 
	   case FRIDGE_G_LIGHT2_IN_CMD:
			GetCtrlVal (fridgeHandle,FRIDGE_G_LIGHT2_IN_CMD,&usVal); 
			data[6] = 12;
			data[5] = 0;
			data[5] |= usVal;
			break;
	   case FRIDGE_G_LSV3_IN_CMD:
			GetCtrlVal (fridgeHandle,FRIDGE_G_LSV3_IN_CMD,&usVal); 
			data[6] = 13;
			data[5] = 0;
			data[5] |= usVal;
			break;
	
	}
	TransmitData_id(CAN_MSG_FRIDGE_TX_ID, data, 0);	
	
}

void tx_fridge_15_msg(int control){
	
    unsigned char data[8]; 
	double dVal = 0.0;
	unsigned short usVal = 0;
	
	data[7] = CAN_TX_FRIDGE_15_MSG; 
		switch(control){  
		case PARAMS_CONVERTOR_TEMP_THR0:
			GetCtrlVal (paramsHandle,PARAMS_CONVERTOR_TEMP_THR0,&dVal); 
			usVal = dVal * 100.0; 
			data[6] = 55;
			data[5] = (usVal & 0xFF00) >> 8;
			data[4] = (usVal & 0x00FF) >> 0;
			break;   
		case PARAMS_CONVERTOR_TEMP_THR1:
			GetCtrlVal (paramsHandle,PARAMS_CONVERTOR_TEMP_THR1,&dVal); 
			usVal = dVal * 100.0; 
			data[6] = 56;
			data[5] = (usVal & 0xFF00) >> 8;
			data[4] = (usVal & 0x00FF) >> 0;
			break; 
		case PARAMS_CONVERTOR_TEMP_THR2:
			GetCtrlVal (paramsHandle,PARAMS_CONVERTOR_TEMP_THR2,&dVal); 
			usVal = dVal * 100.0; 
			data[6] = 57;
			data[5] = (usVal & 0xFF00) >> 8;
			data[4] = (usVal & 0x00FF) >> 0;
			break;
	
	}
	TransmitData_id(CAN_MSG_FRIDGE_TX_ID, data, 0);	
	
}


void tx_fridge_16_msg(int control){
	
    unsigned char data[8]; 
	double dVal = 0.0;
	unsigned short usVal = 0;
	
	data[7] = CAN_TX_FRIDGE_16_MSG; 
		switch(control){  
		case PARAMS_KP_HEATER_MODUL:
			GetCtrlVal (paramsHandle,PARAMS_KP_HEATER_MODUL,&dVal); 
			usVal = dVal * 10.0; 
			data[6] = 55;
			data[5] = (usVal & 0xFF00) >> 8;
			data[4] = (usVal & 0x00FF) >> 0;
			break;   
		case PARAMS_KI_HEATER_MODUL:
			GetCtrlVal (paramsHandle,PARAMS_KI_HEATER_MODUL,&dVal); 
			usVal = dVal * 10.0; 
			data[6] = 56;
			data[5] = (usVal & 0xFF00) >> 8;
			data[4] = (usVal & 0x00FF) >> 0;
			break; 
		case PARAMS_KD_HEATER_MODUL:
			GetCtrlVal (paramsHandle,PARAMS_KD_HEATER_MODUL,&dVal); 
			usVal = dVal * 10.0; 
			data[6] = 57;
			data[5] = (usVal & 0xFF00) >> 8;
			data[4] = (usVal & 0x00FF) >> 0;
			break;
	
	}
	TransmitData_id(CAN_MSG_FRIDGE_TX_ID, data, 0);	
	
}


void tx_fridge_17_msg(int control){
	
    unsigned char data[8]; 
	double dVal = 0.0;
	unsigned short usVal = 0;
	
	data[7] = CAN_TX_FRIDGE_17_MSG; 
		switch(control){  
		case PARAMS_DEFROST_TIME_OFF:
			GetCtrlVal (paramsHandle,PARAMS_DEFROST_TIME_OFF,&dVal); 
			usVal = dVal; 
			data[6] = 55;
			data[5] = (usVal & 0xFF00) >> 8;
			data[4] = (usVal & 0x00FF) >> 0;
			break;   
		case PARAMS_HEAT_OFF_DELTA:
			GetCtrlVal (paramsHandle,PARAMS_HEAT_OFF_DELTA,&dVal); 
			usVal = dVal * 100.0; 
			data[6] = 56;
			data[5] = (usVal & 0xFF00) >> 8;
			data[4] = (usVal & 0x00FF) >> 0;
			break; 
		case PARAMS_DCDC_TEMP_THR2:
			GetCtrlVal (paramsHandle,PARAMS_DCDC_TEMP_THR2,&dVal); 
			usVal = dVal * 100.0; 
			data[6] = 57;
			data[5] = (usVal & 0xFF00) >> 8;
			data[4] = (usVal & 0x00FF) >> 0;
			break;
	
	}
	TransmitData_id(CAN_MSG_FRIDGE_TX_ID, data, 0);	
	
}


void tx_fridge_18_msg(int control){
	
    unsigned char data[8]; 
	double dVal = 0.0;
	
	
	data[7] = CAN_TX_FRIDGE_18_MSG; 
		switch(control){  
		case PARAMS_MIN_SPEED_OIL_CHK:
			GetCtrlVal (paramsHandle,PARAMS_MIN_SPEED_OIL_CHK,&dVal); 
			data[6] = 49;
			data[5] = (unsigned char) dVal;
	       
			break;
		case PARAMS_FORCE_SPED_OIL_CHK:
			GetCtrlVal (paramsHandle,PARAMS_FORCE_SPED_OIL_CHK,&dVal); 
			data[6] = 50;
			data[5] = (unsigned char) dVal; 
			break;   
		case PARAMS_T_SPEED_OIL_CHCK:
			GetCtrlVal (paramsHandle,PARAMS_T_SPEED_OIL_CHCK,&dVal); 
			data[6] = 51;
			data[5] = (unsigned char) dVal; 
			break; 
		case PARAMS_T_FORC_SPEED_OIL_CHK:
			GetCtrlVal (paramsHandle,PARAMS_T_FORC_SPEED_OIL_CHK,&dVal); 
			data[6] = 52;
			data[5] = (unsigned char) dVal; 
			break;
		case PARAMS_DEFROST_FORCE_TIME:
            GetCtrlVal (paramsHandle,PARAMS_DEFROST_FORCE_TIME,&dVal); 
			data[6] = 53;
	        data[5] = (unsigned char) (dVal / 2); 
			break;
		case PARAMS_NO_OF_START_COMP_1HR:
            GetCtrlVal (paramsHandle,PARAMS_NO_OF_START_COMP_1HR,&dVal); 
			data[6] = 54;
	        data[5] = (unsigned char) dVal; 
			break;	
				
	
	}
	TransmitData_id(CAN_MSG_FRIDGE_TX_ID, data, 0);	
	
}

void tx_fridge_19_msg(int control){
	
    unsigned char data[8]; 
	double dVal = 0.0;
	unsigned short usVal = 0;
	
	data[7] = CAN_TX_FRIDGE_19_MSG; 
		switch(control){  
		case PARAMS_DIS_TEMP_THR0:
			GetCtrlVal (paramsHandle,PARAMS_DIS_TEMP_THR0,&dVal); 
			usVal = dVal * 100.0;
			data[6] = 55;
			data[5] = (usVal & 0xFF00) >> 8;
			data[4] = (usVal & 0x00FF) >> 0;
			break;   
		case PARAMS_DIS_TEMP_THR1:
			GetCtrlVal (paramsHandle,PARAMS_DIS_TEMP_THR1,&dVal); 
			usVal = dVal * 100.0;
			data[6] = 56;
			data[5] = (usVal & 0xFF00) >> 8;
			data[4] = (usVal & 0x00FF) >> 0;
			break; 
		case PARAMS_DIS_TEMP_THR2:
			GetCtrlVal (paramsHandle,PARAMS_DIS_TEMP_THR2,&dVal); 
			usVal = dVal * 100.0;
			data[6] = 57;
			data[5] = (usVal & 0xFF00) >> 8;
			data[4] = (usVal & 0x00FF) >> 0;
			break;
	
	}
	TransmitData_id(CAN_MSG_FRIDGE_TX_ID, data, 0);	
	
}



void tx_fridge_20_msg(int control){
	
    unsigned char data[8]; 
	double dVal = 0.0;
	
	data[7] = CAN_TX_FRIDGE_20_MSG; 
		switch(control){  
		case PARAMS_EVAP_FANS_DELAY:
			GetCtrlVal (paramsHandle,PARAMS_EVAP_FANS_DELAY,&dVal); 
			data[6] = 49;
	        data[5] = (unsigned char) dVal; 
			break;
		case PARAMS_TEV1_MOD_SLAVE_ADR:
			GetCtrlVal (paramsHandle,PARAMS_TEV1_MOD_SLAVE_ADR,&dVal); 
			data[6] = 50;
	        data[5] = (unsigned char) dVal; 
			break;   
		case PARAMS_TEVECO_MOD_SLAVE_ADDR:
			GetCtrlVal (paramsHandle,PARAMS_TEVECO_MOD_SLAVE_ADDR,&dVal); 
			data[6] = 51;
	        data[5] = (unsigned char) dVal; 
			break; 
		case PARAMS_SUC_CTRL_STARTUP_PER:
			GetCtrlVal (paramsHandle,PARAMS_SUC_CTRL_STARTUP_PER,&dVal); 
			data[6] = 52; 
	        data[5] = (unsigned char) dVal;  
			break;
		case PARAMS_SUC_PRS_CTRL_START_T:
            GetCtrlVal (paramsHandle,PARAMS_SUC_PRS_CTRL_START_T,&dVal); 
			data[6] = 53;
	        data[5] = (unsigned char) dVal; 
			break;
		case PARAMS_SUC_PRS_OPEN_RAT:
            GetCtrlVal (paramsHandle,PARAMS_SUC_PRS_OPEN_RAT,&dVal); 
			data[6] = 54;
	        data[5] = (unsigned char) dVal; 
			break;	
			
			
			
	}
	TransmitData_id(CAN_MSG_FRIDGE_TX_ID, data, 0);	
	
}


void tx_fridge_21_msg(int control){
	
    unsigned char data[8]; 
	double dVal = 0.0;
	unsigned short usVal = 0;
	
	data[7] = CAN_TX_FRIDGE_21_MSG; 
		switch(control){  
		case PARAMS_SUCT_PRES_CTRL_THR0:
			GetCtrlVal (paramsHandle,PARAMS_SUCT_PRES_CTRL_THR0,&dVal); 
			usVal = dVal * 100.0;
			data[6] = 55;
			data[5] = (usVal & 0xFF00) >> 8;
			data[4] = (usVal & 0x00FF) >> 0;
			break;   
		case PARAMS_SUCT_PRES_CTRL_THR1:
			GetCtrlVal (paramsHandle,PARAMS_SUCT_PRES_CTRL_THR1,&dVal); 
			usVal = dVal * 100.0;
			data[6] = 56;
			data[5] = (usVal & 0xFF00) >> 8;
			data[4] = (usVal & 0x00FF) >> 0;
			break; 
   	   case PARAMS_CP_LO_DIS_SP_HT_MAX_T:
		   
			GetCtrlVal (paramsHandle,PARAMS_CP_LO_DIS_SP_HT_MAX_T,&dVal); 
			usVal = dVal * 100.0;
			data[6] = 57;
			data[5] = (usVal & 0xFF00) >> 8;
			data[4] = (usVal & 0x00FF) >> 0;
			break; 	

	
	}
	TransmitData_id(CAN_MSG_FRIDGE_TX_ID, data, 0);	
	
}




void tx_fridge_22_msg(int control){
	
    unsigned char data[8]; 
	double dVal = 0.0;
	
	data[7] = CAN_TX_FRIDGE_22_MSG; 
		switch(control){  
		case PARAMS_ECO_VALVE_DELAY:
			GetCtrlVal (paramsHandle,PARAMS_ECO_VALVE_DELAY,&dVal); 
			data[6] = 49;
	        data[5] = (unsigned char) dVal; 
			break;
		case PARAMS_TEV1_DELAY:
			GetCtrlVal (paramsHandle,PARAMS_TEV1_DELAY,&dVal); 
			data[6] = 50;
	        data[5] = (unsigned char) dVal; 
			break;   
		case PARAMS_CP_LO_DIS_SP_WAR_TIME:
			GetCtrlVal (paramsHandle,PARAMS_CP_LO_DIS_SP_WAR_TIME,&dVal); 
			data[6] = 51;
	        data[5] = (unsigned char) dVal; 
			break; 
		case PARAMS_CP_LO_DIS_SP_ALA_TIME :
			GetCtrlVal (paramsHandle,PARAMS_CP_LO_DIS_SP_ALA_TIME,&dVal); 
			data[6] = 52; 
	        data[5] = (unsigned char) dVal;  
			break;
		case PARAMS_HDP_COMP_SPEED_INC:
			GetCtrlVal (paramsHandle,PARAMS_HDP_COMP_SPEED_INC,&dVal); 
			data[6] = 53;
	        data[5] = (unsigned char) dVal; 
			break; 
		case PARAMS_LSP_COMP_SPEED_INC :
			GetCtrlVal (paramsHandle,PARAMS_LSP_COMP_SPEED_INC,&dVal); 
			data[6] = 54; 
	        data[5] = (unsigned char) dVal;  
			break;
			
			
	}
	TransmitData_id(CAN_MSG_FRIDGE_TX_ID, data, 0);	
	
}


void tx_fridge_23_msg(int control){
	
    unsigned char data[8]; 
	double dVal = 0.0;
	unsigned short usVal = 0;
	
	data[7] = CAN_TX_FRIDGE_23_MSG; 
		switch(control){  
		case PARAMS_HF_COND_SOL_CONT_TEMP:
			GetCtrlVal (paramsHandle,PARAMS_HF_COND_SOL_CONT_TEMP,&dVal); 
			usVal = dVal * 100.0;
			data[6] = 55;
			data[5] = (usVal & 0xFF00) >> 8;
			data[4] = (usVal & 0x00FF) >> 0;
			break;   
		case PARAMS_COND_CON_SUC_PRES_LOW:
			GetCtrlVal (paramsHandle,PARAMS_COND_CON_SUC_PRES_LOW,&dVal); 
			usVal = dVal * 100.0;
			data[6] = 56;
			data[5] = (usVal & 0xFF00) >> 8;
			data[4] = (usVal & 0x00FF) >> 0;
			break; 
   	   case PARAMS_COND_CON_SUC_PRES_HI:
			GetCtrlVal (paramsHandle,PARAMS_COND_CON_SUC_PRES_HI,&dVal); 
			usVal = dVal * 100.0;
			data[6] = 57;
			data[5] = (usVal & 0xFF00) >> 8;
			data[4] = (usVal & 0x00FF) >> 0;
			break; 	

	
	}
	TransmitData_id(CAN_MSG_FRIDGE_TX_ID, data, 0);	
	
}

void tx_fridge_24_msg(int control){
	
    unsigned char data[8]; 
	double dVal = 0.0;
	unsigned short usVal = 0;
	
	data[7] = CAN_TX_FRIDGE_24_MSG; 
		switch(control){  
		case PARAMS_COND_CON_DIS_PRES_LOW:
			GetCtrlVal (paramsHandle,PARAMS_COND_CON_DIS_PRES_LOW,&dVal); 
			usVal = dVal * 100.0;
			data[6] = 55;
			data[5] = (usVal & 0xFF00) >> 8;
			data[4] = (usVal & 0x00FF) >> 0;
			break;   
		case PARAMS_COND_CON_DIS_PRES_HI:
			GetCtrlVal (paramsHandle,PARAMS_COND_CON_DIS_PRES_HI,&dVal); 
			usVal = dVal * 100.0;
			data[6] = 56;
			data[5] = (usVal & 0xFF00) >> 8;
			data[4] = (usVal & 0x00FF) >> 0;
			break; 
   	   case PARAMS_COND_CON_DIS_PRES_THR:
		   
			GetCtrlVal (paramsHandle,PARAMS_COND_CON_DIS_PRES_THR,&dVal); 
			usVal = dVal * 100.0;
			data[6] = 57;
			data[5] = (usVal & 0xFF00) >> 8;
			data[4] = (usVal & 0x00FF) >> 0;
			break; 	

	
	}
	TransmitData_id(CAN_MSG_FRIDGE_TX_ID, data, 0);	
	
}

void tx_fridge_25_msg(int control){
	double dVal = 0.0;
	unsigned short int usVal = 0;
	int usval1 =0;
	   
	   
    unsigned char data[8]; 
	data[5] = 0;
	data[4] = 0;
	data[3] = 0;
	data[2] = 0;
	data[1] = 0;
	data[0] = 0;
	
	data[7] = 0; 
	switch(control){  
		case FRIDGE_RESET_ALARMS:
			data[6] = CMD_RESET;
			break;
	   case FRIDGE_MOD_CMD_SEND:
			data[6] = SND_MODBUS_CMD;
			GetCtrlVal (fridgeHandle,FRIDGE_MOD_REG_ADR,&dVal); 
            data[5] = ((int)dVal & 0xFF00) >> 8;
			data[4] = ((int)dVal & 0x00FF) >> 0;
			GetCtrlVal (fridgeHandle,FRIDGE_MOD_DATA,&dVal); 
            data[3] = ((int)dVal & 0xFF00) >> 8;
			data[2] = ((int)dVal & 0x00FF) >> 0;
			GetCtrlVal (fridgeHandle,FRIDGE_SLAVE_ADDRESS,&dVal);
			data[1] = dVal;
			break;
	   case FRIDGE_RCV_PARAMETERS:
			data[6] = SND_PARAMETERS_FLAG_CMD;
			GetCtrlVal (fridgeHandle, FRIDGE_RCV_PARAMETERS,&usVal);
			data[5] = usVal;  
			break;
			
	  case  FRIDGE_RESET_PARAMETERS:
		    data[6] = RESET_PARAMETERS_CMD;
			break;
			

	  case  FRIDGE_ACOUSTIC_ALARM_CMD:
		    data[6] = ACOUSTIC_ALARM_CMD;
			break;			
			

	}
	TransmitData_id(CAN_MSG_CMD_TX_ID, data, 0);
	

	
}



void tx_fridge_26_msg(int control){
	
    unsigned char data[8]; 
	double dVal = 0.0;
	unsigned short usVal = 0;
	
	data[7] = CAN_TX_FRIDGE_26_MSG; 
		switch(control){  
		case PARAMS_TCO_MIN:
			GetCtrlVal (paramsHandle,PARAMS_TCO_MIN,&dVal); 
			usVal = dVal * 100.0;
			data[6] = 55;
			data[5] = (usVal & 0xFF00) >> 8;
			data[4] = (usVal & 0x00FF) >> 0;
			break;   
		case PARAMS_TCO_MAX:
			GetCtrlVal (paramsHandle,PARAMS_TCO_MAX,&dVal); 
			usVal = dVal * 100.0;
			data[6] = 56;
			data[5] = (usVal & 0xFF00) >> 8;
			data[4] = (usVal & 0x00FF) >> 0;
			break; 
   	   case PARAMS_T_ENV_MIN:
		   
			GetCtrlVal (paramsHandle,PARAMS_T_ENV_MIN,&dVal); 
			usVal = dVal * 100.0;
			data[6] = 57;
			data[5] = (usVal & 0xFF00) >> 8;
			data[4] = (usVal & 0x00FF) >> 0;
			break; 	

	
	}
	TransmitData_id(CAN_MSG_FRIDGE_TX_ID, data, 0);	
	
}


void tx_fridge_27_msg(int control){
	
    unsigned char data[8]; 
	double dVal = 0.0;
	unsigned short usVal = 0;
	
	data[7] = CAN_TX_FRIDGE_27_MSG; 
		switch(control){  
		case PARAMS_T_ENV_MAX:
			GetCtrlVal (paramsHandle,PARAMS_T_ENV_MAX,&dVal); 
			usVal = dVal * 100.0;
			data[6] = 55;
			data[5] = (usVal & 0xFF00) >> 8;
			data[4] = (usVal & 0x00FF) >> 0;
			break;   
		case PARAMS_T_COND_MIN:
			GetCtrlVal (paramsHandle,PARAMS_T_COND_MIN,&dVal); 
			usVal = dVal * 100.0;
			data[6] = 56;
			data[5] = (usVal & 0xFF00) >> 8;
			data[4] = (usVal & 0x00FF) >> 0;
			break; 
   	   case PARAMS_BEST_COP:
		   
			GetCtrlVal (paramsHandle,PARAMS_BEST_COP,&dVal); 
			usVal = dVal * 100.0;
			data[6] = 57;
			data[5] = (usVal & 0xFF00) >> 8;
			data[4] = (usVal & 0x00FF) >> 0;
			break; 	

	
	}
	TransmitData_id(CAN_MSG_FRIDGE_TX_ID, data, 0);	
	
}

void tx_fridge_28_msg(int control){
	
    unsigned char data[8]; 
	double dVal = 0.0;
	unsigned short usVal = 0;
	
	data[7] = CAN_TX_FRIDGE_28_MSG; 
		switch(control){  
		case PARAMS_T_MOT_MAX:
			GetCtrlVal (paramsHandle,PARAMS_T_MOT_MAX,&dVal); 
			usVal = dVal * 100.0;
			data[6] = 54;
			data[5] = (usVal & 0xFF00) >> 8;
			data[4] = (usVal & 0x00FF) >> 0;
			break;   
		case PARAMS_T_MOT_MIN:
			GetCtrlVal (paramsHandle,PARAMS_T_MOT_MIN,&dVal); 
			usVal = dVal * 100.0;
			data[6] = 55;
			data[5] = (usVal & 0xFF00) >> 8;
			data[4] = (usVal & 0x00FF) >> 0;
			break; 
		case PARAMS_DEFROST_SET_TEMP:
			GetCtrlVal (paramsHandle,PARAMS_DEFROST_SET_TEMP,&dVal); 
			usVal = dVal * 100.0;
			data[6] = 56;
			data[5] = (usVal & 0xFF00) >> 8;
			data[4] = (usVal & 0x00FF) >> 0;
			break;
		case PARAMS_DEFROST_TEMP_STOP_RES:
			GetCtrlVal (paramsHandle,PARAMS_DEFROST_TEMP_STOP_RES,&dVal); 
			usVal = dVal * 100.0;
			data[6] = 57;
			data[5] = (usVal & 0xFF00) >> 8;
			data[4] = (usVal & 0x00FF) >> 0;
			break;
	}
	TransmitData_id(CAN_MSG_FRIDGE_TX_ID, data, 0);	
	
}



void tx_fridge_29_msg(int control){
	
    unsigned char data[8]; 
	double dVal = 0.0;
	unsigned short usVal = 0;
	
	data[7] = CAN_TX_FRIDGE_29_MSG; 
		switch(control){ 
			
		case PARAMS_INC_COND_MIN:
			GetCtrlVal (paramsHandle,PARAMS_INC_COND_MIN,&dVal); 
			data[6] = 49;
	        data[5] = (unsigned char) dVal; 
			break;
			
		case PARAMS_INC_COND_MAX:
			GetCtrlVal (paramsHandle,PARAMS_INC_COND_MAX,&dVal); 
			data[6] = 50;
	        data[5] = (unsigned char) dVal; 
			break; 
			
   	   case PARAMS_COND_MANAGE_DLY:
			GetCtrlVal (paramsHandle,PARAMS_COND_MANAGE_DLY,&dVal); 
			data[6] = 51;
	        data[5] = (unsigned char) dVal; 
			break;
   	   case PARAMS_DEFROST_TIME_MAX:
			GetCtrlVal (paramsHandle,PARAMS_DEFROST_TIME_MAX,&dVal); 
			data[6] = 52;
	        data[5] = (unsigned char) dVal; 
			break; 
   	   case PARAMS_DEFROST_TIME_MIN:
			GetCtrlVal (paramsHandle,PARAMS_DEFROST_TIME_MIN,&dVal); 
			data[6] = 53;
	        data[5] = (unsigned char) dVal; 
			break;
		case PARAMS_DEFROST_DELAY_RES_2:
			GetCtrlVal (paramsHandle,PARAMS_DEFROST_DELAY_RES_2,&dVal); 
			data[6] = 54;
	        data[5] = (unsigned char) dVal; 
			break;	
		case PARAMS_DEFROST_DELAY_RES_3:
			GetCtrlVal (paramsHandle,PARAMS_DEFROST_DELAY_RES_3,&dVal); 
			data[6] = 55;
	        data[5] = (unsigned char) dVal; 
			break;
			
	
	}
	TransmitData_id(CAN_MSG_FRIDGE_TX_ID, data, 0);	
	
}


void tx_fridge_30_msg(int control){
	
    unsigned char data[8]; 
	double dVal = 0.0;
	unsigned short usVal = 0;
	
	data[7] = CAN_TX_FRIDGE_30_MSG; 
		switch(control){  
		case PARAMS_PRESS_CON_START_COM:
			GetCtrlVal (paramsHandle,PARAMS_PRESS_CON_START_COM,&dVal); 
			usVal = dVal * 100.0;
			data[6] = 55;
			data[5] = (usVal & 0xFF00) >> 8;
			data[4] = (usVal & 0x00FF) >> 0;
			break;
			
	    case PARAMS_DIS_TEMP_THR3:
			GetCtrlVal (paramsHandle,PARAMS_DIS_TEMP_THR3,&dVal); 
			usVal = dVal * 100.0;
			data[6] = 56;
			data[5] = (usVal & 0xFF00) >> 8;
			data[4] = (usVal & 0x00FF) >> 0;
			break;
			
	

	}
	TransmitData_id(CAN_MSG_FRIDGE_TX_ID, data, 0);	
	
}

void tx_fridge_31_msg(int control){
	
    unsigned char data[8]; 
	double dVal = 0.0;
	unsigned short usVal = 0;
	
	data[7] = CAN_TX_FRIDGE_31_MSG; 
		switch(control){ 
			
	   case PARAMS_LBV_HEAT_SPEED_INC:
			GetCtrlVal (paramsHandle,PARAMS_LBV_HEAT_SPEED_INC,&dVal); 
			data[6] = 49;
	        data[5] = (unsigned char) dVal; 
			break;
	   case PARAMS_HCT_COMP_SPEED_INC:
			GetCtrlVal (paramsHandle,PARAMS_HCT_COMP_SPEED_INC,&dVal); 
			data[6] = 50;
	        data[5] = (unsigned char) dVal; 
			break; 
   	   case PARAMS_HCT_HEAT_INC_DISABLE:
			GetCtrlVal (paramsHandle,PARAMS_HCT_HEAT_INC_DISABLE,&dVal); 
			data[6] = 51;
	        data[5] = (unsigned char) dVal; 
			break;
   	   case PARAMS_HCIT_COMP_SPEED_INC:
			GetCtrlVal (paramsHandle,PARAMS_HCIT_COMP_SPEED_INC,&dVal); 
			data[6] = 52;
	        data[5] = (unsigned char) dVal; 
			break; 
   	   case PARAMS_HDCDC_COMP_SPEED_INC:
			GetCtrlVal (paramsHandle,PARAMS_HDCDC_COMP_SPEED_INC,&dVal); 
			data[6] = 53;
	        data[5] = (unsigned char) dVal; 
			break;
	   case PARAMS_HGT_COMP_SPEED_INC:
			GetCtrlVal (paramsHandle,PARAMS_HGT_COMP_SPEED_INC,&dVal); 
			data[6] = 54;
	        data[5] = (unsigned char) dVal; 
			break;		
			
	
	}
	TransmitData_id(CAN_MSG_FRIDGE_TX_ID, data, 0);	
	
}


void tx_fridge_32_msg(int control){
	
    unsigned char data[8]; 
	double dVal = 0.0;
	unsigned short usVal = 0;
	
	data[7] = CAN_TX_FRIDGE_32_MSG; 
	switch(control){
		case PARAMS_HI_GEN_TEMP_THR0:
			GetCtrlVal (paramsHandle,PARAMS_HI_GEN_TEMP_THR0,&dVal);
			usVal = dVal * 100.0;
			data[6] = 55;
			data[5] = (usVal & 0xFF00) >> 8;
			data[4] = (usVal & 0x00FF) >> 0;
			break;
    	case PARAMS_HI_GEN_TEMP_THR1:
			GetCtrlVal (paramsHandle,PARAMS_HI_GEN_TEMP_THR1,&dVal);
			usVal = dVal * 100.0;
			data[6] = 56;
			data[5] = (usVal & 0xFF00) >> 8;
			data[4] = (usVal & 0x00FF) >> 0;
			break; 
	   case PARAMS_HI_GEN_TEMP_THR2:
			GetCtrlVal (paramsHandle,PARAMS_HI_GEN_TEMP_THR2,&dVal);
			usVal = dVal * 100.0;
			data[6] = 57;
			data[5] = (usVal & 0xFF00) >> 8;
			data[4] = (usVal & 0x00FF) >> 0;
			break; 

	}
	
	TransmitData_id(CAN_MSG_FRIDGE_TX_ID, data, 0);	
}


  
