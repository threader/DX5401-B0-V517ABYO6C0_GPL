#include <ctype.h>
#include <json/json.h>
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
#include <sys/stat.h>
#include <errno.h>

#define CWMP_SOAP_MSG_DEBUG (1 << 1)

dal_param_t ONLINE_FW_param[]={
{ NULL,	0,	0,	0,	NULL}
};

#ifdef ZYXEL_PERIODIC_ONLINE_UPGRADE_CONFIGURABLE
dal_param_t PeriodicFOTA_param[]={
{"StartTime",		dalType_int,		0,	23,	NULL, NULL, NULL},
{"ShiftTimeRange",	dalType_int,		0,	0,	NULL, NULL, NULL},
{"ForceUpgrade",	dalType_boolean,	0,	0,	NULL, NULL, NULL},
{NULL,				0,					0,	0,	NULL, NULL, NULL},
};
#endif

zcfgRet_t zcfgFeDalOnlineFWInfoGet(struct json_object *Jobj, struct json_object *Jarray, char *replyMsg){
	zcfgRet_t ret = ZCFG_SUCCESS;
	objIndex_t iid = {0};
	struct json_object *paramJobj = NULL;
	struct json_object *Obj = NULL;

	paramJobj = json_object_new_object();
	IID_INIT(iid);
	
	if((ret = zcfgFeObjJsonGet(RDM_OID_ONLINE_F_W_UPGRADE, &iid, &Obj)) == ZCFG_SUCCESS){
		json_object_object_add(paramJobj, "FWVersion", JSON_OBJ_COPY(json_object_object_get(Obj, "FWVersion")));
		json_object_object_add(paramJobj, "FWReleaseDate", JSON_OBJ_COPY(json_object_object_get(Obj, "FWReleaseDate")));
		json_object_object_add(paramJobj, "FWSize", JSON_OBJ_COPY(json_object_object_get(Obj, "FWSize")));
		zcfgFeJsonObjFree(Obj);
	}
	json_object_array_add(Jarray, paramJobj);

	return ret;
}

zcfgRet_t zcfgFeDalOnlineFWInfo(const char *method, struct json_object *Jobj,  struct json_object *Jarray, char *replyMsg){
	zcfgRet_t ret = ZCFG_SUCCESS;

	if(!strcmp(method, "GET"))
		ret = zcfgFeDalOnlineFWInfoGet(Jobj, Jarray, NULL);
	else
		ZOS_PK_M("Unknown method:%s\n", method);

	return ret;
}

#ifdef ZYXEL_PERIODIC_ONLINE_UPGRADE_CONFIGURABLE
zcfgRet_t zcfgFeDalPeriodicFOTAInfoGet(struct json_object *Jobj, struct json_object *Jarray, char *replyMsg){
	zcfgRet_t ret = ZCFG_SUCCESS;
	struct json_object *paramJobj = NULL;
	struct json_object *periodicObj = NULL;
	objIndex_t periodicIid = {0};


	if(zcfgFeObjJsonGetWithoutUpdate(RDM_OID_PERIODIC_ONLINE_F_W_UPGRADE, &periodicIid, &periodicObj) == ZCFG_SUCCESS){
		paramJobj = json_object_new_object();
		///Periodic online upgrade configgurable info
		json_object_object_add(paramJobj, "PeriodicCheckEnable", JSON_OBJ_COPY(json_object_object_get(periodicObj, "PeriodicCheckEnable")));
		json_object_object_add(paramJobj, "PeriodicMode", JSON_OBJ_COPY(json_object_object_get(periodicObj, "PeriodicMode")));
		json_object_object_add(paramJobj, "PeriodicStartDay", JSON_OBJ_COPY(json_object_object_get(periodicObj, "PeriodicStartDay")));

		json_object_object_add(paramJobj, "StartTime", JSON_OBJ_COPY(json_object_object_get(periodicObj, "StartTime")));
		json_object_object_add(paramJobj, "ShiftTimeRange", JSON_OBJ_COPY(json_object_object_get(periodicObj, "ShiftTimeRange")));
		json_object_object_add(paramJobj, "ForceUpgrade", JSON_OBJ_COPY(json_object_object_get(periodicObj, "ForceUpgrade")));
		
		//FW meta status info
		json_object_object_add(paramJobj, "FWVersion", JSON_OBJ_COPY(json_object_object_get(periodicObj, "FWVersion")));
		json_object_object_add(paramJobj, "FWReleaseDate", JSON_OBJ_COPY(json_object_object_get(periodicObj, "FWReleaseDate")));
		json_object_object_add(paramJobj, "FWSize", JSON_OBJ_COPY(json_object_object_get(periodicObj, "FWSize")));
		json_object_object_add(paramJobj, "FWUpdateNotify", JSON_OBJ_COPY(json_object_object_get(periodicObj, "FWUpdateNotify")));

		json_object_array_add(Jarray, paramJobj);
		zcfgFeJsonObjFree(periodicObj);
	}
	return ret;
}

zcfgRet_t zcfgFeDalPeriodicFOTAInfoEdit(struct json_object *Jobj, char *replyMsg){
	zcfgRet_t ret = ZCFG_SUCCESS;
	struct json_object *paramJobj = NULL;
	objIndex_t periodicIid = {0};

	bool PeriodicCheckEnable = false;
	int PeriodicMode = 0;
	int PeriodicStartDay = 0;

	bool ForceUpgrade = false;
	int StartTime = 0;
	int ShiftTimeRange = 0;
	IID_INIT(periodicIid);


	PeriodicCheckEnable = json_object_get_boolean(json_object_object_get(Jobj, "PeriodicCheckEnable"));
	PeriodicMode = json_object_get_int(json_object_object_get(Jobj, "PeriodicMode"));
	PeriodicStartDay = json_object_get_int(json_object_object_get(Jobj, "PeriodicStartDay"));

	ForceUpgrade = json_object_get_boolean(json_object_object_get(Jobj, "ForceUpgrade"));
	StartTime = json_object_get_int(json_object_object_get(Jobj, "StartTime"));
	ShiftTimeRange = json_object_get_int(json_object_object_get(Jobj, "ShiftTimeRange"));

	if(zcfgFeObjJsonGet(RDM_OID_PERIODIC_ONLINE_F_W_UPGRADE, &periodicIid, &paramJobj) == ZCFG_SUCCESS){
		

		if(json_object_object_get(Jobj, "PeriodicCheckEnable"))
			json_object_object_add(paramJobj, "PeriodicCheckEnable", json_object_new_boolean(PeriodicCheckEnable));
		if(json_object_object_get(Jobj, "PeriodicMode"))
			json_object_object_add(paramJobj, "PeriodicMode", json_object_new_int(PeriodicMode));
		if(json_object_object_get(Jobj, "PeriodicStartDay"))
			json_object_object_add(paramJobj, "PeriodicStartDay", json_object_new_int(PeriodicStartDay));

		if(json_object_object_get(Jobj, "ForceUpgrade"))
			json_object_object_add(paramJobj, "ForceUpgrade", json_object_new_boolean(ForceUpgrade));
		if(json_object_object_get(Jobj, "StartTime"))
			json_object_object_add(paramJobj, "StartTime", json_object_new_int(StartTime));
		if(json_object_object_get(Jobj, "ShiftTimeRange"))
			json_object_object_add(paramJobj, "ShiftTimeRange", json_object_new_int(ShiftTimeRange));
		zcfgFeObjJsonSet(RDM_OID_PERIODIC_ONLINE_F_W_UPGRADE, &periodicIid, paramJobj, NULL);
		zcfgFeJsonObjFree(paramJobj);
	}

	return ret;
}

void zcfgFeDalShowPeriodicFOTAInfo(struct json_object *Jarray){
	struct json_object *obj = NULL;
	struct json_object *intfZySccObj = NULL;
	int idxOfScc;

	if(json_object_get_type(Jarray) != json_type_array){
		ZOS_PK_M("wrong Jobj format!\n");
		return;
	}

	ZOS_PK_M("%-20s %-30s %-30s\n", "StartTime", "ShiftTimeRange", "ForceUpgrade");
	obj = json_object_array_get_idx(Jarray, 0);
	ZOS_PK_M("%-20s %-30s %-30s\n",
		json_object_get_string(json_object_object_get(obj, "StartTime")),
		json_object_get_string(json_object_object_get(obj, "ShiftTimeRange")),
		json_object_get_string(json_object_object_get(obj, "ForceUpgrade")));

}

zcfgRet_t zcfgFeDalPeriodicFOTAInfo(const char *method, struct json_object *Jobj,  struct json_object *Jarray, char *replyMsg){
	zcfgRet_t ret = ZCFG_SUCCESS;

	if(!strcmp(method, "GET"))
		ret = zcfgFeDalPeriodicFOTAInfoGet(Jobj, Jarray, NULL);
	else if(!strcmp(method, "PUT"))
		ret = zcfgFeDalPeriodicFOTAInfoEdit(Jobj, replyMsg);
	else
		ZOS_PK_M("Unknown method:%s\n", method);

	return ret;
}
#endif
