#ifndef _ESMD_H
#define _ESMD_H
#ifdef IAAAA_CUSTOMIZATION_Motorola_VIP1003
#include <time.h>
#endif

int esmdApplyAddObjectTmTask(const char *, int , int , const char *);
int esmdApplyDeleteObjectTmTask(const char *);

void updateLinkStatus(const char*);
void netDevLinkTrafficTypeHandle(const char *data);

//void updateLanLinkStatus(void);
//void updateWanLinkStatus(void);
void updateBridgeVlanCounter(const char*);
bool checkFcTableExist (const char*);
bool checkFcTableExistSrcMac (const char*);
void split(char**, char*, const char*);
void emailEventHandle(char *buf, uint8_t clientEid, uint32_t clientPid);

#ifdef ZYXEL_SFP_LINKUP_DELAYTIMES
enum {
	sfpLinkUpPrepare = 0,
	sfpLinkupDelay,
	sfpLinkUpContinue
};
#endif

#ifdef ZYXEL_SIP_DELAYTIMES 
enum {
	SipPrepare = 0,
	SipDelayStatus,
	SipContinue
};
#endif

typedef enum {
		isATM,
		isPTM,
        isXTM,
        isEth,
        isMoca,
        isGpon,
        isEpon,
		isWwan,
		isMulti,
		isCellWan,
		none
} wanLinkType;

typedef enum {
        Eth_Ethwan,
        Eth_SFP
} EthwanLinkType;

#define IFNAME_SIZE 65

//INTERNET_LED_CONTROL
#ifdef ACGK_INTERNET_LED
typedef enum{
	INTERNET_LED_FAIL = 0,
	INTERNET_LED_DATA,
	INTERNET_LED_INTERFACE
}internet_led_t;
typedef enum{
	INTERNET_LED_STATE_OFF = 0,
	INTERNET_LED_STATE_ON,
#ifdef ZYXEL_LED_ERROR_INDICATION_FOR_100M
	INTERNET_LED_STATE_100M,          
#endif	
	INTERNET_LED_STATE_FAIL,
	INTERNET_LED_STATE_DONGLE,
    INTERNET_LED_STATE_InternetDisable_MGTDisable,
    INTERNET_LED_STATE_InternetOn_MGTDisable,
    INTERNET_LED_STATE_InternetOff_MGTDisable,
    INTERNET_LED_STATE_InternetDisable_MGTOn,
    INTERNET_LED_STATE_InternetDisable_MGTOff,
	INTERNET_LED_STATE_InternetOn_MGTOn,
	INTERNET_LED_STATE_InternetOff_MGTOff,
	INTERNET_LED_STATE_InternetOn_MGTOff,
	INTERNET_LED_STATE_InternetOff_MGTOn,
	INTERNET_LED_STATE_NONE
}internet_led_state_t;
#else
typedef enum{
	INTERNET_LED_FAIL = 0,
	INTERNET_LED_DATA
}internet_led_t;

typedef enum{
	INTERNET_LED_STATE_OFF = 0,
	INTERNET_LED_STATE_ON,
#ifdef ZYXEL_LED_ERROR_INDICATION_FOR_100M
	INTERNET_LED_STATE_100M,          
#endif	
	INTERNET_LED_STATE_FAIL,
	INTERNET_LED_STATE_DONGLE,
	INTERNET_LED_STATE_NONE
}internet_led_state_t;
#endif

#ifdef IAAAA_CUSTOMIZATION_Motorola_VIP1003
#define NUM_LAN_PORT 4
typedef struct {
	char portName[16];
	time_t time;
} sPortName;

extern sPortName lanPortName[NUM_LAN_PORT];
#endif
#endif

#define JSON_OBJ_COPY(json_object) json_tokener_parse(json_object_to_json_string(json_object))

#if defined(CONFIG_ZYXEL_HOME_CYBER_SECURITY_FSECURE) || (defined(CONFIG_ZCFG_BE_MODULE_ZYXEL_FSECURE)&& !defined(ZYXEL_HOME_CYBER_SECURITY_FSECURE_CONTAINER))
/* NTP update and notify F-secure */
extern void fsc_ntp_update ( void );
#endif

extern bool wanLinkInfoInit;

#if (defined (ZYXEL_ECONET_OPERATION_MODE) && defined (YAAAB_CUSTOMIZATION)) || defined(ZYXEL_MTK_OPERATION_MODE) || defined (ZYPRJ_WX5610_B0)
extern int var_OPM; //ZYXEL_ECONET_OPERATION_MODE or ZYXEL_MTK_OPERATION_MODE Value
#define OPERTION_MODE_ROUTER 0
#define OPERTION_MODE_AP 1
//LED PING Thread
extern void ping_thread_create();
extern void * LED_PING_TEST_FUN(void *ptr);
#if defined(ZYXEL_SUPPORT_MT7981_CTB_LED_CTRL)
#ifdef ZYXEL_CTB_CUSTOMIZE_LED_BEHAVIOR_EX3320_T1
#define BLUE_INET_LED_GPIO_NUM 4
#define RED_INET_LED_GPIO_NUM 5
#define PWR_LED_GPIO_NUM 6
#define WPS_LED_GPIO_NUM 7
#define ETH_LED_GPIO_NUM 8
#define LED_2G_GPIO_NUM 34
#define LED_5G_GPIO_NUM 35
#endif
#define RED_LED_GPIO_NUM 28
#define BLUE_LED_GPIO_NUM 31
int set_gpio_mode(int gpio_num, int mode);
#endif
#endif
extern void checkFW_thread_create();

#ifdef ZYXEL_PACKAGE_RAS_BIN_BACKUP_ONBOARD
extern void checkAgentFWUpgrade_thread_create();
#endif

#ifdef CONFIG_ZYXEL_MULTI_WAN
/* New Multiple WAN operation */

#else //C0NFIG_ZYXEL_MULTI_WAN
/* Original Multiple WAN operation */
extern wanLinkType currWanLinkType;
extern wanLinkType currWanLinkType;
extern wanLinkType WANPriority;
extern EthwanLinkType currEthWanLinkType;
extern EthwanLinkType EthWANPriority;
extern wanLinkType prevXTMLinkType;
extern bool supportSFP;
extern bool isVcAutoHuntRunnig;
extern bool isVlanAutoHuntRunnig;
extern bool isAutoHuntFinished;

extern void esmd_mwan_init( void );
#endif // C0NFIG_ZYXEL_MULTI_WAN
