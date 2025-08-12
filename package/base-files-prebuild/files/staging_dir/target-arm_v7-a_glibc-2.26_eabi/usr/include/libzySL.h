#ifndef __LIB_ZY_SL_H__
#define __LIB_ZY_SL_H__

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <unistd.h>
#include <stdbool.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <sys/un.h>
#include <fcntl.h>
#include <errno.h>
#include "zos_api.h"

/*========*/
/*  Port  */
/*========*/
#define ZY_SL_MSG_PORT            49999
#define MAP_CONTROLLER_MSG_PORT   49998
#define ZY_SL_CLI_PORT            49997

// Sned event to driver mesh deamon to reduce trigger command
#define ZY_SL_EVT_PORT            49996
#define MAP_CONTROLLER_EVT_PORT   49995

extern int DEBUG;
struct zySL_mesh_interface_ctrl
{
  int s;
  struct sockaddr_un local;
  struct sockaddr_un dest;
};

#define MSGSTR(Msgtpye) ({char *str;switch (Msgtpye){\
    case MESSAGE_TOPOLOGY_RESP: str = S_MESSAGE_TOPOLOGY_RESP; break;\
    case MESSAGE_LINK_METRIC_RESP: str = S_MESSAGE_LINK_METRIC_RESP; break;\
    case MESSAGE_AP_CAP_RPT: str = S_MESSAGE_AP_CAP_RPT; break;\
    case MESSAGE_CLIENT_CAP_RPT: str = S_MESSAGE_CLIENT_CAP_RPT; break;\
    case MESSAGE_AP_METRIC_RESP: str = S_MESSAGE_AP_METRIC_RESP; break;\
    case MESSAGE_ASSOC_STA_LINK_METRIC_RESP: str = S_MESSAGE_ASSOC_STA_LINK_METRIC_RESP; break;\
    case MESSAGE_UNASSOC_STA_LINK_METRIC_RESP: str = S_MESSAGE_UNASSOC_STA_LINK_METRIC_RESP; break;\
    case MESSAGE_BEACON_METRIC_RESP: str = S_MESSAGE_BEACON_METRIC_RESP; break;\
    case MESSAGE_CLINET_STEERING_BTM_RPT: str = S_MESSAGE_CLINET_STEERING_BTM_RPT; break;\
    case MESSAGE_OPERATING_CHANNEL_RPT: str = S_MESSAGE_OPERATING_CHANNEL_RPT; break;\
	case MESSAGE_CHANNEL_PREFERENCE_RPT:str = S_MESSAGE_CHANNEL_PREFERENCE_RPT; break;\
    case MESSAGE_BACKHAUL_STEERING_RESP: str = S_MESSAGE_BACKHAUL_STEERING_RESP; break;\
    case MESSAGE_ZYSL_CLI: str = S_MESSAGE_ZYSL_CLI; break;\
    case MESSAGE_ZYSL_CLI_DATA: str = S_MESSAGE_ZYSL_CLI_DATA; break;\
    case MESSAGE_STA_PROBREQ: str = S_MESSAGE_STA_PROBREQ; break;\
    default: str = "Unknow Msg"; break;\
  };str;})

#if !defined(MAX_DEVICE)
#define MAX_DEVICE              5
#endif

#if (MAX_RADIO_PER_DEVICE == 0)
#undef MAX_RADIO_PER_DEVICE
#if !defined(MAX_RADIO_PER_DEVICE) && defined(TOTAL_INTERFACE_6G)
#define MAX_RADIO_PER_DEVICE 3
#else
#define MAX_RADIO_PER_DEVICE 2
#endif
#endif
#if (MAX_BSS_PER_DEVICE == 0)
#undef MAX_BSS_PER_DEVICE
#define MAX_BSS_PER_DEVICE      15
#endif
#if (MAX_CLIENT_PER_DEVICE == 0)
#undef MAX_CLIENT_PER_DEVICE
#define MAX_CLIENT_PER_DEVICE   128
#endif

#define ZYSL_I5_MSG_LENGTH    10240 //includes all of tlv of one ieee1905 messgae for zySL_Msg_parser
#if defined (ZYSL_MULTI_STA_AIR_MONITOR)
#define ROUTINE_JOB_PERIOD       4//(sec)
#else
#define ROUTINE_JOB_PERIOD       5//(sec)
#endif
#ifndef ZY_WIFI_CHIP_ECONET
#define WBD_AP_METRIC_RESP_PERIOD 10
#endif
#define MAC_ADDR_LEN              6
#define MAX_BSS_PER_RADIO         6
#define MAX_STA_PER_BSS          64 //need to verify, used for AssocStaInfo_t & UnAssocStaInfo_t
#define zyMAX_LINK_NUM            4
#define EVT_BUF_LENGTH          254
#define EVT_MAX_LENGTH       (EVT_BUF_LENGTH+2)
#define BUFFER_LENGTH         32760
#define SOCKET_MAX_LENGTH    (BUFFER_LENGTH+2)
#define MAX_SSID_LENGHT      (32+1)
#define MEDIA_TYPE_LEN            2
#define VENDOR_OUI_LEN            3
#define MAX_UNASSOC_STA_NUM 16

#if 1 //for broadcom event
#define DOT11_MGMT_HDR_LEN       24   /* d11 management header length */
#define BCM_MSG_IFNAME_MAX    16  /* max length of interface name */
#define WL_CHANSPEC_BAND_MASK   0xc000
#define WL_CHANSPEC_BAND_2G   0x0000
#endif

#define tlv_LinkMetricTxOverhead_len          12
#define tlv_LinkMetricTxPerLink_len           29
#define tlv_BTMReport_min_len                 13
#define tlv_BeaconMetricsResp_min_len          8
#define tlv_BeaconReportElement_min_len       13  //zyxel only
#define tlv_TopologyResponseMDID_len           9  //zyxel only
#define tlv_APHECapabilities_min_len           9


/*CAC Capabilities TLV*/
#define MAX_CHANNEL_NUM_PER_OPCLASS     20 
#define MAX_OP_CLASS_NUM_PER_CAC_METHOD 11
#define MAC_CAC_METHOD_NUM_PER_RADIO    4

/* from Channel Scan Capabilities*/
#define MAX_OP_CLASS_NUM_PER_RADIO_PER_CHANNEL_SCAN_CAP 6

/* from AP Radio Basic  Capabilities*/

#define MAX_OP_CLASS_NUM_PER_RADIO 16

/* from Device Inventory */

#define STRLEN_IN_DEVICE_INVENTORY 64+1

/*CAC Status TLV*/
#define MAX_OP_CLASS_CHANNEL_PAIRS_FOR_CAC 68
#define MAX_OP_CLASS_CHANNEL_PAIRS_FOR_CAC_NON_ALLOWED 52








//Message type
#define MESSAGE_TOPOLOGY_RESP                 0x0003
#define MESSAGE_LINK_METRIC_RESP              0x0006
#define MESSAGE_AP_CAP_RPT                    0x8002
#define MESSAGE_CHANNEL_PREFERENCE_RPT        0x8005
#define MESSAGE_OPERATING_CHANNEL_RPT         0x8008
#define MESSAGE_CLIENT_CAP_RPT                0x800A
#define MESSAGE_AP_METRIC_RESP                0x800C
#define MESSAGE_ASSOC_STA_LINK_METRIC_RESP    0x800E
#define MESSAGE_UNASSOC_STA_LINK_METRIC_RESP  0x8010
#define MESSAGE_BEACON_METRIC_RESP            0x8012
#define MESSAGE_CLINET_STEERING_BTM_RPT       0x8015
#define MESSAGE_BACKHAUL_STEERING_RESP        0x801A
#define MESSAGE_ZYSL_CLI                      0xDEB6
#define MESSAGE_ZYSL_CLI_DATA                 0xDEB7

#define MESSAGE_80211_BASE                    0x0040 // zyxel only
#define MESSAGE_STA_PROBREQ                   (MESSAGE_80211_BASE + 0x0004)

#ifdef ZYXEL_WIFI_DATAELEMENT
#define MESSAGE_BYPASS_1905MSG                0xDEB9
#endif

#define S_MESSAGE_TOPOLOGY_RESP                 "Topology Response"
#define S_MESSAGE_LINK_METRIC_RESP              "Link Metric Response"
#define S_MESSAGE_AP_CAP_RPT                    "Ap Capability Report"
#define S_MESSAGE_CLIENT_CAP_RPT                "Client Capability Report"
#define S_MESSAGE_AP_METRIC_RESP                "Ap Metrics Response"
#define S_MESSAGE_ASSOC_STA_LINK_METRIC_RESP    "Associated Sta Link Metric Response"
#define S_MESSAGE_UNASSOC_STA_LINK_METRIC_RESP  "Unassociated Sta Link Metric Response"
#define S_MESSAGE_BEACON_METRIC_RESP            "Beacon Metric Response"
#define S_MESSAGE_CLINET_STEERING_BTM_RPT       "Client Steering BTM Report"
#define S_MESSAGE_OPERATING_CHANNEL_RPT         "Operating Channel Report"
#define S_MESSAGE_CHANNEL_PREFERENCE_RPT        "Channel Preference Report"
#define S_MESSAGE_ZYSL_CLI                      "Zyxel Steering Logic CLI"
#define S_MESSAGE_ZYSL_CLI_DATA                 "Zyxel Steering Logic Data"
#define S_MESSAGE_BACKHAUL_STEERING_RESP        "Backhaul Steering Response"
#define S_MESSAGE_STA_PROBREQ                   "Station Probe Request"
//TLV type
#define MSG_END_TLV               0x00
#define DEVICE_INFO_TLV           0x03
#define LINK_METRIC_TX_TLV        0x09
#define AP_OPER_BSS_TLV           0x83
#define AP_RADIOBASICCAP_TLV      0x85
#define AP_HTCAP_TLV              0x86
#define AP_VHTCAP_TLV             0x87
#define AP_HECAP_TLV              0x88
#define OPERATE_CHAN_TLV          0x8F
#define CLIENT_INFO_TLV           0x90
#define CLIENT_CAP_RPT_TLV        0x91
#define AP_MTRX_TLV               0x94
#define ASSOC_STA_LINKMTRX_TLV    0x96
#define UNASSOC_STA_LINKMTRX_TLV  0x98
#define BCN_MTRX_RESP_TLV         0x9A
#define STEERING_BTM_RPT_TLV      0x9C
#define BH_STEERING_RESP_TLV      0x9F
#define VENDOR_SPECIFIC_TLV       0x0B
#define AP_WIFI6CAP_TLV           0xAA
#define AP_CAP_TLV                0xA1
#define ZY_MDID_TLV               0xC0
#define ASSOC_STA_TRAFFIC_STATS_TLV   0xA2
#define CAC_STATUS_REPORT_TLV     0xB1
#define CHANNEL_PREFERENCE_TLV    0x8B
#define CHANNEL_SCAN_CAP_TLV      0xA5
#define METRIC_COLLECTION_INTERVAL_TLV 0xC5
#define RADIO_METRICS_TLV         0xC6
#define AP_EXTENDED_METRICS_TLV   0xC7
#define ASSOC_STA_EXTENDED_LINKMETRX_TLV 0xC8
#define CAC_CAP_TLV               0xB2
#define P2_AP_CAP_TLV             0xB4
#define DEVICE_INVENTORY_TLV      0xD4
#define IEEE1905_SECURITY_LAYER_CAP_TLV      0xA9


//CLI
#define ZY_MAX_CTRL_STA_NUM       25
#define ZYSLCLI_TOPDB                     0x01
#define ZYSLCLI_RELOAD                    0x02
#define ZYSLCLI_STEER_RECORD              0x03
#define ZYSLCLI_CLIENTDB                  0x04
#define ZYSLCLI_ALLDB                     0x05
#define ZYSLCLI_MONI                      0x06
#define ZYSLCLI_BSSLIST                   0x07
#define ZYSLCLI_STEERING                  0x08
#define ZYSLCLI_CLIENTASSOCCTRL_CURRENT   0x09
#define ZYSLCLI_CLIENTASSOCCTRL_OTHER     0x0A

/*
 * Scan through the tlvs, searching for the requested "type"
 * return  0 : found
 *        -1 : found type, could not extract value
 *        -2 : not found
 */

#define TLV_FOUND               0
#define TLV_FOUND_BUT_NO_VALUE -1
#define TLV_NOT_FOUND          -2

/*Capbility Flag*/
#define HE_MAX_MCS_11   0x0002
#define HE_MAX_MCS_9    0x0001
#define HE_MAX_MCS_7    0x0000
#define VHT_MAX_MCS_9   0x0002
#define VHT_MAX_MCS_8   0x0001
#define VHT_MAX_MCS_7   0x0000

#define dot11be 0x08
#define dot11ax 0x04
#define dot11ac 0x02
#define dot11n  0x01
/*HE capability*/
#define AP_HECAP_FLAG_160MHZ      0x00000001
#define AP_HECAP_FLAG_80P80MHZ    0x00000002

#define ZyVendSpecOui     "\xFC\xF5\x28"

/* Evt type */
#define ZYSL_EVT_UNASSOC_STA_QRY  0x0001

typedef unsigned short uint16;
typedef unsigned int uint32;
typedef unsigned char uint8;
typedef unsigned int uint32;
typedef signed int int32;
/*========================*/
/*  Msg Struct for parsing*/
/*========================*/
typedef struct libzySL_evt_s{
  unsigned short evt_type;
  char buffer[EVT_BUF_LENGTH];
} __attribute__((__packed__)) libzySL_evt_t;

typedef struct libzySL_msg_s{
  unsigned short Msg_type;
  char buffer[BUFFER_LENGTH];
} __attribute__((__packed__)) libzySL_msg_t;

typedef struct tlv_s{
  unsigned char type;
  unsigned short length;
} __attribute__((__packed__)) zytlv_t; // attribute -> compress structure size


#if defined(ZYXEL_WIFI_DATAELEMENT)
typedef struct libzySL_msg_bypass_1905cmdu_s{
  unsigned short Msg_type;
  unsigned short Cmdu_Msg_type;    
  unsigned char  mac[MAC_ADDR_LEN];
  unsigned short buffer_length;  
  unsigned  char buffer[0];  
} __attribute__((__packed__)) libzySL_msg_bypass_1905cmdu_t;
#endif

typedef struct TopologyBSS_s {
  unsigned char BSSID[MAC_ADDR_LEN];
  unsigned char SSID_len;
  char SSID[MAX_SSID_LENGHT];
  unsigned short MDID;
  unsigned char Enable;
}  __attribute__((__packed__)) TopologyBSS_t;

typedef struct TopologyRadio_s {
  unsigned char Radio_MAC[MAC_ADDR_LEN];
  unsigned char BSS_Counts;
  TopologyBSS_t BSS[MAX_BSS_PER_RADIO];
}  __attribute__((__packed__)) TopologyRadio_t;

typedef struct TopologyResp_s {
  unsigned short Msg_type;
  unsigned char Device_ALMAC[MAC_ADDR_LEN];
  unsigned char Radio_Counts;
  unsigned char Media_type[MEDIA_TYPE_LEN];
  unsigned char Vendor_OUI[VENDOR_OUI_LEN];
  TopologyRadio_t Radio[MAX_RADIO_PER_DEVICE];
} __attribute__((__packed__)) TopologyResp_t;

typedef struct LinkMetricPair_s {
  unsigned char Intf_MAC[MAC_ADDR_LEN];           //MAC address of an interface in the receiving 1905.1 AL, which connects to an interface in the neighbor 1905.1 AL
  unsigned char Neighbor_Intf_MAC[MAC_ADDR_LEN];  //MAC address of a 1905.1 interface in a neighbor 1905.1 device, which connects to a 1905.1 interface in the receiving 1905.1 device
  unsigned short phyrate;
  unsigned short macthroughputcap;
} __attribute__((__packed__)) LinkMetricPair_t;

typedef struct LinkMetricPerDev_s {
  unsigned char Neighbor_ALMAC[MAC_ADDR_LEN];     //1905.1 AL MAC address of the neighbor whose link metric is reported in this TLV
  LinkMetricPair_t LinkPair[zyMAX_LINK_NUM];
} __attribute__((__packed__)) LinkMetricPerDev_t;

typedef struct LinkMetricsResp_s {
  unsigned short Msg_type;
  unsigned char Device_ALMAC[MAC_ADDR_LEN];       //1905.1 AL MAC address of the device that transmits the response message that contains this TLV
  LinkMetricPerDev_t Neighbor_LinkInfo[MAX_DEVICE-1];
} __attribute__((__packed__)) LinkMetricsResp_t;


#if defined(ZYXEL_WIFI_DATAELEMENT)


/* from CAC Capabilities TLV */

typedef struct _ChannelsPerOpClass_s {
  unsigned char OpClassValue; //Opclass
  unsigned char NumberOfChannel;
  unsigned char Channel[MAX_CHANNEL_NUM_PER_OPCLASS];
} __attribute__((__packed__)) _ChannelsPerOpClass_t;
/* from CAC Capabilities TLV */

typedef struct _OpClassPerCACMethod_s {
  unsigned char CacMethodSupported;
  unsigned int  CacCap_Duration;
  unsigned char NumberOfOpClass;
  _ChannelsPerOpClass_t OpClass[MAX_OP_CLASS_NUM_PER_CAC_METHOD];
} __attribute__((__packed__)) _OpClassPerCACMethod_t;

/* from CAC Capabilities TLV */

typedef struct CACCapability_s {
  
  unsigned char CacCap_NumberOfCacTypesSupported; 
  
  _OpClassPerCACMethod_t CacCap_OpClassCacMethod[MAC_CAC_METHOD_NUM_PER_RADIO];    
} __attribute__((__packed__)) CACCapability_t;


/* from Channel Scan Capabilities*/

typedef struct ChannelScanCapabilities_s {
  
  unsigned char OnBootOnly;
  unsigned char ScanImpact;
  unsigned char MinimumScanInterval;

  unsigned char NumberOfOpClass;
  _ChannelsPerOpClass_t Opclass[MAX_OP_CLASS_NUM_PER_RADIO_PER_CHANNEL_SCAN_CAP];
} __attribute__((__packed__)) ChannelScanCapabilities_t;


/*AP Wi-Fi 6 Capabilities TLV*/

typedef struct ApWiFi6CapabilitiesRole_s {

	
	unsigned char AgentRole:2;
	unsigned char HE160:1;
	unsigned char HE8080:1;
	unsigned char MCS_NSSLength:4;
	
	unsigned char MCSNSS[12]; //4,8,12 byte, dependend on MCS_NSSLength
		
	unsigned char SUBeamformer:1;
	unsigned char SUBeamformee:1;
	unsigned char MUBeamformerStatus:1;
	unsigned char BeamformeeSTSLess80:1;
	unsigned char BeamformeeSTSGreater80:1;
	unsigned char ULMUMIMO:1;
	unsigned char ULOFDMA:1;
	unsigned char DLOFDMA:1;													
	
																
	unsigned char MaxDLMUMIMOTX:4;
	unsigned char MaxDLMUMIMORX:4;

	unsigned char MaxDLOFDMATX;
	unsigned char MaxULOFDMARX;

	unsigned char RTS:1;
	unsigned char MURTS:1;
	unsigned char MultiBSSID:1;
	unsigned char MUEDCA:1;
		
	unsigned char TWTRequester:1;
	unsigned char TWTResponder:1;
	
	unsigned char SpatialReuse:1; //R4
	unsigned char AnticipatedChannelUsage:1;//R4
		
} __attribute__((__packed__))  ApWiFi6CapabilitiesRole_t;


typedef struct ApWiFi6Capabilities_s {

	unsigned char NumberOfroles;
	ApWiFi6CapabilitiesRole_t roles[2];

} __attribute__((__packed__))  ApWiFi6Capabilities_t;



typedef struct _radioBasicCapabilities_s {
  unsigned char OpClassValue; //Opclass
  unsigned char max_tx_pwr;
  unsigned char NumberOfChannel;
  unsigned char nonOperableChannelList[MAX_CHANNEL_NUM_PER_OPCLASS];
} __attribute__((__packed__)) _radioBasicCapabilities_t;



typedef struct ApRadioBasicCapabilities_s {

	unsigned char max_bss_num;
	unsigned char NumberOfOpClass;
	_radioBasicCapabilities_t caps[MAX_OP_CLASS_NUM_PER_RADIO];
} __attribute__((__packed__))  ApRadioBasicCapabilities_t;


typedef struct DeviceInventoryTLV_devicePart_s {

	unsigned char LengthOfSerialNumber;
	unsigned char SerialNumber[STRLEN_IN_DEVICE_INVENTORY];
	unsigned char LengthOfSoftwareVersion;
	unsigned char SoftwareVersion[STRLEN_IN_DEVICE_INVENTORY];
	unsigned char LengthOfExecutionEnv;
	unsigned char ExecutionEnv[STRLEN_IN_DEVICE_INVENTORY];
	
} __attribute__((__packed__))  DeviceInventoryTLV_devicePart_t;


typedef struct DeviceInventoryTLV_radioPart_s {
	unsigned char LengthOfChipsetVendor;
	unsigned char ChipsetVendor[STRLEN_IN_DEVICE_INVENTORY];
}__attribute__((__packed__))  DeviceInventoryTLV_radioPart_t;


  /*1905 Layer Security Capability TLV*/
typedef struct Ieee1905SecurityLayerTLV_s {

	unsigned char OnboardingProtocol;
	unsigned char MIC_Algorithm;
	unsigned char EncryptionAlgorithm;		
} __attribute__((__packed__))  Ieee1905SecurityLayerTLV_t;

#endif //#if defined(ZYXEL_WIFI_DATAELEMENT)

typedef struct RadioCapability_s {
  unsigned char Radio_MAC[MAC_ADDR_LEN];
  unsigned char OpClass;
  unsigned char supportBW;
  unsigned char shortGI;//|-160-|-80-|-40-|-20-|
  unsigned char TxNss;
  unsigned char RxNss;
  unsigned char support_phytype; //dot11ax, dot11ac, dot11n
  unsigned char max_mcs;
  unsigned char max_transmit_power;
} __attribute__((__packed__)) RadioCapability_t;

typedef struct ApCapabilityRpt_s {
  unsigned short Msg_type;
  unsigned char Device_MAC[MAC_ADDR_LEN];
  unsigned char Radio_Counts;
  unsigned char ApCap_UnaosStaRpt;
  RadioCapability_t Radio[MAX_RADIO_PER_DEVICE];
} __attribute__((__packed__)) ApCapabilityRpt_t;

typedef struct ClientCapabilityRpt_s {
  unsigned short Msg_type;
  unsigned char BSSID[MAC_ADDR_LEN];
  unsigned char STA_MAC[MAC_ADDR_LEN];
  unsigned char supphytype;
  unsigned char curphytype;
  unsigned char support11v;   //0: unsupport; 1:support
  unsigned char bandwidthHT;  //bit 0: 20M, bit 1: 40M
  unsigned char bandwidthVHT; //bit 0: 20M, bit 1: 40M, bit 2: 80M, bit 3: 160 or 80+80
  unsigned char bandwidthHE; //bit 0: 20M, bit 1: 40M, bit 2: 80M, bit 3: 160 or 80+80
  unsigned char sgiHT;        //short guard interval for 20 and 40, bit 1: 20; bit 2: 40
  unsigned char sgiVHT;       //short guard interval for 80
  unsigned char sgiHE;
  unsigned char HT_MCS[16];
  unsigned char VHT_MCS[8];
  unsigned char HE_MCS[12];
  unsigned char max_mcs;
  bool support6G;
} __attribute__((__packed__)) ClientCapabilityRpt_t;

typedef struct AssocStaMetricsResp_s {
  unsigned short Msg_type;
  unsigned char STA_MAC[MAC_ADDR_LEN];
  unsigned int Uplink_rate;               //Estimated MAC Data Rate in downlink (in Mb/s)
  unsigned int Downlink_rate;             //Estimated MAC Data Rate in uplink (in Mb/s)
  unsigned char RCPI;                     //Uplink RCPI for STA
  unsigned char BSSID[MAC_ADDR_LEN];      //STA associated BSS's Bssid
  unsigned int BytesSent;
  unsigned int BytesReceived;
  unsigned int PacketsSent;
  unsigned int PacketsReceived;
  unsigned int TxPacketsErrors;
  unsigned int RxPacketsErrors;
  unsigned int RetransCount;
} __attribute__((__packed__)) AssocStaMetricsResp_t;

typedef struct UnAssocStaInfo_s {
  unsigned char STA_MAC[MAC_ADDR_LEN];
  unsigned char ChannelNum;               //A single channel number in Operating Class on which the RCPI measurement for STA was made
  unsigned char RCPI;                     //Uplink RCPI for STA
} __attribute__((__packed__)) UnAssocStaInfo_t;

#if defined(ZYXEL_WIFI_DATAELEMENT)


//Radio Metrics TLV
typedef struct RadioMetricsPerRadio_s {
  unsigned char Noise;
  unsigned char Transmit;
  unsigned char ReceiveSelf;
  unsigned char ReceiveOther;
} __attribute__((__packed__)) RadioMetricsPerRadio_t;

#if 0
typedef struct RadioMetrics_s {
	unsigned char RUID[MAC_ADDR_LEN];
	RadioMetricsPerRadio_t radioMetricsPerRadio;
} __attribute__((__packed__)) RadioMetrics_t;
#endif

//AP Extended Metrics TLV
typedef struct ApExtendedMetricsPerBss_s {
  unsigned int UnicastBytesSent;
  unsigned int UnicastBytesReceived;
  unsigned int MulticastBytesSent;
  unsigned int MulticastBytesReceived;
  unsigned int BroadcastBytesSent;
  unsigned int BroadcastBytesReceived;
} __attribute__((__packed__)) ApExtendedMetricsPerBss_t;


typedef struct ApMetricsPerBssEstimatedService_s {
	unsigned char include_bit_AC_BE:1;
	unsigned char include_bit_AC_BK:1;
	unsigned char include_bit_AC_VO:1;
	unsigned char include_bit_AC_VI:1;
	unsigned char include_bit_reserved:4;
	unsigned char field_AC_BE[3];
	unsigned char field_AC_BK[3];
	unsigned char field_AC_VO[3];
	unsigned char field_AC_VI[3];		
} __attribute__((__packed__)) ApMetricsPerBssEstimatedService_t;


#endif //#if defined(ZYXEL_WIFI_DATAELEMENT)

typedef struct ApMetricsPerBss_s {
  unsigned char BSSID[MAC_ADDR_LEN];
  unsigned char ChannelUtility;
  unsigned short assocSta_count;
  AssocStaMetricsResp_t AssocSta[MAX_STA_PER_BSS];
} __attribute__((__packed__)) ApMetricsPerBss_t;

typedef struct ApMetricsResp_s {
  unsigned short Msg_type;
  unsigned char bss_Counts;
  ApMetricsPerBss_t ApMetricsBss[MAX_BSS_PER_DEVICE];
} __attribute__((__packed__)) ApMetricsResp_t;

typedef struct UnAssocStaMetricsRsp_s {
  unsigned short Msg_type;
  unsigned char Device_MAC[MAC_ADDR_LEN];
  unsigned char OpClass;
  UnAssocStaInfo_t UnAssocSta[MAX_STA_PER_BSS];
} __attribute__((__packed__)) UnAssocStaMetricsResp_t;

typedef struct BeaconMetricsResp_s {
  unsigned short Msg_type;
  unsigned char Device_MAC[MAC_ADDR_LEN];
  unsigned char STA_MAC[MAC_ADDR_LEN];      //MAC address of the associated STA for which the Beacon Report information is requested.
  unsigned char Num_elements;               //Number of measurement report elements included in this TLV.
  unsigned char RCPI;
  unsigned char RSNI;
} __attribute__((__packed__)) BeaconMetricsResp_t;

typedef struct ClientSteeringBTMRpt_s {
  unsigned short Msg_type;
  unsigned char BSSID[MAC_ADDR_LEN];
  unsigned char STA_MAC[MAC_ADDR_LEN];
  unsigned char BTM_result;
  unsigned char Target_BSSID[MAC_ADDR_LEN];
} __attribute__((__packed__)) ClientSteeringBTMRpt_t;

typedef struct BHSteeringResp_s {
  unsigned short Msg_type;
  unsigned char STA[MAC_ADDR_LEN];
  unsigned char TBSS[MAC_ADDR_LEN];
  unsigned char BHResultCode;
} __attribute__((__packed__)) BHSteeringResp_t;

typedef struct OperatingChanPerRadio_s {
  unsigned char Radio[MAC_ADDR_LEN];
  unsigned char OpClassNum;     //Number of current operating classes. Current only one.
  unsigned char OpClass;
  unsigned char CurChan;
  unsigned char cur_transmit_power;
} __attribute__((__packed__)) OperatingChanPerRadio_t;

typedef struct OperatingChanRpt_s {
  unsigned short Msg_type;
  unsigned char Device_MAC[MAC_ADDR_LEN];
  unsigned char Radio_Counts;     //For record radio number, zyxel only
  OperatingChanPerRadio_t OperatingChanRadio[MAX_RADIO_PER_DEVICE];
} __attribute__((__packed__)) OperatingChanRpt_t;


#if defined(ZYXEL_WIFI_DATAELEMENT)


typedef struct CacStatusTLV_Available_s {
	unsigned char OpClass;
	unsigned char Channel;
	unsigned short Minutes;
} __attribute__((__packed__))CacStatusTLV_Available_t;

typedef struct CacStatusTLV_NonOccupancy_s {
	unsigned char OpClass;
	unsigned char Channel;
	unsigned short Duration;
} __attribute__((__packed__))CacStatusTLV_NonOccupancy_t;

typedef struct CacStatusTLV_Active_s {
	unsigned char OpClass;
	unsigned char Channel;
	unsigned int Countdown; // 3 byte on tlv
} __attribute__((__packed__))CacStatusTLV_Active_t;



typedef struct CacStatusTLV_s {
	unsigned char NumberOfAvailableChannels;
	CacStatusTLV_Available_t available[MAX_OP_CLASS_CHANNEL_PAIRS_FOR_CAC];
	
	unsigned char NumberOfNonOccupancyPairs;
	CacStatusTLV_NonOccupancy_t nonOccupancy[MAX_OP_CLASS_CHANNEL_PAIRS_FOR_CAC_NON_ALLOWED];
	
	unsigned char NumberOfactiveCacOngoingPairs;
	CacStatusTLV_Active_t active[MAX_OP_CLASS_CHANNEL_PAIRS_FOR_CAC];
	
} __attribute__((__packed__))CacStatusTLV_t;



typedef struct ChannelPreferenceTLV_preference_reasonCode_s {
	unsigned char Preference:4;
	unsigned char reasonCode:4;
} __attribute__((__packed__)) ChannelPreferenceTLV_preference_reasonCode_t;


typedef struct ChannelPreferenceTLV_opclass_channel_s {
  unsigned char OperatingClass;
  unsigned char NumberOfChannel;
  unsigned char channelList[MAX_CHANNEL_NUM_PER_OPCLASS];
  ChannelPreferenceTLV_preference_reasonCode_t PreferenceAndReasonCode;
} __attribute__((__packed__)) ChannelPreferenceTLV_opcalss_channel_t;



typedef struct ChannelPreferenceRptPerRadio_s {
  unsigned char NumberOfOperatingClass;
  ChannelPreferenceTLV_opcalss_channel_t opclassChannels[MAX_OP_CLASS_NUM_PER_RADIO];  
} __attribute__((__packed__)) ChannelPreferenceRptPerRadio_t;



typedef struct ChannelPreferenceRptCacStatus_s {
  bool cacStatusTLVExisted;
  CacStatusTLV_t cacStatusTlv;
} __attribute__((__packed__)) ChannelPreferenceRptCacStatus_t;

#endif //#if defined(ZYXEL_WIFI_DATAELEMENT)

typedef struct zySLCli_msg_s {
  unsigned short Msg_type;
  unsigned char CmdID;
  unsigned char stamac[MAC_ADDR_LEN];
  unsigned char bssid[MAC_ADDR_LEN];
  unsigned char devmac[MAC_ADDR_LEN];
  int blockflag;
  int time;
  char stalist[ZY_MAX_CTRL_STA_NUM*18];
} __attribute__((__packed__)) zySLCli_msg_t;

typedef struct ProbeReq_s {
  unsigned short Msg_type;
  unsigned short int Curr_band;
  unsigned char stamac[MAC_ADDR_LEN];
  unsigned char BSSID[MAC_ADDR_LEN];
  int32 rssi;
  char buffer[4076];
} __attribute__((__packed__)) ProbeReq_t;

typedef struct EvtUnAssocStaQry_s {
  unsigned short evt_type;
  unsigned char neighbor_al_mac[MAC_ADDR_LEN];
  unsigned char opClass;
  unsigned char channel;
  unsigned char sta_num;
  unsigned char sta_mac[MAX_UNASSOC_STA_NUM*MAC_ADDR_LEN];
} __attribute__((__packed__)) EvtUnAssocStaQry_t;

typedef struct AssocSTABuffer_s {
  unsigned char STA_MAC[MAC_ADDR_LEN];
  unsigned int BytesSent;
  unsigned int BytesReceived;
  unsigned int PacketsSent;
  unsigned int PacketsReceived;
  unsigned int TxPacketsErrors;
  unsigned int RxPacketsErrors;
  unsigned int RetransCount;
  int bss_idx;
  int sta_idx;
} __attribute__((__packed__)) AssocSTABuffer_t;

typedef struct AssociStaTrafficStatsAndAssociStaLinkMetricBuffer_s {
  AssocSTABuffer_t AssocSta[MAX_STA_PER_BSS];
} __attribute__((__packed__)) AssocStaTrafficStatsAndAssocStaLinkMetricBuffer_t;

void zySL_Wrapper_reg(void);

#ifdef ZCFG_PLATFORM_BROADCOM
void zySL_Evt_send(void *data, int len);
int zySL_Evt_recv(libzySL_evt_t *data);
#endif

struct zySL_mesh_interface_ctrl *zySL_mesh_connection_open();
void zySL_mesh_connection_close(struct zySL_mesh_interface_ctrl *ctrl);
int zySL_mesh_ctrl_request(const char *cmd, unsigned int cmd_len);

int zySL_Socket_init(unsigned int init_port);
void zySL_Socket_deinit(int fd);
void zySL_Msg_recv(libzySL_msg_t *msg);
void zySL_Msg_send(unsigned short msg_type, void *msg, unsigned int dst_port);
#if defined(ZYXEL_WIFI_DATAELEMENT)
void zySL_Msg_CatchPoint(unsigned short msg_type, unsigned char *pbuf, unsigned int dst_port, unsigned char *mac, unsigned short pbuf_length);
#endif
void zySL_Msg_parser(unsigned short msg_type, unsigned char *pbuf, unsigned int dst_port, unsigned char *mac);
void zySL_Msg_free(unsigned short msg_type);
void zySL_hexdump(const char *title, const unsigned char *buf, unsigned int len);
int zySL_ApMetricsRespSendV2(ApMetricsResp_t *msg);

int process_tlv(unsigned short msg_type, unsigned char *pbuf, void *pmem, unsigned char *mac);
bool GetEngDbgFlag(void);

int tlv_DeviceInfo_extract(unsigned char *pvalue, TopologyResp_t *pTopologyResp);
int tlv_LinkMetricTx_extract(unsigned char *pvalue, LinkMetricsResp_t *pLinkMetricsResp, unsigned short len);
int tlv_APOperationBss_extract(unsigned char *pvalue, TopologyResp_t *pTopologyResp, unsigned short len);
int tlv_APRadioBasicCapabilities_extract(unsigned char *pvalue, ApCapabilityRpt_t *ApCapRpt);
int tlv_APHTCapabilities_extract(unsigned char *pvalue, ApCapabilityRpt_t *ApCapRpt);
int tlv_APVHTCapabilities_extract(unsigned char *pvalue, ApCapabilityRpt_t *ApCapRpt);
int tlv_APHECapabilities_extract(unsigned char *pvalue, ApCapabilityRpt_t *ApCapRpt, unsigned short len);
int tlv_ClientInfo_extract(unsigned char *pvalue, ClientCapabilityRpt_t *pCliCapRpt);
int tlv_ClientCapabilityReport_extract(unsigned char *pvalue, ClientCapabilityRpt_t *pCliCapRpt, unsigned short len, unsigned char *device_mac, unsigned char *ap_bssid, unsigned char *cli_mac);
int tlv_APMetrics_extract(unsigned char *pvalue, ApMetricsResp_t *pApMetricsResp, int bss_idx);
int tlv_AssociStaLinkMetric_extract(unsigned char *pvalue, ApMetricsResp_t *pApMetricsResp, AssocStaTrafficStatsAndAssocStaLinkMetricBuffer_t *pAssocStaTrafficStatsAndAssocStaLinkMetricBuffer);
int tlv_AssociStaLinkMetric2_extract(unsigned char *pvalue, AssocStaMetricsResp_t *pAssocStaMetricsResp);
int tlv_UnAssociStaLinkMetric_extract(unsigned char *pvalue, UnAssocStaMetricsResp_t *pUnAssocStaMetricsResp,
  unsigned short len, unsigned char *device_mac);
int tlv_APWifi6Capabilities_extract(unsigned char *pvalue, ApCapabilityRpt_t *ApCapRpt);
int tlv_APCapabilities_extract(unsigned char *pvalue, ApCapabilityRpt_t *ApCapRpt, unsigned char *device_mac);
int tlv_BeaconMetricsResp_extract(unsigned char *pvalue, BeaconMetricsResp_t *pBeaconMetricsResp,
  unsigned short len, unsigned char *device_mac);
int tlv_SteeringBTMReport_extract(unsigned char *pvalue, ClientSteeringBTMRpt_t *pClientSteeringBTMRpt, unsigned short len);
int tlv_OperatingChannelReport_extract(unsigned char *pvalue, OperatingChanRpt_t *pOperatingChanRpt, unsigned short len, int radio_idx, unsigned char *device_mac);
int tlv_BHSteeringResp_extract(unsigned char *pvalue, BHSteeringResp_t *pBHSteeringResp, unsigned short len);
int tlv_VendorSpecific_extract(unsigned char *pvalue, TopologyResp_t *pTopologyResp, unsigned short len);
int management_RequestFrame_extract(unsigned char *pvalue, ClientCapabilityRpt_t *pCliCapRpt, int totlen);
int tlv_AssociStaTrafficStats_extract(unsigned char *pvalue, ApMetricsResp_t *pApMetricsResp, int sta_cnts, AssocStaTrafficStatsAndAssocStaLinkMetricBuffer_t *pAssocStaTrafficStatsAndAssocStaLinkMetricBuffer);
#endif
