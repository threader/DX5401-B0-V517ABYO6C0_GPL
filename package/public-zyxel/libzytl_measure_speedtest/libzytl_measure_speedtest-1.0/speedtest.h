#ifndef _CHTTL_SPEED
#define _CHTTL_SPEED

/*max limination of array and string size */
#define SPEED_MAX_COMMON_LEN 128
#define SPEED_MAX_CACULATION_POINT 512 
#define SPEED_MAX_ETHDEV 8

#define SPEED_ITEM_OF_TRANSMIT 10
#define SPEED_ITEM_OF_RECEIVE 2
#define MAX_DEV_LEN 1024
#define MAX_ITEM_LEN 128
/*related parameter of check mechanism*/
#if defined(_SPEED_LOW_RESERVED)
#define SPEED_MIN_FREE_MEMORY 3096  //kbytes
#else
#define SPEED_MIN_FREE_MEMORY 4096
#endif
#define SPEED_MIN_DOWNLOAD_TRANSFER 256000
#define SPEED_MIN_UPLOAD_TRANSFER 128000
#define SPEED_VALIAD_OFFSET_POINT 3

/*status define*/
#define SPEED_STATUS_ERROR_free_memory_insufficient 11
#define SPEED_STATUS_SUCCESS 0
#define SPEED_STATUS_ERROR_server_no_response 1
#define SPEED_STATUS_ERROR_user_networking 2
#define SPEED_STATUS_ERROR_protential_error 3
#define SPEED_STATUS_ERROR_transfer_error 4
#define SPEED_STATUS_ERROR_counter_error 5

/*Report define*/
#define REPORT_STATUS_SUCCESS                         100
#define REPORT_STATUS_ERROR_SERVER_NO_RESPONSE        101
#define REPORT_STATUS_ERROR_USER_NETWORKING           102
#define REPORT_STATUS_ERROR_PROTENTIAL_ERROR          103
#define REPORT_STATUS_ERROR_TRANSFER_ERROR            104
#define REPORT_STATUS_ERROR_COUNTER_ERROR             105
#define REPORT_STATUS_ERROR_WAN_CONNECTION_ERROR      110
#define REPORT_STATUS_ERROR_FREE_MEMORY_INSUFFICIENT  111

/*CHTTL_SPEED structure */
struct speed_ether_dev
{
   int num;     
   char dev[SPEED_MAX_ETHDEV][SPEED_MAX_COMMON_LEN];
   char transfer_dev[SPEED_MAX_COMMON_LEN];
   int download_test_point;
   int upload_test_point;
   int test_slot_time; 
   float downlink_rate;       
   float uplink_rate;
   float downlink_raw[SPEED_MAX_ETHDEV][SPEED_MAX_CACULATION_POINT];
   float uplink_raw[SPEED_MAX_ETHDEV][SPEED_MAX_CACULATION_POINT];
   int rate_check;      
};
struct speed_ftp_set
{
   char url[SPEED_MAX_COMMON_LEN];
   char username[SPEED_MAX_COMMON_LEN];
   char password[SPEED_MAX_COMMON_LEN];
   int  download_session;
   char download_remote_file[SPEED_MAX_COMMON_LEN];
   int  upload_session;
   char upload_remote_path[SPEED_MAX_COMMON_LEN];
   char upload_file_size[SPEED_MAX_COMMON_LEN];
};
/*CHTTL_SPEED API function */
int CHTTL_SPEED_init(struct speed_ether_dev *etherDev,struct speed_ftp_set *ftpSet);
int CHTTL_SPEED_begin();
int CHTTL_SPEED_download_speed_test(struct speed_ether_dev *etherDev,struct speed_ftp_set *ftpSet);
int CHTTL_SPEED_upload_speed_test(struct speed_ether_dev *etherDev,struct speed_ftp_set *ftpSet,char *test_file);
int CHTTL_SPEED_end();

#if defined(_SPEED_NON_LINUX_ETH_DEVICE)
float SPEED_ethernet_bytes(char* ether_name,int item);
#endif 

#endif
