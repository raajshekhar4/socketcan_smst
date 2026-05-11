

#include "candev.h"



CANDev::CANDev()  {

}

CANDev::~CANDev() { 
    close(socket_fd);
   
}

bool CANDev::isCanInterfaceUp(const std::string& ifname) {
    int sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock < 0) {
        std::cerr << "Unable to create socket." << std::endl;
        return false;
    }

    struct ifreq ifr;
    std::strncpy(ifr.ifr_name, ifname.c_str(), IFNAMSIZ);

    if (ioctl(sock, SIOCGIFFLAGS, &ifr) < 0) {
        std::cerr << "Unable to get interface flags for " << ifname << "." << std::endl;
        close(sock);
        return false;
    }

    close(sock);
    return (ifr.ifr_flags & IFF_UP) != 0;
}




int CANDev::canConfig(const std::string& interface_name){

 struct can_frame frame;
  std::string  temp;
  int sock_fd;
   this->interface_name = interface_name;

  if (!isCanInterfaceUp(interface_name)) {

        memset(&frame, 0, sizeof(struct can_frame));

    temp.clear();
    temp.append("sudo -S ifconfig ");
    temp.append(interface_name);
    temp.append(" down");
    if(system(temp.c_str()) != 0){
        return 0;
    }

    temp.clear();
    temp.append("sudo -S ip link set ");
    temp.append(interface_name);
    temp.append(" type can bitrate 1000000");
    if(system(temp.c_str()) != 0){
        return 0;
    }
    

//ip link set can0 txqueuelen 1000

    temp.clear();
    temp.append("sudo -S ifconfig ");
    temp.append(interface_name);
    temp.append(" up");

  
    if(system(temp.c_str()) != 0){
        return 0;
    }

  }
  
        // Create a socket
    if ((sock_fd = socket(PF_CAN, SOCK_RAW, CAN_RAW)) < 0) {
        perror("Socket");
        exit(EXIT_FAILURE);
    }
    this-> socket_fd = sock_fd;

    // Specify the CAN interface
    strcpy(ifr.ifr_name, interface_name.c_str());
    ioctl(this->socket_fd, SIOCGIFINDEX, &ifr);

    if(CAN_CONSOLE){
    std::cout<<"This is a socket can transmit demo program ,can0 with 1Mbps baud rate\n"<<std::endl;
    std::cout<<"can configured"<<std::endl;
    }


}

int CANDev::sockConn(){

    //     // Bind the socket to the CAN interface
    addr.can_family = AF_CAN;
    addr.can_ifindex = ifr.ifr_ifindex;


    if (bind(this->socket_fd, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        perror("Bind");
        close(this->socket_fd);
        exit(EXIT_FAILURE);
    }
    if(CAN_CONSOLE){
       
    std::cout<<"socket connected and bind configured"<<std::endl;
     }

  
}

bool CANDev::sendMessage(uint32_t can_id, const uint8_t* data, uint8_t length) {
    struct can_frame frame;
    frame.can_id = can_id;
    frame.can_dlc = length;
           memcpy(frame.data, data, length);

    if (write(socket_fd, &frame, sizeof(struct can_frame)) != sizeof(struct can_frame)) {
        perror("Write");
        return false;
    }
    return true;
}


void CANDev::can_receive(CanRxMsg *rx_msg) {
    struct can_frame frame{};
    struct pollfd fds{};
    fds.fd = socket_fd;
    fds.events = POLLIN;

    int ret = poll(&fds, 1, 1000); // 1 second timeout

    if (ret < 0) {
        perror("Poll failed");
        return;
    } else if (ret == 0) {
        // Timeout occurred, no data to read
        std::cerr << "Poll timeout: No data received" << std::endl;
        return;
    }

    if (fds.revents & POLLIN) {
        ssize_t nbytes = read(socket_fd, &frame, sizeof(struct can_frame));
        if (nbytes < 0) {
            if (errno != EAGAIN && errno != EWOULDBLOCK) {
                perror("Read failed");
            }
            return; // Non-blocking read failed
        } else if (nbytes < sizeof(struct can_frame)) {
            std::cerr << "Incomplete CAN frame received" << std::endl;
            return;
        } else {
            // Successfully read CAN frame
            rx_msg->head.StdId = frame.can_id;
            rx_msg->head.DLC = frame.can_dlc;
            memcpy(rx_msg->Data, frame.data, frame.can_dlc);

            // Print the received message if required
            if (CAN_CONSOLE) {
                std::cout << "Received frame: can_id=0x" << std::hex << frame.can_id
                          << ", can_dlc=" << std::dec << static_cast<int>(frame.can_dlc)
                          << ", data=[";
                for (int i = 0; i < frame.can_dlc; ++i) {
                    std::cout << "0x" << std::hex << static_cast<int>(frame.data[i])
                              << (i < frame.can_dlc - 1 ? ", " : "");
                }
                std::cout << "]" << std::endl;
            }
        }
    }
}


void CANDev::cansetmsg(uint32_t ID, uint32_t low, uint32_t high, int sdo_op){

    
    uint32_t tmp;
    uint8_t mail;
    int i;
    can_frame temp_frame;
    //low = 0x0EFEFABCD;
    //high = 0x0ABCDEFAD;
    temp_frame.can_id = ID;
    temp_frame.can_dlc = 8;


    this->cantransmit(temp_frame,sdo_op);
}


int CANDev::cantransmit(can_frame frame,int sdo_op){

    CanTxMsg msg;

        if(CAN_CONSOLE){
            std::cout << "Transmit frame: can_id=0x" << std::hex << frame.can_id
                            << ", can_dlc=" << std::dec << static_cast<int>(frame.can_dlc)
                            << ", data=[";
                    for (int i = 0; i < frame.can_dlc; ++i) {
                        std::cout << "0x" << std::hex << static_cast<int>(frame.data[i]) << (i < frame.can_dlc - 1 ? ", " : "");
                    }
                    std::cout << "]" ;
      
            if(sdo_op == SDO_WRITE){
                std::cout <<" SDO_WR"<<std::endl;
            }else if(sdo_op == SDO_READ){
                std::cout <<" SDO_RD"<<std::endl;
            }
        }

    if (this->sendMessage(frame.can_id,frame.data,frame.can_dlc)) {
        if(CAN_CONSOLE){
            std::cout << "Message sent successfully." << std::endl;
        }
    } else {
        std::cerr << "Failed to send message." << std::endl;
    }
}

 
/************打印CAN帧********************/
void CANDev::msgdisplay(CanRxMsg RxMessage){
     
    std::cout << "Received frame: can_id=0x" << std::hex << RxMessage.head.StdId
              << ", can_dlc=" << std::dec << static_cast<int>(RxMessage.head.DLC)
              << ", data=[";
    for (int i = 0; i < RxMessage.head.DLC; ++i) {
        std::cout << "0x" << std::hex << static_cast<int>(RxMessage.Data[i]) << (i < RxMessage.head.DLC - 1 ? ", " : "");
        }
    std::cout << "]" << std::endl;
}


// Function to send a CAN message





void CANDev::receiveLoop() {
    CanRxMsg msg;
    struct pollfd fds{};
    fds.fd = socket_fd;
    fds.events = POLLIN;


      while (keep_receiving) {
            int ret = poll(&fds, 1, 1000); // 1-second timeout

            if (ret < 0) {
                perror("Poll failed");
                break;
            } else if (ret == 0) {
                // Timeout occurred, no data to read
                continue;
            }

            if (fds.revents & POLLIN) {
                struct can_frame frame{};
                ssize_t nbytes = read(socket_fd, &frame, sizeof(struct can_frame));
                if (nbytes < 0) {
                    if (errno != EAGAIN && errno != EWOULDBLOCK) {
                        perror("Read failed");
                    }
                    continue;
                } else if (nbytes < sizeof(struct can_frame)) {
                    std::cerr << "Incomplete CAN frame received" << std::endl;
                    continue;
                }
                
                // Push the received frame into the queue
                {
                    std::lock_guard<std::mutex> lock(queue_mutex);
                  //  std::cout<<"getframe  ";
                    //message_queue.push(frame);
            
                      msg.head.StdId = frame.can_id;
                      msg.head.DLC = frame.can_dlc;
                      msg.Data[0] = frame.data[0];
                      msg.Data[1] = frame.data[1];
                      msg.Data[2] = frame.data[2];
                      msg.Data[3] = frame.data[3];
                      msg.Data[4] = frame.data[4];
                      msg.Data[5] = frame.data[5];
                      msg.Data[6] = frame.data[6];
                      msg.Data[7] = frame.data[7];

                    receivecanmsg_manage(msg);
                }
                queue_cv.notify_one();
            }
        }
    }

void CANDev::receivecanmsg_manage(CanRxMsg frame){

    uint16_t temp = frame.head.StdId&0x000f;                               
    int targetNodeId = temp;
    int can_id =frame.head.StdId&0x0ff0;

}