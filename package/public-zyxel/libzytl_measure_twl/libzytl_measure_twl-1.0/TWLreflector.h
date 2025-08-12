#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <sys/types.h>
#include <unistd.h>
#include <math.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <net/if.h>
#include <sys/ioctl.h>
#include <pthread.h>
#include "TWL.h"


#define BUFLEN 512	//Max length of buffer
#define TWL_Reflector_ERROR_socket_open_error  -1
#define MAX_UDP_SIZE 1500

struct TwlServer_Buffer
{
   char ClientIP[MAX_COMMON_LEN];
   int ClientPort;
   uint32_t Last_seq_number;
   uint32_t sender_seq_number;
   TWAMPTimestamp receive_time;
   TWAMPTimestamp sender_time;
   uint32_t FirstAccessTime;
   uint32_t LastAccessTime;
   struct TwlServer_Buffer *next;
};


struct TwlServer_Queue
{
   struct TwlServer_Buffer *header;
   struct TwlServer_Buffer *tail;
   int total;
   volatile int lock; 
};

struct TWL_Reflector_Config
{
   char TwlIP[MAX_COMMON_LEN];    /* Not implemented*/ 
   int TwlPort;  
   int TtlSec;    /* Not implemented*/ 
   char IPsec[MAX_COMMON_LEN];     /* Not implemented*/ 
   int UDPsec;    /* Not implemented*/ 
   int ClientMaxNumber;  
   int ClientMaxAccessTime; 
   int ClientTimeoutTime; 
}; 

void TWL_Reflector_init(struct TWL_Reflector_Config *reflectorConfig,struct TwlServer_Queue *serverQueue);
int TWL_Reflector_begin(struct TWL_Reflector_Config *reflectorConfig,struct TwlServer_Queue *serverQueue);
int TWL_Reflector_end(struct TWL_Reflector_Config *reflectorConfig,struct TwlServer_Queue *serverQueue);
static void SignalHandle(int sig);
