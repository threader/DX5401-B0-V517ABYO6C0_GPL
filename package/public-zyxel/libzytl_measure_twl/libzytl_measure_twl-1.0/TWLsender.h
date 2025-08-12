
#include "TWL.h"
#define TWL_Sender_ERROR_socket_open_error  -1
#define TWL_Sender_ERROR_server_ip_incorrect -2
#define MAX_UDP_SIZE 1500

struct TWL_Sender_Config
{
   int SourcePort; 
   int DestPort;   
   int PacketSize; 
   int TTL;        
   int DSCP;       
   float Interval;   
   float TestDuration;   
   int StaticsMaxTH; 
   char SourceIP[MAX_COMMON_LEN]; /* Not implemented */
   char DestIP[MAX_COMMON_LEN];  
   int TempUse;  /*ignore internal use*/
}; 
struct TwlClient_Buffer
{
   int seq_number;
//   TWAMPTimestamp time;
   struct TwlClient_Buffer *next;
};
struct TwlClient_Queue
{
   struct TwlClient_Buffer *header;
   struct TwlClient_Buffer *tail;
   volatile int lock;
};
struct maxtop_buffer
{   
   uint32_t value;
   struct maxtop_buffer *next;
};

struct timer
{
   char TestDateTime[MAX_COMMON_LEN];
};


struct maxtop_Queue
{
   int number;
   struct maxtop_buffer *header;
   struct maxtop_buffer *tail;
};
struct TwlClient_Statics
{
/*stattistics parameters*/
    uint32_t RTTDelayMean;
    uint32_t RTTDelayMax;
    uint32_t RTTDelayMaxTH;
    uint32_t RTTDelayMin; 
    uint32_t RTTJitterMax;
    uint32_t RTTJitterMaxTH;
    uint32_t RTTJitterMean;
    uint32_t RTTPacketLoss;        
    uint32_t StoRDelayMean;
    uint32_t StoRDelayMax;
    uint32_t StoRDelayMaxTH; 
    uint32_t StoRDelayMin;       
    uint32_t StoRJitterMean;
    uint32_t StoRJitterMax;
    uint32_t StoRJitterMaxTH; 
    uint32_t StoRPacketLoss;  
    uint32_t RtoSDelayMean; 
    uint32_t RtoSDelayMax;    
    uint32_t RtoSDelayMaxTH; 
    uint32_t RtoSDelayMin;     
    uint32_t RtoSJitterMean;
    uint32_t RtoSJitterMax;
    uint32_t RtoSJitterMaxTH; 
    uint32_t RtoSPacketLoss;     

    uint32_t GenA;  /*ignore internal use*/
    uint32_t RespC; /*ignore internal use*/
    uint32_t SucessfulD;  /*ignore internal use*/
    TWAMPTimestamp GenApreviousTime; /*ignore internal use*/
    TWAMPTimestamp ReceiveBpreviousTime; /*ignore internal use*/
    TWAMPTimestamp RespCpreviousTime; /*ignore internal use*/
    TWAMPTimestamp SucessfulDpreviousTime; /*ignore internal use*/
    struct timeval SucessfulDTime;
    
    struct maxtop_Queue RTTDelayTopQueue;    /*ignore internal use*/
    struct maxtop_Queue StoRDelayTopQueue;   /*ignore internal use*/
    struct maxtop_Queue RtoSDelayTopQueue;   /*ignore internal use*/
    struct maxtop_Queue StoRJitterTopQueue;  /*ignore internal use*/
    struct maxtop_Queue RtoSJitterTopQueue;  /*ignore internal use*/
   
};


void TWL_Sender_init(struct TWL_Sender_Config *senderConfig,struct TwlClient_Queue *clientQueue,struct TwlClient_Statics *clientStatics);
int TWL_Sender_begin(struct TWL_Sender_Config *senderConfig,struct TwlClient_Queue *clientQueue,struct TwlClient_Statics *clientStatics);

