#include <json/json.h>

#include "zcfg_common.h"
#include "zcfg_rdm_oid.h"
#include "zcfg_rdm_obj.h"
#include "zcfg_debug.h"
#include "zcfg_fe_rdm_string.h"
#include "zcfg_fe_dal_common.h"

#ifdef CONFIG_ZCFG_BE_MODULE_ZYXEL_AP_STEERING

dal_param_t WIFI_ROAM_param[] =
{
	{"roamingEnabled",		dalType_boolean,	0,	0,	NULL,	NULL,	0},
	{"rssiThreshold",		dalType_int,	0,	0,	NULL,	NULL,	0},
	{"stickyFactor",		dalType_int,	0,	0,	NULL,	NULL,	0},
	{NULL,		0,	0,	0,	NULL,	NULL,	0}
};

void zcfgFeDalShowWifiRoam(struct json_object *Jarray){
	int i, len = 0;
	struct json_object *obj;

	if(json_object_get_type(Jarray) != json_type_array){
		ZOS_PK_M("wrong Jobj format!\n");
		return;
	}

	ZOS_PK_M("%-15s %-15s %-15s\n","RoamingEnabled","RssiThreshold","StickyFactor");
	ZOS_PK_M("---------------------------------------------\n");

	len = json_object_array_length(Jarray);
	for(i=0;i<len;i++){
		obj = json_object_array_get_idx(Jarray, i);
		if(obj!=NULL){
			ZOS_PK_M("%-15s ",json_object_to_json_string(json_object_object_get(obj,"roamingEnabled")));
			ZOS_PK_M("%-15s ",json_object_to_json_string(json_object_object_get(obj,"rssiThreshold")));
			ZOS_PK_M("%-15s ",json_object_to_json_string(json_object_object_get(obj,"stickyFactor")));
			ZOS_PK_M("\n");
		}
	}
}

zcfgRet_t zcfgFeDalWifiRoamGet(struct json_object *Jobj, struct json_object *Jarray, char *replyMsg){
	zcfgRet_t ret = ZCFG_SUCCESS;
	struct json_object *paramJobj = NULL;
	struct json_object *obj = NULL;
	objIndex_t iid = {0};

	if(zcfgFeObjJsonGetWithoutUpdate(RDM_OID_WIFI_AP_STEERING, &iid, &obj) == ZCFG_SUCCESS){
		paramJobj = json_object_new_object();
		json_object_object_add(paramJobj, "roamingEnabled", JSON_OBJ_COPY(json_object_object_get(obj,"Enable")));
		//2.4G Threshold is equal to 5G Threshold
		json_object_object_add(paramJobj, "rssiThreshold", JSON_OBJ_COPY(json_object_object_get(obj,"WiFi_24G_NormalToGood_Threshold")));
		json_object_object_add(paramJobj, "stickyFactor", JSON_OBJ_COPY(json_object_object_get(obj,"StickyFactor")));
		json_object_array_add(Jarray, paramJobj);
		zcfgFeObjJsonSet(RDM_OID_WIFI_AP_STEERING, &iid, obj, NULL);
		zcfgFeJsonObjFree(obj);
	}

	return ret;
}

zcfgRet_t zcfgFeDalWifiRoamEdit(struct json_object *Jobj, char *replyMsg)
{
	zcfgRet_t ret = ZCFG_SUCCESS;
	struct json_object *wifiObj = NULL;
	objIndex_t wifiIid = {0};

	bool wifi_Enable = false;
	int wifi_NormalToGood_Threshold = 0;
	int wifi_logLevel = 0;
	IID_INIT(wifiIid);

	wifi_Enable = json_object_get_boolean(json_object_object_get(Jobj, "roamingEnabled"));
	wifi_NormalToGood_Threshold = json_object_get_int(json_object_object_get(Jobj, "rssiThreshold"));
	wifi_logLevel = json_object_get_int(json_object_object_get(Jobj, "stickyFactor"));


	if(zcfgFeObjJsonGet(RDM_OID_WIFI_AP_STEERING, &wifiIid, &wifiObj) == ZCFG_SUCCESS){

		if(json_object_object_get(Jobj, "roamingEnabled"))
		json_object_object_add(wifiObj, "Enable", json_object_new_boolean(wifi_Enable));
		if(json_object_object_get(Jobj, "rssiThreshold"))
		json_object_object_add(wifiObj, "WiFi_24G_NormalToGood_Threshold", json_object_new_int(wifi_NormalToGood_Threshold));
		json_object_object_add(wifiObj, "WiFi_5G_NormalToGood_Threshold", json_object_new_int(wifi_NormalToGood_Threshold));
		if(json_object_object_get(Jobj, "stickyFactor"))
		json_object_object_add(wifiObj, "StickyFactor", json_object_new_int(wifi_logLevel));

		zcfgFeObjJsonSet(RDM_OID_WIFI_AP_STEERING, &wifiIid, wifiObj, NULL);
		zcfgFeJsonObjFree(wifiObj);
	}

	return ret;
}
zcfgRet_t zcfgFeDalWifiRoam(const char *method, struct json_object *Jobj, struct json_object *Jarray, char *replyMsg, size_t replyMsgSize)
{
	zcfgRet_t ret = ZCFG_SUCCESS;

	if(!method || !Jobj)
		return ZCFG_INTERNAL_ERROR;

	if(!strcmp(method, "PUT")) {
		ret = zcfgFeDalWifiRoamEdit(Jobj, NULL);
	}
	else if(!strcmp(method, "GET")) {
		ret = zcfgFeDalWifiRoamGet(Jobj, Jarray, NULL);
	}
	else
		ZOS_PK_M("Unknown method:%s\n", method);

	return ret;
}

#endif