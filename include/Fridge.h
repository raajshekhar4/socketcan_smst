//==============================================================================
//
// Title:       Fridge.h
// Purpose:     A short description of the interface.
//
// Created on:  19/10/2018 at 10:06:48 by Nessuno.
// Copyright:   . All Rights Reserved.
//
//==============================================================================

#ifndef __Fridge_H__
#define __Fridge_H__

#ifdef __cplusplus
    extern "C" {
#endif
 		  
#include <vcinpl.h>

#include "cvidef.h"

//==============================================================================
// Constants
#define FRIDGE_CONNECTION_TIMEOUT 4
		
#define CAN_MSG_FRIDGE_TX_ID 		0x300
#define CAN_MSG_FRIDGE_RX_ID 		0x350
#define CAN_MSG_CMD_TX_ID			0x301		
		
#define CAN_RX_FRIDGE_0_MSG  		0x00
#define CAN_RX_FRIDGE_1_MSG  		0x01
#define CAN_RX_FRIDGE_2_MSG  		0x02
#define CAN_RX_FRIDGE_3_MSG  		0x03
#define CAN_RX_FRIDGE_4_MSG  		0x04
#define CAN_RX_FRIDGE_5_MSG  		0x05
#define CAN_RX_FRIDGE_6_MSG  		0x06
#define CAN_RX_FRIDGE_7_MSG  		0x07
#define CAN_RX_FRIDGE_8_MSG  		0x08		
#define CAN_RX_FRIDGE_9_MSG  		0x09
#define CAN_RX_FRIDGE_10_MSG  		0x0a
#define CAN_RX_FRIDGE_11_MSG  		0x0b
#define CAN_RX_FRIDGE_12_MSG  		0x0c
#define CAN_RX_FRIDGE_13_MSG  		0x0d
#define CAN_RX_FRIDGE_14_MSG  		0x0e
#define CAN_RX_FRIDGE_15_MSG  		0x0f
#define CAN_RX_FRIDGE_16_MSG  		0x10
#define CAN_RX_FRIDGE_17_MSG  		0x11
#define CAN_RX_FRIDGE_18_MSG  		0x12		
#define CAN_RX_FRIDGE_19_MSG  		0x13		
#define CAN_RX_FRIDGE_20_MSG  		0x14
#define CAN_RX_FRIDGE_21_MSG  		0x15		
#define CAN_RX_FRIDGE_22_MSG  		0x16		
#define CAN_RX_FRIDGE_23_MSG  		0x17 		
#define CAN_RX_FRIDGE_24_MSG  		0x18		
#define CAN_RX_FRIDGE_25_MSG  		0x19
#define CAN_RX_FRIDGE_26_MSG  		0x1a		
#define CAN_RX_FRIDGE_27_MSG  		0x1b 		
#define CAN_RX_FRIDGE_28_MSG  		0x1c
		
#define CAN_RX_FRIDGE_29_MSG  		0x1d		
#define CAN_RX_FRIDGE_30_MSG  		0x1e 		
#define CAN_RX_FRIDGE_31_MSG  		0x1f
		
#define CAN_RX_FRIDGE_32_MSG  		0x20		
#define CAN_RX_FRIDGE_33_MSG  		0x21 		
#define CAN_RX_FRIDGE_34_MSG  		0x22		
#define CAN_RX_FRIDGE_35_MSG  		0x23
#define	CAN_RX_FRIDGE_36_MSG		0x24
#define	CAN_RX_FRIDGE_37_MSG		0x25 		
#define	CAN_RX_FRIDGE_38_MSG		0x26
#define	CAN_RX_FRIDGE_39_MSG		0x27
#define	CAN_RX_FRIDGE_40_MSG		0x28
		
#define CAN_TX_FRIDGE_0_MSG         0x00
#define CAN_TX_FRIDGE_1_MSG         0x01
#define CAN_TX_FRIDGE_2_MSG         0x02
#define CAN_TX_FRIDGE_3_MSG         0x03
#define CAN_TX_FRIDGE_4_MSG         0x04
#define CAN_TX_FRIDGE_5_MSG         0x05
#define CAN_TX_FRIDGE_6_MSG         0x06
#define CAN_TX_FRIDGE_7_MSG         0x07
#define CAN_TX_FRIDGE_8_MSG         0x08
#define CAN_TX_FRIDGE_9_MSG         0x09 
#define CAN_TX_FRIDGE_10_MSG  		0x0a
#define CAN_TX_FRIDGE_11_MSG  		0x0b
#define CAN_TX_FRIDGE_12_MSG  		0x0c
#define CAN_TX_FRIDGE_13_MSG  		0x0d
#define CAN_TX_FRIDGE_14_MSG  		0x0e
#define CAN_TX_FRIDGE_15_MSG  		0x0f
#define CAN_TX_FRIDGE_16_MSG  		0x10
#define CAN_TX_FRIDGE_17_MSG  		0x11
#define CAN_TX_FRIDGE_18_MSG  		0x12		
#define CAN_TX_FRIDGE_19_MSG  		0x13		
#define CAN_TX_FRIDGE_20_MSG  		0x14
#define CAN_TX_FRIDGE_21_MSG  		0x15
#define CAN_TX_FRIDGE_22_MSG  		0x16
#define CAN_TX_FRIDGE_23_MSG  		0x17 
#define CAN_TX_FRIDGE_24_MSG  		0x18 
#define CAN_TX_FRIDGE_25_MSG  		0x19
#define CAN_TX_FRIDGE_26_MSG  		0x1a 
		
#define CAN_TX_FRIDGE_27_MSG  		0x1b 
#define CAN_TX_FRIDGE_28_MSG  		0x1c
#define CAN_TX_FRIDGE_29_MSG  		0x1d 
#define CAN_TX_FRIDGE_30_MSG  		0x1e
#define CAN_TX_FRIDGE_31_MSG  		0x1f

		
		
#define CAN_TX_FRIDGE_32_MSG  		0x20
#define CAN_TX_FRIDGE_33_MSG  		0x21
#define CAN_TX_FRIDGE_34_MSG  		0x22		
#define CAN_TX_FRIDGE_35_MSG  		0x23

//==============================================================================
// Types

//==============================================================================
// External variables

extern int fridgeHandle, alarmsHandle;

 //===================================CAN RECEIVING MESSAGES===========================================  //   
// Global functions
void rx_fridge_0_msg(UINT8 data[8]);
void rx_fridge_1_msg(UINT8 data[8]);
void rx_fridge_2_msg(UINT8 data[8]);
void rx_fridge_3_msg(UINT8 data[8]);
void rx_fridge_4_msg(UINT8 data[8]);
void rx_fridge_5_msg(UINT8 data[8]);
void rx_fridge_6_msg(UINT8 data[8]);
void rx_fridge_7_msg(UINT8 data[8]);
void rx_fridge_8_msg(UINT8 data[8]);
void rx_fridge_9_msg(UINT8 data[8]);
void rx_fridge_10_msg(UINT8 data[8]);
void rx_fridge_11_msg(UINT8 data[8]);
void rx_fridge_12_msg(UINT8 data[8]);
void rx_fridge_13_msg(UINT8 data[8]);
void rx_fridge_14_msg(UINT8 data[8]);
void rx_fridge_15_msg(UINT8 data[8]);
void rx_fridge_16_msg(UINT8 data[8]);
void rx_fridge_17_msg(UINT8 data[8]);
void rx_fridge_18_msg(UINT8 data[8]);
void rx_fridge_19_msg(UINT8 data[8]);
void rx_fridge_20_msg(UINT8 data[8]);
void rx_fridge_21_msg(UINT8 data[8]); 
void rx_fridge_22_msg(UINT8 data[8]); 
void rx_fridge_23_msg(UINT8 data[8]); 
void rx_fridge_24_msg(UINT8 data[8]); 
void rx_fridge_25_msg(UINT8 data[8]); 
void rx_fridge_26_msg(UINT8 data[8]); 
void rx_fridge_27_msg(UINT8 data[8]); 
void rx_fridge_28_msg(UINT8 data[8]);
void rx_fridge_29_msg(UINT8 data[8]); 
void rx_fridge_30_msg(UINT8 data[8]); 
void rx_fridge_31_msg(UINT8 data[8]);
void rx_fridge_32_msg(UINT8 data[8]); 
void rx_fridge_33_msg(UINT8 data[8]); 
void rx_fridge_34_msg(UINT8 data[8]);  
void rx_fridge_35_msg(UINT8 data[8]);
void rx_fridge_36_msg(UINT8 data[8]);
void rx_fridge_37_msg(UINT8 data[8]); 
void rx_fridge_38_msg(UINT8 data[8]);
void rx_fridge_39_msg(UINT8 data[8]); 
void rx_fridge_40_msg(UINT8 data[8]); 

void tx_fridge_0_msg(int control);
void tx_fridge_1_msg(int control);
void tx_fridge_2_msg(int control);
void tx_fridge_3_msg(int control);
void tx_fridge_4_msg(int control);
void tx_fridge_5_msg(int control);
void tx_fridge_6_msg(int control);
void tx_fridge_7_msg(int control);
void tx_fridge_8_msg(int control);
void tx_fridge_9_msg(int control);
void tx_fridge_10_msg(int control);
void tx_fridge_11_msg(int control);
void tx_fridge_12_msg(int control);
void tx_fridge_13_msg(int control);
void tx_fridge_14_msg(int control);
void tx_fridge_15_msg(int control);
void tx_fridge_16_msg(int control);
void tx_fridge_17_msg(int control);
void tx_fridge_18_msg(int control);
void tx_fridge_19_msg(int control);
void tx_fridge_20_msg(int control);
void tx_fridge_21_msg(int control);
void tx_fridge_22_msg(int control);
void tx_fridge_23_msg(int control);
void tx_fridge_24_msg(int control);
void tx_fridge_25_msg(int control);
void tx_fridge_26_msg(int control);
void tx_fridge_27_msg(int control);
void tx_fridge_28_msg(int control);
void tx_fridge_29_msg(int control);
void tx_fridge_30_msg(int control);
void tx_fridge_31_msg(int control);
void tx_fridge_32_msg(int control);

#ifdef __cplusplus
    }
#endif

#endif  /* ndef __Fridge_H__ */
