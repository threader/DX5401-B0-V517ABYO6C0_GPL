#include <ctype.h>
#include <json/json.h>
//#include <json/json_object.h>
#include <time.h>

#include "zcfg_common.h"
#include "zcfg_fe_rdm_string.h"
#include "zcfg_fe_rdm_struct.h"
#include "zcfg_fe_rdm_access.h"
#include "zcfg_rdm_oid.h"
#include "zcfg_rdm_obj.h"
#include "zcfg_debug.h"
//#include "zcfg_eid.h"
#include "zcfg_msg.h"
#include "zcfg_fe_dal_common.h"
#include "zcfg_webgui_flag.h"


dal_param_t Fixed_EthWanLan_Mode_param[] = {
	{"Mode", 					dalType_string,	0,	0,	NULL,		NULL,			dal_Edit},
	{NULL,	0,	0,	0,	NULL,	NULL,	0},
};

void zcfgFeDalShowFixedEthWanLanMode(struct json_object *Jarray){
    int i, len = 0;
    struct json_object *obj;

    if(json_object_get_type(Jarray) != json_type_array){
        ZOS_PK_M("wrong Jobj format!\n");
        return;
    }

    ZOS_PK_M("Current Ethernet WAN/LAN mode : ");
    obj = json_object_array_get_idx(Jarray, 0);
    ZOS_PK_M("%s", json_object_get_string(json_object_object_get(obj, "FixedEthWanLanMode")));
    ZOS_PK_M("\n");
}

zcfgRet_t zcfgFeDal_FixedETHWanLanMode_Get(struct json_object *Jobj, struct json_object *Jarray, char *replyMsg) {
    zcfgRet_t ret = ZCFG_SUCCESS;
    struct json_object *featureFlagObj = NULL;
    struct json_object *pramJobj = NULL;
    objIndex_t objIid;

    pramJobj = json_object_new_object();

    IID_INIT(objIid);
    if(zcfgFeObjJsonGetWithoutUpdate(RDM_OID_FEATURE_FLAG, &objIid, &featureFlagObj) == ZCFG_SUCCESS) {
        json_object_object_add(pramJobj, "FixedEthWanLanMode", JSON_OBJ_COPY(json_object_object_get(featureFlagObj,"FixedEthWanLanMode")));
    }
    zcfgFeJsonObjFree(featureFlagObj);

    json_object_array_add(Jarray, JSON_OBJ_COPY(pramJobj));
    zcfgFeJsonObjFree(pramJobj);
    return ret;
}


zcfgRet_t zcfgFeDal_FixedETHWanLanMode_Edit(struct json_object *Jobj, char *replyMsg) {
    zcfgRet_t ret = ZCFG_SUCCESS;
    char wanLanMode[20] = {0};
    struct json_object *featureFlagObj = NULL;
    objIndex_t objIid;

    IID_INIT(objIid);
    if(zcfgFeObjJsonGetWithoutUpdate(RDM_OID_FEATURE_FLAG, &objIid, &featureFlagObj) == ZCFG_SUCCESS) {
        if(json_object_object_get(Jobj, "Mode")) {
            ZOS_STRNCPY(wanLanMode, json_object_get_string(json_object_object_get(Jobj, "Mode")), sizeof(wanLanMode) -1);
            if((strcmp(wanLanMode, "LAN_ONLY") == 0) || (strcmp(wanLanMode, "WAN_ONLY") == 0) || (strcmp(wanLanMode, "WAN_LAN") == 0)) {
                json_object_object_add(featureFlagObj, "FixedEthWanLanMode", json_object_new_string(wanLanMode));

                if((ret = zcfgFeObjJsonBlockedSet(RDM_OID_FEATURE_FLAG, &objIid, featureFlagObj, NULL)) != ZCFG_SUCCESS){
                    zcfgLog(ZCFG_LOG_ERR, "%s(): set featureFlagObj->FixedEthWanLanMode Fail.\n", __FUNCTION__);
                }
            } else {
                ret = ZCFG_INVALID_PARAM_VALUE;
            }
        }
        json_object_put(featureFlagObj);
        featureFlagObj = NULL;
    }
    return ret;
}

zcfgRet_t zcfgFeDalFixedEthWanLanMode(const char *method, struct json_object *Jobj, struct json_object *Jarray, char *replyMsg, size_t replyMsgSize) {
    zcfgRet_t ret = ZCFG_SUCCESS;

    if(!strcmp(method, "PUT")) {
        ret = zcfgFeDal_FixedETHWanLanMode_Edit(Jobj, NULL);
    }else if(!strcmp(method, "GET")) {
        ret = zcfgFeDal_FixedETHWanLanMode_Get(Jobj, Jarray, NULL);
    }else{
        ZOS_PK_M("Unknown method:%s\n", method);
    }

    return ret;
}

