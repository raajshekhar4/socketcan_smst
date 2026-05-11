#ifndef CANDEV_H
#define CANDEV_H

#include <netlink/netlink.h>
#include <netlink/route/link.h>
#include <iostream>
#include <cstring>
#include <cstdio>
#include <cstdlib>
#include <cerrno>
#include <unistd.h>
#include <sys/ioctl.h>
#include <net/if.h>
#include <linux/can.h>
#include <condition_variable>
#include <linux/can/raw.h>
#include <thread>
#include <atomic>
#include <mutex>
#include <list>
#include <queue>
#include "epos_def.h"

#define CAN_RX_BUFFER_SIZE 64
#define CAN_TX_BUFFER_SIZE 64


typedef struct{
  uint8_t data1;
  uint8_t data2;
  uint8_t data3;
  uint8_t data4;
  uint8_t data5;
  uint8_t data6;
  uint8_t data7;
  uint8_t data8;
}candata;




class CANDev {
   private:
   long socket_fd;
    int ret;
    candata can_data;
    struct sockaddr_can addr;
    struct ifreq ifr;
    static int number_of_epos; 
    std::string interface_name;
    std::thread receiver_thread;
    std::queue<can_frame> message_queue;
    std::mutex queue_mutex;
    std::condition_variable queue_cv;

    std::thread can_rx_thread;
    std::thread can_rx_buffer;
    std::atomic<bool> keep_receiving{true};

 public:

    CANDev();
    ~CANDev();

    std::queue<struct can_frame> rxBuffer;
    std::queue<struct can_frame> txBuffer;

    std::mutex rxMutex, txMutex;
    bool isCanInterfaceUp(const std::string& ifname);
    int canConfig(const std::string& interface_name);
    int sockConn();

    bool sendMessage(uint32_t can_id, const uint8_t* data, uint8_t length);
    bool receiveMessage(uint32_t& can_id, uint8_t* data, uint8_t& length);

    void node_uploadtolist(int nodeId);    
    void showlist();
    void cansetmsg(u_int32_t ID, u_int32_t low, u_int32_t high,int sdo_op);
    int cantransmit(can_frame frame,int sdo_op);
    void msgdisplay(CanRxMsg RxMessage);  
    void can_receive(CanRxMsg *rx_msg);
   
    void receiveLoop();
    void canmessage_manage(can_frame frame);
    void startReceiving() ;


    void receivecanmsg_manage(CanRxMsg frame);
};

#endif // CANDEVICE_H