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

//#define JSON_OBJ_COPY(json_object) json_tokener_parse(json_object_to_json_string(json_object))

dal_param_t WIFI_OTHERS_param[]={
	//WiFi Radio
#ifdef TOTAL_INTERFACE_6G
	{"Band",						dalType_string,		0,	0,	NULL,	"2.4GHz|5GHz|6GHz",	dal_Edit},
#else
	{"Band",						dalType_string,		0,	0,	NULL,	"2.4GHz|5GHz",	dal_Edit},
#endif
	{"wlRtsThrshld",				dalType_int,		0,	2347,	NULL,	NULL,	hidden_extender_dalcmd_param},
	{"wlFrgThrshld",				dalType_int, 		256,	2346,	NULL,	NULL,	hidden_extender_dalcmd_param},
	{"AutoChannelTimer",			dalType_int,		0,	0,	NULL,	NULL,	dalcmd_Forbid},
	{"wlCsScanTimer",				dalType_int,		0,	0,	NULL,	NULL,	dalcmd_Forbid},
	{"wlTxPwrPcnt",					dalType_int,		0,	0,	NULL,	"20|40|60|80|100",	0},
	{"wlBcnIntvl",					dalType_int,		50,	1000,	NULL,	NULL,	0},
	{"wlDtmIntvl",					dalType_int,		1,	255,	NULL,	NULL,	0},
	{"wlMode",						dalType_wlanMode,	0,	0,	NULL,	NULL,	0},
	{"wlProtect",					dalType_string,		0,	0,	NULL,	"auto|off",	hidden_extender_dalcmd_param},
	//{"wlRifsAdvert",				dalType_string,		0,	0,	NULL,	NULL,	dalcmd_Forbid},
	{"wlPreamble",					dalType_string, 	0,	0,	NULL,	"long|short",	dalcmd_Forbid},
	{"wlRxChainPwrSave",			dalType_int, 		0,	0,	NULL,	NULL,	dalcmd_Forbid},
	//{"wlObssCox",					dalType_boolean, 	0,	0,	NULL,	NULL,	dalcmd_Forbid},
	{"wlFrameburst",				dalType_boolean,	0,	0,	NULL,	NULL,	dalcmd_Forbid},
	{"wlRegMode",					dalType_int,		0,	0,	NULL,	NULL,	dalcmd_Forbid},
	{"wlDfsPreIsm",					dalType_int, 		0,	0,	NULL,	NULL,	dalcmd_Forbid},
	{"wlTpcDb",						dalType_int, 		0,	0,	NULL,	NULL,	dalcmd_Forbid},
	{"wlDfsPostIsm",				dalType_int, 		0,	0,	NULL,	NULL,	dalcmd_Forbid},
	{"OperatingChannelBandwidth",	dalType_string, 	0,	0,	NULL,	NULL,	dalcmd_Forbid},
	//WiFi AP WPS
	{"wps_v2",						dalType_boolean, 	0,	0,	NULL,	NULL,	dalcmd_Forbid},
	{"atf",							dalType_boolean, 	0,	0,	NULL,	NULL,	dalcmd_Forbid},
	{"InActiveChan",				dalType_string, 	0,	0,	NULL,	NULL,	dalcmd_Forbid},
	{"singleSKU", 					dalType_string, 	0,	0, 	NULL,	NULL,	dalcmd_Forbid},
	{"acs_fcs_mode",				dalType_boolean, 	0,	0,	NULL,	NULL,	dalcmd_Forbid},
	{"cert",						dalType_int,		0,	0,	NULL,	NULL,	0},
#ifdef ZYXEL_WEB_GUI_WLAN_DFS_SW
	{"X_ZYXEL_RegMode", 			        dalType_int, 		0,	0, 	NULL,	NULL,	dalcmd_Forbid},
#endif	
#ifdef ZYXEL_WEB_GUI_WIFI_COUNTRYCODE_SELECT
	{"X_ZYXEL_CountryCode",		dalType_string,		0,	0,	NULL,	NULL,	dalcmd_Forbid},
#endif 
#ifdef ZYXEL_WEB_GUI_BEAMFORMING_SW
	{"X_ZYXEL_BF_Enable",			dalType_boolean,	0,	0,	NULL,	NULL,	dalcmd_Forbid},
#endif
#ifdef ZYXEL_WEB_GUI_FAST_ROAMING_SW
	{"X_ZYXEL_IEEE80211R_Enable",	dalType_boolean,	0,	0,	NULL,	NULL,	dalcmd_Forbid},
#endif

        {NULL,		0,	0,	0,	NULL,	NULL,	0},
};

struct json_object *wifiRadioOthersObj = NULL;
struct json_object *wifiApWpsOthersObj = NULL;

#ifdef ZYXEL_WEB_GUI_FAST_ROAMING_SW
struct json_object *wifiSsidOthersObj   = NULL;
objIndex_t wifiSsidOthersIid   = {0};
#endif

objIndex_t wifiRadioOthersIid = {0};
objIndex_t wifiApWpsOthersIid = {0};

//compare
unsigned int wlRtsThrshld_ori;
unsigned int wlFrgThrshld_ori;
unsigned int wlTxPwrPcnt_ori;
unsigned int wlBcnIntvl_ori;
unsigned int wlDtmIntvl_ori;
const char* wlMode_ori;
const char* wlProtect_ori;
bool atf_ori;
bool acs_fcs_mode_ori;
const char* wlPreamble_ori;
const char* InActiveChan_ori;
//WiFi Radio
unsigned int wlRtsThrshld;
unsigned int wlFrgThrshld;
unsigned int AutoChannelTimer;
unsigned int wlCsScanTimer;
unsigned int wlTxPwrPcnt;
unsigned int wlBcnIntvl;
unsigned int wlDtmIntvl;
const char* wlMode;
const char* wlProtect;
#ifdef ZYXEL_WEB_GUI_WIFI_COUNTRYCODE_SELECT
const char* country;
const char* country_ori;
#endif
//const char* wlRifsAdvert;
const char* wlPreamble;
int wlRxChainPwrSave;
//bool wlObssCox;
bool wlFrameburst;
int wlRegMode;
int wlDfsPreIsm;
int wlTpcDb;
int wlDfsPostIsm;
#ifdef ZYXEL_WEB_GUI_WLAN_DFS_SW
int regmode;
unsigned int regmode_ori;
#endif
#ifdef ZYXEL_WEB_GUI_BEAMFORMING_SW
bool beamforming;
bool beamforming_ori;
#endif
#ifdef ZYXEL_WEB_GUI_FAST_ROAMING_SW
bool fastroaming;
bool fastroaming_ori;
#endif
const char* OperatingChannelBandwidth;
//WiFi AP WPS
bool wps_v2;
bool atf;
bool acs_fcs_mode;
const char* InActiveChan = NULL;
const char* singleSKU = NULL;

void zcfgFeDalShowWifiOthers(struct json_object *Jarray){
	int i, len = 0;
	struct json_object *obj;
#if defined(ZYXEL_ECONET_OPERATION_MODE) || defined(ZYXEL_MTK_OPERATION_MODE)
	int OperationMode=zcfgFeDalGetOpertaionMode();
#endif
	if(json_object_get_type(Jarray) != json_type_array){
		ZOS_PK_M("wrong Jobj format!\n");
		return;
	}

	len = json_object_array_length(Jarray);
	for(i=0;i<len;i++){
		obj = json_object_array_get_idx(Jarray, i);
		if(obj != NULL){
			ZOS_PK_M("%-20s : %s\n","Band",json_object_get_string(json_object_object_get(obj, "Band")));
			ZOS_PK_M("-----------------------------------------------\n");
#ifndef ZYXEL_OPAL_EXTENDER
#if defined(ZYXEL_ECONET_OPERATION_MODE) || defined(ZYXEL_MTK_OPERATION_MODE)
			if(OperationMode == 0)
#endif
			{
			ZOS_PK_M("%-30s : %s\n","RTS/CTS Threshold",json_object_get_string(json_object_object_get(obj, "wlRtsThrshld")));
			ZOS_PK_M("%-30s : %s\n","Fragmentation Threshold",json_object_get_string(json_object_object_get(obj, "wlFrgThrshld")));
			}
#endif
			ZOS_PK_M("%-30s : %s\n","Beacon Interval",json_object_get_string(json_object_object_get(obj, "wlBcnIntvl")));
			ZOS_PK_M("%-30s : %s\n","DTIM Interval",json_object_get_string(json_object_object_get(obj, "wlDtmIntvl")));
			ZOS_PK_M("%-30s : %s\n","ACS Periodl",json_object_get_string(json_object_object_get(obj, "AutoChannelTimer")));
			ZOS_PK_M("%-30s : %s\n","802.11 Mode",json_object_get_string(json_object_object_get(obj, "wlMode")));
			ZOS_PK_M("%-30s : %s\n","Output Power",json_object_get_string(json_object_object_get(obj, "wlTxPwrPcnt")));
#ifndef ZYXEL_OPAL_EXTENDER
#if defined(ZYXEL_ECONET_OPERATION_MODE) || defined(ZYXEL_MTK_OPERATION_MODE)
			if(OperationMode == 0)
#endif
			{
			ZOS_PK_M("%-30s : %s\n","802.11 Protection",json_object_get_string(json_object_object_get(obj, "wlProtect")));
			ZOS_PK_M("%-30s : %s\n","Preamble",json_object_get_string(json_object_object_get(obj, "wlPreamble")));
			}
#endif
			ZOS_PK_M("\n");
		}
	}
	
}

void prepareJObj(struct json_object *Jobj){
	int ssidIndex=0;
	struct json_object *SsidObj = NULL;
	struct json_object *RadioObj = NULL;
	objIndex_t SsidIid={0};	
	objIndex_t RadioIid={0};	
	const char *tmpLowerLayer = NULL;
	uint8_t tmpRadioIndex;

	if(json_object_object_get(Jobj, "Band")){
		while(zcfgFeObjJsonGetNextWithoutUpdate(RDM_OID_WIFI_RADIO, &RadioIid, &RadioObj) == ZCFG_SUCCESS){
			if(!strcmp(json_object_get_string(json_object_object_get(Jobj, "Band")),json_object_get_string(json_object_object_get(RadioObj, "OperatingFrequencyBand")))){
				break;
			}
			zcfgFeJsonObjFree(RadioObj);
		}
		while(zcfgFeObjJsonGetNextWithoutUpdate(RDM_OID_WIFI_SSID, &SsidIid, &SsidObj) == ZCFG_SUCCESS){
			tmpLowerLayer = json_object_get_string(json_object_object_get(SsidObj, "LowerLayers"));
			sscanf(tmpLowerLayer, "WiFi.Radio.%hhu", &tmpRadioIndex);
			if(RadioIid.idx[0] == tmpRadioIndex){
				ssidIndex = SsidIid.idx[0];
				break;
			}
			zcfgFeJsonObjFree(SsidObj);
		}
		json_object_object_add(Jobj, "Index", json_object_new_int(ssidIndex));
		json_object_object_del(Jobj, "Band");
		zcfgFeJsonObjFree(SsidObj);
		zcfgFeJsonObjFree(RadioObj);
	}
}

zcfgRet_t zcfgFeDalWifiOthersGet(struct json_object *Jobj, struct json_object *Jarray, char *replyMsg){
	zcfgRet_t ret = ZCFG_SUCCESS;
	objIndex_t SsidIid={0};
	objIndex_t RadioIid={0};
	bool protection = false;
	struct json_object *SsidObj = NULL;
	struct json_object *RadioObj = NULL;
	struct json_object *pramJobj = NULL;
	const char *tmpLowerLayer = NULL;
	int index;
	uint8_t tmpRadioIndex;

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


	pramJobj = json_object_new_object();
#ifdef ZYXEL_WEB_GUI_WIFI_COUNTRYCODE_SELECT
	json_object_object_add(pramJobj, "X_ZYXEL_CountryCode", JSON_OBJ_COPY(json_object_object_get(RadioObj, "X_ZYXEL_CountryCode")));
#endif
	json_object_object_add(pramJobj, "Band", JSON_OBJ_COPY(json_object_object_get(RadioObj, "OperatingFrequencyBand")));
	json_object_object_add(pramJobj, "SupportedStandards", JSON_OBJ_COPY(json_object_object_get(RadioObj, "SupportedStandards")));
	json_object_object_add(pramJobj, "wlRtsThrshld", JSON_OBJ_COPY(json_object_object_get(RadioObj, "X_ZYXEL_RTS_CTS_Threshold")));
	json_object_object_add(pramJobj, "wlFrgThrshld", JSON_OBJ_COPY(json_object_object_get(RadioObj, "X_ZYXEL_Fragment_Threshold")));
	json_object_object_add(pramJobj, "wlBcnIntvl", JSON_OBJ_COPY(json_object_object_get(RadioObj, "X_ZYXEL_Beacon_Interval")));
	json_object_object_add(pramJobj, "wlDtmIntvl", JSON_OBJ_COPY(json_object_object_get(RadioObj, "X_ZYXEL_DTIM_Interval")));
	json_object_object_add(pramJobj, "AutoChannelTimer", JSON_OBJ_COPY(json_object_object_get(RadioObj, "AutoChannelRefreshPeriod")));
	json_object_object_add(pramJobj, "wlMode", JSON_OBJ_COPY(json_object_object_get(RadioObj, "OperatingStandards")));
	json_object_object_add(pramJobj, "wlTxPwrPcnt", JSON_OBJ_COPY(json_object_object_get(RadioObj, "TransmitPower")));
	/* The type of X_ZYXEL_Protection for data model is boolean and the type of wlProtect for GUI is string. */
	protection = json_object_get_boolean(json_object_object_get(RadioObj, "X_ZYXEL_Protection"));
	if (protection == true)
	{
		json_object_object_add(pramJobj, "wlProtect", json_object_new_string("true"));
	}
	else
	{
		json_object_object_add(pramJobj, "wlProtect", json_object_new_string("false"));
	}
	json_object_object_add(pramJobj, "wlPreamble", JSON_OBJ_COPY(json_object_object_get(RadioObj, "X_ZYXEL_Preamble")));
	json_object_object_add(pramJobj, "InActiveChan", JSON_OBJ_COPY(json_object_object_get(RadioObj, "X_ZYXEL_InActiveChannels")));
	json_object_object_add(pramJobj, "atf", JSON_OBJ_COPY(json_object_object_get(RadioObj, "X_ZYXEL_AirtimeFairness")));
	json_object_object_add(pramJobj, "acs_fcs_mode", JSON_OBJ_COPY(json_object_object_get(RadioObj, "X_ZYXEL_FastChannelSelect")));
#ifdef ZYXEL_WEB_GUI_WLAN_DFS_SW
	json_object_object_add(pramJobj, "X_ZYXEL_RegMode", JSON_OBJ_COPY(json_object_object_get(RadioObj, "X_ZYXEL_RegMode")));
#endif
#ifdef ZYXEL_WEB_GUI_BEAMFORMING_SW
	json_object_object_add(pramJobj, "X_ZYXEL_BF_Enable", JSON_OBJ_COPY(json_object_object_get(RadioObj, "X_ZYXEL_BF_Enable")));
#endif
#ifdef ZYXEL_WEB_GUI_FAST_ROAMING_SW
	json_object_object_add(pramJobj, "X_ZYXEL_IEEE80211R_Enable", JSON_OBJ_COPY(json_object_object_get(SsidObj, "X_ZYXEL_IEEE80211R_Enable")));
#endif


	json_object_array_add(Jarray, pramJobj);

	if(SsidObj)
		zcfgFeJsonObjFree(SsidObj);
	if(RadioObj)
		zcfgFeJsonObjFree(RadioObj);
	return ret;
}

zcfgRet_t setwithoutWlOthersObjects(struct json_object *Jobj){
	zcfgRet_t ret = ZCFG_SUCCESS;

	if(wifiApWpsOthersObj) zcfgFeObjJsonSetWithoutApply(RDM_OID_WIFI_ACCESS_POINT_WPS, &wifiApWpsOthersIid, wifiApWpsOthersObj, NULL);
	if(wifiRadioOthersObj) zcfgFeObjJsonSetWithoutApply(RDM_OID_WIFI_RADIO, &wifiRadioOthersIid, wifiRadioOthersObj, NULL);
#ifdef ZYXEL_WEB_GUI_FAST_ROAMING_SW
	if(wifiSsidOthersObj) zcfgFeObjJsonSetWithoutApply(RDM_OID_WIFI_SSID, &wifiSsidOthersIid, &wifiSsidOthersObj, NULL);
#endif

	return ret;
}

zcfgRet_t setAllWlOthersObjects(struct json_object *Jobj){
	zcfgRet_t ret = ZCFG_SUCCESS,ret_sec = ZCFG_SUCCESS,ret_radio = ZCFG_SUCCESS;
#ifdef ZYXEL_WEB_GUI_FAST_ROAMING_SW
	zcfgRet_t ret_ssid = ZCFG_SUCCESS;
#endif
	
	if(wifiApWpsOthersObj) {
		ret_sec = zcfgFeObjJsonSetWithoutApply(RDM_OID_WIFI_ACCESS_POINT_WPS, &wifiApWpsOthersIid, wifiApWpsOthersObj, NULL);
	}
	if(wifiRadioOthersObj){
		ret_radio = zcfgFeObjJsonBlockedSet(RDM_OID_WIFI_RADIO, &wifiRadioOthersIid, wifiRadioOthersObj, NULL);
	}
#ifdef ZYXEL_WEB_GUI_FAST_ROAMING_SW
	if(wifiSsidOthersObj){
		ret_ssid = zcfgFeObjJsonBlockedSet(RDM_OID_WIFI_SSID, &wifiSsidOthersIid, wifiSsidOthersObj, NULL);
	}
#endif
	if(ret_sec != ZCFG_SUCCESS){
		ret = ret_sec;
	}else if(ret_radio != ZCFG_SUCCESS){
		ret = ret_radio;
	}
#ifdef ZYXEL_WEB_GUI_FAST_ROAMING_SW
	else if(ret_ssid != ZCFG_SUCCESS){
		ret = ret_ssid;
	}
#endif
	
	return ret;
}

zcfgRet_t freeAllWlOthersObjects(){
	
	zcfgRet_t ret = ZCFG_SUCCESS;
	
	if(wifiRadioOthersObj) json_object_put(wifiRadioOthersObj); 
	if(wifiApWpsOthersObj) json_object_put(wifiApWpsOthersObj);
#ifdef ZYXEL_WEB_GUI_FAST_ROAMING_SW
	if(wifiSsidOthersObj) json_object_put(wifiSsidOthersObj);
#endif	
	
	return ret;
}

zcfgRet_t getBasicWlOthersInfo(struct json_object *Jobj, bool *apply){

	zcfgRet_t ret = ZCFG_SUCCESS;
	objIndex_t SsidIid={0};
	objIndex_t RadioIid={0};
	struct json_object *SsidObj = NULL;
	struct json_object *RadioObj = NULL;
	const char *tmpLowerLayer = NULL;
	int index;
	bool protection = false;
	uint8_t tmpRadioIndex;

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


	wlRtsThrshld_ori = json_object_get_int(json_object_object_get(RadioObj, "X_ZYXEL_RTS_CTS_Threshold"));
	wlFrgThrshld_ori = json_object_get_int(json_object_object_get(RadioObj, "X_ZYXEL_Fragment_Threshold"));
	wlBcnIntvl_ori = json_object_get_int(json_object_object_get(RadioObj, "X_ZYXEL_Beacon_Interval"));
	wlDtmIntvl_ori = json_object_get_int(json_object_object_get(RadioObj, "X_ZYXEL_DTIM_Interval"));
	wlMode_ori = json_object_get_string(json_object_object_get(RadioObj, "OperatingStandards"));
	wlTxPwrPcnt_ori = json_object_get_int(json_object_object_get(RadioObj, "TransmitPower"));
	/* The type of X_ZYXEL_Protection for data model is boolean and the type of wlProtect for GUI is string. */
	protection = json_object_get_boolean(json_object_object_get(RadioObj, "X_ZYXEL_Protection"));
	if (protection == true)
		wlProtect_ori = "auto";
	else
		wlProtect_ori = "off";
	wlPreamble_ori = json_object_get_string(json_object_object_get(RadioObj, "X_ZYXEL_Preamble"));
	atf_ori = json_object_get_boolean(json_object_object_get(RadioObj, "X_ZYXEL_AirtimeFairness"));
	acs_fcs_mode_ori = json_object_get_boolean(json_object_object_get(RadioObj, "X_ZYXEL_FastChannelSelect"));
#ifdef ZYXEL_WEB_GUI_WLAN_DFS_SW
	regmode_ori = json_object_get_int(json_object_object_get(RadioObj, "X_ZYXEL_RegMode"));
#endif
#ifdef ZYXEL_WEB_GUI_BEAMFORMING_SW
	beamforming_ori = json_object_get_boolean(json_object_object_get(RadioObj, "X_ZYXEL_BF_Enable"));
#endif
#ifdef ZYXEL_WEB_GUI_FAST_ROAMING_SW
	fastroaming_ori = json_object_get_boolean(json_object_object_get(SsidObj, "X_ZYXEL_IEEE80211R_Enable"));
#endif

#ifdef ZYXEL_WEB_GUI_WIFI_COUNTRYCODE_SELECT
	country_ori = json_object_get_string(json_object_object_get(RadioObj, "X_ZYXEL_CountryCode"));
#endif

	InActiveChan_ori = json_object_get_string(json_object_object_get(RadioObj, "X_ZYXEL_InActiveChannels"));


	//WiFi Radio
	wlRtsThrshld = json_object_get_int(json_object_object_get(Jobj, "wlRtsThrshld"));
	wlFrgThrshld = json_object_get_int(json_object_object_get(Jobj, "wlFrgThrshld"));
	AutoChannelTimer = json_object_get_int(json_object_object_get(Jobj, "AutoChannelTimer"));
	wlCsScanTimer = json_object_get_int(json_object_object_get(Jobj, "wlCsScanTimer"));
	wlTxPwrPcnt = json_object_get_int(json_object_object_get(Jobj, "wlTxPwrPcnt"));
	wlBcnIntvl = json_object_get_int(json_object_object_get(Jobj, "wlBcnIntvl"));
	wlDtmIntvl = json_object_get_int(json_object_object_get(Jobj, "wlDtmIntvl"));
	wlMode = json_object_get_string(json_object_object_get(Jobj, "wlMode"));
	wlProtect = json_object_get_string(json_object_object_get(Jobj, "wlProtect"));
	//wlRifsAdvert = json_object_get_string(json_object_object_get(Jobj, "wlRifsAdvert"));
	wlPreamble = json_object_get_string(json_object_object_get(Jobj, "wlPreamble"));
	wlRxChainPwrSave = json_object_get_int(json_object_object_get(Jobj, "wlRxChainPwrSave"));
	//wlObssCox = json_object_get_boolean(json_object_object_get(Jobj, "wlObssCox"));;
	wlFrameburst = json_object_get_boolean(json_object_object_get(Jobj, "wlFrameburst"));
	wlRegMode = json_object_get_int(json_object_object_get(Jobj, "wlRegMode"));
	wlDfsPreIsm = json_object_get_int(json_object_object_get(Jobj, "wlDfsPreIsm"));
	wlTpcDb = json_object_get_int(json_object_object_get(Jobj, "wlTpcDb"));
	wlDfsPostIsm = json_object_get_int(json_object_object_get(Jobj, "wlDfsPostIsm"));
	OperatingChannelBandwidth = json_object_get_string(json_object_object_get(Jobj, "OperatingChannelBandwidth"));
	//WiFi AP WPS
	wps_v2 = json_object_get_boolean(json_object_object_get(Jobj, "wps_v2"));
	atf = json_object_get_boolean(json_object_object_get(Jobj, "atf"));
	acs_fcs_mode = json_object_get_boolean(json_object_object_get(Jobj, "acs_fcs_mode"));
#ifdef ZYXEL_WEB_GUI_WLAN_DFS_SW
	regmode = json_object_get_int(json_object_object_get(Jobj, "X_ZYXEL_RegMode"));
#endif
	InActiveChan = json_object_get_string(json_object_object_get(Jobj, "InActiveChan"));
	singleSKU = json_object_get_string(json_object_object_get(Jobj, "singleSKU"));
#ifdef ZYXEL_WEB_GUI_WIFI_COUNTRYCODE_SELECT
	country = json_object_get_string(json_object_object_get(Jobj, "X_ZYXEL_CountryCode"));
#endif
#ifdef ZYXEL_WEB_GUI_BEAMFORMING_SW
	beamforming = json_object_get_boolean(json_object_object_get(Jobj, "X_ZYXEL_BF_Enable"));
#endif
#ifdef ZYXEL_WEB_GUI_FAST_ROAMING_SW
	fastroaming = json_object_get_boolean(json_object_object_get(Jobj, "X_ZYXEL_IEEE80211R_Enable"));
#endif


	if(!strcmp(json_object_get_string(json_object_object_get(Jobj, "cmdtype")), "GUI")){
		if ((acs_fcs_mode_ori == acs_fcs_mode) && (atf_ori == atf) && !strcmp(wlPreamble_ori,wlPreamble) && !strcmp(wlProtect_ori,wlProtect) &&
		(wlTxPwrPcnt_ori == wlTxPwrPcnt) && !strcmp(wlMode_ori,wlMode) && (wlDtmIntvl_ori == wlDtmIntvl) &&
		(wlBcnIntvl_ori == wlBcnIntvl) && (wlFrgThrshld_ori == wlFrgThrshld) &&
		(wlRtsThrshld_ori == wlRtsThrshld) && !strcmp(InActiveChan_ori,InActiveChan)
#ifdef ZYXEL_WEB_GUI_WLAN_DFS_SW
		&& (regmode_ori == regmode)
#endif	
#ifdef ZYXEL_WEB_GUI_WIFI_COUNTRYCODE_SELECT
		&& !strcmp(country, country_ori)
#endif	 
#ifdef ZYXEL_WEB_GUI_BEAMFORMING_SW
		&&(beamforming == beamforming_ori)
#endif
#ifdef ZYXEL_WEB_GUI_FAST_ROAMING_SW
		&&(fastroaming == fastroaming_ori)
#endif
		){
			*apply = false;
		}
	}
	if(SsidObj)
		zcfgFeJsonObjFree(SsidObj);
	if(RadioObj)
		zcfgFeJsonObjFree(RadioObj);
	return ret;
}

void initGlobalWlOthersObjects(){
	
	wifiRadioOthersObj = NULL;
	wifiApWpsOthersObj = NULL;

#ifdef ZYXEL_WEB_GUI_FAST_ROAMING_SW
	wifiSsidOthersObj = NULL;
	IID_INIT(wifiSsidOthersIid);
#endif
	
	IID_INIT(wifiRadioOthersIid);
	IID_INIT(wifiApWpsOthersIid);
}

#ifdef ZYXEL_WEB_GUI_FAST_ROAMING_SW
zcfgRet_t editWifiSsidOthersObjects(struct json_object *Jobj){
	zcfgRet_t ret = ZCFG_SUCCESS;
	IID_INIT(wifiSsidOthersIid);
	wifiSsidOthersIid.level = 1;
	wifiSsidOthersIid.idx[0] = json_object_get_int(json_object_object_get(Jobj, "Index"));
	if((ret = zcfgFeObjJsonGetWithoutUpdate(RDM_OID_WIFI_SSID, &wifiSsidOthersIid, &wifiSsidOthersObj)) != ZCFG_SUCCESS){
		return ret;
	}

	if(json_object_object_get(Jobj, "X_ZYXEL_IEEE80211R_Enable"))
		json_object_object_add(wifiSsidOthersObj, "X_ZYXEL_IEEE80211R_Enable", json_object_new_boolean(fastroaming));

	return ret;
}
#endif

zcfgRet_t editwifiRadioOthersObjects(struct json_object *Jobj){

	zcfgRet_t ret = ZCFG_SUCCESS;
	const char* tmpOperatingFrequencyBand;

	objIndex_t SsidIid={0};
	struct json_object *SsidObj = NULL;
	const char *tmpLowerLayer = NULL;
	uint8_t tmpRadioIndex;
#ifdef ZYXEL_WEB_GUI_WIFI_COUNTRYCODE_SELECT
	const char *countrycode = NULL;
#endif
	
	SsidIid.level = 1;
	SsidIid.idx[0] = json_object_get_int(json_object_object_get(Jobj, "Index"));
	if((ret = zcfgFeObjJsonGet(RDM_OID_WIFI_SSID, &SsidIid, &SsidObj)) != ZCFG_SUCCESS)
		return ret;
	tmpLowerLayer = json_object_get_string(json_object_object_get(SsidObj, "LowerLayers"));
	sscanf(tmpLowerLayer, "WiFi.Radio.%hhu", &tmpRadioIndex);
	IID_INIT(wifiRadioOthersIid);
	wifiRadioOthersIid.level = 1;
	wifiRadioOthersIid.idx[0] = tmpRadioIndex;
	zcfgFeJsonObjFree(SsidObj);
	
	if((ret = zcfgFeObjJsonGetWithoutUpdate(RDM_OID_WIFI_RADIO, &wifiRadioOthersIid, &wifiRadioOthersObj)) != ZCFG_SUCCESS) {
		return ret;
	}

	if(json_object_object_get(Jobj, "wlRtsThrshld"))
		json_object_object_add(wifiRadioOthersObj, "X_ZYXEL_RTS_CTS_Threshold", json_object_new_int(wlRtsThrshld));
	if(json_object_object_get(Jobj, "wlFrgThrshld"))
		json_object_object_add(wifiRadioOthersObj, "X_ZYXEL_Fragment_Threshold", json_object_new_int(wlFrgThrshld));
	if(json_object_object_get(Jobj, "AutoChannelTimer"))
		json_object_object_add(wifiRadioOthersObj, "AutoChannelRefreshPeriod", json_object_new_int(AutoChannelTimer));
	if(json_object_object_get(Jobj, "wlMode"))
		json_object_object_add(wifiRadioOthersObj, "OperatingStandards", json_object_new_string(wlMode));
	if(json_object_object_get(Jobj, "wlTxPwrPcnt"))
		json_object_object_add(wifiRadioOthersObj, "TransmitPower", json_object_new_int(wlTxPwrPcnt));
	if(json_object_object_get(Jobj, "wlProtect")){
		if(!strcmp(wlProtect, "off"))
			json_object_object_add(wifiRadioOthersObj, "X_ZYXEL_Protection", json_object_new_boolean(false));
		else
			json_object_object_add(wifiRadioOthersObj, "X_ZYXEL_Protection", json_object_new_boolean(true));
	}
	if(json_object_object_get(Jobj, "wlPreamble"))
		json_object_object_add(wifiRadioOthersObj, "X_ZYXEL_Preamble", json_object_new_string(wlPreamble));
	//if (!strcmp(wlRifsAdvert, "off"))
	//	json_object_object_add(wifiRadioOthersObj, "X_ZYXEL_RIFS_Advertisement", json_object_new_boolean(false));
	//else
	//	json_object_object_add(wifiRadioOthersObj, "X_ZYXEL_RIFS_Advertisement", json_object_new_boolean(true));
	if(json_object_object_get(Jobj, "wlFrameburst"))
		json_object_object_add(wifiRadioOthersObj, "X_ZYXEL_Frameburst", json_object_new_boolean(wlFrameburst));
	//json_object_object_add(wifiRadioOthersObj, "X_ZYXEL_OBSS_coex", json_object_new_boolean(wlObssCox));
	tmpOperatingFrequencyBand = json_object_get_string(json_object_object_get(wifiRadioOthersObj, "OperatingFrequencyBand"));
#ifdef ZYXEL_WEB_GUI_WIFI_COUNTRYCODE_SELECT
	if(json_object_object_get(Jobj, "X_ZYXEL_CountryCode")){
		countrycode = json_object_get_string(json_object_object_get(Jobj, "X_ZYXEL_CountryCode"));
		if(strstr(countrycode,"US") || strstr(countrycode,"EU") || strstr(countrycode,"BR")){
			json_object_object_add(wifiRadioOthersObj, "X_ZYXEL_CountryCode", json_object_new_string(country));
			if(strstr(countrycode,"US"))
				json_object_object_add(wifiRadioOthersObj, "RegulatoryDomain", json_object_new_string("US"));
			else if(strstr(countrycode,"BR"))
				json_object_object_add(wifiRadioOthersObj, "RegulatoryDomain", json_object_new_string("BR"));
			else
				json_object_object_add(wifiRadioOthersObj, "RegulatoryDomain", json_object_new_string("EU"));
			}
	}
#endif
	if(!strcmp(tmpOperatingFrequencyBand,"5GHz"))
	{
		if(json_object_object_get(Jobj, "wlDfsPreIsm"))
			json_object_object_add(wifiRadioOthersObj, "X_ZYXEL_DfsPreIsm", json_object_new_int(wlDfsPreIsm));
		if(json_object_object_get(Jobj, "wlDfsPostIsm"))
			json_object_object_add(wifiRadioOthersObj, "X_ZYXEL_DfsPostIsm", json_object_new_int(wlDfsPostIsm));
		if(json_object_object_get(Jobj, "wlTpcDb"))
			json_object_object_add(wifiRadioOthersObj, "X_ZYXEL_TpcDb", json_object_new_int(wlTpcDb));
	}

#ifdef ZY_WIFI_DBDC_MODE
	if(!strcmp(tmpOperatingFrequencyBand,"2.4GHz"))
#endif
	{
		if(json_object_object_get(Jobj, "wlBcnIntvl"))
			json_object_object_add(wifiRadioOthersObj, "X_ZYXEL_Beacon_Interval", json_object_new_int(wlBcnIntvl));
		if(json_object_object_get(Jobj, "wlDtmIntvl"))
			json_object_object_add(wifiRadioOthersObj, "X_ZYXEL_DTIM_Interval", json_object_new_int(wlDtmIntvl));
	}

	if(json_object_object_get(Jobj, "atf"))
		json_object_object_add(wifiRadioOthersObj, "X_ZYXEL_AirtimeFairness", json_object_new_boolean(atf));
	if(json_object_object_get(Jobj, "acs_fcs_mode"))
		json_object_object_add(wifiRadioOthersObj, "X_ZYXEL_FastChannelSelect", json_object_new_boolean(acs_fcs_mode));
#ifdef ZYXEL_WEB_GUI_WLAN_DFS_SW
	if(json_object_object_get(Jobj, "X_ZYXEL_RegMode"))
		json_object_object_add(wifiRadioOthersObj, "X_ZYXEL_RegMode", json_object_new_int(regmode));
#endif
#ifdef ZYXEL_WEB_GUI_BEAMFORMING_SW
	if(json_object_object_get(Jobj, "X_ZYXEL_BF_Enable"))
		json_object_object_add(wifiRadioOthersObj, "X_ZYXEL_BF_Enable", json_object_new_boolean(beamforming));
#endif
	if(json_object_object_get(Jobj, "InActiveChan")){
		if(InActiveChan) {
			json_object_object_add(wifiRadioOthersObj, "X_ZYXEL_InActiveChannels", json_object_new_string(InActiveChan));
		}
		else {
			json_object_object_add(wifiRadioOthersObj, "X_ZYXEL_InActiveChannels", json_object_new_string(""));
		}
	}
/* __ZyXEL__, Melissa, 20161111, Costomization for VMG1312-T20A Brazil */
	if(json_object_object_get(Jobj, "singleSKU")){
		if(singleSKU) {
			json_object_object_add(wifiRadioOthersObj, "X_ZYXEL_SingleSKU", json_object_new_string(singleSKU));
		}
		else {
			json_object_object_add(wifiRadioOthersObj, "X_ZYXEL_SingleSKU", json_object_new_string(""));
		}
	}
	
	return ret;
}


zcfgRet_t editWifiOthersApWpsObject(struct json_object *Jobj){

	zcfgRet_t ret = ZCFG_SUCCESS;
	
	IID_INIT(wifiApWpsOthersIid);
	wifiApWpsOthersIid.level = 1;
	wifiApWpsOthersIid.idx[0] = json_object_get_int(json_object_object_get(Jobj,"Index"));
	if((ret = zcfgFeObjJsonGetWithoutUpdate(RDM_OID_WIFI_ACCESS_POINT_WPS, &wifiApWpsOthersIid, &wifiApWpsOthersObj)) != ZCFG_SUCCESS) {
		return ret;
	}
	
	if(json_object_object_get(Jobj, "wps_v2"))
		json_object_object_add(wifiApWpsOthersObj, "X_ZYXEL_WPS_V2", json_object_new_boolean(wps_v2));
	
	return ret;
}

zcfgRet_t zcfgFeDalWifiOthersEdit(struct json_object *Jobj, char *replyMsg){
	zcfgRet_t ret = ZCFG_SUCCESS;
	ZOS_PK_M("%s %s %d \n",json_object_to_json_string(Jobj),__func__,__LINE__);
	bool apply = true;
	
	initGlobalWlOthersObjects();

	getBasicWlOthersInfo(Jobj, &apply);
	if(apply != true){
		goto dalwlan_edit_fail;
	}

	if((ret = editWifiOthersApWpsObject(Jobj)) != ZCFG_SUCCESS){
		ZOS_PK_M("editWifiOthersApWpsObject fail at %d\n", __LINE__);
		goto dalwlan_edit_fail;
	}

#ifdef ZYXEL_WEB_GUI_FAST_ROAMING_SW
	if((ret = editWifiSsidOthersObjects(Jobj)) != ZCFG_SUCCESS){
		printf("editWifiSsidOthersObjects fail at %d\n", __LINE__);
		goto dalwlan_edit_fail;
	}
#endif
	
		
	 
	if((ret = editwifiRadioOthersObjects(Jobj)) != ZCFG_SUCCESS){
		ZOS_PK_M("editwifiRadioOthersObjects fail at %d\n", __LINE__);
		goto dalwlan_edit_fail;
	}
			
	if(json_object_get_int(json_object_object_get(Jobj, "cert")))
		ret = setwithoutWlOthersObjects(Jobj);
	else
		ret = setAllWlOthersObjects(Jobj);

dalwlan_edit_fail:
	freeAllWlOthersObjects();
	
	return ret;
}

zcfgRet_t zcfgFeDalWifiOthers(const char *method, struct json_object *Jobj, struct json_object *Jarray, char *replyMsg, size_t replyMsgSize){
	zcfgRet_t ret = ZCFG_SUCCESS;
	
	prepareJObj(Jobj);
	
	//if(!strcmp(method, "POST"))
		//ret = zcfgFeDalWifiOthersAdd(Jobj, NULL);
	if(!strcmp(method, "PUT"))
		ret = zcfgFeDalWifiOthersEdit(Jobj, NULL);
	else if(!strcmp(method, "GET"))
		ret = zcfgFeDalWifiOthersGet(Jobj, Jarray, replyMsg);
	else
		ZOS_PK_M("Unknown method:%s\n", method);

	return ret;
}


