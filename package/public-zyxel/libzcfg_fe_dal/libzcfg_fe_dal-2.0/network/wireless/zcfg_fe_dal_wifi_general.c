#include <ctype.h>
#include <json/json.h>
//#include <json/json_object.h>
#include <time.h>

#include "zcfg_common.h"
#include "zcfg_fe_rdm_string.h"
#include "zcfg_fe_rdm_struct.h"
#include "zcfg_rdm_oid.h"
#include "zcfg_rdm_obj.h"
#include "zcfg_debug.h"
//#include "zcfg_eid.h"
#include "zcfg_msg.h"
#include "zcfg_fe_dal_common.h"
#include "zcfg_feature_flag.h"
#include "zos_api.h"

#define AutoChannel 0
//#define JSON_OBJ_COPY(json_object) json_tokener_parse(json_object_to_json_string(json_object))
#ifdef ABUU_CUSTOMIZATION
#define MBITS2KBITS 1024
#endif

#define IS_USA_PRODUCT_TMP_FILE  "/tmp/isUSAProduct"

dal_param_t WIFI_GENERAL_param[]={
#ifdef TOTAL_INTERFACE_6G
	{"Band",				dalType_string,		0,	0,	NULL,	"2.4GHz|5GHz|6GHz",	dal_Edit},
#else
	{"Band",				dalType_string,		0,	0,	NULL,	"2.4GHz|5GHz",	dal_Edit},
#endif
#ifdef ZYXEL_ONESSID
	{"oneSsidEnable",		dalType_boolean,	0,	0,	NULL,		NULL,			0},
	{"oneSsidEnable_ori",		dalType_boolean,	0,	0,	NULL,		NULL,			0},
#endif
	//WiFi SSID
	//{"Index",				dalType_int,		1,	8,	NULL,		NULL,		dal_Edit},
	{"MainSSID",			dalType_boolean,	0,	0,	NULL,		NULL,		dal_Edit},
	{"GuestSSID",			dalType_int,		0,	0,	NULL,		NULL,			0},
	{"wlEnable",			dalType_boolean,	0,	0,	NULL,		NULL,			0},
	{"SSID",				dalType_string,	 	0,	0,	NULL,		NULL,			0},
	{"X_ZYXEL_Multicast_Fwd",dalType_boolean,	0,	0,	NULL,		NULL,			0},
	{"upRate",				dalType_int,		0,	0,	NULL,		NULL,			hidden_extender_dalcmd_param},
	{"downRate",			dalType_int,		0,	0,	NULL,		NULL,			hidden_extender_dalcmd_param},
#ifdef ZXYEL_GUEST_AP_SESSION_CTL
	{"MaxSessionPerGuestAPHost",	dalType_int,		0,	20480,	NULL,	NULL,	0},
#endif
	//WiFi Radio
	{"radioenable",		dalType_boolean,	0,	0,	NULL,		NULL,			dalcmd_Forbid},
	{"div_wifiAdvance",		dalType_boolean,	0,	0,	NULL,		NULL,			dalcmd_Forbid},
	{"bandwidth",			dalType_int,		0,	0,	NULL,		NULL,			0},
	{"extcha",				dalType_int,		0,	0,	NULL,		NULL,			dalcmd_Forbid},
	{"channel",				dalType_int,		0,	0,	NULL,		NULL,			0},
	{"PossibleChannels",		dalType_string,		0,	0,	NULL,	NULL,	dalcmd_Forbid},	
	{"OperatingStandards",		dalType_string,		0,	0,	NULL,	NULL,	dalcmd_Forbid},
	{"X_ZYXEL_UpperChannels",	dalType_string,		0,	0,	NULL,	NULL,	dalcmd_Forbid},
	{"X_ZYXEL_LowerChannels",	dalType_string,		0,	0,	NULL,	NULL,	dalcmd_Forbid},
	{"X_ZYXEL_AC80_Channels",	dalType_string,		0,	0,	NULL,	NULL,	dalcmd_Forbid},
	{"X_ZYXEL_AX160_Channels",	dalType_string,		0,	0,	NULL,	NULL,	dalcmd_Forbid},
	{"X_ZYXEL_OBSS_coex",		dalType_boolean,	0,	0,	NULL,	NULL,	dalcmd_Forbid},
	{"X_ZYXEL_InActiveChannels",	dalType_string,		0,	0,	NULL,	NULL,	dalcmd_Forbid},
#ifdef ZYXEL_AUTO_WITHOUT_DFS_CHANNEL
	{"isautowithoutDFS",	dalType_string,	 	0,	0,	NULL,		NULL,			0},
#endif
#ifdef ABUU_CUSTOMIZATION
	//WiFi Access Point
	{"MaxAssociatedDevices",dalType_int,		1,	256,NULL,		NULL,			0},
#else
	{"MaxAssociatedDevices",dalType_int,		1,	64,	NULL,		NULL,			0},
#endif
	{"wlHide",				dalType_boolean, 	0,	0,	NULL,		NULL,			0},
	{"wlGwMode",			dalType_string, 	0,	0,	NULL,		NULL,			0},
	{"wlEnableGuest",		dalType_boolean, 	0,	0,	NULL,		NULL,			0},
	//WiFi Access Point Sec
	{"ModesSupported",		dalType_string,		0,	0,	NULL,		NULL,			dalcmd_Forbid},
#ifdef ZYXEL_OPAL_EXTENDER
	{"securityLevel",		dalType_string,		0,	0,	NULL,		"NoSecurity|MoreSecure",	0},
#else
	{"securityLevel",		dalType_string,		0,	0,	NULL,		"NoSecurity|Basic|MoreSecure",	0},
#endif
	{"secMode",				dalType_int,		0,	0,	NULL,		"43|149|255",	dalcmd_Forbid},
	{"wep",					dalType_string,		0,	0,	NULL,		NULL,			hidden_extender_dalcmd_param}, // 64bit|128bit if need enumeration
	{"WEPKey",				dalType_string, 	0,	0,	NULL,		NULL,			hidden_extender_dalcmd_param},
#if defined(ZYXEL_WIFI_SUPPORT_WEP_MODE)
	{"X_ZYXEL_AutoGenWepKey",dalType_boolean,	0,	0,	NULL,		NULL,			0},
	{"X_ZYXEL_WEPKey2",		dalType_string, 	0,	0,	NULL,		NULL,			0},
	{"X_ZYXEL_WEPKey3",		dalType_string, 	0,	0,	NULL,		NULL,			0},
	{"X_ZYXEL_WEPKey4",		dalType_string, 	0,	0,	NULL,		NULL,			0},
	{"X_ZYXEL_WEP64Key1",	dalType_string, 	0,	0,	NULL,		NULL,			0},
	{"X_ZYXEL_WEP64Key2",	dalType_string, 	0,	0,	NULL,		NULL,			0},
	{"X_ZYXEL_WEP64Key3",	dalType_string, 	0,	0,	NULL,		NULL,			0},
	{"X_ZYXEL_WEP64Key4",	dalType_string, 	0,	0,	NULL,		NULL,			0},
#endif
	{"AutoGenWepKey",dalType_boolean,	0,	0,	NULL,		NULL,			0},
	{"WEPKey2",		dalType_string, 	0,	0,	NULL,		NULL,			hidden_extender_dalcmd_param},
	{"WEPKey3",		dalType_string, 	0,	0,	NULL,		NULL,			hidden_extender_dalcmd_param},
	{"WEPKey4",		dalType_string, 	0,	0,	NULL,		NULL,			hidden_extender_dalcmd_param},
	{"WEP64Key1",	dalType_string, 	0,	0,	NULL,		NULL,			hidden_extender_dalcmd_param},
	{"WEP64Key2",	dalType_string, 	0,	0,	NULL,		NULL,			hidden_extender_dalcmd_param},
	{"WEP64Key3",	dalType_string, 	0,	0,	NULL,		NULL,			hidden_extender_dalcmd_param},
	{"WEP64Key4",	dalType_string, 	0,	0,	NULL,		NULL,			hidden_extender_dalcmd_param},
	{"wepid",				dalType_string,		0,	0,	NULL,		"key1|key2|key3|key4",			hidden_extender_dalcmd_param},
	{"wlpmf",				dalType_string,	0,	0,	NULL,	"required|capable|disabled",		0},
#ifdef ZYXEL_WIFI_SUPPORT_WEP_WPA_MIXMODE
#ifdef ZYXEL_DPP_R2
	{"wpaMode",				dalType_string,		0,	0,	NULL,		"wpapsk|wpawpa2psk|wpa2psk|wpawpa2|wpa3sae|wpa2pskwpa3sae|dpp|wpa3saedpp|wpa2pskwpa3saedpp",	0},
#else//ZYXEL_DPP_R2
	{"wpaMode",				dalType_string,		0,	0,	NULL,		"wpapsk|wpawpa2psk|wpa2psk|wpawpa2|wpa3sae|wpa2pskwpa3sae",	0},
#endif//ZYXEL_DPP_R2
#else
#ifdef ZYXEL_WIFI_SUPPORT_WPA_ONLY_MODE
#ifdef ZYXEL_DPP_R2
	{"wpaMode",				dalType_string,		0,	0,	NULL,		"wpapsk|wpa2psk|wpa2|wpa3sae|wpa2pskwpa3sae|dpp|wpa3saedpp|wpa2pskwpa3saedpp",			0},
#else//ZYXEL_DPP_R2
	{"wpaMode",				dalType_string,		0,	0,	NULL,		"wpapsk|wpa2psk|wpa2|wpa3sae|wpa2pskwpa3sae",			0},
#endif//ZYXEL_DPP_R2
#else
#ifdef ZYXEL_DPP_R2
	{"wpaMode",				dalType_string,		0,	0,	NULL,		"wpa2psk|wpa2|wpa3sae|wpa2pskwpa3sae|dpp|wpa3saedpp|wpa2pskwpa3saedpp",			0},
#else//ZYXEL_DPP_R2
	{"wpaMode",				dalType_string,		0,	0,	NULL,		"wpa2psk|wpa2|wpa3sae|wpa2pskwpa3sae",			0},
#endif//ZYXEL_DPP_R2
#endif
#endif
#ifdef TOTAL_INTERFACE_6G
	{"owe",dalType_boolean,	0,	0,	NULL,		NULL,			0},
#endif
	// {"X_ZYXEL_AutoGenPSK",	dalType_boolean,	0,	0,	NULL,		NULL,			0},
	{"AutoGenPSK",	dalType_boolean,	0,	0,	NULL,		NULL,			0},
	{"psk_value",			dalType_string, 	0,	0,	NULL,		NULL,			0},
	{"RekeyingInterval",	dalType_int,		0,	0,	NULL,		NULL,			0},
	{"RadiusServerIPAddr",	dalType_string, 	0,	0,	NULL,		NULL,			dalcmd_Forbid},
	{"RadiusServerPort",	dalType_int,		0,	0,	NULL,		NULL,			dalcmd_Forbid},
	{"RadiusAccountingPort",	dalType_int,		0,	0,	NULL,		NULL,			dalcmd_Forbid},
	{"RadiusSecret",		dalType_string, 	0,	0,	NULL,		NULL,			dalcmd_Forbid},
#ifdef ZYXEL_SUPPORT_8021X
	{"SecondaryRadiusServerIPAddr",	dalType_string, 	0,	0,	NULL,		NULL,			dalcmd_Forbid},
	{"SecondaryRadiusServerPort",	dalType_int,		0,	0,	NULL,		NULL,			dalcmd_Forbid},
	{"SecondaryRadiusSecret",		dalType_string, 	0,	0,	NULL,		NULL,			dalcmd_Forbid},
#endif
	{"X_ZYXEL_Preauth",		dalType_boolean,	0,	0,	NULL,		NULL,			dalcmd_Forbid},
	{"X_ZYXEL_ReauthInterval",dalType_int,		0,	0,	NULL,		NULL,			0},
#if defined(ZYXEL_WIFI_SUPPORT_WEP_WPA_MIXMODE) || defined(ZYXEL_WIFI_SUPPORT_WPA_ONLY_MODE)
	{"encryp",				dalType_string, 	0,	0,	NULL,		"tkip|tkipaes|aes",		0},
#else
	{"encryp",				dalType_string, 	0,	0,	NULL,		"aes",			0},
#endif
	{"X_ZYXEL_PassphraseType",dalType_int,		0,	0,	NULL,		NULL,			dalcmd_Forbid},
	//DHCPV4 SRV SUBNET
	{"div_wifiSubnet",		dalType_boolean,	0,	0,	NULL,		NULL,			dalcmd_Forbid},
	{"wlSubnetState",		dalType_boolean,	0,	0,	NULL,		NULL,			0},
	{"Interface",			dalType_string, 	0,	0,	NULL,		NULL,			dalcmd_Forbid},
	{"MinAddress",			dalType_string, 	0,	0,	NULL,		NULL,			0},
	{"MaxAddress",			dalType_string, 	0,	0,	NULL,		NULL,			0},
	{"SubnetMask",			dalType_string, 	0,	0,	NULL,		NULL,			0},
	{"LANIP",				dalType_string, 	0,	0,	NULL,		NULL,			0},
	{"subnetObjAction",		dalType_string, 	0,	0,	NULL,		NULL,			dalcmd_Forbid},
	{"cert",				dalType_int,		0,	0,	NULL,		NULL,			0},
	{NULL,		0,	0,	0,	NULL},
};

struct json_object *wifiRadioObj  = NULL;
struct json_object *wifiSsidObj   = NULL;
struct json_object *wifiApWpsObj  = NULL;
struct json_object *wifiApObj     = NULL;
struct json_object *wifiAccObj    = NULL;
struct json_object *wifiSecObj    = NULL;
struct json_object *wifiSubnetObj = NULL;
#ifdef CONFIG_ZCFG_BE_MODULE_WLAN_SCHEDULER
struct json_object *wifiSchedObj  = NULL;
#endif

#ifdef ZYXEL_ONESSID
struct json_object *wifiOneSsidObj = NULL;
objIndex_t wifiOneSsidIid = {0};
#endif

objIndex_t wifiRadioIid  = {0};
objIndex_t wifiSsidIid   = {0};
objIndex_t wifiApWpsIid  = {0};
objIndex_t wifiApIid     = {0};
objIndex_t wifiSecIid    = {0};
objIndex_t wifiAccIid    = {0};
objIndex_t wifiSubnetIid = {0};
#ifdef CONFIG_ZCFG_BE_MODULE_WLAN_SCHEDULER
objIndex_t wifiSchedIid  = {0};
#endif

#ifdef WIFI_ONESSID_SECURITY_SYNC
struct json_object *syncWifiSecObj = NULL;
objIndex_t syncWifiSecIid = {0};
bool bSyncSameSSID;
#endif //WIFI_ONESSID_SECURITY_SYNC

unsigned int SLIDER_POS_NONE       = 43;
unsigned int SLIDER_POS_BASIC      = 149;
unsigned int SLIDER_POS_MORESECURE = 255;
unsigned int upRate;
unsigned int upRate_ori;
unsigned int downRate;
unsigned int downRate_ori;
unsigned int channel;
unsigned int channel_ori;
unsigned int bandwidth;
unsigned int bandwidth_ori;
unsigned int MaxAssociatedDevices;
unsigned int MaxAssociatedDevices_ori;
unsigned int RekeyingInterval;
unsigned int RekeyingInterval_ori;
unsigned int extcha;
unsigned int extcha_ori;
unsigned int RadiusServerPort;
unsigned int RadiusAccountingPort;
unsigned int X_ZYXEL_ReauthInterval;
unsigned int X_ZYXEL_PassphraseType;

const char* X_ZYXEL_Auto_WepKey26;
const char* X_ZYXEL_Auto_WepKey10;
const char* X_ZYXEL_Auto_PSK;
const char* SSID;
const char* SSID_ori;
const char* psk_value;
const char* psk_value_ori;
const char* wlGwMode;
const char* wlGwMode_ori;
const char* encryp;
const char* encryp_ori;
const char* secLv;
const char* wep;
const char* WEPKey;
const char* X_ZYXEL_WEPKey2;
const char* X_ZYXEL_WEPKey3;
const char* X_ZYXEL_WEPKey4;
const char* X_ZYXEL_WEP64Key1;
const char* X_ZYXEL_WEP64Key2;
const char* X_ZYXEL_WEP64Key3;
const char* X_ZYXEL_WEP64Key4;
const char* wepid;
const char* wpaMode;
const char* wlpmf;
const char* wlpmf_ori;
#ifdef TOTAL_INTERFACE_6G
bool owe;
#endif
const char* RadiusServerIPAddr;
const char* RadiusSecret;
const char* Interface;
const char* MinAddress;
const char* MaxAddress;
const char* SubnetMask;
const char* LANIP;
const char* subnetObjAction;

#ifdef ZYXEL_ONESSID
bool oneSsidEnable;
bool oneSsidEnable_ori;
#endif
bool wlEnable;
bool wlEnable_ori;
bool X_ZYXEL_Multicast_Fwd;
bool X_ZYXEL_Multicast_Fwd_ori;
bool wlHide;
bool wlHide_ori;
bool div_wifiAdvance;
bool wlEnableGuest;
bool wlBssidBlock;
bool X_ZYXEL_AutoGenWepKey;
bool X_ZYXEL_AutoGenPSK;
bool X_ZYXEL_Preauth;
bool div_wifiSubnet;
bool wlSubnetState;
#ifdef ZYXEL_AUTO_WITHOUT_DFS_CHANNEL
bool isautowithoutDFS;
#endif
#ifdef ZYXEL_WLAN_PARTIAL_RELOAD_ENHANCE
bool autoGenWepKey_ori;
int apply_5g = 0;
#endif


int secMode;
int secMode_ori;
int showwpa3mode = 0;

#ifdef ZYXEL_SUPPORT_8021X
unsigned int SecondaryRadiusServerPort;
const char* SecondaryRadiusServerIPAddr;
const char* SecondaryRadiusSecret;
#endif

time_t t1, t2;


bool isChannelInList(int, char *);

//convert string to lower case
void stolower(char *str, char *buf, size_t size)
{

	int n;

	for(n = 0; n < size && str[n] != '\0'; n++) {
		buf[n] = tolower(str[n]);
	}
	buf[n] = '\0';

	return;

}

#ifdef ZXYEL_GUEST_AP_SESSION_CTL
zcfgRet_t editGuestAPHostMaxSession(const int max_session)
{
	zcfgRet_t ret = ZCFG_SUCCESS;
	objIndex_t objIid;
	struct json_object *natSessionJobj = NULL;
	int cur_max_session = 0;

	IID_INIT(objIid);
	if (zcfgFeObjJsonGetWithoutUpdate(RDM_OID_NAT_SESSION_CTL, &objIid, &natSessionJobj) == ZCFG_SUCCESS) {
		// Set object when value is changed
		cur_max_session = json_object_get_int(json_object_object_get(natSessionJobj, "MaxSessionPerGuestAPHost"));
		if ((max_session >= 0) && (max_session < 20480) && (max_session != cur_max_session)) {
			json_object_object_add(natSessionJobj, "MaxSessionPerGuestAPHost", json_object_new_int(max_session));
			if((ret = zcfgFeObjJsonSet(RDM_OID_NAT_SESSION_CTL, &objIid, natSessionJobj, NULL)) != ZCFG_SUCCESS) {
				ZOS_PK_M("%s: Write object fail\n", __FUNCTION__);
				if (natSessionJobj)
					zcfgFeJsonObjFree(natSessionJobj);
				return ret;
			}
		}
		zcfgFeJsonObjFree(natSessionJobj);
	}
	return ret;
}

zcfgRet_t getGuestAPHostMaxSession(int *max_session)
{
	zcfgRet_t ret = ZCFG_SUCCESS;
	objIndex_t objIid;
	struct json_object *natSessionJobj = NULL;

	IID_INIT(objIid);
	if ((ret = zcfgFeObjJsonGetWithoutUpdate(RDM_OID_NAT_SESSION_CTL, &objIid, &natSessionJobj)) == ZCFG_SUCCESS) {
		*max_session = json_object_get_int(json_object_object_get(natSessionJobj, "MaxSessionPerGuestAPHost"));
		zcfgFeJsonObjFree(natSessionJobj);
	}
	return ret;
}
#endif

zcfgRet_t zcfgFeDalWifiGeneralGet(struct json_object *Jobj, struct json_object *Jarray, char *replyMsg){
	zcfgRet_t ret = ZCFG_SUCCESS;
	objIndex_t iid;
	objIndex_t subnetIid;
	struct json_object *obj = NULL;
	struct json_object *obj2 = NULL;
	struct json_object *obj3 = NULL;
	struct json_object *subnetObj = NULL;
	char path[64] = {0};
	const char *RadioReference = NULL;
	const char *SSIDReference = NULL;
	struct json_object *RadioMultiObj = NULL;
	struct json_object *AccessPointMultiObj = NULL;
	struct json_object *pramJobj = NULL;
	char *modeEn = NULL;
	bool PMF_enable = true;
	int subnetInterface = 0, PMF_method = 0;
#ifdef ABUU_CUSTOMIZATION
	int uprate = 0, downrate = 0;
	int max_session = 0;
#endif
#ifdef ABUU_CUSTOMIZATION_WLAN_SCHEDULER
	char cmdArg[64] = {0};
	FILE *fp = NULL;
	char *Ifname = NULL;
#endif
#if defined(ZYXEL_RADIO_MAIN_SSID_INDEPENDENT) && !defined(ACEN_CUSTOMIZATION)
	//No Sync radio & SSID for wifi button behavior for ACEN CUSTOMIZATION
	bool ssidEnable = false, radioEnable = false;
#endif

#ifdef ZYXEL_ONESSID
	struct json_object *OneSsidObj = NULL;

	OneSsidObj = json_object_new_object();
	IID_INIT(iid);
	if(zcfgFeObjJsonGetWithoutUpdate(RDM_OID_WIFI_ONE_SSID, &iid, &obj) == ZCFG_SUCCESS) {
		json_object_object_add(OneSsidObj, "oneSsidEnable", JSON_OBJ_COPY(json_object_object_get(obj, "Enable")));
		json_object_object_add(OneSsidObj, "oneSsidEnable_ori", JSON_OBJ_COPY(json_object_object_get(obj, "Enable")));
		zcfgFeJsonObjFree(obj);
	}
#endif

	RadioMultiObj = json_object_new_object();
	IID_INIT(iid);
	while(zcfgFeObjJsonGetNext(RDM_OID_WIFI_RADIO, &iid, &obj) == ZCFG_SUCCESS) {
		sprintf(path, "WiFi.Radio.%u", iid.idx[0]);
		json_object_object_add(RadioMultiObj, path, obj);
	}

	AccessPointMultiObj = json_object_new_object();
	IID_INIT(iid);
	while(zcfgFeObjJsonGetNextWithoutUpdate(RDM_OID_WIFI_ACCESS_POINT, &iid, &obj) == ZCFG_SUCCESS) {
		//sprintf(path, "WiFi.AccessPoint.%u", iid.idx[0]);
		SSIDReference = json_object_get_string(json_object_object_get(obj, "SSIDReference"));
		json_object_object_add(AccessPointMultiObj, SSIDReference, obj);

		if(zcfgFeObjJsonGetWithoutUpdate(RDM_OID_WIFI_ACCESS_POINT_SEC, &iid, &obj2)== ZCFG_SUCCESS){
			json_object_object_add(obj, "Security", obj2);
		}

		if(zcfgFeObjJsonGetWithoutUpdate(RDM_OID_WIFI_ACCESS_POINT_ACCOUNTING, &iid, &obj3) == ZCFG_SUCCESS)
			json_object_object_add(obj, "Accounting", obj3);
	}

	IID_INIT(iid);
	while(zcfgFeObjJsonGetNextWithoutUpdate(RDM_OID_WIFI_SSID, &iid, &obj) == ZCFG_SUCCESS) {
		pramJobj = json_object_new_object();
		json_object_object_add(pramJobj, "Index", json_object_new_int(iid.idx[0]));
		json_object_object_add(pramJobj, "wlEnable", JSON_OBJ_COPY(json_object_object_get(obj, "Enable")));
		json_object_object_add(pramJobj, "SSID", JSON_OBJ_COPY(json_object_object_get(obj, "SSID")));
		json_object_object_add(pramJobj, "MainSSID", JSON_OBJ_COPY(json_object_object_get(obj, "X_ZYXEL_MainSSID")));
		json_object_object_add(pramJobj, "X_ZYXEL_Multicast_Fwd", JSON_OBJ_COPY(json_object_object_get(obj, "X_ZYXEL_Multicast_Fwd")));
#ifdef ABUU_CUSTOMIZATION_WLAN_SCHEDULER
       // wlan real status ; in case disable by wlan scheduler
		Ifname = (char *)json_object_get_string(json_object_object_get(obj, "Name"));
		sprintf(cmdArg, "wlctl -i %s bss", Ifname);
		fp = popen(cmdArg,"r");
		if(fp != NULL){
			char wlan_status_check[128] = {0};
			if ( fgets(wlan_status_check, sizeof(wlan_status_check)-1, fp) != NULL){
				if(strstr(wlan_status_check, "up")){
					json_object_object_add(pramJobj, "wlstatus", json_object_new_boolean(true));
				}else{
					json_object_object_add(pramJobj, "wlstatus",json_object_new_boolean(false));
				}
			}else
				json_object_object_add(pramJobj, "wlstatus", json_object_new_boolean(true));
			pclose(fp);
		}else
			json_object_object_add(pramJobj, "wlstatus", json_object_new_boolean(true));
#endif		
#if defined(ABUU_CUSTOMIZATION) && defined(ZXYEL_GUEST_AP_SESSION_CTL)
		uprate = json_object_get_int(json_object_object_get(obj, "X_ZYXEL_UpstreamRate")) / MBITS2KBITS;
		downrate = json_object_get_int(json_object_object_get(obj, "X_ZYXEL_DownstreamRate")) / MBITS2KBITS;
		json_object_object_add(pramJobj, "upRate", json_object_new_int(uprate));
		json_object_object_add(pramJobj, "downRate", json_object_new_int(downrate));
		if (getGuestAPHostMaxSession(&max_session) == ZCFG_SUCCESS)
			json_object_object_add(pramJobj, "MaxSessionPerGuestAPHost", json_object_new_int(max_session));
#else
		json_object_object_add(pramJobj, "upRate", JSON_OBJ_COPY(json_object_object_get(obj, "X_ZYXEL_UpstreamRate")));
		json_object_object_add(pramJobj, "downRate", JSON_OBJ_COPY(json_object_object_get(obj, "X_ZYXEL_DownstreamRate")));
#endif
		json_object_object_add(pramJobj, "BSSID", JSON_OBJ_COPY(json_object_object_get(obj, "BSSID")));
		json_object_object_add(pramJobj, "X_ZYXEL_Attribute", JSON_OBJ_COPY(json_object_object_get(obj, "X_ZYXEL_Attribute")));
#ifdef ZYXEL_ONESSID
		json_object_object_add(pramJobj, "oneSsidEnable", JSON_OBJ_COPY(json_object_object_get(OneSsidObj, "oneSsidEnable")));
		json_object_object_add(pramJobj, "oneSsidEnable_ori", JSON_OBJ_COPY(json_object_object_get(OneSsidObj, "oneSsidEnable")));
#endif

		RadioReference = json_object_get_string(json_object_object_get(obj, "LowerLayers"));
		obj2 = json_object_object_get(RadioMultiObj, RadioReference);
		if(obj2){

#if defined(ZYXEL_RADIO_MAIN_SSID_INDEPENDENT) && !defined(ACEN_CUSTOMIZATION)
	//No Sync radio & SSID for wifi button behavior for ACEN CUSTOMIZATION
		ssidEnable = json_object_get_boolean(json_object_object_get(obj, "Enable"));
		radioEnable = json_object_get_boolean(json_object_object_get(obj2, "Enable"));
		if(ssidEnable && radioEnable){
			ZOS_PK_M("[%s][%d]true\n",__FUNCTION__,__LINE__);
			json_object_object_add(pramJobj, "wlEnable", json_object_new_boolean(true));
		}else{
			ZOS_PK_M("[%s][%d]false\n",__FUNCTION__,__LINE__);
			json_object_object_add(pramJobj, "wlEnable", json_object_new_boolean(false));		
		}
#endif
			json_object_object_add(pramJobj, "band", JSON_OBJ_COPY(json_object_object_get(obj2, "OperatingFrequencyBand")));
			json_object_object_add(pramJobj, "AutoChannelEnable", JSON_OBJ_COPY(json_object_object_get(obj2, "AutoChannelEnable")));
			json_object_object_add(pramJobj, "channel", JSON_OBJ_COPY(json_object_object_get(obj2, "Channel")));
			json_object_object_add(pramJobj, "radioenable", JSON_OBJ_COPY(json_object_object_get(obj2, "Enable")));
			json_object_object_add(pramJobj, "bandwidth", JSON_OBJ_COPY(json_object_object_get(obj2, "OperatingChannelBandwidth")));
			json_object_object_add(pramJobj, "PossibleChannels", JSON_OBJ_COPY(json_object_object_get(obj2, "PossibleChannels")));
			json_object_object_add(pramJobj, "SupportedStandards", JSON_OBJ_COPY(json_object_object_get(obj2, "SupportedStandards")));
			json_object_object_add(pramJobj, "OperatingStandards", JSON_OBJ_COPY(json_object_object_get(obj2, "OperatingStandards")));
			json_object_object_add(pramJobj, "X_ZYXEL_UpperChannels", JSON_OBJ_COPY(json_object_object_get(obj2, "X_ZYXEL_UpperChannels")));
			json_object_object_add(pramJobj, "X_ZYXEL_LowerChannels", JSON_OBJ_COPY(json_object_object_get(obj2, "X_ZYXEL_LowerChannels")));
			json_object_object_add(pramJobj, "X_ZYXEL_AC80_Channels", JSON_OBJ_COPY(json_object_object_get(obj2, "X_ZYXEL_AC80_Channels")));
			json_object_object_add(pramJobj, "X_ZYXEL_AX160_Channels", JSON_OBJ_COPY(json_object_object_get(obj2, "X_ZYXEL_AX160_Channels")));
			json_object_object_add(pramJobj, "X_ZYXEL_OBSS_coex", JSON_OBJ_COPY(json_object_object_get(obj2, "X_ZYXEL_OBSS_coex")));
			json_object_object_add(pramJobj, "X_ZYXEL_InActiveChannels", JSON_OBJ_COPY(json_object_object_get(obj2, "X_ZYXEL_InActiveChannels")));
			{
			        char *band = (char *)json_object_get_string(json_object_object_get(obj2, "OperatingFrequencyBand"));;
			        char *chList = (char *)json_object_get_string(json_object_object_get(obj2, "PossibleChannels"));
			        char *chListUpper = (char *)json_object_get_string(json_object_object_get(obj2, "X_ZYXEL_UpperChannels"));;
			        char *chListLower = (char *)json_object_get_string(json_object_object_get(obj2, "X_ZYXEL_LowerChannels"));;
					char *sideBand = (char *)json_object_get_string(json_object_object_get(obj2, "ExtensionChannel"));
#ifdef ZYXEL_AUTO_WITHOUT_DFS_CHANNEL					
					char *autoskip = (char *)json_object_get_string(json_object_object_get(obj2, "X_ZYXEL_Auto_Channel_Skip"));
#endif
				unsigned int bw = json_object_get_int(json_object_object_get(obj2, "OperatingChannelBandwidth"));
				unsigned int ch = 0;
	
		                if(json_object_get_boolean(json_object_object_get(obj2, "AutoChannelEnable")))
		                        ch = AutoChannel;
		                else
                		        ch = json_object_get_int(json_object_object_get(obj2, "Channel"));


		                if(!strcmp(band,"2.4GHz")){
							if(!strcmp(sideBand, "BelowControlChannel")){
								json_object_object_add(pramJobj, "extcha", json_object_new_int(2));
							}
							else if(!strcmp(sideBand, "AboveControlChannel")){
								json_object_object_add(pramJobj, "extcha", json_object_new_int(1));
							}
                		}
#ifdef TOTAL_INTERFACE_6G
		                else if(!strcmp(band,"5GHz")){ // 5G
					        char *chListAC80 = (char *)json_object_get_string(json_object_object_get(obj2, "X_ZYXEL_AC80_Channels"));
					        char *chListAX160 = (char *)json_object_get_string(json_object_object_get(obj2, "X_ZYXEL_AX160_Channels"));

		                    if(bw==20 && isChannelInList(ch,chList)){
                            	json_object_object_add(pramJobj, "extcha", json_object_new_int(0));
		                    }
                		    else if(bw==40 && isChannelInList(ch,chListLower)){
		                        json_object_object_add(pramJobj, "extcha", json_object_new_int(1));
                		    }
		                    else if(bw==40 && isChannelInList(ch,chListUpper)){
                           		json_object_object_add(pramJobj, "extcha", json_object_new_int(2));
		                    }
                		    else if(bw==80 && isChannelInList(ch,chListAC80)){
		                        json_object_object_add(pramJobj, "extcha", json_object_new_int(0));
                		    }
							else if(bw==160 && isChannelInList(ch,chListAX160)){
		                        json_object_object_add(pramJobj, "extcha", json_object_new_int(0));
                		    }
                		}
		                else if(!strcmp(band,"6GHz")){ // 6G
					        char *chListAC80 = (char *)json_object_get_string(json_object_object_get(obj2, "X_ZYXEL_AC80_Channels"));
					        char *chListAX160 = (char *)json_object_get_string(json_object_object_get(obj2, "X_ZYXEL_AX160_Channels"));

		                    if(bw==20 && isChannelInList(ch,chList)){
                            	json_object_object_add(pramJobj, "extcha", json_object_new_int(0));
		                    }
                		    else if(bw==40 && isChannelInList(ch,chListLower)){
		                        json_object_object_add(pramJobj, "extcha", json_object_new_int(1));
                		    }
		                    else if(bw==40 && isChannelInList(ch,chListUpper)){
                            	json_object_object_add(pramJobj, "extcha", json_object_new_int(2));
		                    }
                		    else if(bw==80 && isChannelInList(ch,chListAC80)){
		                        json_object_object_add(pramJobj, "extcha", json_object_new_int(0));
                		    }
							else if(bw==160 && isChannelInList(ch,chListAX160)){
		                        json_object_object_add(pramJobj, "extcha", json_object_new_int(0));
                		    }
                		}
#else
		                else{ // 5G
#ifdef ZYXEL_AUTO_WITHOUT_DFS_CHANNEL	
							if(!strcmp(autoskip,"UNII-2,UNII-2e")){
								json_object_object_add(pramJobj, "isautowithoutDFS", json_object_new_boolean(true));
							}
							else{
								json_object_object_add(pramJobj, "isautowithoutDFS", json_object_new_boolean(false));
							}
#endif
					char *chListAC80 = (char *)json_object_get_string(json_object_object_get(obj2, "X_ZYXEL_AC80_Channels"));
					char *chListAX160 = (char *)json_object_get_string(json_object_object_get(obj2, "X_ZYXEL_AX160_Channels"));

		                        if(bw==20 && isChannelInList(ch,chList)){
                                		json_object_object_add(pramJobj, "extcha", json_object_new_int(0));
		                        }
                		        else if(bw==40 && isChannelInList(ch,chListLower)){
		                                json_object_object_add(pramJobj, "extcha", json_object_new_int(1));
                		        }
		                        else if(bw==40 && isChannelInList(ch,chListUpper)){
                                		json_object_object_add(pramJobj, "extcha", json_object_new_int(2));
		                        }
                		        else if(bw==80 && isChannelInList(ch,chListAC80)){
		                                json_object_object_add(pramJobj, "extcha", json_object_new_int(0));
                		        }
								else if(bw==160 && isChannelInList(ch,chListAX160)){
		                                json_object_object_add(pramJobj, "extcha", json_object_new_int(0));
                		        }
                		}
#endif
			}
		}

		//json_object_object_add(pramJobj, "SecurityMode", json_object_new_string("None"));
		sprintf(path, "WiFi.SSID.%u", iid.idx[0]);
		SSIDReference = (const char*)path;
		obj2 = json_object_object_get(AccessPointMultiObj, SSIDReference);
		if(obj2){
			json_object_object_add(pramJobj, "MaxAssociatedDevices", JSON_OBJ_COPY(json_object_object_get(obj2, "MaxAssociatedDevices")));
			
			if (json_object_get_boolean(json_object_object_get(obj2, "SSIDAdvertisementEnabled")))
			{
				json_object_object_add(pramJobj, "wlHide", json_object_new_boolean(false));
			}
			else
			{
				json_object_object_add(pramJobj, "wlHide", json_object_new_boolean(true));
			}

			json_object_object_add(pramJobj, "IsolationEnable", JSON_OBJ_COPY(json_object_object_get(obj2, "IsolationEnable")));
			json_object_object_add(pramJobj, "X_ZYXEL_BssIdIsolation", JSON_OBJ_COPY(json_object_object_get(obj2, "X_ZYXEL_BssIdIsolation")));
			
			obj3 = json_object_object_get(obj2, "Accounting");
			if(obj3)
				json_object_object_add(pramJobj, "RadiusAccountingPort", JSON_OBJ_COPY(json_object_object_get(obj3, "ServerPort")));

			obj2 = json_object_object_get(obj2, "Security");
			if(obj2){
				json_object_object_add(pramJobj, "ModesSupported" , JSON_OBJ_COPY(json_object_object_get(obj2, "ModesSupported")));
				json_object_object_add(pramJobj, "SecurityMode", JSON_OBJ_COPY(json_object_object_get(obj2, "ModeEnabled")));
				modeEn = (char *)json_object_get_string(json_object_object_get(obj2, "ModeEnabled"));
				PMF_enable = json_object_get_boolean(json_object_object_get(obj2, "EnableManagementFrameProtection"));
				PMF_method = json_object_get_int(json_object_object_get(obj2, "X_ZYXEL_PmfMethod"));
				if(PMF_enable){
					if(PMF_method){
						json_object_object_add(pramJobj, "wlpmf", json_object_new_string("required"));
					}else{
						json_object_object_add(pramJobj, "wlpmf", json_object_new_string("capable"));
					}
				}else{
					json_object_object_add(pramJobj, "wlpmf", json_object_new_string("disabled"));
				}
				//if(!strcmp("None",modeEn)){
				//	json_object_object_add(pramJobj, "PskDisplay", json_object_new_string("None"));
				//}
				if(!strcmp("WPA2-Personal",modeEn) || !strcmp("None",modeEn) || !strcmp("WPA3-Personal",modeEn) || !strcmp("WPA3-Personal-Transition",modeEn)
#if defined(ZYXEL_WIFI_SUPPORT_WEP_WPA_MIXMODE) || defined(ZYXEL_WIFI_SUPPORT_WPA_ONLY_MODE)
					|| !strcmp("WPA-Personal",modeEn) || !strcmp("WPA-WPA2-Personal",modeEn)
#endif
#ifdef ZYXEL_DPP_R2
					|| !strcmp("DPP",modeEn) || !strcmp("DPP+WPA3-Personal",modeEn) || !strcmp("DPP+WPA3-Personal-Transition",modeEn)
#endif
				){
					if(json_object_get_boolean(json_object_object_get(obj2, "X_ZYXEL_AutoGenPSK"))){
						json_object_object_add(pramJobj, "PskDisplay", JSON_OBJ_COPY(json_object_object_get(obj2, "X_ZYXEL_Auto_PSK")));
					}
					else if(strlen(json_object_get_string(json_object_object_get(obj2, "KeyPassphrase")) ) > 0){
						json_object_object_add(pramJobj, "PskDisplay", JSON_OBJ_COPY(json_object_object_get(obj2, "KeyPassphrase")));
					}
					else{
						json_object_object_add(pramJobj, "PskDisplay", JSON_OBJ_COPY(json_object_object_get(obj2, "PreSharedKey")));
					}
				}
				else{
					json_object_object_add(pramJobj, "PskDisplay", json_object_new_string("N/A"));
				}
				json_object_object_add(pramJobj, "AutoGenPSK", JSON_OBJ_COPY(json_object_object_get(obj2, "X_ZYXEL_AutoGenPSK")));
				json_object_object_add(pramJobj, "AutoGenPSKValue", JSON_OBJ_COPY(json_object_object_get(obj2, "X_ZYXEL_Auto_PSK")));
				json_object_object_add(pramJobj, "RekeyingInterval", JSON_OBJ_COPY(json_object_object_get(obj2, "RekeyingInterval")));
				json_object_object_add(pramJobj, "encryp", JSON_OBJ_COPY(json_object_object_get(obj2, "X_ZYXEL_Encryption")));
				json_object_object_add(pramJobj, "RadiusServerIPAddr", JSON_OBJ_COPY(json_object_object_get(obj2, "RadiusServerIPAddr")));
				json_object_object_add(pramJobj, "RadiusServerPort", JSON_OBJ_COPY(json_object_object_get(obj2, "RadiusServerPort")));
				json_object_object_add(pramJobj, "RadiusSecret", JSON_OBJ_COPY(json_object_object_get(obj2, "RadiusSecret")));
				json_object_object_add(pramJobj, "X_ZYXEL_Preauth", JSON_OBJ_COPY(json_object_object_get(obj2, "X_ZYXEL_Preauth")));
				json_object_object_add(pramJobj, "X_ZYXEL_ReauthInterval", JSON_OBJ_COPY(json_object_object_get(obj2, "X_ZYXEL_ReauthInterval")));				

#if defined(ZYXEL_WIFI_SUPPORT_WEP_MODE)
				json_object_object_add(pramJobj, "AutoGenWepKey", JSON_OBJ_COPY(json_object_object_get(obj2, "X_ZYXEL_AutoGenWepKey")));
				json_object_object_add(pramJobj, "WEPKey", JSON_OBJ_COPY(json_object_object_get(obj2, "WEPKey")));
				json_object_object_add(pramJobj, "X_ZYXEL_WEPKey2", JSON_OBJ_COPY(json_object_object_get(obj2, "X_ZYXEL_WEPKey2")));
				json_object_object_add(pramJobj, "X_ZYXEL_WEPKey3", JSON_OBJ_COPY(json_object_object_get(obj2, "X_ZYXEL_WEPKey3")));
				json_object_object_add(pramJobj, "X_ZYXEL_WEPKey4", JSON_OBJ_COPY(json_object_object_get(obj2, "X_ZYXEL_WEPKey4")));
				json_object_object_add(pramJobj, "X_ZYXEL_WEP64Key1", JSON_OBJ_COPY(json_object_object_get(obj2, "X_ZYXEL_WEP64Key1")));
				json_object_object_add(pramJobj, "X_ZYXEL_WEP64Key2", JSON_OBJ_COPY(json_object_object_get(obj2, "X_ZYXEL_WEP64Key2")));
				json_object_object_add(pramJobj, "X_ZYXEL_WEP64Key3", JSON_OBJ_COPY(json_object_object_get(obj2, "X_ZYXEL_WEP64Key3")));
				json_object_object_add(pramJobj, "X_ZYXEL_WEP64Key4", JSON_OBJ_COPY(json_object_object_get(obj2, "X_ZYXEL_WEP64Key4")));
				json_object_object_add(pramJobj, "AutoGenWepValue", JSON_OBJ_COPY(json_object_object_get(obj2, "X_ZYXEL_Auto_WepKey26")));
				json_object_object_add(pramJobj, "AutoGenWep64Value", JSON_OBJ_COPY(json_object_object_get(obj2, "X_ZYXEL_Auto_WepKey10")));
				json_object_object_add(pramJobj, "X_ZYXEL_WEPAuthentication", JSON_OBJ_COPY(json_object_object_get(obj2, "X_ZYXEL_WEPAuthentication")));
				json_object_object_add(pramJobj, "X_ZYXEL_WEPEncryption", JSON_OBJ_COPY(json_object_object_get(obj2, "X_ZYXEL_WEPEncryption")));
				json_object_object_add(pramJobj, "X_ZYXEL_WepModeSelect", JSON_OBJ_COPY(json_object_object_get(obj2, "X_ZYXEL_WepModeSelect")));
				json_object_object_add(pramJobj, "X_ZYXEL_DefaultKeyID", JSON_OBJ_COPY(json_object_object_get(obj2, "X_ZYXEL_DefaultKeyID")));
#endif
			}
		}

		// SSID Subnet
		IID_INIT(subnetIid);
		while(zcfgFeObjJsonGetNextWithoutUpdate(RDM_OID_DHCPV4_SRV_SUBNET, &subnetIid, &subnetObj) == ZCFG_SUCCESS){
			sscanf(json_object_get_string(json_object_object_get(subnetObj, "Interface")), "WiFi.SSID.%u", &subnetInterface);
			
			
			if(subnetInterface == iid.idx[0]){
				json_object_object_add(pramJobj, "wlSubnetState", JSON_OBJ_COPY(json_object_object_get(subnetObj, "Enable")));
				json_object_object_add(pramJobj, "MinAddress", JSON_OBJ_COPY(json_object_object_get(subnetObj, "MinAddress")));
				json_object_object_add(pramJobj, "MaxAddress", JSON_OBJ_COPY(json_object_object_get(subnetObj, "MaxAddress")));
				json_object_object_add(pramJobj, "SubnetMask", JSON_OBJ_COPY(json_object_object_get(subnetObj, "SubnetMask")));
				json_object_object_add(pramJobj, "LANIP", JSON_OBJ_COPY(json_object_object_get(subnetObj, "LANIP")));
			}
			zcfgFeJsonObjFree(subnetObj);
		}

		json_object_array_add(Jarray, pramJobj);
		zcfgFeJsonObjFree(obj);
	}

#ifdef ZYXEL_ONESSID
	zcfgFeJsonObjFree(OneSsidObj);
#endif
	zcfgFeJsonObjFree(RadioMultiObj);
	zcfgFeJsonObjFree(AccessPointMultiObj);
	zcfgFeJsonObjFree(subnetObj);
	
	return ret;
}

void zcfgFeDalShowWifiGeneral(struct json_object *Jarray){

	int i, len = 0;
	struct json_object *obj = NULL;
	char channel[16] = {0};
	
	if(json_object_get_type(Jarray) != json_type_array){
		ZOS_PK_M("wrong Jobj format!\n");
		return;
	}

	ZOS_PK_M("%-7s %-8s %-35s %-10s %-10s %-10s %-12s %-20s %-20s %-8s\n",
		    "Index", "Band", "SSID", "Enable", "Bandwidth", "Channel", "MaxDevices", "SecurityMode", "PskValue", "PMF");
	
	len = json_object_array_length(Jarray);
	for(i=0;i<len;i++){
		obj = json_object_array_get_idx(Jarray, i);
		if(obj != NULL){
			if(json_object_get_boolean(json_object_object_get(obj, "AutoChannelEnable")))
				ZOS_STRNCPY(channel, "Auto", sizeof(channel));
			else
				sprintf(channel, "%llu", json_object_get_int(json_object_object_get(obj, "channel")));

			/*
				Bug #48715: 
				Security issue: "Cfg wlan get" command will show hidden preset and hidden backhaul SSID and password.
				Expectation: Need to remove this in the cfg wlan get command.
				This is for all Multy Pro supported devices with CLI command support.
				Solution: Hide Preset and Backhaul Wifi information. Skip if X_ZYXEL_Attribute is not equal to 0.
			*/
			if(json_object_get_int(json_object_object_get(obj, "X_ZYXEL_Attribute"))==0){
			ZOS_PK_M("%-7llu %-8s %-35s %-10u %-10s %-10s %-12llu %-20s %-20s %-8s\n",
			    json_object_get_int(json_object_object_get(obj, "Index")),
			    json_object_get_string(json_object_object_get(obj, "band")),
			    json_object_get_string(json_object_object_get(obj, "SSID")),
			    json_object_get_boolean(json_object_object_get(obj, "wlEnable")),
			    json_object_get_string(json_object_object_get(obj, "bandwidth")),
			    channel,
			    json_object_get_int(json_object_object_get(obj, "MaxAssociatedDevices")),
			    json_object_get_string(json_object_object_get(obj, "SecurityMode")),
				strcmp(json_object_get_string(json_object_object_get(obj, "SecurityMode")),"None")?json_object_get_string(json_object_object_get(obj, "PskDisplay")):"None",
				json_object_get_string(json_object_object_get(obj, "wlpmf")));
			}
		}
	}
	
}

zcfgRet_t compareWlObj(struct json_object *Jobj, bool *apply) {

	zcfgRet_t ret = ZCFG_SUCCESS;
	objIndex_t SsidIid={0};
	objIndex_t RadioIid={0};
	objIndex_t APSecIid={0};
	objIndex_t APIid={0};
	struct json_object *SsidObj = NULL;
	struct json_object *RadioObj = NULL;
	struct json_object *APObj = NULL;
	struct json_object *APSecObj = NULL;
	const char *tmpLowerLayer = NULL;
	int index = 0, PMF_method = 0;
	bool mainssid, wlEnableGuest_ori, PMF_enable = true;
	uint8_t tmpRadioIndex;
	const char *band = NULL;
	char *modeEn_ori = NULL;;
	char modeEn[32] = {0};
	bool autogen_psk = false, autogen_psk_orig = false;
#if defined(ZYXEL_RADIO_MAIN_SSID_INDEPENDENT) && !defined(ACEN_CUSTOMIZATION)
	//No Sync radio & SSID for wifi button behavior for ACEN CUSTOMIZATION
	bool ssidenable = false, radioenable = false;
#endif
#ifdef ZYXEL_WLAN_PARTIAL_RELOAD_ENHANCE
	bool autoGenWepKey = false;
#endif

#ifdef ZYXEL_ONESSID

	struct json_object *OneSsidObj = NULL;
	objIndex_t OneSsidIid={0};
	OneSsidObj = json_object_new_object();
	IID_INIT(OneSsidIid);
	if(zcfgFeObjJsonGetWithoutUpdate(RDM_OID_WIFI_ONE_SSID, &OneSsidIid, &OneSsidObj) == ZCFG_SUCCESS) {
		oneSsidEnable_ori = json_object_get_boolean(json_object_object_get(OneSsidObj, "Enable"));
	}
#endif

	autogen_psk = json_object_get_boolean(json_object_object_get(Jobj, "AutoGenPSK"));
	index = json_object_get_int(json_object_object_get(Jobj, "Index"));
	SsidIid.level = 1;
	SsidIid.idx[0] = index;
	if((ret = zcfgFeObjJsonGet(RDM_OID_WIFI_SSID, &SsidIid, &SsidObj)) != ZCFG_SUCCESS)
		return ret;
	tmpLowerLayer = json_object_get_string(json_object_object_get(SsidObj, "LowerLayers"));
	sscanf(tmpLowerLayer, "WiFi.Radio.%hhu", &tmpRadioIndex);
	RadioIid.level = 1;
	RadioIid.idx[0] = tmpRadioIndex;
	if((ret = zcfgFeObjJsonGet(RDM_OID_WIFI_RADIO, &RadioIid, &RadioObj)) != ZCFG_SUCCESS)
		return ret;

	APIid.level = 1;
	APIid.idx[0] = index;
	if((ret = zcfgFeObjJsonGet(RDM_OID_WIFI_ACCESS_POINT, &APIid, &APObj)) != ZCFG_SUCCESS)
		return ret;

	APSecIid.level = 1;
	APSecIid.idx[0] = index;
	if((ret = zcfgFeObjJsonGet(RDM_OID_WIFI_ACCESS_POINT_SEC, &APSecIid, &APSecObj)) != ZCFG_SUCCESS)
		return ret;


	mainssid = json_object_get_boolean(json_object_object_get(SsidObj, "X_ZYXEL_MainSSID"));
	SSID_ori = json_object_get_string(json_object_object_get(SsidObj, "SSID"));
#ifdef ABUU_CUSTOMIZATION
	upRate_ori = json_object_get_int(json_object_object_get(SsidObj, "X_ZYXEL_UpstreamRate")) / MBITS2KBITS;
	downRate_ori = json_object_get_int(json_object_object_get(SsidObj, "X_ZYXEL_DownstreamRate")) / MBITS2KBITS;
#else
	upRate_ori = json_object_get_int(json_object_object_get(SsidObj, "X_ZYXEL_UpstreamRate"));
	downRate_ori = json_object_get_int(json_object_object_get(SsidObj, "X_ZYXEL_DownstreamRate"));
#endif
#if defined(ZYXEL_RADIO_MAIN_SSID_INDEPENDENT) && !defined(ACEN_CUSTOMIZATION)
	//No Sync radio & SSID for wifi button behavior for ACEN CUSTOMIZATION
	ssidenable = json_object_get_boolean(json_object_object_get(SsidObj, "Enable"));
	radioenable = json_object_get_boolean(json_object_object_get(RadioObj, "Enable"));
	if(ssidenable && radioenable)
		wlEnable_ori = true;
	else
		wlEnable_ori = false;
#else
	wlEnable_ori = json_object_get_boolean(json_object_object_get(SsidObj, "Enable"));
#endif
	X_ZYXEL_Multicast_Fwd_ori = json_object_get_boolean(json_object_object_get(SsidObj, "X_ZYXEL_Multicast_Fwd"));
	bandwidth_ori = json_object_get_int(json_object_object_get(RadioObj, "OperatingChannelBandwidth"));
	if(json_object_get_boolean(json_object_object_get(RadioObj, "X_ZYXEL_OBSS_coex")))
		bandwidth_ori = 0;

	band = json_object_get_string(json_object_object_get(RadioObj, "OperatingFrequencyBand"));
	if(json_object_get_boolean(json_object_object_get(RadioObj, "AutoChannelEnable")))
		channel_ori = AutoChannel;
	else
		channel_ori = json_object_get_int(json_object_object_get(RadioObj, "Channel"));

	char *sideBand_ori = (char *)json_object_get_string(json_object_object_get(RadioObj, "ExtensionChannel"));
	MaxAssociatedDevices_ori = json_object_get_int(json_object_object_get(APObj, "MaxAssociatedDevices"));
	wlHide_ori = json_object_get_boolean(json_object_object_get(APObj, "SSIDAdvertisementEnabled"));
	if(wlEnableGuest){
		if(json_object_get_boolean(json_object_object_get(APObj, "IsolationEnable")))
			wlGwMode_ori = "0";
		else
			wlGwMode_ori = "1";
	}
	else
		wlGwMode_ori = "0";
	wlEnableGuest_ori = json_object_get_boolean(json_object_object_get(APObj, "X_ZYXEL_BssIdIsolation"));
	psk_value_ori = json_object_get_string(json_object_object_get(APSecObj, "KeyPassphrase"));
	RekeyingInterval_ori = json_object_get_int(json_object_object_get(APSecObj, "RekeyingInterval"));
	modeEn_ori = (char *)json_object_get_string(json_object_object_get(APSecObj, "ModeEnabled"));
	encryp_ori = json_object_get_string(json_object_object_get(APSecObj, "X_ZYXEL_Encryption"));
	autogen_psk_orig = json_object_get_boolean(json_object_object_get(APObj, "X_ZYXEL_AutoGenPSK"));
	PMF_enable = json_object_get_boolean(json_object_object_get(APSecObj, "EnableManagementFrameProtection"));
	PMF_method = json_object_get_int(json_object_object_get(APSecObj, "X_ZYXEL_PmfMethod"));
	if(PMF_enable){
		if(PMF_method){
			wlpmf_ori = "required";
		}else{
			wlpmf_ori = "capable";

		}
	}else{
			wlpmf_ori = "disabled";

	}
	//char *chList = (char *)json_object_get_string(json_object_object_get(RadioObj, "PossibleChannels"));

	if(!strcmp(band,"2.4GHz")){
		if(!strcmp(sideBand_ori, "BelowControlChannel"))
			extcha_ori = 2;
		else if(!strcmp(sideBand_ori, "AboveControlChannel"))
			extcha_ori = 1;
	}
	// check card page case
	if(wlEnable != wlEnable_ori){
		*apply = true;
		goto compare_done;
	}
#ifdef TOTAL_INTERFACE_6G
	if((wpaMode == NULL && !owe) || SSID == NULL || psk_value == NULL){
#else
	if(wpaMode == NULL || SSID == NULL || psk_value == NULL){
#endif
		*apply = false;
		goto compare_done;
	}
#ifdef ZYXEL_WLAN_PARTIAL_RELOAD_ENHANCE
	autoGenWepKey = json_object_get_boolean(json_object_object_get(Jobj, "AutoGenWepKey"));
	autoGenWepKey_ori = json_object_get_boolean(json_object_object_get(APObj, "X_ZYXEL_AutoGenWepKey"));

	if (mainssid) {	
		//when modify wlhide,the new value and old value are the same, because the value of wlhide is negated when it is set to RDM
		if ((strcmp(SSID_ori, SSID) || autoGenWepKey != autoGenWepKey_ori || strcmp(psk_value,psk_value_ori)) || wlHide == wlHide_ori) {
			*apply = true;
			goto compare_done;
		}
	}
#endif 
#ifdef TOTAL_INTERFACE_6G
    if (owe)
        ZOS_STRNCPY(modeEn,"OWE", sizeof(modeEn));
	else if(!strcmp(wpaMode,"wpa2pskwpa3sae"))
#else
	if(!strcmp(wpaMode,"wpa2pskwpa3sae"))
#endif
		ZOS_STRNCPY(modeEn,"WPA3-Personal-Transition", sizeof(modeEn));
	else if(!strcmp(wpaMode,"wpa3sae"))
		ZOS_STRNCPY(modeEn,"WPA3-Personal", sizeof(modeEn));
	else if(!strcmp(wpaMode,"wpa2psk"))
		ZOS_STRNCPY(modeEn,"WPA2-Personal", sizeof(modeEn));
#if defined(ZYXEL_WIFI_SUPPORT_WEP_WPA_MIXMODE) || defined(ZYXEL_WIFI_SUPPORT_WPA_ONLY_MODE)
	else if (!strcmp(wpaMode,"wpapsk"))
		ZOS_STRNCPY(modeEn,"WPA-Personal", sizeof(modeEn));
	else if(!strcmp(wpaMode,"wpawpa2psk"))
		ZOS_STRNCPY(modeEn,"WPA-WPA2-Personal", sizeof(modeEn));
#endif
	else
		ZOS_STRNCPY(modeEn,"None", sizeof(modeEn));

	if(!strcmp("WPA2-Personal",modeEn_ori) || !strcmp("WPA3-Personal-Transition",modeEn_ori) ||
#if defined(ZYXEL_WIFI_SUPPORT_WEP_WPA_MIXMODE) || defined(ZYXEL_WIFI_SUPPORT_WPA_ONLY_MODE)
		!strcmp("WPA-Personal",modeEn_ori) || !strcmp("WPA-WPA2-Personal",modeEn_ori) ||
#endif
#ifdef TOTAL_INTERFACE_6G
		!strcmp("OWE",modeEn_ori) ||
#endif
		!strcmp("WPA3-Personal",modeEn_ori))
		secMode_ori = SLIDER_POS_MORESECURE;
	else if (!strcmp("None",modeEn_ori))
		secMode_ori = SLIDER_POS_NONE;
	else
		secMode_ori = SLIDER_POS_BASIC;
		
		
	if ( secMode != secMode_ori){
		zcfgLog(ZCFG_LOG_INFO, "Wifi:security mode changed!");
	}

	if(mainssid){
		if ( !strcmp(SSID_ori,SSID) && (upRate_ori == upRate) && (downRate == downRate_ori) &&
			(wlEnable == wlEnable_ori) && (channel_ori == channel) && (bandwidth == bandwidth_ori) &&
			(MaxAssociatedDevices_ori == MaxAssociatedDevices) && (wlHide != wlHide_ori)
			&& !strcmp(psk_value,psk_value_ori) && (RekeyingInterval == RekeyingInterval_ori) &&
			(secMode == secMode_ori) && !strcmp(modeEn_ori, modeEn) && !strcmp(encryp_ori, encryp) && (autogen_psk_orig == autogen_psk)
			&& (X_ZYXEL_Multicast_Fwd_ori == X_ZYXEL_Multicast_Fwd) && (extcha == extcha_ori)
			&& (wlBssidBlock == wlEnableGuest_ori) && (wlpmf != NULL && !strncmp(wlpmf,wlpmf_ori,strlen(wlpmf)))
#ifdef ZYXEL_ONESSID
			&& (oneSsidEnable_ori == oneSsidEnable)
#endif
			){
			*apply = false;
			goto compare_done;
		}
	}
	else{
		if ( !strcmp(SSID_ori,SSID) && (upRate_ori == upRate) && (downRate == downRate_ori) &&
			(wlEnable == wlEnable_ori) && (wlHide != wlHide_ori) && !strcmp(psk_value,psk_value_ori) && (autogen_psk_orig == autogen_psk)
			&& !strcmp(wlGwMode,wlGwMode_ori) && (wlEnableGuest == wlEnableGuest_ori) &&
#ifdef ABUU_CUSTOMIZATION
			(secMode == secMode_ori) &&
#endif
			!strcmp(modeEn_ori, modeEn) && !strcmp(encryp_ori, encryp) && (RekeyingInterval == RekeyingInterval_ori) &&
			(wlpmf != NULL && !strncmp(wlpmf,wlpmf_ori,strlen(wlpmf)))
			) {
			*apply = false;
			goto compare_done;
		}
	}

compare_done:
#ifdef ZYXEL_ONESSID
	if(OneSsidObj)
		zcfgFeJsonObjFree(OneSsidObj);
#endif
	if(SsidObj)
		zcfgFeJsonObjFree(SsidObj);
	if(RadioObj)
		zcfgFeJsonObjFree(RadioObj);
	if(APSecObj)
		zcfgFeJsonObjFree(APSecObj);
	return ret;
}

zcfgRet_t setAllWlObjects(struct json_object *Jobj){
	zcfgRet_t ret = ZCFG_SUCCESS;

#ifdef ZYXEL_ONESSID
	int index=0;
	size_t len = 0;
	size_t tail_len = 0;
	char *str = NULL , *X_ZYXEL_SplitSSIDSuffix = NULL;
	bool oneSsidEnable_ori2 = false;
	bool change = false;
	if(wifiOneSsidObj)
	{
		if(json_object_object_get(Jobj, "Index") != NULL){
			index =  json_object_get_int(json_object_object_get(Jobj,"Index"));
		}
#ifdef ZYXEL_WEB_WIRELESS_NEW_VERSION_ONE //sync Mastermain and masterGuest when index is 1 or 2
		objIndex_t syncOneSsidIid = {0};
		struct json_object *syncOneSsidObj = NULL;

		IID_INIT(syncOneSsidIid);
		if(zcfgFeObjJsonGetWithoutUpdate(RDM_OID_WIFI_ONE_SSID, &syncOneSsidIid, &syncOneSsidObj) == ZCFG_SUCCESS){
			int en_old = json_object_get_boolean(json_object_object_get(syncOneSsidObj, "Enable"));
			int en_new = json_object_get_boolean(json_object_object_get(wifiOneSsidObj, "Enable"));
			if(en_old == en_new)
				goto onessid_done;
		}

		zcfgFeObjJsonBlockedSet(RDM_OID_WIFI_ONE_SSID, &wifiOneSsidIid, wifiOneSsidObj, NULL);
		objIndex_t syncSsidIid = {0};
		struct json_object *syncSsidObj = NULL;

		syncSsidIid.level = 1;
		syncSsidIid.idx[0] = json_object_get_int(json_object_object_get(Jobj,"Index"));

		// ssid/ap/sec
		if(zcfgFeObjJsonGetWithoutUpdate(RDM_OID_WIFI_SSID, &syncSsidIid, &syncSsidObj) != ZCFG_SUCCESS){
			ZOS_PK_M("%s : Get RDM_OID_WIFI_SSID object failed.\n",__FUNCTION__);
		}

		json_object_object_add(wifiSsidObj, "X_ZYXEL_MasterMain", JSON_OBJ_COPY(json_object_object_get(syncSsidObj, "X_ZYXEL_MasterMain")));
		json_object_object_add(wifiSsidObj, "X_ZYXEL_MasterGuest", JSON_OBJ_COPY(json_object_object_get(syncSsidObj, "X_ZYXEL_MasterGuest")));
		json_object_object_add(wifiSsidObj, "X_ZYXEL_MasterMainSSID", JSON_OBJ_COPY(json_object_object_get(syncSsidObj, "X_ZYXEL_MasterMainSSID")));
		json_object_object_add(wifiSsidObj, "X_ZYXEL_MasterGuestSSID", JSON_OBJ_COPY(json_object_object_get(syncSsidObj, "X_ZYXEL_MasterGuestSSID")));
		json_object_object_add(wifiSsidObj, "X_ZYXEL_MasterMainPassword", JSON_OBJ_COPY(json_object_object_get(syncSsidObj, "X_ZYXEL_MasterMainPassword")));
		json_object_object_add(wifiSsidObj, "X_ZYXEL_MasterGuestPassword", JSON_OBJ_COPY(json_object_object_get(syncSsidObj, "X_ZYXEL_MasterGuestPassword")));
		if(syncSsidObj) json_object_put(syncSsidObj);

onessid_done:
		if(syncOneSsidObj) json_object_put(syncOneSsidObj);

#else
	zcfgFeObjJsonSetWithoutApply(RDM_OID_WIFI_ONE_SSID, &wifiOneSsidIid, wifiOneSsidObj, NULL);
#endif
	}
#endif
	if(wifiApObj) zcfgFeObjJsonSetWithoutApply(RDM_OID_WIFI_ACCESS_POINT, &wifiApIid, wifiApObj, NULL);
	if(wifiAccObj) zcfgFeObjJsonSetWithoutApply(RDM_OID_WIFI_ACCESS_POINT_ACCOUNTING, &wifiAccIid, wifiAccObj, NULL);
#ifdef ABVG_CUSTOMIZATION
	if(wifiSecObj) zcfgFeObjJsonSet(RDM_OID_WIFI_ACCESS_POINT_SEC, &wifiSecIid, wifiSecObj, NULL);
#else
	if(wifiSecObj) zcfgFeObjJsonSetWithoutApply(RDM_OID_WIFI_ACCESS_POINT_SEC, &wifiSecIid, wifiSecObj, NULL);
#endif
	if(wifiRadioObj) zcfgFeObjJsonSetWithoutApply(RDM_OID_WIFI_RADIO, &wifiRadioIid, wifiRadioObj, NULL);
#ifdef CONFIG_ZCFG_BE_MODULE_WLAN_SCHEDULER
	if(wifiSchedObj) zcfgFeObjJsonSetWithoutApply(RDM_OID_WLAN_SCHEDULER, &wifiSchedIid, wifiSchedObj, NULL);
#endif
	if(wifiSsidObj)zcfgFeObjJsonBlockedSet(RDM_OID_WIFI_SSID, &wifiSsidIid, wifiSsidObj, NULL);
#ifdef ZYXEL_ONESSID
	if((index == 1) && (wifiOneSsidObj != NULL) )
	{
		oneSsidEnable_ori2 =  json_object_get_boolean(json_object_object_get(Jobj,"oneSsidEnable_ori"));
		if((oneSsidEnable == true) && (oneSsidEnable_ori2 == false))
		{
			objIndex_t ssidObjIid;
			struct json_object *ssidObj = NULL;

			IID_INIT(ssidObjIid);
			while(zcfgFeObjJsonGetNextWithoutUpdate(RDM_OID_WIFI_SSID, &ssidObjIid, &ssidObj) == ZCFG_SUCCESS) {
				X_ZYXEL_SplitSSIDSuffix = json_object_get_string(json_object_object_get(ssidObj, "X_ZYXEL_SplitSSIDSuffix"));
				if((json_object_get_int(json_object_object_get(ssidObj, "X_ZYXEL_Attribute")) == 0) && (strlen(X_ZYXEL_SplitSSIDSuffix) > 0)) {
					str = json_object_get_string(json_object_object_get(ssidObj, "SSID"));
					len = strlen(str);
					tail_len = strlen(X_ZYXEL_SplitSSIDSuffix);

					if (strcmp(str + len - tail_len, X_ZYXEL_SplitSSIDSuffix) == 0) {
						str[len - tail_len] = '\0'; // remove ssidObj->X_ZYXEL_SplitSSIDSuffix string
						json_object_object_add(ssidObj, "SSID", json_object_new_string(str));
						change = true;
					}
					if(change){
						if(zcfgFeObjJsonBlockedSet(RDM_OID_WIFI_SSID, &ssidObjIid, ssidObj, NULL) != ZCFG_SUCCESS) {
							zcfgLog(ZCFG_LOG_ERR, "%s : Set WiFi.SSID.%d fail\n", __FUNCTION__, ssidObjIid.idx[0]);
						}
					}
				}
				zcfgFeJsonObjFree(ssidObj);
			}
		}
		else if((oneSsidEnable == false) && (oneSsidEnable_ori2 == true))
		{
			objIndex_t ssidObjIid;
			struct json_object *ssidObj = NULL;
			
			int main2gFound = 0, main5gFound = 0;
			char lowerlayers[20] = {0};
			char main_2G[33]={0} , guest1_2G[33]={0};
			
			IID_INIT(ssidObjIid);
			while(zcfgFeObjJsonGetNextWithoutUpdate(RDM_OID_WIFI_SSID, &ssidObjIid, &ssidObj) == ZCFG_SUCCESS) {
				X_ZYXEL_SplitSSIDSuffix = json_object_get_string(json_object_object_get(ssidObj, "X_ZYXEL_SplitSSIDSuffix"));

				/* For USA Product */
				if(access(IS_USA_PRODUCT_TMP_FILE,F_OK) == 0)
				{
					str = json_object_get_string(json_object_object_get(ssidObj, "SSID"));
					if (json_object_get_boolean(json_object_object_get(ssidObj, "X_ZYXEL_MainSSID"))) {
						ZOS_STRCPY_M(lowerlayers, json_object_get_string(json_object_object_get(ssidObj, "LowerLayers")));
						if (strncmp(lowerlayers, "WiFi.Radio.1", strlen("WiFi.Radio.1")) == 0) {
							main2gFound = ssidObjIid.idx[0];
							ZOS_STRCPY_M(main_2G , str);
						} else if (strncmp(lowerlayers, "WiFi.Radio.2", strlen("WiFi.Radio.2")) == 0) {
							main5gFound = ssidObjIid.idx[0];
							ZOS_STRCPY_M(str, main_2G);
							ZOS_STRCAT(str , "_5G", 32);
						}
					}
					else if ((main2gFound) && (ssidObjIid.idx[0] == (main2gFound + 1))) { //2g guest1
						ZOS_STRCPY_M(guest1_2G, str);
					}
					else if ((main5gFound) && (ssidObjIid.idx[0] == (main5gFound + 1))) { //5g guest1
						ZOS_STRCPY_M(str, guest1_2G);
						ZOS_STRCAT(str , "_5G", 32);
					}
					
					json_object_object_add(ssidObj, "SSID", json_object_new_string(str));
					if(zcfgFeObjJsonBlockedSet(RDM_OID_WIFI_SSID, &ssidObjIid, ssidObj, NULL) != ZCFG_SUCCESS) {
						zcfgLog(ZCFG_LOG_ERR, "%s : Set WiFi.SSID.%d fail\n", __FUNCTION__, ssidObjIid.idx[0]);
					}
				}
				else if((json_object_get_int(json_object_object_get(ssidObj, "X_ZYXEL_Attribute")) == 0) && (strlen(X_ZYXEL_SplitSSIDSuffix) > 0)) {
					change = true;
					str = json_object_get_string(json_object_object_get(ssidObj, "SSID"));
					ZOS_STRCAT(str , X_ZYXEL_SplitSSIDSuffix, 32);
					json_object_object_add(ssidObj, "SSID", json_object_new_string(str));

					if(change){
						if(zcfgFeObjJsonBlockedSet(RDM_OID_WIFI_SSID, &ssidObjIid, ssidObj, NULL) != ZCFG_SUCCESS) {
							zcfgLog(ZCFG_LOG_ERR, "%s : Set WiFi.SSID.%d fail\n", __FUNCTION__, ssidObjIid.idx[0]);
						}
					}
				}
				zcfgFeJsonObjFree(ssidObj);
			}
		}
	}
#endif
	if(wifiSubnetObj) zcfgFeObjJsonBlockedSet(RDM_OID_DHCPV4_SRV_SUBNET, &wifiSubnetIid, wifiSubnetObj, NULL);
#ifdef WIFI_ONESSID_SECURITY_SYNC
	if(syncWifiSecObj) zcfgFeObjJsonBlockedSet(RDM_OID_WIFI_ACCESS_POINT_SEC, &syncWifiSecIid, syncWifiSecObj, NULL);
#endif //WIFI_ONESSID_SECURITY_SYNC
	return ret;
}

zcfgRet_t setAllWlObjectsWithoutApply(struct json_object *Jobj){
	zcfgRet_t ret = ZCFG_SUCCESS;

#ifdef ZYXEL_ONESSID
	if(wifiOneSsidObj) zcfgFeObjJsonSetWithoutApply(RDM_OID_WIFI_ONE_SSID, &wifiOneSsidIid, wifiOneSsidObj, NULL);
#endif
	if(wifiApObj) zcfgFeObjJsonSetWithoutApply(RDM_OID_WIFI_ACCESS_POINT, &wifiApIid, wifiApObj, NULL);
	if(wifiAccObj) zcfgFeObjJsonSetWithoutApply(RDM_OID_WIFI_ACCESS_POINT_ACCOUNTING, &wifiAccIid, wifiAccObj, NULL);
	if(wifiSecObj) zcfgFeObjJsonSetWithoutApply(RDM_OID_WIFI_ACCESS_POINT_SEC, &wifiSecIid, wifiSecObj, NULL);
	if(wifiRadioObj) zcfgFeObjJsonSetWithoutApply(RDM_OID_WIFI_RADIO, &wifiRadioIid, wifiRadioObj, NULL);
#ifdef CONFIG_ZCFG_BE_MODULE_WLAN_SCHEDULER
	if(wifiSchedObj) zcfgFeObjJsonSetWithoutApply(RDM_OID_WLAN_SCHEDULER, &wifiSchedIid, wifiSchedObj, NULL);
#endif
	if(wifiSsidObj)zcfgFeObjJsonSetWithoutApply(RDM_OID_WIFI_SSID, &wifiSsidIid, wifiSsidObj, NULL);
	if(wifiSubnetObj) zcfgFeObjJsonSetWithoutApply(RDM_OID_DHCPV4_SRV_SUBNET, &wifiSubnetIid, wifiSubnetObj, NULL);
#ifdef WIFI_ONESSID_SECURITY_SYNC
	if(syncWifiSecObj) zcfgFeObjJsonSetWithoutApply(RDM_OID_WIFI_ACCESS_POINT_SEC, &syncWifiSecIid, syncWifiSecObj, NULL);
#endif //WIFI_ONESSID_SECURITY_SYNC
	return ret;
}

zcfgRet_t freeAllWlObjects(){
	zcfgRet_t ret = ZCFG_SUCCESS;

#ifdef ZYXEL_ONESSID
	if(wifiOneSsidObj) json_object_put(wifiOneSsidObj);
#endif

	if(wifiRadioObj) json_object_put(wifiRadioObj); 
	if(wifiSsidObj) json_object_put(wifiSsidObj);
	if(wifiApWpsObj) json_object_put(wifiApWpsObj);
	if(wifiApObj) json_object_put(wifiApObj);
	if(wifiAccObj) json_object_put(wifiAccObj);
	if(wifiSecObj) json_object_put(wifiSecObj);
#ifdef CONFIG_ZCFG_BE_MODULE_WLAN_SCHEDULER
	if(wifiSchedObj) json_object_put(wifiSchedObj);
#endif
#ifdef WIFI_ONESSID_SECURITY_SYNC
	if(syncWifiSecObj) json_object_put(syncWifiSecObj);
#endif //WIFI_ONESSID_SECURITY_SYNC
	if(wifiSubnetObj) json_object_put(wifiSubnetObj);

	return ret;
}

zcfgRet_t getBasicWlInfo(struct json_object *Jobj){
	zcfgRet_t ret = ZCFG_SUCCESS;

#ifdef ZYXEL_ONESSID
	if(json_object_object_get(Jobj, "oneSsidEnable") != NULL){
		oneSsidEnable = json_object_get_boolean(json_object_object_get(Jobj, "oneSsidEnable"));
		oneSsidEnable_ori = json_object_get_boolean(json_object_object_get(Jobj, "oneSsidEnable"));
	}
	else {
		oneSsidEnable = json_object_get_boolean(json_object_object_get(wifiOneSsidObj, "oneSsidEnable"));
		oneSsidEnable_ori = json_object_get_boolean(json_object_object_get(wifiOneSsidObj, "oneSsidEnable"));
	}
#endif

	wlEnable              = json_object_get_boolean(json_object_object_get(Jobj, "wlEnable"));
#ifdef ZYXEL_AUTO_WITHOUT_DFS_CHANNEL
	isautowithoutDFS	  = json_object_get_boolean(json_object_object_get(Jobj, "isautowithoutDFS"));
#endif
	SSID                  = json_object_get_string(json_object_object_get(Jobj, "SSID"));
	X_ZYXEL_Multicast_Fwd = json_object_get_boolean(json_object_object_get(Jobj, "X_ZYXEL_Multicast_Fwd"));
	upRate                = json_object_get_int(json_object_object_get(Jobj, "upRate"));
	downRate              = json_object_get_int(json_object_object_get(Jobj, "downRate"));

	//WiFi Radio
	div_wifiAdvance = json_object_get_boolean(json_object_object_get(Jobj, "div_wifiAdvance"));
	bandwidth       = json_object_get_int(json_object_object_get(Jobj, "bandwidth"));
	extcha          = json_object_get_int(json_object_object_get(Jobj, "extcha"));
	if(json_object_get_string(json_object_object_get(Jobj, "channel")) && !strcasecmp("auto", json_object_get_string(json_object_object_get(Jobj, "channel"))))
		channel = 0; // if "auto" then change it to 0
	else
		channel = json_object_get_int(json_object_object_get(Jobj, "channel"));

#if defined(ECONET_PLATFORM)
	if(json_object_get_int(json_object_object_get(Jobj, "channel_changed")))
		ZOS_SYSTEM("/userfs/bin/mapd_cli /tmp/mapd_ctrl ch_change_notification 1");
#endif

	//WiFi Access Point
	MaxAssociatedDevices = json_object_get_int(json_object_object_get(Jobj, "MaxAssociatedDevices"));
	wlHide               = json_object_get_boolean(json_object_object_get(Jobj, "wlHide"));
	wlGwMode             = json_object_get_string(json_object_object_get(Jobj, "wlGwMode"));
	wlEnableGuest        = json_object_get_boolean(json_object_object_get(Jobj, "wlEnableGuest"));
	wlBssidBlock		 = json_object_get_boolean(json_object_object_get(Jobj, "X_ZYXEL_BssIdIsolation"));

	//WiFi Access Point Sec
	// dalcmd: securityLevel, GUI: secMode
	if(json_object_object_get(Jobj, "securityLevel")){
		secLv = json_object_get_string(json_object_object_get(Jobj, "securityLevel"));
		if(!strcmp(secLv,"NoSecurity"))
			json_object_object_add(Jobj, "secMode", json_object_new_int(43));
		else if(!strcmp(secLv,"Basic"))
			json_object_object_add(Jobj, "secMode", json_object_new_int(149));
		else if(!strcmp(secLv,"MoreSecure"))
			json_object_object_add(Jobj, "secMode", json_object_new_int(255));
		else
			ZOS_PK_M("Security level has wrong value.\n");
	}
	secMode               = json_object_get_int(json_object_object_get(Jobj, "secMode"));
	wep                   = json_object_get_string(json_object_object_get(Jobj, "wep"));
	X_ZYXEL_AutoGenWepKey = json_object_get_boolean(json_object_object_get(Jobj, "AutoGenWepKey"));
	WEPKey                = json_object_get_string(json_object_object_get(Jobj, "WEPKey"));
	X_ZYXEL_WEPKey2       = json_object_get_string(json_object_object_get(Jobj, "WEPKey2"));
	X_ZYXEL_WEPKey3       = json_object_get_string(json_object_object_get(Jobj, "WEPKey3"));
	X_ZYXEL_WEPKey4       = json_object_get_string(json_object_object_get(Jobj, "WEPKey4"));
	X_ZYXEL_WEP64Key1     = json_object_get_string(json_object_object_get(Jobj, "WEP64Key1"));
	X_ZYXEL_WEP64Key2     = json_object_get_string(json_object_object_get(Jobj, "WEP64Key2"));
	X_ZYXEL_WEP64Key3     = json_object_get_string(json_object_object_get(Jobj, "WEP64Key3"));
	X_ZYXEL_WEP64Key4     = json_object_get_string(json_object_object_get(Jobj, "WEP64Key4"));
	wepid                 = json_object_get_string(json_object_object_get(Jobj, "wepid"));
	wpaMode               = json_object_get_string(json_object_object_get(Jobj, "wpaMode"));
	wlpmf               = json_object_get_string(json_object_object_get(Jobj, "wlpmf"));
#ifdef TOTAL_INTERFACE_6G
	owe                   = json_object_get_boolean(json_object_object_get(Jobj, "owe"));
#endif
	X_ZYXEL_AutoGenPSK    = json_object_get_boolean(json_object_object_get(Jobj, "AutoGenPSK"));
	psk_value             = json_object_get_string(json_object_object_get(Jobj, "psk_value"));
	RekeyingInterval      = json_object_get_int(json_object_object_get(Jobj, "RekeyingInterval"));
	RadiusServerIPAddr    = json_object_get_string(json_object_object_get(Jobj, "RadiusServerIPAddr"));
	RadiusServerPort      = json_object_get_int(json_object_object_get(Jobj, "RadiusServerPort"));
	RadiusAccountingPort        = json_object_get_int(json_object_object_get(Jobj, "RadiusAccountingPort"));
	RadiusSecret          = json_object_get_string(json_object_object_get(Jobj, "RadiusSecret"));
#ifdef ZYXEL_SUPPORT_8021X
	SecondaryRadiusServerIPAddr = json_object_get_string(json_object_object_get(Jobj, "RadiusServerIPAddr"));
	SecondaryRadiusServerPort   = json_object_get_int(json_object_object_get(Jobj, "RadiusServerPort"));
	SecondaryRadiusSecret       = json_object_get_string(json_object_object_get(Jobj, "RadiusSecret"));
#endif
	X_ZYXEL_Preauth        = json_object_get_boolean(json_object_object_get(Jobj, "X_ZYXEL_Preauth"));
	X_ZYXEL_ReauthInterval = json_object_get_int(json_object_object_get(Jobj, "X_ZYXEL_ReauthInterval"));
	encryp                 = json_object_get_string(json_object_object_get(Jobj, "encryp"));
	X_ZYXEL_PassphraseType = json_object_get_int(json_object_object_get(Jobj, "X_ZYXEL_PassphraseType")); 

	//DHCPV4 SRV SUBNET
	wlSubnetState   = json_object_get_boolean(json_object_object_get(Jobj, "wlSubnetState"));
	div_wifiSubnet  = json_object_get_boolean(json_object_object_get(Jobj, "div_wifiSubnet"));
	Interface       = json_object_get_string(json_object_object_get(Jobj, "Interface"));
	MinAddress      = json_object_get_string(json_object_object_get(Jobj, "MinAddress"));
	MaxAddress      = json_object_get_string(json_object_object_get(Jobj, "MaxAddress"));
	SubnetMask      = json_object_get_string(json_object_object_get(Jobj, "SubnetMask"));
	LANIP           = json_object_get_string(json_object_object_get(Jobj, "LANIP"));
	subnetObjAction = json_object_get_string(json_object_object_get(Jobj, "subnetObjAction"));

	return ret;
}

void initGlobalWlObjects(){

	wifiRadioObj   = NULL;
	wifiSsidObj    = NULL;
	wifiApWpsObj   = NULL;
	wifiApObj      = NULL;
	wifiAccObj     = NULL;
	wifiSecObj     = NULL;
#ifdef WIFI_ONESSID_SECURITY_SYNC
	syncWifiSecObj = NULL;
#endif //WIFI_ONESSID_SECURITY_SYNC
	wifiSubnetObj  = NULL;
#ifdef ZYXEL_ONESSID
	wifiOneSsidObj = NULL;
	IID_INIT(wifiOneSsidIid);
#endif

	IID_INIT(wifiRadioIid);
	IID_INIT(wifiSsidIid);
	IID_INIT(wifiApWpsIid);
	IID_INIT(wifiApIid);
	IID_INIT(wifiAccIid);
	IID_INIT(wifiSecIid);
	IID_INIT(wifiSubnetIid);

}

zcfgRet_t editWifiRadioObjects(struct json_object *Jobj){

	zcfgRet_t ret = ZCFG_SUCCESS;
	const char *band = NULL;

	if (channel == 0)
	{
		json_object_object_add(wifiRadioObj, "AutoChannelEnable", json_object_new_boolean(true));
	}else
	{
		json_object_object_add(wifiRadioObj, "AutoChannelEnable", json_object_new_boolean(false));
		json_object_object_add(wifiRadioObj, "Channel", json_object_new_int(channel));
	}
	
	band = json_object_get_string(json_object_object_get(wifiRadioObj, "OperatingFrequencyBand"));

	if(bandwidth == 0){
		json_object_object_add(wifiRadioObj, "X_ZYXEL_OBSS_coex", json_object_new_boolean(true));

		if(!strcmp(band, "2.4GHz")){
			json_object_object_add(wifiRadioObj, "OperatingChannelBandwidth", json_object_new_string("40MHz"));
#ifdef ZYXEL_ACGK_CUSTOMIZATION
			json_object_object_add(wifiRadioObj, "X_TTG_WiFi_BandWidth", json_object_new_string("auto"));
#endif
#ifdef SAAAC_CUSTOMIZATION
			json_object_object_add(wifiRadioObj, "X_ZYXEL_Auto_Channel_Skip", json_object_new_string("1,2,4,5,6,7,8,9,10,12,13"));
#endif
			if(extcha == 2)
				json_object_object_add(wifiRadioObj, "ExtensionChannel", json_object_new_string("BelowControlChannel"));
			else
				json_object_object_add(wifiRadioObj, "ExtensionChannel", json_object_new_string("AboveControlChannel"));
		}
	}
	else{
		json_object_object_add(wifiRadioObj, "X_ZYXEL_OBSS_coex", json_object_new_boolean(false));
		if (bandwidth == 20) {
			json_object_object_add(wifiRadioObj, "OperatingChannelBandwidth", json_object_new_string("20MHz"));
#ifdef ZYXEL_ACGK_CUSTOMIZATION
			json_object_object_add(wifiRadioObj, "X_TTG_WiFi_BandWidth", json_object_new_string("20"));
#endif
#ifdef SAAAC_CUSTOMIZATION
			if(!strcmp(band, "2.4GHz")) {
				json_object_object_add(wifiRadioObj, "X_ZYXEL_Auto_Channel_Skip", json_object_new_string("2,3,4,5,7,8,9,10,12,13"));
			}
#endif
		}
		else if (bandwidth == 40) {
			json_object_object_add(wifiRadioObj, "OperatingChannelBandwidth", json_object_new_string("40MHz"));
#ifdef ZYXEL_ACGK_CUSTOMIZATION
			json_object_object_add(wifiRadioObj, "X_TTG_WiFi_BandWidth", json_object_new_string("40"));
#endif
#ifdef SAAAC_CUSTOMIZATION
			if(!strcmp(band, "2.4GHz")) {
				json_object_object_add(wifiRadioObj, "X_ZYXEL_Auto_Channel_Skip", json_object_new_string("1,2,4,5,6,7,8,9,10,12,13"));
			}
#endif
		}
		else if (bandwidth == 80){
			json_object_object_add(wifiRadioObj, "OperatingChannelBandwidth", json_object_new_string("80MHz"));
#ifdef ZYXEL_ACGK_CUSTOMIZATION
			json_object_object_add(wifiRadioObj, "X_TTG_WiFi_BandWidth", json_object_new_string("auto"));
#endif
		}else if (bandwidth == 160){
			json_object_object_add(wifiRadioObj, "OperatingChannelBandwidth", json_object_new_string("160MHz"));
#ifdef ZYXEL_ACGK_CUSTOMIZATION
			json_object_object_add(wifiRadioObj, "X_TTG_WiFi_BandWidth", json_object_new_string("160"));
#endif
		}
		if (bandwidth == 40)
		{
			if(extcha == 2)
				json_object_object_add(wifiRadioObj, "ExtensionChannel", json_object_new_string("BelowControlChannel"));
			else
				json_object_object_add(wifiRadioObj, "ExtensionChannel", json_object_new_string("AboveControlChannel"));
		}
#ifdef ZYXEL_AUTO_WITHOUT_DFS_CHANNEL
		if(!strcmp(band, "5GHz")){
			if(isautowithoutDFS){
				json_object_object_add(wifiRadioObj, "X_ZYXEL_Auto_Channel_Skip", json_object_new_string("UNII-2,UNII-2e"));
			}
			else if(!isautowithoutDFS){		
				json_object_object_add(wifiRadioObj, "X_ZYXEL_Auto_Channel_Skip", json_object_new_string(""));
			}
		}
#endif
	}
	
	return ret;
}

zcfgRet_t editWifiSsidObjects(struct json_object *Jobj){

	zcfgRet_t ret = ZCFG_SUCCESS;

#ifdef ZYXEL_ONESSID
	json_object_object_add(wifiOneSsidObj, "Enable", json_object_new_boolean(oneSsidEnable));
#ifdef ZYXEL_MESH_WITHOUT_ONESSID
	struct json_object *EasyMeshObj = NULL;
	EasyMeshObj = json_object_new_object();
	objIndex_t EasyMeshIid = {0};
	IID_INIT(EasyMeshIid);
	int BandSteeringEnable = true;
	if(!oneSsidEnable){
		BandSteeringEnable = false;
	}
	json_object_object_add(EasyMeshObj, "BandSteering", json_object_new_boolean(BandSteeringEnable));
	zcfgFeObjJsonSetWithoutApply(RDM_OID_EASY_MESH, &EasyMeshIid, EasyMeshObj, NULL);
	zcfgFeJsonObjFree(EasyMeshObj);
#endif
#endif

	json_object_object_add(wifiSsidObj, "Enable", json_object_new_boolean(wlEnable));
	json_object_object_add(wifiSsidObj, "X_ZYXEL_Multicast_Fwd", json_object_new_boolean(X_ZYXEL_Multicast_Fwd));
	json_object_object_add(wifiSsidObj, "SSID", json_object_new_string(SSID));



#if defined(ZYXEL_RADIO_MAIN_SSID_INDEPENDENT) && !defined(ACEN_CUSTOMIZATION)
		//No Sync radio & SSID for wifi button behavior for ACEN CUSTOMIZATION
	if(wlEnable){
		ZOS_PK_M("[%s][%d]set radio enable=[%d]\n",__FUNCTION__,__LINE__,wlEnable);
		if(wifiRadioObj)
			json_object_object_add(wifiRadioObj, "Enable", json_object_new_boolean(wlEnable));
		else
			ZOS_PK_M("[%s][%d]no wifiRadioObj\n",__FUNCTION__,__LINE__);

	}
#endif

#ifdef CONFIG_ZCFG_BE_MODULE_WLAN_SCHEDULER
	if(wifiSchedObj) json_object_object_add(wifiSchedObj, "SSID", json_object_new_string(SSID));
#endif

	if(upRate)
#ifdef ABUU_CUSTOMIZATION
		json_object_object_add(wifiSsidObj, "X_ZYXEL_UpstreamRate", json_object_new_int(upRate * MBITS2KBITS));
#else
		json_object_object_add(wifiSsidObj, "X_ZYXEL_UpstreamRate", json_object_new_int(upRate));
#endif
	else
		json_object_object_add(wifiSsidObj, "X_ZYXEL_UpstreamRate", json_object_new_int(0));
	
	if(downRate)
#ifdef ABUU_CUSTOMIZATION
		json_object_object_add(wifiSsidObj, "X_ZYXEL_DownstreamRate", json_object_new_int(downRate * MBITS2KBITS));
#else
		json_object_object_add(wifiSsidObj, "X_ZYXEL_DownstreamRate", json_object_new_int(downRate));
#endif
	else
		json_object_object_add(wifiSsidObj, "X_ZYXEL_DownstreamRate", json_object_new_int(0));

#ifdef WIFI_ONESSID_SECURITY_SYNC
	struct json_object *syncWifiSsidObj = NULL;
	objIndex_t syncWifiSsidIid = {0};
	char *syncSSID = NULL;
	int getIndex = wifiSsidIid.idx[0];
	int syncIndex = 0;

#ifdef ZYXEL_ONESSID
	/* if onessid enabled, backend will handle it for main & guest1 */
#ifdef TOTAL_INTERFACE_6G
	if(oneSsidEnable && (getIndex == 1 || getIndex == 2 || getIndex == (TOTAL_INTERFACE_24G+1) || getIndex == (TOTAL_INTERFACE_24G+2) || getIndex == (TOTAL_INTERFACE_24G+TOTAL_INTERFACE_5G+1) || getIndex == (TOTAL_INTERFACE_24G+TOTAL_INTERFACE_5G+2))) {
#else
	if(oneSsidEnable && (getIndex == 1 || getIndex == 2 || getIndex == (TOTAL_INTERFACE_24G+1) || getIndex == (TOTAL_INTERFACE_24G+2))) {
#endif
		bSyncSameSSID = false;
		return ret;
	}
#endif
	syncIndex = DualbandSync(getIndex);
	IID_INIT(syncWifiSsidIid);
	syncWifiSsidIid.level = 1;
	syncWifiSsidIid.idx[0] = syncIndex;
	if((ret = zcfgFeObjJsonGetWithoutUpdate(RDM_OID_WIFI_SSID, &syncWifiSsidIid, &syncWifiSsidObj)) != ZCFG_SUCCESS) {
		bSyncSameSSID = false;
		return ret;
	}
	syncSSID = json_object_get_string(json_object_object_get(syncWifiSsidObj, "SSID"));
	if (!strcmp(syncSSID, SSID)){
		bSyncSameSSID = true;
		ZOS_PK_M("\n%s: Wireless network security object synchronization for Same SSID.\n", __FUNCTION__);
		ZOS_PK_M("%s: WiFi Interface[%d]-%s synchronization from Interface[%d]-%s !!!! \n", __FUNCTION__, syncIndex, syncSSID, getIndex, SSID);
	}
	else{
		bSyncSameSSID = false;
	}
	zcfgFeJsonObjFree(syncWifiSsidObj);
#endif //WIFI_ONESSID_SECURITY_SYNC

	return ret;
}

#ifdef WIFI_ONESSID_SECURITY_SYNC
int DualbandSync(int wifiIdx){
/* 
	1. Security Level
	2. Security Mode
	3. Generate password automatically
	4. password
	5. WPA Compatible
	6. Encryption
	7. Group Key Update Timer.
*/
	if (wifiIdx < (TOTAL_INTERFACE_24G + 1)){
		return (wifiIdx + TOTAL_INTERFACE_24G);
	}
	else{
		return (wifiIdx - TOTAL_INTERFACE_24G);
	}
}
#endif //WIFI_ONESSID_SECURITY_SYNC

zcfgRet_t editWiFiPMFtoCapable(int wifiSec_idx) {

	zcfgRet_t ret = ZCFG_SUCCESS;
	struct json_object *wifiOtherSsidObj = NULL;
	struct json_object *wifiOtherSecObj = NULL;
	objIndex_t wifiOtherSsidIid;
	objIndex_t wifiOtherSecIid;
	char lowerlayer[16] = {0}, cur_radio[2] = {0}, tmp_radio[2] = {0};

	// Search current interface radio
	IID_INIT(wifiOtherSsidIid);
	wifiOtherSsidIid.level = 1;
	wifiOtherSsidIid.idx[0] = wifiSecIid.idx[0];
	if ((ret = zcfgFeObjJsonGetWithoutUpdate(RDM_OID_WIFI_SSID, &wifiOtherSsidIid, &wifiOtherSsidObj)) != ZCFG_SUCCESS) {
		return ret;
	}
	ZOS_STRNCPY(lowerlayer, json_object_get_string(json_object_object_get(wifiOtherSsidObj, "LowerLayers")), sizeof(lowerlayer));
	sscanf(lowerlayer, "WiFi.Radio.%1s", cur_radio);
	zcfgFeJsonObjFree(wifiOtherSsidObj);

	IID_INIT(wifiOtherSecIid);
	wifiOtherSecIid.level = 1;
	while (zcfgFeObjJsonGetNextWithoutUpdate(RDM_OID_WIFI_ACCESS_POINT_SEC, &wifiOtherSecIid, &wifiOtherSecObj) == ZCFG_SUCCESS) {
		// Search other interface radio
		IID_INIT(wifiOtherSsidIid);
		wifiOtherSsidIid.level = 1;
		wifiOtherSsidIid.idx[0] = wifiOtherSecIid.idx[0];
		if ((ret = zcfgFeObjJsonGetWithoutUpdate(RDM_OID_WIFI_SSID, &wifiOtherSsidIid, &wifiOtherSsidObj)) != ZCFG_SUCCESS) {
			zcfgFeJsonObjFree(wifiOtherSecObj);
			return ret;
		}
		ZOS_STRNCPY(lowerlayer, json_object_get_string(json_object_object_get(wifiOtherSsidObj, "LowerLayers")), sizeof(lowerlayer));
		sscanf(lowerlayer, "WiFi.Radio.%1s", tmp_radio);
		zcfgFeJsonObjFree(wifiOtherSsidObj);

		if (!strcmp(tmp_radio, cur_radio)) {
			json_object_object_add(wifiOtherSecObj, "EnableManagementFrameProtection", json_object_new_boolean(true));
			json_object_object_add(wifiOtherSecObj, "X_ZYXEL_PmfMethod", json_object_new_int(0));
			zcfgFeObjJsonSetWithoutApply(RDM_OID_WIFI_ACCESS_POINT_SEC, &wifiOtherSecIid, wifiOtherSecObj, NULL);
		}
		zcfgFeJsonObjFree(wifiOtherSecObj);
	}
	return ret;
}

#ifdef ACGX_CUSTOMIZATION
zcfgRet_t CheckMaxAssociatedDevices(struct json_object *Jobj, struct json_object *OriJobj){
	objIndex_t wifiIid;
	struct json_object *wifiObj = NULL;
	rdm_WifiAccessPoint_t *apObj = NULL;
	objIndex_t apIid;
	int MaxAssociatedDevices5G = 0, MaxAssociatedDevices24G = 0, X_ZYXEL_AssociateTotalTerminalNumber=0;
	const char *SSIDReference = NULL;
	uint8_t SSIDIdx;

	//total
	IID_INIT(wifiIid);
	if(zcfgFeObjJsonGetWithoutUpdate(RDM_OID_WIFI, &wifiIid, &wifiObj) == ZCFG_SUCCESS)
	{
		X_ZYXEL_AssociateTotalTerminalNumber =
			json_object_get_int(json_object_object_get(wifiObj, "X_ZYXEL_AssociateTotalTerminalNumber"));
		//ZOS_PK_M("[%s](%d)X_ZYXEL_AssociateTotalTerminalNumber=%d\n ",__func__,__LINE__,
		//	X_ZYXEL_AssociateTotalTerminalNumber);
		zcfgFeJsonObjFree(wifiObj);
	}
	else {
		return ZCFG_INTERNAL_ERROR;
	}

	if(wifiApIid.idx[0] == 1){ //user set 2.4G MaxAssociatedDevices, check 5G.
		IID_INIT(apIid);
		apIid.level = 1;
		apIid.idx[0] = 5;
		if(zcfgFeObjJsonGetWithoutUpdate(RDM_OID_WIFI_ACCESS_POINT, &apIid, &apObj) == ZCFG_SUCCESS){
			MaxAssociatedDevices5G = json_object_get_int(json_object_object_get(apObj, "MaxAssociatedDevices"));
			if((MaxAssociatedDevices+MaxAssociatedDevices5G)>X_ZYXEL_AssociateTotalTerminalNumber ){
				ZOS_PK_M("[%s](%d)set:%d, 5G:%d, total:%d, return fail\n ",__func__,__LINE__,
					MaxAssociatedDevices,MaxAssociatedDevices5G,X_ZYXEL_AssociateTotalTerminalNumber );
				json_object_object_add(OriJobj  , "__multi_lang_replyMsg", json_object_new_string("zylang.Wireless_page.General.CheckMaxAssociatedDevices"));
				return ZCFG_INVALID_PARAM_VALUE;
			}
			json_object_put(apObj);
			apObj = NULL;
		}
	}else if(wifiApIid.idx[0] == 5){ //user set 5G MaxAssociatedDevices, check 2.4G.
		IID_INIT(apIid);
		apIid.level = 1;
		apIid.idx[0] = 1;
		if(zcfgFeObjJsonGetWithoutUpdate(RDM_OID_WIFI_ACCESS_POINT, &apIid, &apObj) == ZCFG_SUCCESS){
			MaxAssociatedDevices24G = json_object_get_int(json_object_object_get(apObj, "MaxAssociatedDevices"));
			if((MaxAssociatedDevices+MaxAssociatedDevices24G)>X_ZYXEL_AssociateTotalTerminalNumber ){
				ZOS_PK_M("[%s](%d)set:%d, 2.4G:%d, total:%d, return fail\n ",__func__,__LINE__,
					MaxAssociatedDevices,MaxAssociatedDevices24G,X_ZYXEL_AssociateTotalTerminalNumber );
				json_object_object_add(OriJobj, "__multi_lang_replyMsg", json_object_new_string("zylang.Wireless_page.General.CheckMaxAssociatedDevices"));
				return ZCFG_INVALID_PARAM_VALUE;
			}
			json_object_put(apObj);
			apObj = NULL;
		}
	}
	return ZCFG_SUCCESS;

}
#endif //ACGX_CUSTOMIZATION

zcfgRet_t editWifiApObject(struct json_object *Jobj){

	zcfgRet_t ret = ZCFG_SUCCESS;
	int Maxclientnum;

#ifdef ZYXEL_CONFIG_MAX_WLAN_CLIENT
	objIndex_t wifiIid;
	struct json_object *wifiObj = NULL;

	
	IID_INIT(wifiIid);
	if(zcfgFeObjJsonGetWithoutUpdate(RDM_OID_WIFI, &wifiIid, &wifiObj) == ZCFG_SUCCESS) 
	{
		Maxclientnum = json_object_get_int(json_object_object_get(wifiObj, "X_ZYXEL_MaxAssociatedDevices"));
		if( MaxAssociatedDevices  > Maxclientnum || MaxAssociatedDevices < 1)
		{
			ZOS_PK_M("\nAvailable Max values are %d\n",Maxclientnum);
			return ZCFG_INTERNAL_ERROR;
		}
		zcfgFeJsonObjFree(wifiObj);
	}
	else {
		return ZCFG_INTERNAL_ERROR;
	}
#else
	objIndex_t wifiSsidIid;
	int tmpInt, ssidIndex;
	zcfgMsg_t *sendMsgHdr = NULL;
	struct json_object *chObject = NULL;
	char *iface = NULL, *tmp = NULL, *sendBuf = NULL, *recvBuf = NULL;
	struct json_object *wlSt = NULL, *wifiSsidObj = NULL;
	
	ssidIndex = json_object_get_int(json_object_object_get(Jobj,"Index"));
	
	IID_INIT(wifiSsidIid);
	wifiSsidIid.level = 1;
	wifiSsidIid.idx[0] = ssidIndex;

	if(!wlEnableGuest){
		if(zcfgFeObjJsonGetWithoutUpdate(RDM_OID_WIFI_SSID, &wifiSsidIid, &wifiSsidObj) == ZCFG_SUCCESS){
			iface = (char *)json_object_get_string(json_object_object_get(wifiSsidObj, "Name"));
			chObject = json_object_new_array();
			json_object_array_add(chObject, json_object_new_string("SupportMaxClients"));
			tmp = (char *)json_object_to_json_string(chObject);
			if ((sendBuf = ZOS_MALLOC(sizeof(zcfgMsg_t)+ strlen(tmp) +1))) {
				sendMsgHdr = (zcfgMsg_t *)sendBuf;
				sendMsgHdr->type = ZCFG_MSG_WIFI_ST_UPDATE;
				sendMsgHdr->srcEid = ZCFG_EID_DALCMD;
				sendMsgHdr->dstEid = ZCFG_EID_WIFID;
				ZOS_STRNCPY(sendMsgHdr->reserve, iface, sizeof(sendMsgHdr->reserve));
				sendMsgHdr->length = strlen(tmp)+1;
				ZOS_STRNCPY(sendBuf+sizeof(zcfgMsg_t), tmp, (strlen(tmp) +1));

				if(zcfgMsgSendAndGetReply(sendMsgHdr, (zcfgMsg_t **)&recvBuf, 30000) == ZCFG_SUCCESS){
					if(((zcfgMsg_t *)recvBuf)->statCode == ZCFG_SUCCESS && ((zcfgMsg_t *)recvBuf)->length > 0 &&
						(wlSt = json_tokener_parse(recvBuf+sizeof(zcfgMsg_t))) > 0){
						if((Jobj = json_object_object_get(wlSt, "SupportMaxClients")) && (tmpInt = json_object_get_int(Jobj))){
							Maxclientnum = tmpInt;
							if(MaxAssociatedDevices  >  Maxclientnum || MaxAssociatedDevices< 1){
								ZOS_PK_M("\nAvailable Max values are %d\n",Maxclientnum);
								return ZCFG_INTERNAL_ERROR;
							}
						}
					}
				ZOS_FREE(recvBuf);
				recvBuf = NULL;
				}
			}
		}
	}
#endif

	json_object_object_add(wifiApObj, "MaxAssociatedDevices", json_object_new_int(MaxAssociatedDevices));

	if(wlHide)
		json_object_object_add(wifiApObj, "SSIDAdvertisementEnabled", json_object_new_boolean(false));
	else
		json_object_object_add(wifiApObj, "SSIDAdvertisementEnabled", json_object_new_boolean(true));
	if(wlEnableGuest)
	{
		if(!strcmp(wlGwMode, "0"))
		{
			json_object_object_add(wifiApObj, "IsolationEnable", json_object_new_boolean(true));
			json_object_object_add(wifiApObj, "X_ZYXEL_BssIdIsolation", json_object_new_boolean(true));
		}
		else
		{
			json_object_object_add(wifiApObj, "IsolationEnable", json_object_new_boolean(false));
			json_object_object_add(wifiApObj, "X_ZYXEL_BssIdIsolation", json_object_new_boolean(true));
		}
	}
	else
	{
		json_object_object_add(wifiApObj, "IsolationEnable", json_object_new_boolean(false));
		json_object_object_add(wifiApObj, "X_ZYXEL_BssIdIsolation", json_object_new_boolean(false));
	}
	
	return ret;
}

zcfgRet_t editWifiAccObject(struct json_object *Jobj){
	if(wpaMode && !strcmp(wpaMode,"wpa2"))
		json_object_object_add(wifiAccObj, "ServerPort", json_object_new_int(RadiusAccountingPort));
	return ZCFG_SUCCESS;
}

zcfgRet_t editWifiSecObject(struct json_object *Jobj){

	zcfgRet_t ret = ZCFG_SUCCESS;
	char *psk_lowercase = NULL;
	struct json_object *featureFlagObj = NULL;
	objIndex_t featureFlagIid = {0};
	unsigned int featureFlag = 0;

	// [Customization] WiFi PMF can be manually set instead of automatically enable by security mode
	if(zcfgFeObjJsonGetWithoutUpdate(RDM_OID_FEATURE_FLAG, &featureFlagIid, &featureFlagObj) == ZCFG_SUCCESS) {
		featureFlag = json_object_get_int(json_object_object_get(featureFlagObj, "Flag"));
		zcfgFeJsonObjFree(featureFlagObj);
	}

	// Index: from dalcmd
#if defined(TOTAL_INTERFACE_6G) && defined(ZYXEL_OPAL_EXTENDER) //6G RDM_OID_WIFI_ACCESS_POINT idx is different from RDM_OID_WIFI_SSID
	int ap_idx = 0;
	struct json_object *obj = NULL;
	objIndex_t iid = {0};
	while(zcfgFeObjJsonGetNextWithoutUpdate(RDM_OID_WIFI_ACCESS_POINT, &iid, &obj) == ZCFG_SUCCESS) {
		sscanf(json_object_get_string(json_object_object_get(obj, "SSIDReference")), "WiFi.SSID.%u", &ap_idx);
		if(json_object_get_int(json_object_object_get(Jobj, "Index")) == ap_idx){
			wifiSecIid.idx[0] = iid.idx[0];
			if(wifiSecIid.idx[0] != 0)
				wifiSecIid.level = 1;
			zcfgFeJsonObjFree(obj);
			break;
		}
		zcfgFeJsonObjFree(obj);
	}
#else
	if(json_object_object_get(Jobj, "Index")){
		wifiSecIid.idx[0] = json_object_get_int(json_object_object_get(Jobj, "Index"));
		if(wifiSecIid.idx[0] != 0)
			wifiSecIid.level = 1;
	}
#endif
	if(secMode == SLIDER_POS_NONE)
		json_object_object_add(wifiSecObj, "ModeEnabled", json_object_new_string("None"));
	else if(secMode == SLIDER_POS_BASIC)
	{
		if (!strcmp(wep,"128bit"))
		{
			json_object_object_add(wifiSecObj, "ModeEnabled", json_object_new_string("WEP-128"));
			json_object_object_add(wifiSecObj, "X_ZYXEL_WepModeSelect", json_object_new_string("WEP-128"));
		}
		else
		{
			json_object_object_add(wifiSecObj, "ModeEnabled", json_object_new_string("WEP-64"));
			json_object_object_add(wifiSecObj, "X_ZYXEL_WepModeSelect", json_object_new_string("WEP-64"));
		}
		
		json_object_object_add(wifiSecObj, "X_ZYXEL_WEPAuthentication", json_object_new_string("None"));
		json_object_object_add(wifiSecObj, "X_ZYXEL_WEPEncryption", json_object_new_string("WEPEncryption"));
		json_object_object_add(wifiSecObj, "X_ZYXEL_AutoGenWepKey", json_object_new_boolean(X_ZYXEL_AutoGenWepKey));
		
		if(X_ZYXEL_AutoGenWepKey)
		{
			json_object_object_add(wifiSecObj, "X_ZYXEL_DefaultKeyID", json_object_new_int(1));
			
			if (!strcmp(wep,"128bit"))
			{
				X_ZYXEL_Auto_WepKey26 = json_object_get_string(json_object_object_get(wifiSecObj, "X_ZYXEL_Auto_WepKey26"));
				json_object_object_add(wifiSecObj, "WEPKey", json_object_new_string(X_ZYXEL_Auto_WepKey26));
			}
			else
			{
				X_ZYXEL_Auto_WepKey10 = json_object_get_string(json_object_object_get(wifiSecObj, "X_ZYXEL_Auto_WepKey10"));
				json_object_object_add(wifiSecObj, "WEPKey", json_object_new_string(X_ZYXEL_Auto_WepKey10));
			}
		}
		else
		{
			if (!strcmp(wep,"128bit"))
			{
				if(json_object_object_get(Jobj, "WEPKey"))
					json_object_object_add(wifiSecObj, "WEPKey", json_object_new_string(WEPKey));
				if(json_object_object_get(Jobj, "WEPKey2"))
					json_object_object_add(wifiSecObj, "X_ZYXEL_WEPKey2", json_object_new_string(X_ZYXEL_WEPKey2));
				if(json_object_object_get(Jobj, "WEPKey3"))
					json_object_object_add(wifiSecObj, "X_ZYXEL_WEPKey3", json_object_new_string(X_ZYXEL_WEPKey3));
				if(json_object_object_get(Jobj, "WEPKey4"))
					json_object_object_add(wifiSecObj, "X_ZYXEL_WEPKey4", json_object_new_string(X_ZYXEL_WEPKey4));
			}
			else
			{
				if(json_object_object_get(Jobj, "WEP64Key1"))
					json_object_object_add(wifiSecObj, "X_ZYXEL_WEP64Key1", json_object_new_string(X_ZYXEL_WEP64Key1));
				if(json_object_object_get(Jobj, "WEP64Key2"))
					json_object_object_add(wifiSecObj, "X_ZYXEL_WEP64Key2", json_object_new_string(X_ZYXEL_WEP64Key2));
				if(json_object_object_get(Jobj, "WEP64Key3"))
					json_object_object_add(wifiSecObj, "X_ZYXEL_WEP64Key3", json_object_new_string(X_ZYXEL_WEP64Key3));
				if(json_object_object_get(Jobj, "WEP64Key4"))
					json_object_object_add(wifiSecObj, "X_ZYXEL_WEP64Key4", json_object_new_string(X_ZYXEL_WEP64Key4));
			}
			
			json_object_object_add(wifiSecObj, "wepid", json_object_new_string(wepid));
			
			if(strlen(wepid) == 0)
				json_object_object_add(wifiSecObj, "X_ZYXEL_DefaultKeyID", json_object_new_int(1));
			else
			{
				json_object_object_add(wifiSecObj, "X_ZYXEL_DefaultKeyID", json_object_new_int(wepid[3]-'0'));
				//The value of wepid[3] is 1~4 but character, so it needs to be changed to number
				if(wepid[3]-'0' <= 0 || wepid[3]-'0' > 4)
					json_object_object_add(wifiSecObj, "X_ZYXEL_DefaultKeyID", json_object_new_int(1));
			}
		}
	}
	else if(secMode == SLIDER_POS_MORESECURE)
	{
#ifdef TOTAL_INTERFACE_6G
        if(owe){
            json_object_object_add(wifiSecObj, "ModeEnabled", json_object_new_string("OWE"));
			if(!(featureFlag & WIFI_PMF_SET_MANUALLY)) {
				if (wlEnable == true) { //interface enable
					json_object_object_add(wifiSecObj, "EnableManagementFrameProtection", json_object_new_boolean(true));
					json_object_object_add(wifiSecObj, "X_ZYXEL_PmfMethod", json_object_new_int(1));
					/* Set PMF with required when enable OWE for other interfaces with the same band */
					if ((ret = editWiFiPMFtoCapable(wifiSecIid.idx[0])) != ZCFG_SUCCESS) {
						return ret;
					}
				}
			}
        }
#if defined(ZYXEL_WIFI_SUPPORT_WEP_WPA_MIXMODE) || defined(ZYXEL_WIFI_SUPPORT_WPA_ONLY_MODE)
		else if(!strcmp(wpaMode,"wpa2psk") || !strcmp(wpaMode,"wpapsk") || !strcmp(wpaMode,"wpawpa2psk"))
#else
		else if(!strcmp(wpaMode,"wpa2psk"))
#endif
#else
#if defined(ZYXEL_WIFI_SUPPORT_WEP_WPA_MIXMODE) || defined(ZYXEL_WIFI_SUPPORT_WPA_ONLY_MODE)
		if(!strcmp(wpaMode,"wpa2psk") || !strcmp(wpaMode,"wpapsk") || !strcmp(wpaMode,"wpawpa2psk"))
#else
		if(!strcmp(wpaMode,"wpa2psk"))
#endif
#endif
		{
			if(!strcmp(wpaMode,"wpa2psk")){
				json_object_object_add(wifiSecObj, "ModeEnabled", json_object_new_string("WPA2-Personal"));
				if(!(featureFlag & WIFI_PMF_SET_MANUALLY)) {
					if (wlEnable == true) { //interface enable
						json_object_object_add(wifiSecObj, "EnableManagementFrameProtection", json_object_new_boolean(true));
						json_object_object_add(wifiSecObj, "X_ZYXEL_PmfMethod", json_object_new_int(0));
						if(wlpmf != NULL){
							if(!strncmp(wlpmf,"required",strlen("required"))){
								json_object_object_add(wifiSecObj, "EnableManagementFrameProtection", json_object_new_boolean(true));
								json_object_object_add(wifiSecObj, "X_ZYXEL_PmfMethod", json_object_new_int(1));
							}else if(!strncmp(wlpmf,"disabled",strlen("disabled"))){
								json_object_object_add(wifiSecObj, "EnableManagementFrameProtection", json_object_new_boolean(false));
								json_object_object_add(wifiSecObj, "X_ZYXEL_PmfMethod", json_object_new_int(0));
							}
						}
					}
				}
			}
#if defined(ZYXEL_WIFI_SUPPORT_WEP_WPA_MIXMODE) || defined(ZYXEL_WIFI_SUPPORT_WPA_ONLY_MODE)
			else if(!strcmp(wpaMode,"wpapsk")){
				json_object_object_add(wifiSecObj, "ModeEnabled", json_object_new_string("WPA-Personal"));
			}
			else{
				json_object_object_add(wifiSecObj, "ModeEnabled", json_object_new_string("WPA-WPA2-Personal"));
			}
#endif
			// AutoGenPSK be from user (Jobj) or default (wifiSecObj)
			if(json_object_object_get(Jobj,"AutoGenPSK")){
				json_object_object_add(wifiSecObj, "X_ZYXEL_AutoGenPSK", json_object_new_boolean(X_ZYXEL_AutoGenPSK));
			}
			else{
				X_ZYXEL_AutoGenPSK = json_object_get_boolean(json_object_object_get(wifiSecObj, "X_ZYXEL_AutoGenPSK"));
				psk_value = json_object_get_string(json_object_object_get(wifiSecObj, "X_ZYXEL_Auto_PSK"));
			}
			/*Beacause SAEPassphrae just support in wpa3sae and wpa2pskwpa3sae,let SAEPassphrae="" in wpa2psk and wpawpa2psk*/
			json_object_object_add(wifiSecObj, "SAEPassphrase", json_object_new_string(""));

			if(X_ZYXEL_AutoGenPSK)
			{
				X_ZYXEL_Auto_PSK = json_object_get_string(json_object_object_get(wifiSecObj, "X_ZYXEL_Auto_PSK"));
				json_object_object_add(wifiSecObj, "KeyPassphrase", json_object_new_string(X_ZYXEL_Auto_PSK));
				json_object_object_add(wifiSecObj, "PreSharedKey", json_object_new_string(""));
			}
			else {
				if(strlen(psk_value) == 64) {
					psk_lowercase = (char*)malloc(strlen(psk_value)+1);
					memset(psk_lowercase, 0, strlen(psk_value)+1);
					stolower((char *)psk_value, psk_lowercase, strlen(psk_value));
					json_object_object_add(wifiSecObj, "KeyPassphrase", json_object_new_string(""));
					json_object_object_add(wifiSecObj, "PreSharedKey", json_object_new_string(psk_lowercase));
				}
				else {
					json_object_object_add(wifiSecObj, "KeyPassphrase", json_object_new_string(psk_value));
				}
			}
		}
#if defined( ZYXEL_WIFI_SUPPORT_WEP_WPA_MIXMODE) || defined(ZYXEL_WIFI_SUPPORT_WPA_ONLY_MODE)
		else if(!strcmp(wpaMode,"wpa"))
			json_object_object_add(wifiSecObj, "ModeEnabled", json_object_new_string("WPA-Enterprise"));
#endif
		else if(!strcmp(wpaMode,"wpa2"))
		{
			json_object_object_add(wifiSecObj, "ModeEnabled", json_object_new_string("WPA2-Enterprise"));
			json_object_object_add(wifiSecObj, "X_ZYXEL_Preauth", json_object_new_boolean(X_ZYXEL_Preauth));
			json_object_object_add(wifiSecObj, "X_ZYXEL_ReauthInterval", json_object_new_int(X_ZYXEL_ReauthInterval));
			
			json_object_object_add(wifiSecObj, "RadiusServerIPAddr", json_object_new_string(RadiusServerIPAddr));
			json_object_object_add(wifiSecObj, "RadiusServerPort", json_object_new_int(RadiusServerPort));
			json_object_object_add(wifiSecObj, "RadiusSecret", json_object_new_string(RadiusSecret));
#ifdef ZYXEL_SUPPORT_8021X
			json_object_object_add(wifiSecObj, "SecondaryRadiusServerIPAddr", json_object_new_string(SecondaryRadiusServerIPAddr));
			json_object_object_add(wifiSecObj, "SecondaryRadiusServerPort", json_object_new_int(SecondaryRadiusServerPort));
			json_object_object_add(wifiSecObj, "SecondaryRadiusSecret", json_object_new_string(SecondaryRadiusSecret));
#endif
		}
		else if(!strcmp(wpaMode,"wpa3sae") || !strcmp(wpaMode,"wpa2pskwpa3sae"))
		{
			if(!(featureFlag & WIFI_PMF_SET_MANUALLY)) {
				if (wlEnable == true) { //interface enable
					json_object_object_add(wifiSecObj, "EnableManagementFrameProtection", json_object_new_boolean(true));
					json_object_object_add(wifiSecObj, "X_ZYXEL_PmfMethod", (!strncmp(wpaMode,"wpa3sae",strlen("wpa3sae")))?
						json_object_new_int(1) : json_object_new_int(0));
				}
			}
			if(!strcmp(wpaMode,"wpa3sae")){
				json_object_object_add(wifiSecObj, "ModeEnabled", json_object_new_string("WPA3-Personal"));
			}
			else{
				json_object_object_add(wifiSecObj, "ModeEnabled", json_object_new_string("WPA3-Personal-Transition"));
			}
				// AutoGenPSK be from user (Jobj) or default (wifiSecObj)
			if(json_object_object_get(Jobj,"AutoGenPSK")){
				json_object_object_add(wifiSecObj, "X_ZYXEL_AutoGenPSK", json_object_new_boolean(X_ZYXEL_AutoGenPSK));
			}
			else{
				X_ZYXEL_AutoGenPSK = json_object_get_boolean(json_object_object_get(wifiSecObj, "X_ZYXEL_AutoGenPSK"));
				psk_value = json_object_get_string(json_object_object_get(wifiSecObj, "X_ZYXEL_Auto_PSK"));
			}
			if(X_ZYXEL_AutoGenPSK)
			{
				X_ZYXEL_Auto_PSK = json_object_get_string(json_object_object_get(wifiSecObj, "X_ZYXEL_Auto_PSK"));
				json_object_object_add(wifiSecObj, "KeyPassphrase", json_object_new_string(X_ZYXEL_Auto_PSK));
				json_object_object_add(wifiSecObj, "SAEPassphrase", json_object_new_string(X_ZYXEL_Auto_PSK));
				json_object_object_add(wifiSecObj, "PreSharedKey", json_object_new_string(""));
			}
			else {
				if(strlen(psk_value) == 64) {
					psk_lowercase = (char*)malloc(strlen(psk_value)+1);
					memset(psk_lowercase, 0, strlen(psk_value)+1);
					stolower((char *)psk_value, psk_lowercase, strlen(psk_value));
					json_object_object_add(wifiSecObj, "KeyPassphrase", json_object_new_string(""));
					json_object_object_add(wifiSecObj, "SAEPassphrase", json_object_new_string(""));
					json_object_object_add(wifiSecObj, "PreSharedKey", json_object_new_string(psk_lowercase));
				}
				else {
					json_object_object_add(wifiSecObj, "KeyPassphrase", json_object_new_string(psk_value));
					json_object_object_add(wifiSecObj, "SAEPassphrase", json_object_new_string(psk_value));
				}
			}
		}
		else if(!strcmp(wpaMode,"dpp") || !strcmp(wpaMode,"wpa3saedpp") || !strcmp(wpaMode,"wpa2pskwpa3saedpp"))
		{
			if(!(featureFlag & WIFI_PMF_SET_MANUALLY)) {
				if (wlEnable == true) { //interface enable
					json_object_object_add(wifiSecObj, "EnableManagementFrameProtection", json_object_new_boolean(true));
					json_object_object_add(wifiSecObj, "X_ZYXEL_PmfMethod", json_object_new_int(1));
					/* Set PMF with required when enable DPP for other interfaces with the same band */
					if ((ret = editWiFiPMFtoCapable(wifiSecIid.idx[0])) != ZCFG_SUCCESS) {
						return ret;
					}
				}
			}
			if(!strcmp(wpaMode,"dpp")){
				json_object_object_add(wifiSecObj, "ModeEnabled", json_object_new_string("DPP"));
			}
			else if(!strcmp(wpaMode,"wpa3saedpp")){
				json_object_object_add(wifiSecObj, "ModeEnabled", json_object_new_string("DPP+WPA3-Personal"));
			}
			else{
				json_object_object_add(wifiSecObj, "ModeEnabled", json_object_new_string("DPP+WPA3-Personal-Transition"));
			}
				// AutoGenPSK be from user (Jobj) or default (wifiSecObj)
			if(json_object_object_get(Jobj,"AutoGenPSK")){
				json_object_object_add(wifiSecObj, "X_ZYXEL_AutoGenPSK", json_object_new_boolean(X_ZYXEL_AutoGenPSK));
			}
			else{
				X_ZYXEL_AutoGenPSK = json_object_get_boolean(json_object_object_get(wifiSecObj, "X_ZYXEL_AutoGenPSK"));
				psk_value = json_object_get_string(json_object_object_get(wifiSecObj, "X_ZYXEL_Auto_PSK"));
			}
			if(X_ZYXEL_AutoGenPSK)
			{
				X_ZYXEL_Auto_PSK = json_object_get_string(json_object_object_get(wifiSecObj, "X_ZYXEL_Auto_PSK"));
				json_object_object_add(wifiSecObj, "KeyPassphrase", json_object_new_string(X_ZYXEL_Auto_PSK));
				json_object_object_add(wifiSecObj, "SAEPassphrase", json_object_new_string(X_ZYXEL_Auto_PSK));
				json_object_object_add(wifiSecObj, "PreSharedKey", json_object_new_string(""));
			}
			else {
				if(strlen(psk_value) == 64) {
					psk_lowercase = (char*)malloc(strlen(psk_value)+1);
					memset(psk_lowercase, 0, strlen(psk_value)+1);
					stolower((char *)psk_value, psk_lowercase, strlen(psk_value));
					json_object_object_add(wifiSecObj, "KeyPassphrase", json_object_new_string(""));
					json_object_object_add(wifiSecObj, "SAEPassphrase", json_object_new_string(""));
					json_object_object_add(wifiSecObj, "PreSharedKey", json_object_new_string(psk_lowercase));
				}
				else {
					json_object_object_add(wifiSecObj, "KeyPassphrase", json_object_new_string(psk_value));
					json_object_object_add(wifiSecObj, "SAEPassphrase", json_object_new_string(psk_value));
				}
			}
		}
		if(json_object_object_get(Jobj, "encryp")){
#if defined(ZYXEL_WIFI_SUPPORT_WEP_WPA_MIXMODE) || defined(ZYXEL_WIFI_SUPPORT_WPA_ONLY_MODE)
			if(!strcmp(encryp, "tkip")){
				json_object_object_add(wifiSecObj, "X_ZYXEL_Encryption", json_object_new_string("tkip"));
			}
			if(!strcmp(encryp, "tkipaes")){
				json_object_object_add(wifiSecObj, "X_ZYXEL_Encryption", json_object_new_string("tkipaes"));
			}
#endif
			if(!strcmp(encryp, "aes")){
				json_object_object_add(wifiSecObj, "X_ZYXEL_Encryption", json_object_new_string("aes"));
			}
		}

		// RekeyingInterval be from user (Jobj) or default
		if(json_object_object_get(Jobj, "RekeyingInterval")){
			json_object_object_add(wifiSecObj, "RekeyingInterval", json_object_new_int(RekeyingInterval));
		}
	}
#ifdef WIFI_ONESSID_SECURITY_SYNC
    //Sync WiFi Security object
	if (bSyncSameSSID == true){
		int getIndex = wifiSecIid.idx[0] ;
		int syncIndex = DualbandSync(getIndex);
			
		IID_INIT(syncWifiSecIid);
		syncWifiSecIid.level = 1;
		syncWifiSecIid.idx[0] = syncIndex;
		if((ret = zcfgFeObjJsonGetWithoutUpdate(RDM_OID_WIFI_ACCESS_POINT_SEC, &syncWifiSecIid, &syncWifiSecObj)) != ZCFG_SUCCESS) {
			return ret;
		}

		if(secMode == SLIDER_POS_NONE)
			json_object_object_add(syncWifiSecObj, "ModeEnabled", json_object_new_string("None"));
		else if(secMode == SLIDER_POS_BASIC)
		{
			if (!strcmp(wep,"128bit"))
			{
				json_object_object_add(syncWifiSecObj, "ModeEnabled", json_object_new_string("WEP-128"));
				json_object_object_add(syncWifiSecObj, "X_ZYXEL_WepModeSelect", json_object_new_string("WEP-128"));
			}
			else
			{
				json_object_object_add(syncWifiSecObj, "ModeEnabled", json_object_new_string("WEP-64"));
				json_object_object_add(syncWifiSecObj, "X_ZYXEL_WepModeSelect", json_object_new_string("WEP-64"));
			}
			
			json_object_object_add(syncWifiSecObj, "X_ZYXEL_WEPAuthentication", json_object_new_string("None"));
			json_object_object_add(syncWifiSecObj, "X_ZYXEL_WEPEncryption", json_object_new_string("WEPEncryption"));
			
			json_object_object_add(syncWifiSecObj, "X_ZYXEL_AutoGenWepKey", json_object_new_boolean(X_ZYXEL_AutoGenWepKey));
			
			if(X_ZYXEL_AutoGenWepKey)
			{
				json_object_object_add(syncWifiSecObj, "X_ZYXEL_DefaultKeyID", json_object_new_int(1));
				
				if (!strcmp(wep,"128bit"))
				{
					X_ZYXEL_Auto_WepKey26 = json_object_get_string(json_object_object_get(syncWifiSecObj, "X_ZYXEL_Auto_WepKey26"));
					json_object_object_add(syncWifiSecObj, "WEPKey", json_object_new_string(X_ZYXEL_Auto_WepKey26));
				}
				else
				{
					X_ZYXEL_Auto_WepKey10 = json_object_get_string(json_object_object_get(syncWifiSecObj, "X_ZYXEL_Auto_WepKey10"));
					json_object_object_add(syncWifiSecObj, "WEPKey", json_object_new_string(X_ZYXEL_Auto_WepKey10));
				}
			}
			else
			{
				if (!strcmp(wep,"128bit"))
				{
					json_object_object_add(syncWifiSecObj, "WEPKey", json_object_new_string(WEPKey));
					json_object_object_add(syncWifiSecObj, "X_ZYXEL_WEPKey2", json_object_new_string(X_ZYXEL_WEPKey2));
					json_object_object_add(syncWifiSecObj, "X_ZYXEL_WEPKey3", json_object_new_string(X_ZYXEL_WEPKey3));
					json_object_object_add(syncWifiSecObj, "X_ZYXEL_WEPKey4", json_object_new_string(X_ZYXEL_WEPKey4));
				}
				else
				{
					json_object_object_add(syncWifiSecObj, "X_ZYXEL_WEP64Key1", json_object_new_string(X_ZYXEL_WEP64Key1));
					json_object_object_add(syncWifiSecObj, "X_ZYXEL_WEP64Key2", json_object_new_string(X_ZYXEL_WEP64Key2));
					json_object_object_add(syncWifiSecObj, "X_ZYXEL_WEP64Key3", json_object_new_string(X_ZYXEL_WEP64Key3));
					json_object_object_add(syncWifiSecObj, "X_ZYXEL_WEP64Key4", json_object_new_string(X_ZYXEL_WEP64Key4));
				}
				
				json_object_object_add(syncWifiSecObj, "wepid", json_object_new_string(wepid));
				
				if(strlen(wepid) == 0)
					json_object_object_add(syncWifiSecObj, "X_ZYXEL_DefaultKeyID", json_object_new_int(1));
				else
				{
					json_object_object_add(syncWifiSecObj, "X_ZYXEL_DefaultKeyID", json_object_new_int(wepid[3]-'0'));
					//The value of wepid[3] is 1~4 but character, so it needs to be changed to number
					if(wepid[3]-'0' <= 0 || wepid[3]-'0' > 4)
						json_object_object_add(syncWifiSecObj, "X_ZYXEL_DefaultKeyID", json_object_new_int(1));
				}
			}
		}
		else if(secMode == SLIDER_POS_MORESECURE)
		{
#ifdef TOTAL_INTERFACE_6G
            if(owe){
                json_object_object_add(syncWifiSecObj, "ModeEnabled", json_object_new_string("OWE"));
            }
#if defined( ZYXEL_WIFI_SUPPORT_WEP_WPA_MIXMODE) || defined(ZYXEL_WIFI_SUPPORT_WPA_ONLY_MODE)
			else if(!strcmp(wpaMode,"wpa2psk") || !strcmp(wpaMode,"wpapsk") || !strcmp(wpaMode,"wpawpa2psk"))
#else
			else if(!strcmp(wpaMode,"wpa2psk"))
#endif
#else
#if defined( ZYXEL_WIFI_SUPPORT_WEP_WPA_MIXMODE) || defined(ZYXEL_WIFI_SUPPORT_WPA_ONLY_MODE)
			if(!strcmp(wpaMode,"wpa2psk") || !strcmp(wpaMode,"wpapsk") || !strcmp(wpaMode,"wpawpa2psk"))
#else
			if(!strcmp(wpaMode,"wpa2psk"))
#endif
#endif
			{
				if(!strcmp(wpaMode,"wpa2psk")){
					json_object_object_add(syncWifiSecObj, "ModeEnabled", json_object_new_string("WPA2-Personal"));
				}
#if defined(ZYXEL_WIFI_SUPPORT_WEP_WPA_MIXMODE) || defined(ZYXEL_WIFI_SUPPORT_WPA_ONLY_MODE)
				else if(!strcmp(wpaMode,"wpapsk")){
					json_object_object_add(syncWifiSecObj, "ModeEnabled", json_object_new_string("WPA-Personal"));
				}
				else{
					json_object_object_add(syncWifiSecObj, "ModeEnabled", json_object_new_string("WPA-WPA2-Personal"));
				}
#endif
				json_object_object_add(syncWifiSecObj, "X_ZYXEL_AutoGenPSK", json_object_new_boolean(X_ZYXEL_AutoGenPSK));
			
				if(X_ZYXEL_AutoGenPSK)
				{
					X_ZYXEL_Auto_PSK = json_object_get_string(json_object_object_get(syncWifiSecObj, "X_ZYXEL_Auto_PSK"));
					json_object_object_add(syncWifiSecObj, "KeyPassphrase", json_object_new_string(X_ZYXEL_Auto_PSK));
					json_object_object_add(syncWifiSecObj, "PreSharedKey", json_object_new_string(""));
				}
				else {
					if(strlen(psk_value) == 64) {
						psk_lowercase = (char*)malloc(strlen(psk_value)+1);
						memset(psk_lowercase, 0, strlen(psk_value)+1);
						stolower((char *)psk_value, psk_lowercase, strlen(psk_value));
						json_object_object_add(syncWifiSecObj, "KeyPassphrase", json_object_new_string(""));
						json_object_object_add(syncWifiSecObj, "PreSharedKey", json_object_new_string(psk_lowercase));
					}
					else {
						json_object_object_add(syncWifiSecObj, "KeyPassphrase", json_object_new_string(psk_value));
					}
				}
			}
#ifdef ZYXEL_WIFI_SUPPORT_WEP_WPA_MIXMODE
			else if(!strcmp(wpaMode,"wpa")){
					json_object_object_add(syncWifiSecObj, "ModeEnabled", json_object_new_string("WPA-Enterprise"));
			}
#endif
			else if(!strcmp(wpaMode,"wpa2"))
			{

				json_object_object_add(syncWifiSecObj, "ModeEnabled", json_object_new_string("WPA2-Enterprise"));
				json_object_object_add(syncWifiSecObj, "X_ZYXEL_Preauth", json_object_new_boolean(X_ZYXEL_Preauth));
				json_object_object_add(syncWifiSecObj, "X_ZYXEL_ReauthInterval", json_object_new_int(X_ZYXEL_ReauthInterval));
				
				json_object_object_add(syncWifiSecObj, "RadiusServerIPAddr", json_object_new_string(RadiusServerIPAddr));
				json_object_object_add(syncWifiSecObj, "RadiusServerPort", json_object_new_int(RadiusServerPort));
				json_object_object_add(syncWifiSecObj, "RadiusSecret", json_object_new_string(RadiusSecret));
			}
			else if(!strcmp(wpaMode,"wpa3sae")|| !strcmp(wpaMode,"wpa2pskwpa3sae")){
				if(!strcmp(wpaMode,"wpa3sae")){
					json_object_object_add(wifiSecObj, "ModeEnabled", json_object_new_string("WPA3-Personal"));
				}
				else{
					json_object_object_add(wifiSecObj, "ModeEnabled", json_object_new_string("WPA3-Personal-Transition"));
				}
				json_object_object_add(syncWifiSecObj, "X_ZYXEL_AutoGenPSK", json_object_new_boolean(X_ZYXEL_AutoGenPSK));
				if(X_ZYXEL_AutoGenPSK)
				{
					X_ZYXEL_Auto_PSK = json_object_get_string(json_object_object_get(syncWifiSecObj, "X_ZYXEL_Auto_PSK"));
					json_object_object_add(syncWifiSecObj, "KeyPassphrase", json_object_new_string(X_ZYXEL_Auto_PSK));
					json_object_object_add(syncWifiSecObj, "PreSharedKey", json_object_new_string(""));
				}
				else {
					if(strlen(psk_value) == 64) {
						psk_lowercase = (char*)malloc(strlen(psk_value)+1);
						memset(psk_lowercase, 0, strlen(psk_value)+1);
						stolower((char *)psk_value, psk_lowercase, strlen(psk_value));
						json_object_object_add(syncWifiSecObj, "KeyPassphrase", json_object_new_string(""));
						json_object_object_add(syncWifiSecObj, "PreSharedKey", json_object_new_string(psk_lowercase));
					}
					else {
						json_object_object_add(syncWifiSecObj, "KeyPassphrase", json_object_new_string(psk_value));
					}
				}
			}
			if(!strcmp(encryp, "aes")){
				json_object_object_add(syncWifiSecObj, "X_ZYXEL_Encryption", json_object_new_string("aes"));
			}
#if defined(ZYXEL_WIFI_SUPPORT_WEP_WPA_MIXMODE) || defined(ZYXEL_WIFI_SUPPORT_WPA_ONLY_MODE)
			if(!strcmp(encryp, "tkip")){
				json_object_object_add(syncWifiSecObj, "X_ZYXEL_Encryption", json_object_new_string("tkip"));
			}
			if(!strcmp(encryp, "tkipaes")){
				json_object_object_add(syncWifiSecObj, "X_ZYXEL_Encryption", json_object_new_string("tkipaes"));
			}
#endif
			json_object_object_add(syncWifiSecObj, "RekeyingInterval", json_object_new_int(RekeyingInterval));
		}
	}
#endif //WIFI_ONESSID_SECURITY_SYNC
	return ret;
}

zcfgRet_t cfgWifiSubnetObject(struct json_object *Jobj, const char* action, bool *apply){

	zcfgRet_t ret = ZCFG_SUCCESS;
	objIndex_t subnetIid;
	struct json_object *subnetObj = NULL;
	int Index = 0, subnetInterface = 0;
	char *SubnetMask_ori = NULL, *LANIP_ori = NULL, *MinAddress_ori = NULL, *MaxAddress_ori = NULL;
	if(!strcmp(action, "DELETE"))
	{
		zcfgFeObjJsonDel(RDM_OID_DHCPV4_SRV_SUBNET, &wifiSubnetIid, NULL);
		*apply = true;
		return ret;
	}
	else if(!strcmp(action, "POST"))
	{
		zcfgFeObjJsonAdd(RDM_OID_DHCPV4_SRV_SUBNET, &wifiSubnetIid, NULL);
		if((ret = zcfgFeObjJsonGetWithoutUpdate(RDM_OID_DHCPV4_SRV_SUBNET, &wifiSubnetIid, &wifiSubnetObj)) != ZCFG_SUCCESS) {
			return ret;
		}
		*apply = true;
		goto set_subnet;
	}
	else if(!strcmp(action, "PUT"))
	{
		if((ret = zcfgFeObjJsonGetWithoutUpdate(RDM_OID_DHCPV4_SRV_SUBNET, &wifiSubnetIid, &wifiSubnetObj)) != ZCFG_SUCCESS) {
			return ret;
		}
	}

	Index = json_object_get_int(json_object_object_get(Jobj, "Index"));
	IID_INIT(subnetIid);
	while(zcfgFeObjJsonGetNextWithoutUpdate(RDM_OID_DHCPV4_SRV_SUBNET, &subnetIid, &subnetObj) == ZCFG_SUCCESS){
		sscanf(json_object_get_string(json_object_object_get(subnetObj, "Interface")), "WiFi.SSID.%u", &subnetInterface);
		if(subnetInterface == Index){
			MinAddress_ori = (char *)json_object_get_string(json_object_object_get(subnetObj, "MinAddress"));
			MaxAddress_ori = (char *)json_object_get_string(json_object_object_get(subnetObj, "MaxAddress"));
			SubnetMask_ori = (char *)json_object_get_string(json_object_object_get(subnetObj, "SubnetMask"));
			LANIP_ori = (char *)json_object_get_string(json_object_object_get(subnetObj, "LANIP"));
			break;
		}
	}

	if(strcmp(MinAddress_ori,MinAddress) || strcmp(MaxAddress_ori,MaxAddress) ||
		strcmp(SubnetMask_ori,SubnetMask) || strcmp(LANIP_ori,LANIP)){
		*apply = true;
	}

set_subnet:
	json_object_object_add(wifiSubnetObj, "Enable", json_object_new_boolean(wlSubnetState));
	json_object_object_add(wifiSubnetObj, "MinAddress", json_object_new_string(MinAddress));
	json_object_object_add(wifiSubnetObj, "MaxAddress", json_object_new_string(MaxAddress));
	json_object_object_add(wifiSubnetObj, "SubnetMask", json_object_new_string(SubnetMask));
	json_object_object_add(wifiSubnetObj, "LANIP", json_object_new_string(LANIP));
	json_object_object_add(wifiSubnetObj, "Interface", json_object_new_string(Interface));

	if(subnetObj)
		zcfgFeJsonObjFree(subnetObj);
	return ret;
}

zcfgRet_t getWlObj(struct json_object *Jobj, char *replyMsg){
	zcfgRet_t ret = ZCFG_SUCCESS;
	int ssidIndex;

	// radio obj
	const char *tmpLowerLayer = NULL;
	uint8_t tmpRadioIndex;

	if(!json_object_object_get(Jobj,"Index")){
		ZOS_PK_M("Error : %s needs parameter \"Index\".\n",__FUNCTION__);
		return ZCFG_NO_SUCH_PARAMETER;
	}

#ifdef ZYXEL_ONESSID
	IID_INIT(wifiOneSsidIid);
	if(zcfgFeObjJsonGetWithoutUpdate(RDM_OID_WIFI_ONE_SSID, &wifiOneSsidIid, &wifiOneSsidObj) != ZCFG_SUCCESS){
		ZOS_PK_M("%s : Get RDM_OID_WIFI_ONE_SSID object failed.\n",__FUNCTION__);
		return ZCFG_NO_SUCH_OBJECT;
	}
#endif

	// get index
	ssidIndex = json_object_get_int(json_object_object_get(Jobj,"Index"));

	// ssid/ap/sec 
	wifiSsidIid.level = 1;
	wifiSsidIid.idx[0] = ssidIndex;
	wifiApIid.level = 1;
	wifiApIid.idx[0] = ssidIndex;
	wifiSecIid.level = 1;
	wifiSecIid.idx[0] = ssidIndex;
	wifiAccIid.level = 1;
	wifiAccIid.idx[0] = ssidIndex;

	// RDM_OID_WIFI_SSID
	if(zcfgFeObjJsonGetWithoutUpdate(RDM_OID_WIFI_SSID, &wifiSsidIid, &wifiSsidObj) != ZCFG_SUCCESS){
		ZOS_PK_M("%s : Get RDM_OID_WIFI_SSID object failed.\n",__FUNCTION__);
		return ZCFG_NO_SUCH_OBJECT;
	}
	// RDM_OID_WIFI_ACCESS_POINT
	if(zcfgFeObjJsonGetWithoutUpdate(RDM_OID_WIFI_ACCESS_POINT, &wifiApIid, &wifiApObj) != ZCFG_SUCCESS){
		ZOS_PK_M("%s : Get RDM_OID_WIFI_ACCESS_POINT object failed.\n",__FUNCTION__);
		return ZCFG_NO_SUCH_OBJECT;
	}
	// RDM_OID_WIFI_ACCESS_POINT_SEC
	if(zcfgFeObjJsonGetWithoutUpdate(RDM_OID_WIFI_ACCESS_POINT_SEC, &wifiSecIid, &wifiSecObj) != ZCFG_SUCCESS){
		ZOS_PK_M("%s : Get RDM_OID_WIFI_ACCESS_POINT_SEC object failed.\n",__FUNCTION__);
		return ZCFG_NO_SUCH_OBJECT;
	}
	// RDM_OID_WIFI_ACCESS_POINT_ACCOUNTING
	if(zcfgFeObjJsonGetWithoutUpdate(RDM_OID_WIFI_ACCESS_POINT_ACCOUNTING, &wifiAccIid, &wifiAccObj) != ZCFG_SUCCESS){
		ZOS_PK_M("%s : Get RDM_OID_WIFI_ACCESS_POINT_ACCOUNTING object failed.\n",__FUNCTION__);
		return ZCFG_NO_SUCH_OBJECT;
	}

#ifdef CONFIG_ZCFG_BE_MODULE_WLAN_SCHEDULER
	int wlanSched_index = 0;
	
	// RDM_OID_WLAN_SCHEDULER
	IID_INIT(wifiSchedIid);
	while(zcfgFeObjJsonGetNext(RDM_OID_WLAN_SCHEDULER, &wifiSchedIid, &wifiSchedObj) == ZCFG_SUCCESS){
		wlanSched_index = json_object_get_int(json_object_object_get(wifiSchedObj, "Interface"));
		if(ssidIndex == wlanSched_index)
		{
			ZOS_PK_M("%s: Match with wlan scheduler rule!\n",__FUNCTION__);
			break;
		}
		zcfgFeJsonObjFree(wifiSchedObj);
	}
#endif
	// RDM_OID_WIFI_RADIO
	if(json_object_get_boolean(json_object_object_get(wifiSsidObj, "X_ZYXEL_MainSSID"))){
		// get radio iid
		tmpLowerLayer = json_object_get_string(json_object_object_get(wifiSsidObj, "LowerLayers"));
		sscanf(tmpLowerLayer, "WiFi.Radio.%hhu", &tmpRadioIndex);
		wifiRadioIid.level = 1;
		wifiRadioIid.idx[0] = tmpRadioIndex;

		// get radio obj
		if((ret = zcfgFeObjJsonGetWithoutUpdate(RDM_OID_WIFI_RADIO, &wifiRadioIid, &wifiRadioObj)) != ZCFG_SUCCESS) {
			ZOS_PK_M("%s : Get RDM_OID_WIFI_RADIO object failed.\n",__FUNCTION__);
			return ZCFG_NO_SUCH_OBJECT;
		}

	}
	else{ // subnet
#if defined(ZYXEL_RADIO_MAIN_SSID_INDEPENDENT) && !defined(ACEN_CUSTOMIZATION)
		//No Sync radio & SSID for wifi button behavior for ACEN CUSTOMIZATION
		tmpLowerLayer = json_object_get_string(json_object_object_get(wifiSsidObj, "LowerLayers"));
		sscanf(tmpLowerLayer, "WiFi.Radio.%hhu", &tmpRadioIndex);
		wifiRadioIid.level = 1;
		wifiRadioIid.idx[0] = tmpRadioIndex;
		if((ret = zcfgFeObjJsonGetWithoutUpdate(RDM_OID_WIFI_RADIO, &wifiRadioIid, &wifiRadioObj)) != ZCFG_SUCCESS)
			return ZCFG_NO_SUCH_OBJECT;
#endif
	}

	return ZCFG_SUCCESS;
}

bool isChannelInList(int num, char *list){
	char tmpList[100] = {0};
	char tmpChannel[8] = {0};
	sprintf(tmpList,",%d,%s,",AutoChannel,list);
	sprintf(tmpChannel,",%d,",num);
	if(strstr(tmpList,tmpChannel))
		return true;
	else
		return false;
}

zcfgRet_t validateWifiRadioObj(struct json_object *Jobj, char *replyMsg){
	zcfgRet_t ret = ZCFG_SUCCESS;

	// radio
	bool isMainSSID;
	bool hasBandwidth;
	bool hasChannel;
	const char *wl_mode     = NULL;
	const char *curBand     = NULL;
	const char *band        = NULL;
	const char *chList      = NULL;
	const char *chListUpper = NULL;
	const char *chListLower = NULL;
	const char *chListAC80  = NULL;
	const char *chListAX160 = NULL;

	// radio: get mainSSID status, OperatingStandards
	isMainSSID = json_object_get_boolean(json_object_object_get(wifiSsidObj, "X_ZYXEL_MainSSID"));
	wl_mode = json_object_get_string(json_object_object_get(wifiRadioObj, "OperatingStandards"));
	curBand = json_object_get_string(json_object_object_get(wifiRadioObj, "OperatingFrequencyBand"));

	// radio: get bandwidth and channel status
	if(json_object_object_get(Jobj, "bandwidth"))
		hasBandwidth = true;
	else
		hasBandwidth = false;
	if(json_object_object_get(Jobj, "channel"))
		hasChannel = true;
	else
		hasChannel = false;

	// radio: check "bandwidth" and "channel" show or not
	if(!hasBandwidth && !hasChannel){
		// pass
	}
	else if(!isMainSSID && (hasBandwidth || hasChannel)){
		ZOS_PK_M("Guest SSID does not support Bandwidth and Channel setting.\n");
		return ZCFG_INVALID_PARAM_VALUE;
	}
	else if((hasBandwidth && !hasChannel) || (!hasBandwidth && hasChannel)){
		ZOS_PK_M("Bandwidth and Channel should be set together.\n");
		return ZCFG_INVALID_PARAM_VALUE;
	}
	else{ // main_SSID and hasBandwidth and hasChannel

		// check band and mode
		if(!strcmp(curBand,"2.4GHz") && (strstr(wl_mode,"n") != NULL)){
			if(!(bandwidth == 20 || bandwidth == 40 || bandwidth == 0)){
				ZOS_PK_M("In %s %s mode only support \"bandwidth\" = %s.\n",curBand,wl_mode,"20, 40, and 0");
				return ZCFG_INVALID_PARAM_VALUE;
			}
		}
		else if(!strcmp(curBand,"2.4GHz") && (strstr(wl_mode,"n") == NULL)){
			if(!(bandwidth == 20)){
				ZOS_PK_M("In %s %s mode only support \"bandwidth\" = %s.\n",curBand,wl_mode,"20");
				return ZCFG_INVALID_PARAM_VALUE;
			}
		}
		else if(!strcmp(curBand,"5GHz") && (strstr(wl_mode,"n") != NULL) && (strstr(wl_mode,"ac") != NULL)){
			if(!(bandwidth == 20 || bandwidth == 40 || bandwidth == 80 || bandwidth == 160)){
				ZOS_PK_M("In %s %s mode only support \"bandwidth\" = %s.\n",curBand,wl_mode,"20, 40, 80 and 160");
				return ZCFG_INVALID_PARAM_VALUE;
			}
		}
		else if(!strcmp(curBand,"5GHz") && (strstr(wl_mode,"n") != NULL) && (strstr(wl_mode,"ac") == NULL)){
			if(!(bandwidth == 20 || bandwidth == 40)){
				ZOS_PK_M("In %s %s mode only support \"bandwidth\" = %s.\n",curBand,wl_mode,"20 and 40");
				return ZCFG_INVALID_PARAM_VALUE;
			}
		}
		else if(!strcmp(curBand,"5GHz") && (strstr(wl_mode,"n") == NULL) && (strstr(wl_mode,"ac") != NULL)){
			if(!(bandwidth == 20 || bandwidth == 40 || bandwidth == 80)){
				ZOS_PK_M("In %s %s mode only support \"bandwidth\" = %s.\n",curBand,wl_mode,"20, 40 and 80");
				return ZCFG_INVALID_PARAM_VALUE;
			}
		}
		else if(!strcmp(curBand,"5GHz") && (strstr(wl_mode,"n") == NULL) && (strstr(wl_mode,"ac") == NULL)){
			if(!(bandwidth == 20)){
				ZOS_PK_M("In %s %s mode only support \"bandwidth\" = %s.\n",curBand,wl_mode,"20");
				return ZCFG_INVALID_PARAM_VALUE;
			}
		}
#ifdef TOTAL_INTERFACE_6G
		else if(!strcmp(curBand,"6GHz") && ((strstr(wl_mode,"n") != NULL) && (strstr(wl_mode,"ac") != NULL) || (strstr(wl_mode,"ax") != NULL))){
			if(!(bandwidth == 20 || bandwidth == 40 || bandwidth == 80 || bandwidth == 160)){
				ZOS_PK_M("In %s %s mode only support \"bandwidth\" = %s.\n",curBand,wl_mode,"20, 40, 80 and 160");
				return ZCFG_INVALID_PARAM_VALUE;
			}
		}
		else if(!strcmp(curBand,"6GHz") && (strstr(wl_mode,"n") != NULL) && (strstr(wl_mode,"ac") == NULL)){
			if(!(bandwidth == 20 || bandwidth == 40)){
				ZOS_PK_M("In %s %s mode only support \"bandwidth\" = %s.\n",curBand,wl_mode,"20 and 40");
				return ZCFG_INVALID_PARAM_VALUE;
			}
		}
		else if(!strcmp(curBand,"6GHz") && (strstr(wl_mode,"n") == NULL) && (strstr(wl_mode,"ac") != NULL)){
			if(!(bandwidth == 20 || bandwidth == 40 || bandwidth == 80)){
				ZOS_PK_M("In %s %s mode only support \"bandwidth\" = %s.\n",curBand,wl_mode,"20, 40 and 80");
				return ZCFG_INVALID_PARAM_VALUE;
			}
		}
		else if(!strcmp(curBand,"6GHz") && (strstr(wl_mode,"n") == NULL) && (strstr(wl_mode,"ac") == NULL)){
			if(!(bandwidth == 20)){
				ZOS_PK_M("In %s %s mode only support \"bandwidth\" = %s.\n",curBand,wl_mode,"20");
				return ZCFG_INVALID_PARAM_VALUE;
			}
		}
#endif
		else{
			// pass
		}

		// check if channel number correct
		band = json_object_get_string(json_object_object_get(wifiRadioObj, "OperatingFrequencyBand"));
		if(!strcmp(band,"2.4GHz")){
			chList = json_object_get_string(json_object_object_get(wifiRadioObj, "PossibleChannels"));
			chListUpper = json_object_get_string(json_object_object_get(wifiRadioObj, "X_ZYXEL_UpperChannels"));
			chListLower = json_object_get_string(json_object_object_get(wifiRadioObj, "X_ZYXEL_LowerChannels"));

			if(!isChannelInList(channel,(char *)chList)){
				ZOS_PK_M("%s : available channels are %s\n",__FUNCTION__,chList);
				return ZCFG_INVALID_PARAM_VALUE;
			}
			else if(((bandwidth == 40) || (bandwidth == 0)) && !(isChannelInList(channel,(char *)chListLower) || isChannelInList(channel,(char *)chListUpper))){
				ZOS_PK_M("%s : available channels are %s,%s\n",__FUNCTION__,chListLower,chListUpper);
				return ZCFG_INVALID_PARAM_VALUE;
			}
			else{
				// pass
			}			

		}
#ifdef TOTAL_INTERFACE_6G
		else if(!strcmp(band,"5GHz")){ // 5G
			chList = json_object_get_string(json_object_object_get(wifiRadioObj, "PossibleChannels"));
			chListUpper = json_object_get_string(json_object_object_get(wifiRadioObj, "X_ZYXEL_UpperChannels"));
			chListLower = json_object_get_string(json_object_object_get(wifiRadioObj, "X_ZYXEL_LowerChannels"));
			chListAC80 = json_object_get_string(json_object_object_get(wifiRadioObj, "X_ZYXEL_AC80_Channels"));
			chListAX160 = json_object_get_string(json_object_object_get(wifiRadioObj, "X_ZYXEL_AX160_Channels"));

			if((bandwidth == 20) && !isChannelInList(channel,(char *)chList)){
				ZOS_PK_M("%s : available channels are %s\n",__FUNCTION__,chList);
				return ZCFG_INVALID_PARAM_VALUE;
			}
			else if((bandwidth == 40) && !(isChannelInList(channel,(char *)chListLower) || isChannelInList(channel,(char *)chListUpper))){
				ZOS_PK_M("%s : available channels are %s,%s\n",__FUNCTION__,chListLower,chListUpper);
				return ZCFG_INVALID_PARAM_VALUE;
			}
			else if((bandwidth == 80) && !isChannelInList(channel,(char *)chListAC80)){
				ZOS_PK_M("%s : available channels are %s\n",__FUNCTION__,chListAC80);
				return ZCFG_INVALID_PARAM_VALUE;
			}
			else if((bandwidth == 160) && !isChannelInList(channel,(char *)chListAX160)){
				ZOS_PK_M("%s : available channels are %s\n",__FUNCTION__,chListAX160);
				return ZCFG_INVALID_PARAM_VALUE;
			}
			else{
				// pass
			}			
		}
		else if(!strcmp(band,"6GHz")){ // 6G
			chList = json_object_get_string(json_object_object_get(wifiRadioObj, "PossibleChannels"));
			chListUpper = json_object_get_string(json_object_object_get(wifiRadioObj, "X_ZYXEL_UpperChannels"));
			chListLower = json_object_get_string(json_object_object_get(wifiRadioObj, "X_ZYXEL_LowerChannels"));
			chListAC80 = json_object_get_string(json_object_object_get(wifiRadioObj, "X_ZYXEL_AC80_Channels"));
			chListAX160 = json_object_get_string(json_object_object_get(wifiRadioObj, "X_ZYXEL_AX160_Channels"));

			if((bandwidth == 20) && !isChannelInList(channel,(char *)chList)){
				ZOS_PK_M("%s : available channels are %s\n",__FUNCTION__,chList);
				return ZCFG_INVALID_PARAM_VALUE;
			}
			else if((bandwidth == 40) && !(isChannelInList(channel,(char *)chListLower) || isChannelInList(channel,(char *)chListUpper))){
				ZOS_PK_M("%s : available channels are %s,%s\n",__FUNCTION__,chListLower,chListUpper);
				return ZCFG_INVALID_PARAM_VALUE;
			}
			else if((bandwidth == 80) && !isChannelInList(channel,(char *)chListAC80)){
				ZOS_PK_M("%s : available channels are %s\n",__FUNCTION__,chListAC80);
				return ZCFG_INVALID_PARAM_VALUE;
			}
			else if((bandwidth == 160) && !isChannelInList(channel,(char *)chListAX160)){
				ZOS_PK_M("%s : available channels are %s\n",__FUNCTION__,chListAX160);
				return ZCFG_INVALID_PARAM_VALUE;
			}
			else{
				// pass
			}			
		}
#else
		else{ // 5G
			chList = json_object_get_string(json_object_object_get(wifiRadioObj, "PossibleChannels"));
			chListUpper = json_object_get_string(json_object_object_get(wifiRadioObj, "X_ZYXEL_UpperChannels"));
			chListLower = json_object_get_string(json_object_object_get(wifiRadioObj, "X_ZYXEL_LowerChannels"));
			chListAC80 = json_object_get_string(json_object_object_get(wifiRadioObj, "X_ZYXEL_AC80_Channels"));
			chListAX160 = json_object_get_string(json_object_object_get(wifiRadioObj, "X_ZYXEL_AX160_Channels"));

			if((bandwidth == 20) && !isChannelInList(channel,(char *)chList)){
				ZOS_PK_M("%s : available channels are %s\n",__FUNCTION__,chList);
				return ZCFG_INVALID_PARAM_VALUE;
			}
			else if((bandwidth == 40) && !(isChannelInList(channel,(char *)chListLower) || isChannelInList(channel,(char *)chListUpper))){
				ZOS_PK_M("%s : available channels are %s,%s\n",__FUNCTION__,chListLower,chListUpper);
				return ZCFG_INVALID_PARAM_VALUE;
			}
			else if((bandwidth == 80) && !isChannelInList(channel,(char *)chListAC80)){
				ZOS_PK_M("%s : available channels are %s\n",__FUNCTION__,chListAC80);
				return ZCFG_INVALID_PARAM_VALUE;
			}
			else if((bandwidth == 160) && !isChannelInList(channel,(char *)chListAX160)){
				ZOS_PK_M("%s : available channels are %s\n",__FUNCTION__,chListAX160);
				return ZCFG_INVALID_PARAM_VALUE;
			}
			else{
				// pass
			}			
		}
#endif
	}

	return ret;
}
zcfgRet_t validateWifiSubnetObj(struct json_object *Jobj, char *replyMsg){
	zcfgRet_t ret = ZCFG_SUCCESS;
	bool newSubnetState;

	// subnet: check if sunbet setting is correct
	if(json_object_object_get(Jobj,"wlSubnetState")){
		newSubnetState = json_object_get_boolean(json_object_object_get(Jobj,"wlSubnetState"));
		if(newSubnetState){
			if(!(json_object_object_get(Jobj,"MinAddress")&&
				 json_object_object_get(Jobj,"MaxAddress")&&
				 json_object_object_get(Jobj,"SubnetMask")&&
				 json_object_object_get(Jobj,"LANIP"))){
				ZOS_PK_M("When enabling subnet setting, all subnet related parameters should be entered.\n");
				ret = ZCFG_INVALID_PARAM_VALUE;
			}
		}
		if(!newSubnetState){
			if(json_object_object_get(Jobj,"MinAddress")||
				 json_object_object_get(Jobj,"MaxAddress")||
				 json_object_object_get(Jobj,"SubnetMask")||
				 json_object_object_get(Jobj,"LANIP")){
				ZOS_PK_M("When disabling subnet setting, no subnet related parameter is allowed.\n");
				ret = ZCFG_INVALID_PARAM_VALUE;
			}
		}
	}
	else{
		if(json_object_object_get(Jobj,"MinAddress")||
			 json_object_object_get(Jobj,"MaxAddress")||
			 json_object_object_get(Jobj,"SubnetMask")||
			 json_object_object_get(Jobj,"LANIP")){
			ZOS_PK_M("Please set \"wlSubnetState\" to 1 or 0.\n");
			ret = ZCFG_INVALID_PARAM_VALUE;
		}
	}
	return ret;
}
zcfgRet_t validateWifiSecObj(struct json_object *Jobj, char *replyMsg){
	zcfgRet_t ret = ZCFG_SUCCESS;
	objIndex_t wifiWPSIid, radioIid, ssidIid, secIid;
	struct json_object *wifiWPSObj = NULL, *wlst = NULL, *radioObj = NULL, *tmpJobj = NULL, *ssidObj = NULL, *secObj = NULL;
	char iface[16], *tmp = NULL, *sendBuf = NULL, *recvBuf = NULL, lowerlayers[20] = {0}, wifi_radio[2] = {0}, ModesSupported[200] = {0};
	struct json_object *chObject = NULL;
	zcfgMsg_t *sendMsgHdr = NULL;
	int tmpInt, ssidIndex;
	int Index;
	bool autoGenMoreSecurePasswd;
	bool wpsEnabled = false;
#ifndef ZYXEL_SUPPORT_8021X
#if defined(ZYXEL_WIFI_SUPPORT_WEP_WPA_MIXMODE) || defined(ZYXEL_WIFI_SUPPORT_WPA_ONLY_MODE)
	bool isMainSSID;
#endif
#endif

	ssidIndex = json_object_get_int(json_object_object_get(Jobj,"Index"));
	IID_INIT(ssidIid);
	ssidIid.level = 1;
	ssidIid.idx[0] = ssidIndex;
	if(zcfgFeObjJsonGetWithoutUpdate(RDM_OID_WIFI_SSID, &ssidIid, &ssidObj) == ZCFG_SUCCESS){
		ZOS_STRNCPY(lowerlayers, json_object_get_string(json_object_object_get(ssidObj, "LowerLayers")), sizeof(lowerlayers));
		sscanf(lowerlayers, "WiFi.Radio.%s", wifi_radio);
		json_object_put(ssidObj);
		ssidObj = NULL;
	}
	IID_INIT(radioIid);
	radioIid.level = 1;
	radioIid.idx[0] = atoi(wifi_radio);
	if(zcfgFeObjJsonGetWithoutUpdate(RDM_OID_WIFI_RADIO, &radioIid, &radioObj) == ZCFG_SUCCESS){
		tmp = (char *)json_object_get_string(json_object_object_get(radioObj, "X_ZYXEL_IfName"));
		ZOS_STRNCPY(iface, tmp, sizeof(iface));
		chObject = json_object_new_array();
		json_object_array_add(chObject, json_object_new_string("SupportWPA3Mode"));
		tmp = (char *)json_object_to_json_string(chObject);
		if((sendBuf = ZOS_MALLOC(sizeof(zcfgMsg_t)+ strlen(tmp) +1))){
			sendMsgHdr = (zcfgMsg_t *)sendBuf;
			sendMsgHdr->type = ZCFG_MSG_WIFI_ST_UPDATE;
			sendMsgHdr->srcEid = ZCFG_EID_DALCMD;
			sendMsgHdr->dstEid = ZCFG_EID_WIFID;
			ZOS_STRNCPY(sendMsgHdr->reserve, iface, sizeof(sendMsgHdr->reserve));
			sendMsgHdr->length = strlen(tmp)+1;
			ZOS_STRNCPY(sendBuf+sizeof(zcfgMsg_t), tmp, (strlen(tmp) +1));

			if(zcfgMsgSendAndGetReply(sendMsgHdr, (zcfgMsg_t **)&recvBuf, 30000) == ZCFG_SUCCESS){
				if(((zcfgMsg_t *)recvBuf)->statCode == ZCFG_SUCCESS && ((zcfgMsg_t *)recvBuf)->length > 0 &&
					(wlst = json_tokener_parse(recvBuf+sizeof(zcfgMsg_t))) > 0){
					if((tmpJobj = json_object_object_get(wlst, "SupportWPA3Mode")) && (tmpInt = json_object_get_int(tmpJobj))){
						showwpa3mode = tmpInt;
					}
				}
				ZOS_FREE(recvBuf);
				recvBuf = NULL;
			}
		}
	}
	IID_INIT(secIid);
	secIid.level = 1;
	secIid.idx[0] = ssidIndex;
	if(zcfgFeObjJsonGetWithoutUpdate(RDM_OID_WIFI_ACCESS_POINT_SEC, &secIid, &secObj) == ZCFG_SUCCESS){
		ZOS_STRNCPY(ModesSupported, json_object_get_string(json_object_object_get(secObj, "ModesSupported")), sizeof(ModesSupported));
		json_object_put(secObj);
		ssidObj = NULL;
	}
	if(!json_object_object_get(Jobj, "securityLevel") && !json_object_object_get(Jobj, "secMode")){
		if(json_object_object_get(Jobj, "wep")||
			json_object_object_get(Jobj, "WEPKey")||
			json_object_object_get(Jobj, "AutoGenWepKey")||
			json_object_object_get(Jobj, "WEPKey2")||
			json_object_object_get(Jobj, "WEPKey3")||
			json_object_object_get(Jobj, "WEPKey4")||
			json_object_object_get(Jobj, "WEP64Key1")||
			json_object_object_get(Jobj, "WEP64Key2")||
			json_object_object_get(Jobj, "WEP64Key3")||
			json_object_object_get(Jobj, "WEP64Key4")||
			json_object_object_get(Jobj, "wepid")||
			json_object_object_get(Jobj, "wpaMode")||
			json_object_object_get(Jobj, "wlpmf")||
			json_object_object_get(Jobj, "AutoGenPSK")||
			json_object_object_get(Jobj, "psk_value")||
			json_object_object_get(Jobj, "encryp")||
			json_object_object_get(Jobj, "RekeyingInterval")){
			ZOS_PK_M("\"securityLevel\" has to be set.\n");
			return ZCFG_INVALID_PARAM_VALUE;
		}
		else
			return ZCFG_SUCCESS;
	}

	// get parameters
	Index = json_object_get_int(json_object_object_get(Jobj, "Index"));
#ifndef ZYXEL_SUPPORT_8021X
#if defined(ZYXEL_WIFI_SUPPORT_WEP_WPA_MIXMODE) || defined(ZYXEL_WIFI_SUPPORT_WPA_ONLY_MODE)
	isMainSSID = json_object_get_boolean(json_object_object_get(wifiSsidObj, "X_ZYXEL_MainSSID"));
#endif
#endif

	IID_INIT(wifiWPSIid);
	wifiWPSIid.level = 1;
#ifdef ZYXEL_SUPPORT_8021X
	if(Index >= 1 && Index <= TOTAL_INTERFACE_24G)
		wifiWPSIid.idx[0] = 1;
	else if(Index >= (TOTAL_INTERFACE_24G + 1) && Index <= (TOTAL_INTERFACE_24G + TOTAL_INTERFACE_5G))
	{
		wifiWPSIid.idx[0] = (TOTAL_INTERFACE_24G + 1);
	}
#ifdef TOTAL_INTERFACE_6G
	else if(Index >= (TOTAL_INTERFACE_24G + TOTAL_INTERFACE_5G + 1) && Index <= (TOTAL_INTERFACE_24G + TOTAL_INTERFACE_5G + TOTAL_INTERFACE_6G))
	{
		wifiWPSIid.idx[0] = (TOTAL_INTERFACE_24G + TOTAL_INTERFACE_5G + 1);
	}
#endif
#else
	wifiWPSIid.idx[0] = Index;
#endif
	if((ret = zcfgFeObjJsonGetWithoutUpdate(RDM_OID_WIFI_ACCESS_POINT_WPS, &wifiWPSIid, &wifiWPSObj)) == ZCFG_SUCCESS) {
		if(json_object_get_boolean(json_object_object_get(wifiWPSObj, "Enable"))){
			wpsEnabled = true;
		}
		json_object_put(wifiWPSObj);
	}
	else{
		ZOS_PK_M("%s : Get WPS object fail.\n",__FUNCTION__);
		return ZCFG_NO_SUCH_OBJECT;
	}


	// secMode must be set to proper value
	if(!json_object_object_get(Jobj, "secMode")){
		return ZCFG_INVALID_PARAM_VALUE;
	}

	if(secMode == SLIDER_POS_NONE){
		return ZCFG_SUCCESS;
	}
	else if(secMode == SLIDER_POS_BASIC){

		// if WPS is on, return false
		if(wpsEnabled){
			ZOS_PK_M("WEP security does not support WPS. You should disable WPS first.\n");
			return ZCFG_REQUEST_REJECT;
		}

		// wep must be set to proper value
		if(!json_object_object_get(Jobj, "wep")){
			ZOS_PK_M("wep must be set.\n");
			return ZCFG_INVALID_PARAM_VALUE;
		}
		else if(strcmp(wep,"128bit") && strcmp(wep,"64bit")){
			ZOS_PK_M("wep must be set to \"64bit\" or \"128bit\".\n");
			return ZCFG_INVALID_PARAM_VALUE;
		}

		// AutoGenWepKey must be set
		if(!json_object_object_get(Jobj, "AutoGenWepKey")){
			ZOS_PK_M("AutoGenWepKey must be set.\n");
			return ZCFG_INVALID_PARAM_VALUE;
		}

		// if user-defined passwd be set, wepid must match key's order
		if(X_ZYXEL_AutoGenWepKey == false){

			// wepid must be set to proper value
			if(strcmp(wepid,"key1") && strcmp(wepid,"key2") && strcmp(wepid,"key3") && strcmp(wepid,"key4")){
				ZOS_PK_M("wepid must be set to \"key1\", \"key2\", \"key3\", or \"key4\".\n");
				return ZCFG_INVALID_PARAM_VALUE;
			}

			if(!strcmp(wep,"128bit") && !strcmp(wepid,"key1") && !json_object_object_get(Jobj, "WEPKey")){
				ZOS_PK_M("\"key1\" and \"WEPKey\" should be set together.\n");
				return ZCFG_INVALID_PARAM_VALUE;
			}
			else if(!strcmp(wep,"128bit") && !strcmp(wepid,"key2") && !json_object_object_get(Jobj, "WEPKey2")){
				ZOS_PK_M("\"key2\" and \"WEPKey2\" should be set together.\n");
				return ZCFG_INVALID_PARAM_VALUE;
			}
			else if(!strcmp(wep,"128bit") && !strcmp(wepid,"key3") && !json_object_object_get(Jobj, "WEPKey3")){
				ZOS_PK_M("\"key3\" and \"WEPKey3\" should be set together.\n");
				return ZCFG_INVALID_PARAM_VALUE;
			}
			else if(!strcmp(wep,"128bit") && !strcmp(wepid,"key4") && !json_object_object_get(Jobj, "WEPKey4")){
				ZOS_PK_M("\"key4\" and \"WEPKey4\" should be set together.\n");
				return ZCFG_INVALID_PARAM_VALUE;
			}
			else if(!strcmp(wep,"64bit") && !strcmp(wepid,"key1") && !json_object_object_get(Jobj, "WEP64Key1")){
				ZOS_PK_M("\"key1\" and \"WEP64Key1\" should be set together.\n");
				return ZCFG_INVALID_PARAM_VALUE;
			}
			else if(!strcmp(wep,"64bit") && !strcmp(wepid,"key2") && !json_object_object_get(Jobj, "WEP64Key2")){
				ZOS_PK_M("\"key2\" and \"WEP64Key2\" should be set together.\n");
				return ZCFG_INVALID_PARAM_VALUE;
			}
			else if(!strcmp(wep,"64bit") && !strcmp(wepid,"key3") && !json_object_object_get(Jobj, "WEP64Key3")){
				ZOS_PK_M("\"key3\" and \"WEP64Key3\" should be set together.\n");
				return ZCFG_INVALID_PARAM_VALUE;
			}
			else if(!strcmp(wep,"64bit") && !strcmp(wepid,"key4") && !json_object_object_get(Jobj, "WEP64Key4")){
				ZOS_PK_M("\"key4\" and \"WEP64Key4\" should be set together.\n");
				return ZCFG_INVALID_PARAM_VALUE;
			}
			else{
				dbg_printf("%s : wep=%s wepid=%s ..\n",__FUNCTION__,wep,wepid);
				return ZCFG_SUCCESS;
			}
		}
	}
	else if(secMode == SLIDER_POS_MORESECURE){
#ifdef ZYXEL_SUPPORT_8021X
		// if WPS is on, return false
		if(!strcmp(wpaMode,"wpa2"))
		{
			if(wpsEnabled){
				ZOS_PK_M("WPA/WPA2 security does not support WPS. You should disable WPS first.\n");
				return ZCFG_REQUEST_REJECT;
			}
		}
#endif

		// wpaMode must be set
#ifdef TOTAL_INTERFACE_6G
		if(!json_object_object_get(Jobj, "wpaMode") && !json_object_object_get(Jobj, "owe")){
#else
		if(!json_object_object_get(Jobj, "wpaMode")){
#endif
			ZOS_PK_M("wpaMode must be set in \"MoreSecure\" mode.\n");
			return ZCFG_INVALID_PARAM_VALUE;
		}
	
#ifndef ZYXEL_SUPPORT_8021X
		// wpaMode must be set to a proper value
#if defined(ZYXEL_WIFI_SUPPORT_WEP_WPA_MIXMODE) || defined(ZYXEL_WIFI_SUPPORT_WPA_ONLY_MODE)
		if(showwpa3mode == 1 && strstr(ModesSupported, "WPA3")){
#ifdef ZYXEL_DPP_R2
			if(strcmp(wpaMode,"wpapsk") && strcmp(wpaMode,"wpa2psk") && strcmp(wpaMode,"wpawpa2psk") && strcmp(wpaMode,"wpa3sae") &&
				strcmp(wpaMode,"wpa2pskwpa3sae") || strcmp(wpaMode,"dpp") || strcmp(wpaMode,"wpa3saedpp") || strcmp(wpaMode,"wpa2pskwpa3saedpp")){
				ZOS_PK_M("wpaMode must be set to \"wpapsk\" or \"wpa2psk\" or \"wpawpa2psk\" or \"wpa3sae\" or \"wpa2pskwpa3sae\" or \"dpp\" or \"wpa3saedpp\" or \"wpa2pskwpa3saedpp\".\n");
				return ZCFG_INVALID_PARAM_VALUE;
			}
#else//ZYXEL_DPP_R2
			if(strcmp(wpaMode,"wpapsk") && strcmp(wpaMode,"wpa2psk") && strcmp(wpaMode,"wpawpa2psk") && strcmp(wpaMode,"wpa3sae") && strcmp(wpaMode,"wpa2pskwpa3sae")){
				ZOS_PK_M("wpaMode must be set to \"wpapsk\" or \"wpa2psk\" or \"wpawpa2psk\" or \"wpa3sae\" or \"wpa2pskwpa3sae\".\n");
				return ZCFG_INVALID_PARAM_VALUE;
			}
#endif//ZYXEL_DPP_R2
		}
		else{
#ifdef ZYXEL_WIFI_SUPPORT_WPA_ONLY_MODE
			if(strcmp(wpaMode,"wpa2psk") && strcmp(wpaMode,"wpapsk")  && strcmp(wpaMode,"wpawpa2psk")){
				ZOS_PK_M("wpa3 is not support!!\n");
				ZOS_PK_M("wpaMode must be set to \"wpapsk\", \"wpa2psk\" or \"wpawpa2psk\".\n");
				return ZCFG_INVALID_PARAM_VALUE;
			}
#else
			if(strcmp(wpaMode,"wpa2psk") && strcmp(wpaMode,"wpawpa2psk") ){
				ZOS_PK_M("wpa3 is not support!!\n");
				ZOS_PK_M("wpaMode must be set to \"wpa2psk\" or \"wpawpa2psk\".\n");
				return ZCFG_INVALID_PARAM_VALUE;
			}
#endif
 		}
#ifndef ZYXEL_ACGK_CUSTOMIZATION
#ifndef ZYXEL_SWITCH_WPA_MODE
		// for main SSID, if WPS is on, then wpapsk is not available
		if(!strcmp(wpaMode,"wpapsk") && wpsEnabled && isMainSSID){
			json_object_object_add(Jobj, "__multi_lang_replyMsg", json_object_new_string("zylang.Wireless_page.General.Wps2NotSuppWPAPSK"));
			ZOS_PK_M("WPS2.0 does not support WPA-PSK. You should disable WPS first.");
			return ZCFG_REQUEST_REJECT;
		}
#endif
#endif
#else
 		if(showwpa3mode == 1 && strstr(ModesSupported, "WPA3")){
#ifdef ZYXEL_WIFI_SUPPORT_WPA_MIX_MODE
#ifdef ZYXEL_DPP_R2
 			if(strcmp(wpaMode,"wpapsk") && strcmp(wpaMode,"wpa2psk") && strcmp(wpaMode,"wpa2") && strcmp(wpaMode,"wpa3sae") && strcmp(wpaMode,"wpa2pskwpa3sae") && strcmp(wpaMode,"dpp") && strcmp(wpaMode,"wpa3saedpp") && strcmp(wpaMode,"wpa2pskwpa3saedpp")){
				ZOS_PK_M("wpaMode must be set to \"wpapsk\" or \"wpa2psk\" or \"wpa2\" or \"wpa3sae\" or \"wpa2pskwpa3sae\" or \"dpp\" or \"wpa3saedpp\" or \"wpa2pskwpa3saedpp\".\n");
				return ZCFG_INVALID_PARAM_VALUE;
			}
#else//ZYXEL_DPP_R2
			if(strcmp(wpaMode,"wpapsk") && strcmp(wpaMode,"wpa2psk") && strcmp(wpaMode,"wpa2") && strcmp(wpaMode,"wpa3sae") && strcmp(wpaMode,"wpa2pskwpa3sae")){
				ZOS_PK_M("wpaMode must be set to \"wpapsk\" or \"wpa2psk\" or \"wpa2\" or \"wpa3sae\" or \"wpa2pskwpa3sae\".\n");
				return ZCFG_INVALID_PARAM_VALUE;
			}
#endif//ZYXEL_DPP_R2
#else
#ifdef ZYXEL_DPP_R2
			if(strcmp(wpaMode,"wpa2psk") && strcmp(wpaMode,"wpa2") && strcmp(wpaMode,"wpa3sae") && strcmp(wpaMode,"wpa2pskwpa3sae") &&
				strcmp(wpaMode,"dpp") && strcmp(wpaMode,"wpa3saedpp") && strcmp(wpaMode,"wpa2pskwpa3saedpp")){
				ZOS_PK_M("wpaMode must be set to \"wpa2psk\" or \"wpa2\" or \"wpa3sae\" or \"wpa2pskwpa3sae\" or \"dpp\" or \"wpa3saedpp\" or \"wpa2pskwpa3saedpp\".\n");
				return ZCFG_INVALID_PARAM_VALUE;
			}
#else//ZYXEL_DPP_R2
#ifdef TOTAL_INTERFACE_6G
			if(!owe)
#endif
			if(strcmp(wpaMode,"wpa2psk") && strcmp(wpaMode,"wpa2") && strcmp(wpaMode,"wpa3sae") && strcmp(wpaMode,"wpa2pskwpa3sae")){
				ZOS_PK_M("wpaMode must be set to \"wpa2psk\" or \"wpa2\" or \"wpa3sae\" or \"wpa2pskwpa3sae\".\n");
				return ZCFG_INVALID_PARAM_VALUE;
			}
#endif//ZYXEL_DPP_R2
#endif
		}
		else{
#ifdef ZYXEL_WIFI_SUPPORT_WPA_ONLY_MODE
			if(strcmp(wpaMode,"wpapsk")  && strcmp(wpaMode,"wpa2psk") && strcmp(wpaMode,"wpa2")){
				ZOS_PK_M("wpa3 is not support!!\n");
				ZOS_PK_M("wpaMode must be set to \"wpapsk\", \"wpa2psk\" or \"wpa2\".\n");
				return ZCFG_INVALID_PARAM_VALUE;
			}
#else
			if(strcmp(wpaMode,"wpa2psk") && strcmp(wpaMode,"wpa2")){
				ZOS_PK_M("wpa3 is not support!!\n");
				ZOS_PK_M("wpaMode must be set to \"wpa2psk\" or \"wpa2\".\n");
				return ZCFG_INVALID_PARAM_VALUE;
			}
#endif
		}
#endif
#endif

		if(wlpmf != NULL){
			if(!strncmp(wpaMode,"wpa2pskwpa3sae",strlen("wpa2pskwpa3sae")) && strncmp(wlpmf,"capable",strlen("capable"))){
				ZOS_PK_M("PMF must be capable for %s!!\n",wpaMode);
				return ZCFG_INVALID_PARAM_VALUE;
			}else if(!strncmp(wpaMode,"wpa3sae",strlen("wpa3sae")) && strncmp(wlpmf,"required",strlen("required"))){
				ZOS_PK_M("PMF must be required for %s!!\n",wpaMode);
				return ZCFG_INVALID_PARAM_VALUE;
			}
		}

		// AutoGenPSK is optional
		if(!json_object_object_get(Jobj, "AutoGenPSK")){
			if(json_object_object_get(Jobj, "psk_value")){
				ZOS_PK_M("\"psk_value\" should be set when auto-generated password is disabled.\n");
				return ZCFG_INVALID_PARAM_VALUE;
			}
		}
		else{
			// When AutoGenPSK is set, psk_value must be set according to AutoGenPSK's value
			autoGenMoreSecurePasswd = json_object_get_boolean(json_object_object_get(Jobj, "AutoGenPSK"));
			if(!autoGenMoreSecurePasswd && !json_object_object_get(Jobj, "psk_value")){
				ZOS_PK_M("\"psk_value\" should be set when auto-generated password is disabled.\n");
				return ZCFG_INVALID_PARAM_VALUE;
			}
		}

		// encryp must be set
		if(json_object_object_get(Jobj, "encryp")){
#if defined(ZYXEL_WIFI_SUPPORT_WEP_WPA_MIXMODE) || defined(ZYXEL_WIFI_SUPPORT_WPA_ONLY_MODE)
			if(strcmp(encryp, "tkip") && strcmp(encryp, "tkipaes") && strcmp(encryp, "aes")){
				ZOS_PK_M("encryp must be set to \"tkip\" or \"tkipaes\" or \"aes\".\n");
				return ZCFG_INVALID_PARAM_VALUE;
			}
#else
			if(strcmp(encryp, "aes")){
				ZOS_PK_M("encryp must be set to \"aes\".\n");
				return ZCFG_INVALID_PARAM_VALUE;
			}
#endif
		}

		return ZCFG_SUCCESS;
	}
	else{
		return ZCFG_INVALID_PARAM_VALUE;
	}
	return ZCFG_SUCCESS;
}

zcfgRet_t validateWlObj(struct json_object *Jobj, char *replyMsg, struct json_object *OriJobj){
	zcfgRet_t ret = ZCFG_SUCCESS;
	// ap: make sure when "wlEnableGuest" is set to 1 then "wlGwMode" must be set too
	if(json_object_object_get(Jobj, "wlEnableGuest") && json_object_get_boolean(json_object_object_get(Jobj, "wlEnableGuest")) && !json_object_object_get(Jobj, "wlGwMode")){
		ZOS_PK_M("\"wlEnableGuest\" and \"wlGwMode\" should be set in pair.\n");
		return ZCFG_INVALID_PARAM_VALUE;
	}

	// radio & subnet
	if(json_object_get_boolean(json_object_object_get(wifiSsidObj, "X_ZYXEL_MainSSID"))){
		if((ret = validateWifiRadioObj(Jobj,NULL)) != ZCFG_SUCCESS){
			return ret;
		}
	}
	else{
		if((ret = validateWifiSubnetObj(Jobj,NULL)) != ZCFG_SUCCESS){
			return ret;
		}
	}

	// sec obj
	if((ret = validateWifiSecObj(Jobj,NULL)) != ZCFG_SUCCESS){
		ZOS_PK_M("Security related parameters failed validation..\n");
		return ret;
	}
	/*
	*/
#ifdef ACGX_CUSTOMIZATION
	if((ret = CheckMaxAssociatedDevices(Jobj, OriJobj)) != ZCFG_SUCCESS){
		ZOS_PK_M("CheckMaxAssociatedDevices failed validation..\n");
		return ret;
	}
#endif //#ACGX_CUSTOMIZATION
	return ret;
}

void prepareWifiRadioObj(struct json_object *Jobj){

  	// radio obj: prepare extcha
	const char *band        = NULL;
	const char *chList      = NULL;
	const char *chListUpper = NULL;
	const char *chListLower = NULL;
	const char *chListAC80  = NULL;
	const char *chListAX160 = NULL;

	band = json_object_get_string(json_object_object_get(wifiRadioObj, "OperatingFrequencyBand"));

	// Prepare div_wifiAdvance
	if(!json_object_object_get(Jobj,"div_wifiAdvance")){
		if(json_object_get_boolean(json_object_object_get(wifiSsidObj,"X_ZYXEL_MainSSID")))
			div_wifiAdvance = true;
		else
			div_wifiAdvance = false;
		json_object_object_add(Jobj, "div_wifiAdvance", json_object_new_boolean(div_wifiAdvance));
	}	

	// If guest SSIDs, return
	if(!div_wifiAdvance){
		dbg_printf("%s : not main SSID, no need to prepare Radio obj..\n",__FUNCTION__);
		return;
	}

	// Prepare bandwidth
	if(!json_object_object_get(Jobj, "bandwidth")){
		bandwidth = json_object_get_int(json_object_object_get(wifiRadioObj, "OperatingChannelBandwidth"));
		/* special case: In 2.4G, 
		 *	1. if X_ZYXEL_OBSS_coex == true && bandwidth == 40 then bandwidth is 20/40
		 *	2. if X_ZYXEL_OBSS_coex == false && bandwidth == 40 then bandwidth is 40
		*/
		if(!strcmp(band,"2.4GHz") && (bandwidth == 40) && json_object_get_boolean(json_object_object_get(wifiRadioObj, "X_ZYXEL_OBSS_coex"))){
			bandwidth = 0;
			dbg_printf("%s : In 2.4G, OBSS coexistence is on, so bandwidth is 20/40\n",__FUNCTION__);
		}
		json_object_object_add(Jobj, "bandwidth", json_object_new_int(bandwidth));
	}

	// Prepare channel
	if(!json_object_object_get(Jobj, "channel")){
		if(json_object_get_boolean(json_object_object_get(wifiRadioObj, "AutoChannelEnable")))
			channel = AutoChannel;
		else		
			channel = json_object_get_int(json_object_object_get(wifiRadioObj, "Channel"));
		json_object_object_add(Jobj, "channel", json_object_new_int(channel));
	}

	// Prepare extcha
	if(!json_object_object_get(Jobj, "extcha")){
		if(!strcmp(band,"2.4GHz")){
			chList = json_object_get_string(json_object_object_get(wifiRadioObj, "PossibleChannels"));
			chListUpper = json_object_get_string(json_object_object_get(wifiRadioObj, "X_ZYXEL_UpperChannels"));
			chListLower = json_object_get_string(json_object_object_get(wifiRadioObj, "X_ZYXEL_LowerChannels"));
			if(bandwidth==20 && isChannelInList(channel,(char *)chList)){
				extcha = 0;
				json_object_object_add(Jobj, "extcha", json_object_new_int(0));
			}
			else if(bandwidth==40 && isChannelInList(channel,(char *)chListLower)){
				extcha = 1;
				json_object_object_add(Jobj, "extcha", json_object_new_int(1));
			}
			else if(bandwidth==40 && isChannelInList(channel,(char *)chListUpper)){
				extcha = 2;
				json_object_object_add(Jobj, "extcha", json_object_new_int(2));
			}
			else if(bandwidth==0 && isChannelInList(channel,(char *)chListLower)){
				extcha = 1;
				json_object_object_add(Jobj, "extcha", json_object_new_int(1));
			}
			else if(bandwidth==0 && isChannelInList(channel,(char *)chListUpper)){
				extcha = 2;
				json_object_object_add(Jobj, "extcha", json_object_new_int(2));
			}
			else{
				ZOS_PK_M("%s: ERROR!\n",__FUNCTION__);
			}
		}
#ifdef TOTAL_INTERFACE_6G
		else if(!strcmp(band,"5GHz")){ // 5G
			chList = json_object_get_string(json_object_object_get(wifiRadioObj, "PossibleChannels"));
			chListUpper = json_object_get_string(json_object_object_get(wifiRadioObj, "X_ZYXEL_UpperChannels"));
			chListLower = json_object_get_string(json_object_object_get(wifiRadioObj, "X_ZYXEL_LowerChannels"));
			chListAC80 = json_object_get_string(json_object_object_get(wifiRadioObj, "X_ZYXEL_AC80_Channels"));
			chListAX160 = json_object_get_string(json_object_object_get(wifiRadioObj, "X_ZYXEL_AX160_Channels"));
			if(bandwidth==20 && isChannelInList(channel,(char *)chList)){
				extcha = 0;
				json_object_object_add(Jobj, "extcha", json_object_new_int(0));
			}
			else if(bandwidth==40 && isChannelInList(channel,(char *)chListLower)){
				extcha = 1;
				json_object_object_add(Jobj, "extcha", json_object_new_int(1));
			}
			else if(bandwidth==40 && isChannelInList(channel,(char *)chListUpper)){
				extcha = 2;
				json_object_object_add(Jobj, "extcha", json_object_new_int(2));
			}
			else if(bandwidth==80 && isChannelInList(channel,(char *)chListAC80)){
				extcha = 0;
				json_object_object_add(Jobj, "extcha", json_object_new_int(0));
			}
			else if(bandwidth==160 && isChannelInList(channel,(char *)chListAX160)){
				extcha = 0;
				json_object_object_add(Jobj, "extcha", json_object_new_int(0));
			}
			else{
				ZOS_PK_M("%s: ERROR!\n",__FUNCTION__);
			}
		}
		else if(!strcmp(band,"6GHz")){ // 6G
			chList = json_object_get_string(json_object_object_get(wifiRadioObj, "PossibleChannels"));
			chListUpper = json_object_get_string(json_object_object_get(wifiRadioObj, "X_ZYXEL_UpperChannels"));
			chListLower = json_object_get_string(json_object_object_get(wifiRadioObj, "X_ZYXEL_LowerChannels"));
			chListAC80 = json_object_get_string(json_object_object_get(wifiRadioObj, "X_ZYXEL_AC80_Channels"));
			chListAX160 = json_object_get_string(json_object_object_get(wifiRadioObj, "X_ZYXEL_AX160_Channels"));
			if(bandwidth==20 && isChannelInList(channel,(char *)chList)){
				extcha = 0;
				json_object_object_add(Jobj, "extcha", json_object_new_int(0));
			}
			else if(bandwidth==40 && isChannelInList(channel,(char *)chListLower)){
				extcha = 1;
				json_object_object_add(Jobj, "extcha", json_object_new_int(1));
			}
			else if(bandwidth==40 && isChannelInList(channel,(char *)chListUpper)){
				extcha = 2;
				json_object_object_add(Jobj, "extcha", json_object_new_int(2));
			}
			else if(bandwidth==80 && isChannelInList(channel,(char *)chListAC80)){
				extcha = 0;
				json_object_object_add(Jobj, "extcha", json_object_new_int(0));
			}
			else if(bandwidth==160 && isChannelInList(channel,(char *)chListAX160)){
				extcha = 0;
				json_object_object_add(Jobj, "extcha", json_object_new_int(0));
			}
			else{
				ZOS_PK_M("%s: ERROR!\n",__FUNCTION__);
			}
		}
#else
		else{ // 5G
			chList = json_object_get_string(json_object_object_get(wifiRadioObj, "PossibleChannels"));
			chListUpper = json_object_get_string(json_object_object_get(wifiRadioObj, "X_ZYXEL_UpperChannels"));
			chListLower = json_object_get_string(json_object_object_get(wifiRadioObj, "X_ZYXEL_LowerChannels"));
			chListAC80 = json_object_get_string(json_object_object_get(wifiRadioObj, "X_ZYXEL_AC80_Channels"));
			chListAX160 = json_object_get_string(json_object_object_get(wifiRadioObj, "X_ZYXEL_AX160_Channels"));
			if(bandwidth==20 && isChannelInList(channel,(char *)chList)){
				extcha = 0;
				json_object_object_add(Jobj, "extcha", json_object_new_int(0));
			}
			else if(bandwidth==40 && isChannelInList(channel,(char *)chListLower)){
				extcha = 1;
				json_object_object_add(Jobj, "extcha", json_object_new_int(1));
			}
			else if(bandwidth==40 && isChannelInList(channel,(char *)chListUpper)){
				extcha = 2;
				json_object_object_add(Jobj, "extcha", json_object_new_int(2));
			}
			else if(bandwidth==80 && isChannelInList(channel,(char *)chListAC80)){
				extcha = 0;
				json_object_object_add(Jobj, "extcha", json_object_new_int(0));
			}
			else if(bandwidth==160 && isChannelInList(channel,(char *)chListAX160)){
				extcha = 0;
				json_object_object_add(Jobj, "extcha", json_object_new_int(0));
			}
			else{
				ZOS_PK_M("%s: ERROR!\n",__FUNCTION__);
			}
		}
#endif
	}
}

void prepareWifiSubnetObj(struct json_object *Jobj){
	int index = 0;
	objIndex_t subnetIid;
	struct json_object *subnetObj = NULL;
	const char *subnetIntf = NULL;
	uint8_t SubnetIdx;
	bool foundSubnet = false;
	bool curSubnetState;
	bool newSubnetState;
	char ssidIntf[20] = {0};

	// get index
	index = json_object_get_int(json_object_object_get(Jobj,"Index"));

	// get RDM subnet obj
	IID_INIT(subnetIid);
	while(zcfgFeObjJsonGetNextWithoutUpdate(RDM_OID_DHCPV4_SRV_SUBNET, &subnetIid, &subnetObj) == ZCFG_SUCCESS) {
		subnetIntf = json_object_get_string(json_object_object_get(subnetObj, "Interface"));
		sscanf(subnetIntf, "WiFi.SSID.%hhu", &SubnetIdx);
		if(SubnetIdx == index){
			foundSubnet = true;
			break;
		}
		json_object_put(subnetObj);
		subnetObj = NULL;
	}

	// Get current and new subnet state
	if(foundSubnet)
		curSubnetState = json_object_get_boolean(json_object_object_get(subnetObj,"Enable"));
	else
		curSubnetState = false;

	newSubnetState = json_object_get_boolean(json_object_object_get(Jobj,"wlSubnetState"));
#ifdef ABUU_CUSTOMIZATION
	// Guest wlan enable in cardpage will clear default subnet setting
	if (newSubnetState == false){
		json_object_object_add(Jobj, "subnetObjAction", json_object_new_string(""));
		subnetObjAction = "";
	}
#endif

	// Prepare action
	if(!json_object_object_get(Jobj,"subnetObjAction")){
		if(!curSubnetState && !newSubnetState){
			json_object_object_add(Jobj, "subnetObjAction", json_object_new_string(""));
			subnetObjAction = "";
		}
		if(!curSubnetState && newSubnetState){
			json_object_object_add(Jobj, "subnetObjAction", json_object_new_string("POST"));
			subnetObjAction = "POST";
		}
		if(curSubnetState && !newSubnetState){
			json_object_object_add(Jobj, "subnetObjAction", json_object_new_string("DELETE"));
			subnetObjAction = "DELETE";
		}
		if(curSubnetState && newSubnetState){
			json_object_object_add(Jobj, "subnetObjAction", json_object_new_string("PUT"));
			subnetObjAction = "PUT";
		}
	}
	else{
		// special case
		if(subnetObjAction == NULL){
			json_object_object_add(Jobj, "subnetObjAction", json_object_new_string(""));
			subnetObjAction = "";
		}
	}

	// Prepare iid
	if(!strcmp(subnetObjAction,"DELETE") || !strcmp(subnetObjAction,"PUT")){
		wifiSubnetIid.level = 1;
		wifiSubnetIid.idx[0] = subnetIid.idx[0];
	}

	// Prepare Interface
	if(!json_object_object_get(Jobj,"Interface")){
		if(newSubnetState){
			sprintf(ssidIntf, "WiFi.SSID.%u", index);
			json_object_object_add(Jobj, "Interface", json_object_new_string(ssidIntf));
			Interface = json_object_get_string(json_object_object_get(Jobj,"Interface"));
		}
	}

	// Prepare div_wifiSubnet
	if(!json_object_object_get(Jobj,"div_wifiSubnet")){
		if(json_object_get_boolean(json_object_object_get(wifiSsidObj,"X_ZYXEL_MainSSID"))){
			json_object_object_add(Jobj, "div_wifiSubnet", json_object_new_boolean(false));
			div_wifiSubnet = false;
		}
		else{
			json_object_object_add(Jobj, "div_wifiSubnet", json_object_new_boolean(true));
			div_wifiSubnet = true;
		}
	}	

	json_object_put(subnetObj);
}

void prepareWlObj(struct json_object *Jobj){
#ifdef ZYXEL_ONESSID
	if(!json_object_object_get(Jobj, "oneSsidEnable")){
		oneSsidEnable = json_object_get_boolean(json_object_object_get(wifiOneSsidObj, "Enable"));
	}
#endif

	// ssid obj
	if(!json_object_object_get(Jobj, "wlEnable")){
		wlEnable = json_object_get_boolean(json_object_object_get(wifiSsidObj, "Enable"));
	}
	if(!json_object_object_get(Jobj, "SSID")){
		SSID = json_object_get_string(json_object_object_get(wifiSsidObj, "SSID"));
	}
	if(!json_object_object_get(Jobj, "X_ZYXEL_Multicast_Fwd")){
		X_ZYXEL_Multicast_Fwd = json_object_get_boolean(json_object_object_get(wifiSsidObj, "X_ZYXEL_Multicast_Fwd"));
	}
	if(!json_object_object_get(Jobj, "upRate")){
		upRate = json_object_get_int(json_object_object_get(wifiSsidObj, "X_ZYXEL_UpstreamRate"));
	}
	if(!json_object_object_get(Jobj, "downRate")){
		downRate = json_object_get_int(json_object_object_get(wifiSsidObj, "X_ZYXEL_DownstreamRate"));
	}

	// ap obj
	if(!json_object_object_get(Jobj,"MaxAssociatedDevices")){
		MaxAssociatedDevices = json_object_get_int(json_object_object_get(wifiApObj, "MaxAssociatedDevices"));
	}
	if(!json_object_object_get(Jobj,"wlHide")){
		if(json_object_get_boolean(json_object_object_get(wifiApObj, "SSIDAdvertisementEnabled"))){
			wlHide = false;
			json_object_object_add(Jobj, "wlHide", json_object_new_boolean(false));
		}
		else{
			wlHide = true;
			json_object_object_add(Jobj, "wlHide", json_object_new_boolean(true));
		}
	}
	if(!json_object_object_get(Jobj,"wlEnableGuest")){
		if(json_object_get_boolean(json_object_object_get(wifiApObj, "X_ZYXEL_BssIdIsolation"))){
			wlEnableGuest = true;
			json_object_object_add(Jobj, "wlEnableGuest", json_object_new_boolean(true));
		}
		else{
			wlEnableGuest = false;
			json_object_object_add(Jobj, "wlEnableGuest", json_object_new_boolean(false));
		}
		if(json_object_get_boolean(json_object_object_get(wifiApObj, "IsolationEnable"))){
			wlGwMode = "0";
			json_object_object_add(Jobj, "wlGwMode", json_object_new_string("0"));
		}
		else{
			wlGwMode = "1";
			json_object_object_add(Jobj, "wlGwMode", json_object_new_string("1"));
		}
	}

	// radio obj
	prepareWifiRadioObj(Jobj);

	// subnet obj
	prepareWifiSubnetObj(Jobj);
}

zcfgRet_t zcfgFeDalWifiGeneralEdit(struct json_object *Jobj, char *replyMsg, bool apply, struct json_object *OriJobj){
	zcfgRet_t ret = ZCFG_SUCCESS;
	struct json_object *tmpRadioObj = NULL;
	objIndex_t tmpRadioIid;
	struct json_object *tmpSSIDObj = NULL;
	objIndex_t tmpSSIDIid;
	const char *band = NULL;
	const char *OperaBand = NULL;
	bool found = false;
	uint8_t radio = 0, tmpRadio = 0;
	bool mainSSID = false;
	int guestSSID = 0;
	int tmpGuestIdx = 0;
	const char *tmpLowerLayer = NULL;
#ifdef ZXYEL_GUEST_AP_SESSION_CTL
	int max_session = 0;
#endif
#ifdef ZYXEL_WLAN_PARTIAL_RELOAD_ENHANCE
	int ori_apply = apply;
#endif

	initGlobalWlObjects();
	getBasicWlInfo(Jobj);

	/* Check CLI wlan edit input. */
	if(json_object_object_get(Jobj, "Band")){
		band = json_object_get_string(json_object_object_get(Jobj,"Band"));
		IID_INIT(tmpRadioIid);
		/* Check device if it supports the band that input from CLI. */
		while(zcfgFeObjJsonGetNextWithoutUpdate(RDM_OID_WIFI_RADIO, &tmpRadioIid, &tmpRadioObj) == ZCFG_SUCCESS){
			OperaBand = json_object_get_string(json_object_object_get(tmpRadioObj, "OperatingFrequencyBand"));
			if(!strcmp(band, OperaBand)) {
				found = true;
				json_object_put(tmpRadioObj);
				break;
			}
			json_object_put(tmpRadioObj);
		}
		if(found == false){
			ZOS_PK_M("%s:%d : This device doesn't support %s.\n", __FUNCTION__, __LINE__, band);
			goto dalwlan_edit_fail;
		}
		/* Accordong Band, MainSSID or GuestSSID to add Index to Jobj. */
		if (!strcmp(band, "2.4GHz"))
			radio = 1;
		else if (!strcmp(band, "5GHz"))
			radio = 2;
#ifdef TOTAL_INTERFACE_6G
		else if (!strcmp(band, "6GHz"))
			radio = 3;
#endif
		mainSSID = json_object_get_boolean(json_object_object_get(Jobj, "MainSSID"));
		if (mainSSID == false){
			guestSSID = json_object_get_int(json_object_object_get(Jobj, "GuestSSID"));
		}
		IID_INIT(tmpSSIDIid);
		while(zcfgFeObjJsonGetNextWithoutUpdate(RDM_OID_WIFI_SSID, &tmpSSIDIid, &tmpSSIDObj) == ZCFG_SUCCESS){
			if ((mainSSID == json_object_get_boolean(json_object_object_get(tmpSSIDObj, "X_ZYXEL_MainSSID")))
				&& (json_object_get_int(json_object_object_get(tmpSSIDObj, "X_ZYXEL_Attribute")) == 0)){
				tmpLowerLayer = json_object_get_string(json_object_object_get(tmpSSIDObj, "LowerLayers"));
				sscanf(tmpLowerLayer, "WiFi.Radio.%hhu", &tmpRadio);
				if (radio == tmpRadio){
					if (mainSSID){ //wlan edit main ssid
						json_object_object_add(Jobj, "Index", json_object_new_int(tmpSSIDIid.idx[0]));
						json_object_put(tmpSSIDObj);
						break;
					}
					else { //wlan edit guest ssid
						tmpGuestIdx++;
						if (guestSSID == tmpGuestIdx){ //enter guest ssid can be found in datamodel
							json_object_object_add(Jobj, "Index", json_object_new_int(tmpSSIDIid.idx[0]));
							json_object_put(tmpSSIDObj);
							break;
						}
					}
				}
			}
			json_object_put(tmpSSIDObj);
		}
	}

	if((ret = getWlObj(Jobj,NULL)) != ZCFG_SUCCESS)
		goto dalwlan_edit_fail;

	if((ret = validateWlObj(Jobj,NULL, OriJobj)) != ZCFG_SUCCESS)
		goto dalwlan_edit_fail;

	prepareWlObj(Jobj);

#ifdef ZXYEL_GUEST_AP_SESSION_CTL
	if (wlEnableGuest)
	{
		// Set max session of guest ap host for A1
		// This parameter, MaxSessionPerGuestAPHost, is NOT saved on wireless data model.
		// All guest ap use the same max session (RDM_OID_NAT_SESSION_CTL -> MaxSessionPerGuestAPHost).
		if (json_object_object_get(Jobj, "MaxSessionPerGuestAPHost")) {
			max_session = json_object_get_int(json_object_object_get(Jobj, "MaxSessionPerGuestAPHost"));
			editGuestAPHostMaxSession(max_session);
		}
	}
#endif

	if(json_object_get_string(json_object_object_get(Jobj, "cmdtype"))!= NULL) {
		if(!strcmp(json_object_get_string(json_object_object_get(Jobj, "cmdtype")), "GUI")){
			compareWlObj(Jobj, &apply);
			if(apply != true && !div_wifiSubnet){
#ifdef ZYXEL_WLAN_PARTIAL_RELOAD_ENHANCE
				if (apply_5g) {
					apply = true;
				} else {
#endif
					goto dalwlan_edit_fail;
#ifdef ZYXEL_WLAN_PARTIAL_RELOAD_ENHANCE
					}
#endif
			}
		}
	}
	else{
		compareWlObj(Jobj, &apply);
		if(apply != true && !div_wifiSubnet){
#ifdef ZYXEL_WLAN_PARTIAL_RELOAD_ENHANCE
			if (apply_5g) {
				apply = true;
			} else {
#endif
				goto dalwlan_edit_fail;
#ifdef ZYXEL_WLAN_PARTIAL_RELOAD_ENHANCE
			}
#endif
		}
	}

	if((ret = editWifiSsidObjects(Jobj)) != ZCFG_SUCCESS)
		goto dalwlan_edit_fail;

	if((ret = editWifiSecObject(Jobj)) != ZCFG_SUCCESS)
		goto dalwlan_edit_fail;

	if((ret = editWifiAccObject(Jobj)) != ZCFG_SUCCESS)
		goto dalwlan_edit_fail;

	/*if((ret = editWifiApWpsObject(Jobj)) != ZCFG_SUCCESS)
		goto dalwlan_edit_fail;*/

	if((ret = editWifiApObject(Jobj)) != ZCFG_SUCCESS)
		goto dalwlan_edit_fail;

	if(div_wifiSubnet)
	{
		if((!strcmp(subnetObjAction, "POST")) || (!strcmp(subnetObjAction, "PUT")) || (!strcmp(subnetObjAction, "DELETE"))) {
			if((ret = cfgWifiSubnetObject(Jobj, subnetObjAction, &apply)) != ZCFG_SUCCESS || apply != true)
				goto dalwlan_edit_fail;
		}
	}

	if(div_wifiAdvance)
	{
		if((ret = editWifiRadioObjects(Jobj)) != ZCFG_SUCCESS)
			goto dalwlan_edit_fail;
	}
	if(json_object_get_int(json_object_object_get(Jobj, "cert")))
		apply = false;
	else
		apply = true;

#ifdef ZYXEL_WLAN_PARTIAL_RELOAD_ENHANCE
	band = json_object_get_string(json_object_object_get(wifiRadioObj, "OperatingFrequencyBand"));
	if ((band && !strcmp(band, "5GHz")) && !ori_apply) {
		apply_5g = apply;
		apply = false;
	}
#endif

	if (apply) {
		setAllWlObjects(Jobj);
	}
	else {
		setAllWlObjectsWithoutApply(Jobj);
	}

dalwlan_edit_fail:
	freeAllWlObjects();
	return ret;
}

void zcfgDalGetIid(struct json_object *Jobj, char *iidName, objIndex_t *iid)
{
	if(!strcmp(iidName,"wlSsidIid") && !strcmp(iidName,"wlApIid") && !strcmp(iidName,"wlSecIid")){
		iid->level = 1;
		iid->idx[0] = json_object_get_int(json_object_object_get(Jobj,"Index"));
	}
	else{
		ZOS_PK_M("Iid name %s is not yet supported.\n",iidName);
	}
	return;
}

zcfgRet_t check_band(struct json_object *Jobj, char *BAND) {
	zcfgRet_t ret = ZCFG_SUCCESS;
	objIndex_t ssidIid, radioIid;
	struct json_object *ssidObj = NULL;
	struct json_object *radioObj = NULL;
	const char *LowerLayer = NULL;
	const char *OperaBand = NULL;
	uint8_t radioIndex = 0;
	int ssidIndex = 0;

	// get index
	ssidIndex = json_object_get_int(json_object_object_get(Jobj,"Index"));
#ifdef ABUU_CUSTOMIZATION
	ssidIndex--;
#endif

	// get ssid obj
	IID_INIT(ssidIid);
	ssidIid.level = 1;
	ssidIid.idx[0] = ssidIndex;
	if(zcfgFeObjJsonGetWithoutUpdate(RDM_OID_WIFI_SSID, &ssidIid, &ssidObj) == ZCFG_SUCCESS) {
		LowerLayer = json_object_get_string(json_object_object_get(ssidObj, "LowerLayers"));
		sscanf(LowerLayer, "WiFi.Radio.%hhu", &radioIndex);
		json_object_put(ssidObj);
		ssidObj = NULL;
	}
	else {
		ZOS_PK_M("%s(%d) : Get RDM_OID_WIFI_SSID object failed, ssidIndex = %d.\n",__FUNCTION__, __LINE__, ssidIndex);
		return ZCFG_NO_SUCH_OBJECT;
	}

	// get radio obj
	IID_INIT(radioIid);
	radioIid.level = 1;
	radioIid.idx[0] = radioIndex;
	if((ret = zcfgFeObjJsonGetWithoutUpdate(RDM_OID_WIFI_RADIO, &radioIid, &radioObj)) == ZCFG_SUCCESS) {
		OperaBand = json_object_get_string(json_object_object_get(radioObj, "OperatingFrequencyBand"));
		ZOS_STRNCPY(BAND, OperaBand, 8);
	}
	else {
		ZOS_PK_M("%s(%d) : Get RDM_OID_WIFI_RADIO object failed, radioIndex = %d.\n", __FUNCTION__, __LINE__, radioIndex);
		return ZCFG_NO_SUCH_OBJECT;
	}
	ZOS_PK_M("%s(%d): BAND = %s\n", __FUNCTION__, __LINE__, BAND);
	return ret;
}

#ifdef TOTAL_INTERFACE_6G
zcfgRet_t check_6G_setting_apply(struct json_object *Jobj, bool *apply) {
	zcfgRet_t ret = ZCFG_SUCCESS;
	bool one_ssid_enable = false;

#ifdef ZYXEL_ONESSID
	if(json_object_object_get(Jobj, "oneSsidEnable") != NULL){
		one_ssid_enable = json_object_get_boolean(json_object_object_get(Jobj, "oneSsidEnable"));
	}
	else {
		one_ssid_enable = json_object_get_boolean(json_object_object_get(wifiOneSsidObj, "oneSsidEnable"));
	}
#endif

	if (one_ssid_enable){
		/* apply both 2.4G and 6G in cardpage when onessid enable, so 6G don't need reload */
		*apply = false;
	}
	else {
		*apply = true;
	}

	return ret;
}
#endif

zcfgRet_t check_5G_setting_apply(struct json_object *Jobj, bool *apply) {
	zcfgRet_t ret = ZCFG_SUCCESS;
	bool one_ssid_enable = false;

#ifdef ZYXEL_ONESSID
	if(json_object_object_get(Jobj, "oneSsidEnable") != NULL){
		one_ssid_enable = json_object_get_boolean(json_object_object_get(Jobj, "oneSsidEnable"));
	}
	else {
		one_ssid_enable = json_object_get_boolean(json_object_object_get(wifiOneSsidObj, "oneSsidEnable"));
	}
#endif

	if (one_ssid_enable){
		/* apply both 2.4G and 5G in cardpage when onessid enable, so 5G don't need reload */
		*apply = false;
	}
	else {
		*apply = true;
	}

	return ret;
}

zcfgRet_t zcfgFeDalWifiGeneral(const char *method, struct json_object *Jobj, struct json_object *Jarray, char *replyMsg, size_t replyMsgSize){
	zcfgRet_t ret = ZCFG_SUCCESS;
	int arrLen=0;
	int idx=0;
	struct json_object *obj = NULL;
	bool apply = true;
	char BAND[8] = {0};

	const char *checkSSID = NULL;
	const char *checkPreSharedKey = NULL;


	// for new gui
	if ((json_object_get_type(Jobj) == json_type_array) && (!strcmp(method, "PUT")))
	{
		arrLen = json_object_array_length(Jobj);

		for (idx = 0; idx < arrLen; idx++) {
			obj = json_object_array_get_idx(Jobj,idx);
			checkSSID = json_object_get_string(json_object_object_get(obj, "SSID"));
			checkPreSharedKey = json_object_get_string(json_object_object_get(obj, "psk_value"));

			if(checkSSID!=NULL && strcmp("",checkSSID)==0){
                json_object_object_add(obj, "__multi_lang_replyMsg", json_object_new_string("zylang.Wireless_page.General.InvalidWirelessNetworkName"));
                return ZCFG_INVALID_PARAM_VALUE;
            }
		}

		if(arrLen == 1) {
			apply = true;
			struct json_object *oneObj = json_object_array_get_idx(Jobj, 0);
			ret = zcfgFeDalWifiGeneralEdit(oneObj, NULL, apply, Jobj);
		}
		else {
#ifdef TOTAL_INTERFACE_6G
			for (idx = 0; idx < arrLen; idx++) {
				/* Find 6G obj and set first (don't reload if onessid enabled) */
				obj = json_object_array_get_idx(Jobj,idx);
				if((check_band(obj, BAND) == ZCFG_SUCCESS) && (!strcmp(BAND, "6GHz"))) {
					check_6G_setting_apply(obj, &apply); 
					ret = zcfgFeDalWifiGeneralEdit(obj, NULL, apply, Jobj);
				}
			}
#endif
			for (idx = 0; idx < arrLen; idx++) {
				/* Find 5G obj and set first (don't reload if onessid enabled) */
				obj = json_object_array_get_idx(Jobj,idx);
				if((check_band(obj, BAND) == ZCFG_SUCCESS) && (!strcmp(BAND, "5GHz"))) {
#ifdef ZYXEL_WLAN_PARTIAL_RELOAD_ENHANCE 
					apply = false;
					apply_5g = 0;
#else
					check_5G_setting_apply(obj, &apply); 
#endif
					ret = zcfgFeDalWifiGeneralEdit(obj, NULL, apply, Jobj);
				}
			}
			for (idx = 0; idx < arrLen; idx++) {
				/* Find 2.4G obj and set, then reload 2.4G */
				/* zcfg_be will copy config to 5G then reload 5G if onessid enabled */
				obj = json_object_array_get_idx(Jobj,idx);
				if((check_band(obj, BAND) == ZCFG_SUCCESS) && (!strcmp(BAND, "2.4GHz"))) {
					/* find 2.4G and reload */
					apply = true;
					ret = zcfgFeDalWifiGeneralEdit(obj, NULL, apply, Jobj);
				}
			}
			if(apply == false) {
				ZOS_PK_M("%s:%d : Have not apply wifi setting yet!!!!!!\n", __FUNCTION__, __LINE__);
			}
		}
	}
	else
	{
		//if(!strcmp(method, "POST"))
			//ret = zcfgFeDalWifiGeneralAdd(Jobj, NULL);
		if(!strcmp(method, "PUT")) {
			ret = zcfgFeDalWifiGeneralEdit(Jobj, NULL, apply, Jobj);
		}
		else if(!strcmp(method, "GET"))
			ret = zcfgFeDalWifiGeneralGet(Jobj, Jarray, NULL);
		else
			ZOS_PK_M("Unknown method:%s\n", method);
	}
	return ret;
}
