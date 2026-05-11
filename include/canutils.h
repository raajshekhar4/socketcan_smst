
#ifndef CANUTILS_H
#define CANUTILS_H

#include <cstring>
#include <cstdio>
#include <cstdlib>
#include <cerrno>
#include <unistd.h>
#include <sys/ioctl.h>
#include "epos_def.h"


#define can 

#define FLAGS_BT_RCV_0                              0x00

#define SOFTPOS_PARM_RCV_1                          0x01
#define M_P_V_PARM_RCV_2                            0x02
#define M_M_S_PARM_RCV_3                            0x03
#define M_G_I_PARM_RCV_4                            0x04
#define Q_S_D_PARM_RCV_5                            0x05
#define M_A_PARM_RCV_6                              0x06
#define D_I_PARM_RCV_7                              0x07
#define N_C_PARM_RCV_8                              0x08
#define M_T_C_PARM_RCV_9                            0x09
#define C_C_P_PARM_RCV_10                           0x0A
#define P_D_PARM_RCV_11                             0x0B
#define F_E_W_PARM_RCV_12                           0x0C
#define M_R_T_PARM_RCV_13                           0x0D
#define V_C_P_PARM_RCV_14                           0x0E
#define P_C_P_PARM_RCV_15                           0x0F
#define M_d_PARM_RCV_16                             0x10

#define T_P_CMD_RCV_17                              0x11 //target position
#define P_V_CMD_RCV_18                              0x12 //profile velocity
#define P_A_CMD_RCV_19                              0x13 //profile acceleration
#define P_D_CMD_RCV_20                              0x14 //profile deceleration
#define M_P_T_CMD_RCV_21                            0x15 //motion profile type
#define T_V_CMD_RCV_22                              0x16 //target velocity

#define H_M_CMD_RCV_23                              0x17 //homming method
#define H_S_CMD_RCV_24                              0x18 //homming speed
#define H_A_CMD_RCV_25                              0x19 //homing acceleration
#define H_O_CMD_RCV_26                              0x20 //home offset move distance
#define H_P_CMD_RCV_27                              0x21 //home position
#define C_T_H_CMD_RCV_28                            0x22  //current threshold for homing mode

#define T_P_CMD_RCV_29                              0x23 //target position
#define P_O_CMD_RCV_30                              0x24 //position offset
#define T_O_CMD_RCV_31                              0x25 // torque offset
#define T_V_CMD_RCV_32                              0x26 //target velocity
#define V_O_CMD_RCV_33                              0x27 //velocity offset
//#define T_T_CMD_RCV_34                              0x28 //target torque

#define CAN_MSG_GUI_TX_0                           0x00
#define CAN_MSG_GUI_TX_1                           0x01
#define CAN_MSG_GUI_TX_2                           0x02
#define CAN_MSG_GUI_TX_3                           0x03
#define CAN_MSG_GUI_TX_4                           0x04
#define CAN_MSG_GUI_TX_5                           0x05
#define CAN_MSG_GUI_TX_6                           0x06
#define CAN_MSG_GUI_TX_7                           0x07
#define CAN_MSG_GUI_TX_8                           0x08
#define CAN_MSG_GUI_TX_9                           0x09
#define CAN_MSG_GUI_TX_10                          0x0A
#define CAN_MSG_GUI_TX_11                          0x0B
#define CAN_MSG_GUI_TX_12                          0x0C
#define CAN_MSG_GUI_TX_13                          0x0D
#define CAN_MSG_GUI_TX_14                          0x0E

#define CAN_MSG_RCV_0   0x00
#define CAN_MSG_RCV_1   0x01
#define CAN_MSG_RCV_2   0x02
#define CAN_MSG_RCV_3   0x03
#define CAN_MSG_RCV_4   0x04
#define CAN_MSG_RCV_5   0x05
#define CAN_MSG_RCV_6   0x06
#define CAN_MSG_RCV_7   0x07
#define CAN_MSG_RCV_8   0x08
#define CAN_MSG_RCV_9   0x09
#define CAN_MSG_RCV_10  0x0A
#define CAN_MSG_RCV_11  0x0B
#define CAN_MSG_RCV_12  0x0C
#define CAN_MSG_RCV_13  0x0D





#define CMD_ALARM_RESET                   0
#define SEND_MODBUS_CMD                   1
#define RCV_PARAMETERS_FLAG               2
#define RESET_PARAMS_CMD                  3
#define ACOUSTIC_ALARM_CMD                4

//void CanUtilsParseData(candata data);

// void can_utils_init_vars(void);
// void ECanManageReceivedMsg(Uint16 msgIndex);
// void can_tx_gui(void);
// void can_tx_gui_parameters(void);
// void can_tx_system(void);
// void can_tx_hmi_msg_0(void);
// void CanUtils_SaveDataToMemory(Uint32 data, Uint16 address);
// void reset_alarms(void);
// void send_modbus_cmd(CanData_Type data);
// void can_rx_cmd(CanData_Type data);
// void can_rx_hmi_msg_0(CanData_Type data);
// bool Send_Canmsg_Id(int16_t* pMsg, const uint32_t nbox, const uint16_t newPGN);

// extern Uint16 engine_alive_counter;
// extern Uint16 inverter_alive_counter;
// extern Uint16 dcdc_alive_counter;
// extern _iq24 Temp_mot_term;


void CanUtilsParseData_hmi(CanRxMsg data);

#endif // CANDEVICE_H