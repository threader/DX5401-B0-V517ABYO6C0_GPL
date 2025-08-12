#ifndef _CHTTL_UDPechoPlusClient
#define _CHTTL_UDPechoPlusClient

/*max limination of array and string size */
#define UDPechoPlusClient_MAX_COMMON_LEN 128
#define UDPechoPlusClient_MAX_UDP_SIZE 1500
#define UDPechoPlusClient_MIN_UDP_SIZE 20
#define UDPechoPlusClient_MAX_WAITING_TIME 3
#define UDPechoPlusClient_MIN_PACKET_BACK 10
#define UDPechoPlusClient_MIN_PACKET_INTERVAL 100
#define UDPechoPlusClient_MAX_TIMESTAMP 99999999
#define UDPechoPlusClient_MAX_TH 200
/*status define*/
#define UDPechoPlusClient_SUCCESS 0
#define UDPechoPlusClient_ERROR_server_no_response 1
#define UDPechoPlusClient_ERROR_server_ip_incorrect 2
#define UDPechoPlusClient_ERROR_socket_open_error 3
#define UDPechoPlusClient_ERROR_statistics_error 4
#define UDPechoPlusClient_ERROR_user_networking_rate 21
#define UDPechoPlusClient_ERROR_user_networking_packet 22
#define UDPechoPlusClient_ERROR_memory_release_error 31
//============rate check/packet check===
#define BYTES_ITEM_OF_TRANSMIT 10
#define BYTES_ITEM_OF_RECEIVE 2
#define PACKETS_ITEM_OF_TRANSMIT 11
#define PACKETS_ITEM_OF_RECEIVE 3

/*max limination of array and string size */
#define SPEED_MAX_COMMON_LEN 128
#define SPEED_MAX_CACULATION_POINT 512 
#define SPEED_MAX_ETHDEV 8

#define MAX_DEV_LEN 1024
#define MAX_ITEM_LEN 128

/*inner structure begin*/
struct UDPechoPlus_header
{
   uint32_t TestGenSN;
   uint32_t TestRespSN;
   uint32_t TestRespRecvTimeStamp;
   uint32_t TestRespReplyTimeStamp;
   uint32_t TestRespReplyFailureCount; 
};

struct maxtop_buffer
{   
   uint32_t value;
   struct maxtop_buffer *next;
};

struct maxtop_Queue
{
   int number;
   struct maxtop_buffer *header;
   struct maxtop_buffer *tail;
};

struct UDPechoPlusClient_Buffer
{
   int TestGenSN;
   uint32_t SendTimeStamp;
   struct UDPechoPlusClient_Buffer *next;
};
/*inner structure end*/

/*CHTTL_UDPechoPlusClient structure begin*/
struct UDPechoPlusClient_Set
{
   int PacketTotal;
   int PacketInterval;
   int UDPsize;
   int UDPport;
   int StaticsMaxTH; 
   int RateCheck;
   int PacketCheck;     
   char SourceIPAddress[UDPechoPlusClient_MAX_COMMON_LEN]; 
   char WanDev[UDPechoPlusClient_MAX_COMMON_LEN];
};

struct UDPechoPlusClient_Queue
{
   struct UDPechoPlusClient_Buffer *header;
   struct UDPechoPlusClient_Buffer *tail;
   volatile int lock;
};

struct UDPechoPlusClient_Statics
{
/*stattistics parameters*/
    uint32_t RoundTripDelayMean;
    uint32_t RoundTripDelayMax;
    uint32_t RoundTripDelayMaxTH;
    uint32_t RoundTripDelayMin;
    uint32_t SentPathJitterMean;
    uint32_t SentPathJitterMax;
    uint32_t SentPathJitterMaxTH;  
    uint32_t ReceivePathJitterMean;
    uint32_t ReceivePathJitterMax;
    uint32_t ReceivePathJitterMaxTH;
    uint32_t RoundTripPacketLoss;
    uint32_t SentPathPacketLoss;
    uint32_t ReceivePathPacketLoss;
/*counting inner paramters*/
    uint32_t SentPathPacketExceed;
    uint32_t ReceivePathPacketExceed;
    uint32_t SucessfulEchoCnt;    
    uint32_t TestGenSN;
    uint32_t TestRespSN;  
    uint32_t TestRespReplyFailureCount;  
    uint32_t SendTimePrevious;
    uint32_t ReceiveTimePrevious;
    uint32_t ResponseTimePrevious;
    uint32_t FinishTimePrevious;    
    uint32_t RoundTripDelayMaxTop[UDPechoPlusClient_MAX_TH];
    uint32_t SentPathJitterMaxTop[UDPechoPlusClient_MAX_TH];
    uint32_t ReceivePathJitterMaxTop[UDPechoPlusClient_MAX_TH];
    struct maxtop_Queue RTDtopQueue;
    struct maxtop_Queue SJitterTopQueue;
    struct maxtop_Queue RJitterTopQueue;    
};
/*CHTTL_UDPechoPlusClient structure end */

/*CHTTL_UDPechoPlusClient API function */
int CHTTL_UDPechoPlusClient_init(struct UDPechoPlusClient_Set* clientSet, 
                                 struct UDPechoPlusClient_Queue* clientQueue,
                                 struct UDPechoPlusClient_Statics* clientStatics);
int CHTTL_UDPechoPlusClient_begin(struct UDPechoPlusClient_Set* clientSet,
                                 struct UDPechoPlusClient_Queue* clientQueue, 
                                 struct UDPechoPlusClient_Statics* clientStatics);
int CHTTL_UDPechoPlusClient_end(struct UDPechoPlusClient_Queue* clientQueue,
                                 struct UDPechoPlusClient_Statics* clientStatics);

/*CHTTL_UDPechoPlusClient API function end*/

#if defined(_UDPechoPlusClient_NON_LINUX_ETH_DEVICE)
unsigned int UDPechoPlusClient_ethernet_info(char* ether_name,int item);
#endif 

#endif
