/*This is a socket CAN transmiter test programmer*/
#include <iostream>
#include <yaml-cpp/yaml.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <net/if.h>
#include <signal.h>

#include <sys/ioctl.h>
#include <sys/socket.h>
#include <linux/can.h>
#include <linux/can/raw.h>
#include <string>
#include "candev.h" 
#include "canutils.h"




#define CAN_EFF_FLAG 0x80000000U
#define CAN_RTR_FLAG 0x40000000U
#define CAN_ERR_FLAG 0x20000000U 

#define WCS   0x22U
#define RCS   0x40U





static int task_1ms_counter = 0;
static int task_10ms_counter = 0;
static int task_200ms_counter = 0;
static int task_1s_counter = 0;
static int task_5s_counter = 0;
static int task_15s_counter = 0;


CANDev *canptr;
CANDev canDevice;
can_frame sync_frame;
bool init_flag = false;


int socket_can1;
struct sockaddr_can addr1;
struct ifreq ifr1;


void task_1ms(void) ;
void task_10ms(void) ;


//struct can_frame frame;

unsigned char  find_can(const int port)
{
 char buf[128]={0};
 sprintf(buf,"/sys/class/net/can%d/can_bittiming/bitrate",port);
 return((access(buf,0)==0));
}

// }
bool sendMessage(uint32_t can_id, const uint8_t* data, uint8_t length) {
    struct can_frame frame;
    frame.can_id = can_id;
    frame.can_dlc = length;
           memcpy(frame.data, data, length);

    if (write(socket_can1, &frame, sizeof(struct can_frame)) != sizeof(struct can_frame)) {
        perror("Write");
        return false;
    }
    return true;
}


void can_setmsg(uint8_t *data,uint8_t d1,uint8_t d2, uint8_t d3,uint8_t d4,
                                 uint8_t d5,uint8_t d6,uint8_t d7,uint8_t d8);
                                 




//this->main_thrd = std::thread(&main_sys::main_thread, this);

int main(int argc, char* argv[]){
        int i = 0;
        int ret;
    
 
    if (argc != 2) {
        std::cerr << "Usage: " << argv[0] << " <path to config.yaml>" << std::endl;
        return 1; // Return with an error code
    }

    std::string yamlFilePath = argv[1];
    

    
    while(1){
		std::this_thread::sleep_for(std::chrono::milliseconds(1));
        task_1ms();       
	}

    return(0);
    
}






void task_1ms(void) {
    uint8_t SYNC_data[8] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}; 
    switch(task_1ms_counter) {
    case 0:
        // if(nmt_status == MAIN_FSM_ACTIVATE){
        //     sync_frame.can_id = 0x080;         // CAN ID 0x80
        //     sync_frame.can_dlc = 8;           // Data length code: 1 byte    
        //     canDevice.sendMessage( sync_frame.can_id,SYNC_data,8);
        // }
      //  std::cout<<"nmt_status"<<nmt_status<<std::endl;
        task_1ms_counter++;
        break;
    case 1:
 
        task_1ms_counter++;
        break;
    case 2:

        task_1ms_counter++;
        break;
    case 3:
        
        task_1ms_counter++;
        break;
    case 4:
        
        task_1ms_counter++;
        break;
    case 5:
	//	GetCpldSignals();
        task_1ms_counter++;
        break;
    case 6:
       // parse_rcv_msg();
        task_1ms_counter++;
        break;
    case 7:

        task_1ms_counter++;
        break;
    case 8:

        task_1ms_counter++;
        break;
    case 9:
        task_10ms();
        task_1ms_counter = 0;
        break;
    default:
        task_1ms_counter = 0;
        break;
    }
}

/**
 * Funzione chiamata @ 10ms
 */
void task_10ms(void) {

    static uint16_t send_can_msg = 0;
    uint16_t max_send_can_msg = 3;


	switch (task_10ms_counter) {
	case 0:
        //GpioDataRegs.GPATOGGLE.bit.GPIO20 = 1;

       // ResetCANBusOff();

	    switch (send_can_msg) {
            case 0:
             //   can_tx_gui();
                break;
            case 1:
            	//can_tx_system();
                break;
            case 2:
            	//can_tx_hmi_msg_0();
                break;
            case 3:
                //Can_Tx_Hmi_Msg_Period();   //RV HMI Wurt
                break;
            case 4:
                //can_tx_gui_parameters();
                break;

            default:
                break;
        }
	    send_can_msg++;
	    if(send_can_msg > max_send_can_msg){
	        send_can_msg = 0;
	    }
		task_10ms_counter++;
		break;
	case 1:

		task_10ms_counter++;
		break;
	case 2:

		task_10ms_counter++;
		break;
	case 3:
        
		task_10ms_counter++;
		break;
	case 4:

		task_10ms_counter++;
		break;
	case 5:

		task_10ms_counter++;
		break;
	case 6:

		task_10ms_counter++;
		break;
	case 7:
    
		task_10ms_counter++;
		break;
	case 8:

		task_10ms_counter++;
		break;
	case 9:
   

		task_10ms_counter = 0;
		break;

	default:
		task_10ms_counter = 0;
		break;
	}
}

