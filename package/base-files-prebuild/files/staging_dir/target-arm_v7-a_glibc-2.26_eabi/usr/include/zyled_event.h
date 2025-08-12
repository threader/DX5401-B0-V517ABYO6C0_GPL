/*
 * led event message  
 */
typedef enum
{
	ZY_LED_MSG_RESET = 1,
	ZY_LED_MSG_FW_UPGRADE,
	ZY_LED_MSG_MESH,
	ZY_LED_MSG_WPS,
    ZY_LED_MSG_WLAN_2G,
    ZY_LED_MSG_WLAN_5G,
	ZY_LED_MSG_INTERNET,
	ZY_LED_MSG_ETH_LAN,
    ZY_LED_MSG_CFG_ENABLE     //9
}zy_led_event;

typedef enum
{
    ZY_LED_MESH_PAIR = 1,
    ZY_LED_MESH_SUCC,
    ZY_LED_MESH_FAIL
}zy_mesh_wps_st;

#define LED_ON      0x1
#define LED_OFF     0x2
#define LED_BLINK   0x3

#define RECV_MASK               0xFF 
#define PAYLOAD_EVENT_MASK      0xF0
#define PAYLOAD_ACTION_MASK     0xF
#define WLAN_2G                 0x4
#define WLAN_5G                 0x8

#define MESH_START              0x00
#define MESH_SUC                0x01
#define MESH_FIR                0x02

#define WPS_START               0x01

/* evnet format: ZYXEL_LED_{event_type}_{action} */
#define ZYXEL_LED_RSET_BLINK            ZCFG_NO_WAIT_REPLY | 0x13  /* (ZY_LED_MSG_RESET << 4) | LED_BLINK     0x80000013 */
#define ZYXEL_LED_FW_UPGRADE            ZCFG_NO_WAIT_REPLY | 0x20  /* (ZY_LED_MSG_FW_UPGRADE << 4)            0x80000020 */
/* evnet format: ZYXEL_LED_{event_type}_{state} */
#define ZYXEL_LED_MESH_PAIR             ZCFG_NO_WAIT_REPLY | 0x30  /* (ZY_LED_MSG_MESH << 4 )                 0x80000030 */
#define ZYXEL_LED_MESH_SUCC             ZCFG_NO_WAIT_REPLY | 0x31  /* (ZY_LED_MSG_MESH << 4 ) |  MESH_SUC     0x80000031 */
#define ZYXEL_LED_MESH_FAIL             ZCFG_NO_WAIT_REPLY | 0x32  /* (ZY_LED_MSG_MESH << 4 ) |  MESH_FIR     0x80000032 */
/* event format: ZYXEL_LED_{wps_type}_{action}*/
#define ZYXEL_LED_WPS_PAIR              ZCFG_NO_WAIT_REPLY | 0x41  /* (ZY_LED_MSG_WPS << 4 )  |  MESH_SUC     0x80000041 */
//#define ZYXEL_LED_WPS_FINL            ZCFG_NO_WAIT_REPLY |(ZY_LED_MSG_WPS << 4 )  |  MESH_FIR     /* 0x42 */
/* event format: ZYXEL_LED_{2.4g}_{action}*/
#define ZYXEL_LED_2G_ON                 ZCFG_NO_WAIT_REPLY | 0x51  /* (ZY_LED_MSG_WLAN_2G << 4 ) | LED_ON     0x80000051*/
#define ZYXEL_LED_2G_OFF                ZCFG_NO_WAIT_REPLY | 0x52  /* (ZY_LED_MSG_WLAN_2G << 4 ) | LED_OFF    0x80000052*/
/* event format: ZYXEL_LED_{5g}_{action}*/
#define ZYXEL_LED_5G_ON                 ZCFG_NO_WAIT_REPLY | 0x61  /* (ZY_LED_MSG_WLAN_5G << 4 ) | LED_ON     0x80000061*/ 
#define ZYXEL_LED_5G_OFF                ZCFG_NO_WAIT_REPLY | 0x62  /* (ZY_LED_MSG_WLAN_5G << 4 ) | LED_OFF    0x80000062*/
/* event format: ZYXEL_LED_INTERNET_{action}*/
#define ZYXEL_LED_INTERNET_ON           ZCFG_NO_WAIT_REPLY | 0x71  /* (ZY_LED_MSG_INTERNET << 4 ) | LED_ON    0x80000071 */
#define ZYXEL_LED_INTERNET_OFF          ZCFG_NO_WAIT_REPLY | 0x72  /* (ZY_LED_MSG_INTERNET << 4 ) | LED_OFF   0x80000072 */
/* event format: ZYXEL_LED_ETH_{port_action}*/
#define ZYXEL_LED_ETH_ON                ZCFG_NO_WAIT_REPLY | 0x81  /* (ZY_LED_MSG_ETH_LAN << 4 ) | LED_ON     0x80000081 */
#define ZYXEL_LED_ETH_OFF               ZCFG_NO_WAIT_REPLY | 0x82  /* (ZY_LED_MSG_ETH_LAN << 4 ) | LED_OFF    0x80000082 */
/* event format: ZYXEL_LED_CFG_ENABLE_{on/off}*/
#define ZYXEL_LED_CFG_ENABLE_ON         ZCFG_NO_WAIT_REPLY | 0x91  /* (ZY_LED_MSG_CFG_ENABLE << 4 ) | LED_ON    0x80000091 */
#define ZYXEL_LED_CFG_ENABLE_OFF        ZCFG_NO_WAIT_REPLY | 0x92  /* (ZY_LED_MSG_CFG_ENABLE << 4 ) | LED_OFF   0x80000092 */


/* add new led action on above */

