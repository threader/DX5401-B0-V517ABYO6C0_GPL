#include <ctype.h>
#include <json/json.h>
#include <time.h>

#include "zcfg_common.h"
#include "zcfg_fe_rdm_string.h"
#include "zcfg_fe_rdm_struct.h"
#include "zcfg_rdm_oid.h"
#include "zcfg_rdm_obj.h"
#include "zcfg_debug.h"
#include "zcfg_msg.h"
#include "zcfg_fe_dal_common.h"

/*
typedef struct rdm_WifiOACS_s {   // RDM_OID_WIFI_O_A_C_S
	bool EnableSchedule;
	uint32_t ScheduleDuration;
	bool TriggerOACS;
	uint32_t OperateNumberOfEntries;
} rdm_WifiOACS_t;
*/
dal_param_t WIFI_OACS_param[]={
	{"EnableSchedule",			dalType_boolean,0,	0,		NULL,	NULL,	0},
	{"ScheduleDuration",		dalType_int,	0,	0,		NULL,	NULL,	0},
	{"OcacInterval",			dalType_int,  200, 1000,	NULL,	NULL,	0},
	{"TriggerOACS",				dalType_boolean,0,	0,		NULL,	NULL,	0},
	{NULL,						0,				0,	0,		NULL,	NULL,	0}
};

void zcfgFeDalShowOACS(struct json_object *Jarray)
{
	struct json_object *Jobj;

	if (json_object_get_type(Jarray) != json_type_array) {
		ZOS_PK_M("Wrong Jobj format!\n");
		return;
	}
	Jobj = json_object_array_get_idx(Jarray, 0);

	ZOS_PK_M("OACS Information:\n");
	ZOS_PK_M("%-45s %s\n", "EnableSchedule", json_object_get_string(json_object_object_get(Jobj, "EnableSchedule")));
	ZOS_PK_M("%-45s %s\n", "ScheduleDuration", json_object_get_string(json_object_object_get(Jobj, "ScheduleDuration")));
	ZOS_PK_M("%-45s %s\n", "OcacInterval", json_object_get_string(json_object_object_get(Jobj, "OcacInterval")));
	ZOS_PK_M("%-45s %s\n", "TriggerOACS", json_object_get_string(json_object_object_get(Jobj, "TriggerOACS")));
}

static zcfgRet_t zcfgFeDalOACSGet(struct json_object *Jobj, struct json_object *Jarray, char *replyMsg)
{
	zcfgRet_t ret = ZCFG_SUCCESS;
	struct json_object *paramJobj = NULL, *oacsJobj = NULL;
	objIndex_t objIid;
	paramJobj = json_object_new_object();

	IID_INIT(objIid);
	if((ret = zcfgFeObjJsonGet(RDM_OID_WIFI_O_A_C_S, &objIid, &oacsJobj)) == ZCFG_SUCCESS) {
		json_object_object_add(paramJobj, "EnableSchedule", JSON_OBJ_COPY(json_object_object_get(oacsJobj, "EnableSchedule")));
		json_object_object_add(paramJobj, "ScheduleDuration", JSON_OBJ_COPY(json_object_object_get(oacsJobj, "ScheduleDuration")));
		json_object_object_add(paramJobj, "OcacInterval", JSON_OBJ_COPY(json_object_object_get(oacsJobj, "OcacInterval")));
		json_object_object_add(paramJobj, "TriggerOACS", JSON_OBJ_COPY(json_object_object_get(oacsJobj, "TriggerOACS")));
		zcfgFeJsonObjFree(oacsJobj);
	}

	json_object_array_add(Jarray, paramJobj);
	return ret;
}

static zcfgRet_t zcfgFeDalOACSSet(struct json_object *paramObj, char *replyMsg)
{
	zcfgRet_t ret = ZCFG_SUCCESS;
	const char *paraName;
	objIndex_t objIid;
	struct json_object *oacsJobj = NULL;
	int paramModified = 0, n = 0;

	paraName = (const char *)WIFI_OACS_param[n++].paraName;

	IID_INIT(objIid);
	if ((ret = zcfgFeObjJsonGetWithoutUpdate(RDM_OID_WIFI_O_A_C_S, &objIid, &oacsJobj)) != ZCFG_SUCCESS) {
		ZOS_PK_M("%s: Object retrieve fail\n", __FUNCTION__);
		return ret;
	}

	while (paraName) {
		struct json_object *paramValue = json_object_object_get(paramObj, paraName);
		if (!paramValue) {
			paraName = (const char *)WIFI_OACS_param[n++].paraName;
			continue;
		}

		if (!strcmp(paraName, "EnableSchedule")) {
			bool enable = json_object_get_boolean(paramValue);
			json_object_object_add(oacsJobj, "EnableSchedule", json_object_new_boolean(enable));
			paramModified = 1;
		}
		else if (!strcmp(paraName, "ScheduleDuration")) {
			int jobj_int = json_object_get_int(paramValue);
			json_object_object_add(oacsJobj, "ScheduleDuration", json_object_new_int(jobj_int));
			paramModified = 1;
		}
		else if (!strcmp(paraName, "OcacInterval")) {
			int jobj_int = json_object_get_int(paramValue);
			json_object_object_add(oacsJobj, "OcacInterval", json_object_new_int(jobj_int));
			paramModified = 1;
		}
		else if (!strcmp(paraName, "TriggerOACS")) {
			bool enable = json_object_get_boolean(paramValue);
			json_object_object_add(oacsJobj, "TriggerOACS", json_object_new_boolean(enable));
			paramModified = 1;
		}
		else {
			json_object_object_add(oacsJobj, paraName, JSON_OBJ_COPY(paramValue));
			paramModified = 1;
		}
		paraName = (const char *)WIFI_OACS_param[n++].paraName;
	}

	if (paramModified) {
		if((ret = zcfgFeObjJsonSet(RDM_OID_WIFI_O_A_C_S, &objIid, oacsJobj, NULL)) != ZCFG_SUCCESS)
			ZOS_PK_M("%s: Write object fail\n", __FUNCTION__);
	}
	json_object_put(oacsJobj);
	return ret;
}

zcfgRet_t zcfgFeDalOACS(const char *method, struct json_object *Jobj, struct json_object *Jarray, char *replyMsg, size_t replyMsgSize)
{
	zcfgRet_t ret = ZCFG_SUCCESS;

	if (!method || !Jobj)
		return ZCFG_INTERNAL_ERROR;

	if (!strcmp(method, "PUT")) {
		ret = zcfgFeDalOACSSet(Jobj, replyMsg);
	}
	else if (!strcmp(method, "GET")) {
		ret = zcfgFeDalOACSGet(Jobj, Jarray, NULL);
	}

	return ret;
}


/*
typedef struct rdm_OACSOperate_s {   // RDM_OID_O_A_C_S_OPERATE
	char OperatingBand[9];
	uint32_t ScanDuration;
	uint32_t ChannelUtilizationThreshold;
} rdm_OACSOperate_t;
*/

dal_param_t WIFI_OACS_Operate_param[]={
	{"Index",							dalType_int, 	0, 	0,	 	NULL,	NULL,	dal_Edit},
	{"OperatingBand",					dalType_string,	0,	0,		NULL,	NULL,	dal_ReadOnly},
	{"ScanDuration",					dalType_int,	1,	60,		NULL,	NULL,	0},
	{"ChannelUtilizationThreshold",		dalType_int,	1,	20,		NULL,	NULL,	0},
	{NULL,								0,				0,	0,		NULL,	NULL,	0}
};


void zcfgFeDalShowOACSOperate(struct json_object *Jarray)
{
	int i, len = 0;
	struct json_object *obj = NULL;

	if (json_object_get_type(Jarray) != json_type_array) {
		ZOS_PK_M("%s(): wrong Jobj format!\n",__FUNCTION__);
		return;
	}

	ZOS_PK_M("%-6s %-15s %-15s %-28s\n",
		"Index", "OperatingBand ", "ScanDuration  ", "ChannelUtilizationThreshold");
	ZOS_PK_M("%-6s %-15s %-15s %-28s\n",
		"=====", "==============", "==============", "===========================");

	len = json_object_array_length(Jarray);
	for (i = 0; i < len; i++) {
		obj = json_object_array_get_idx(Jarray, i);
		if(obj) {
			ZOS_PK_M( "%-6s %-15s %-15s %-28s\n",
				json_object_get_string(json_object_object_get(obj, "Index")),
				json_object_get_string(json_object_object_get(obj, "OperatingBand")),
				json_object_get_string(json_object_object_get(obj, "ScanDuration")),
				json_object_get_string(json_object_object_get(obj, "ChannelUtilizationThreshold")) );
		}
		obj = NULL;
	}
}

static zcfgRet_t zcfgFeDalOACSOperateGet(struct json_object *Jobj, struct json_object *Jarray, char *replyMsg)
{
	zcfgRet_t ret = ZCFG_SUCCESS;
	struct json_object *paramJobj = NULL, *oacsJobj = NULL;
	int count = 1;
	objIndex_t objIid;

	IID_INIT(objIid);
	while(zcfgFeObjJsonGetNextWithoutUpdate(RDM_OID_O_A_C_S_OPERATE, &objIid, &oacsJobj) == ZCFG_SUCCESS) {
		paramJobj = json_object_new_object();
		json_object_object_add(paramJobj, "Index", json_object_new_int(count));
		json_object_object_add(paramJobj, "OperatingBand", JSON_OBJ_COPY(json_object_object_get(oacsJobj, "OperatingBand")));
		json_object_object_add(paramJobj, "ScanDuration", JSON_OBJ_COPY(json_object_object_get(oacsJobj, "ScanDuration")));
		json_object_object_add(paramJobj, "ChannelUtilizationThreshold", JSON_OBJ_COPY(json_object_object_get(oacsJobj, "ChannelUtilizationThreshold")));
		json_object_array_add(Jarray, paramJobj);
		zcfgFeJsonObjFree(oacsJobj);
		count++;
	}
	return ret;
}

static zcfgRet_t zcfgFeDalOACSOperateSet(struct json_object *paramObj, char *replyMsg){
	zcfgRet_t ret= ZCFG_SUCCESS;
	struct json_object *oacsEntryObj = NULL;
	objIndex_t oacsEntryIid = {0};
	const char *paraName = NULL;
	int paramModified = 0, n = 0;
	int index = 0;
	zcfg_offset_t oid;
	oid = RDM_OID_O_A_C_S_OPERATE;

	index = json_object_get_int(json_object_object_get(paramObj, "Index"));
	ret = convertIndextoIid(index, &oacsEntryIid, oid, NULL, NULL, replyMsg);
	if(ret != ZCFG_SUCCESS) {
		ZOS_PK_M("%s: convertIndextoIid fail\n", __FUNCTION__);
		return ret;
	}

	if((ret = zcfgFeObjJsonGet(oid, &oacsEntryIid, &oacsEntryObj)) != ZCFG_SUCCESS) {
		ZOS_PK_M("%s: Object retrieve fail\n", __FUNCTION__);
		return ret;
	}

	paraName = (const char *)WIFI_OACS_Operate_param[n++].paraName;
	while (paraName) {
		struct json_object *paramValue = json_object_object_get(paramObj, paraName);
		if (!paramValue) {
			paraName = (const char *)WIFI_OACS_Operate_param[n++].paraName;
			continue;
		}

		if(!strcmp(paraName, "ScanDuration")) {
			int intVal = json_object_get_int(paramValue);
			json_object_object_add(oacsEntryObj, paraName, json_object_new_int(intVal));
			paramModified = 1;
		}
		else if(!strcmp(paraName, "ChannelUtilizationThreshold")) {
			int intVal = json_object_get_int(paramValue);
			json_object_object_add(oacsEntryObj, paraName, json_object_new_int(intVal));
			paramModified = 1;
		}
		else {
			json_object_object_add(oacsEntryObj, paraName, JSON_OBJ_COPY(paramValue));
			paramModified = 1;
		}

		paraName = (const char *)WIFI_OACS_Operate_param[n++].paraName;
	}

	if (paramModified) {
		if((ret = zcfgFeObjJsonSet(oid, &oacsEntryIid, oacsEntryObj, NULL)) != ZCFG_SUCCESS) {
			ZOS_PK_M("%s: Write object fail\n", __FUNCTION__);
		}
	}

	zcfgFeJsonObjFree(oacsEntryObj);
	return ret;
}

zcfgRet_t zcfgFeDalOACSOperate(const char *method, struct json_object *Jobj, struct json_object *Jarray, char *replyMsg, size_t replyMsgSize)
{
	zcfgRet_t ret = ZCFG_SUCCESS;

	if (!method || !Jobj)
		return ZCFG_INTERNAL_ERROR;

	if (!strcmp(method, "PUT")) {
		ret = zcfgFeDalOACSOperateSet(Jobj, replyMsg);
	}
	else if (!strcmp(method, "GET")) {
		ret = zcfgFeDalOACSOperateGet(Jobj, Jarray, NULL);
	}

	return ret;
}

/*
typedef struct rdm_OACSOperateResult_s {   // RDM_OID_O_A_C_S_OPERATE_RESULT
	char TimeStamp[32];
	char Type[17];
	char Status[33];
	char Messages[257];
} rdm_OACSOperateResult_t;
*/

dal_param_t WIFI_OACS_Operate_Result_param[]={
	{"Index",				dalType_int, 	0, 	0,	 	NULL,	NULL,	dal_ReadOnly},
	{"TimeStamp",			dalType_boolean,0,	0,		NULL,	NULL,	dal_ReadOnly},
	{"Type",				dalType_string,	0,	0,		NULL,	NULL,	dal_ReadOnly},
	{"Status",				dalType_string,	0,	0,		NULL,	NULL,	dal_ReadOnly},
	{"Messages",			dalType_string,	0,	0,		NULL,	NULL,	dal_ReadOnly},
	{NULL,					0,				0,	0,		NULL,	NULL,	0}
};

void zcfgFeDalShowOACSOperateResult(struct json_object *Jarray)
{
	int i, len = 0;
	struct json_object *obj = NULL;

	if (json_object_get_type(Jarray) != json_type_array) {
		ZOS_PK_M("%s(): wrong Jobj format!\n",__FUNCTION__);
		return;
	}

	ZOS_PK_M("%-6s %-21s %-17s %-30s %-52s\n",
		"Index", "TimeStamp           ", "Type            ", "Status                       ", "Messages                                           ");
	ZOS_PK_M("%-6s %-21s %-17s %-30s %-52s\n",
		"=====", "====================", "================", "=============================", "===================================================");

	len = json_object_array_length(Jarray);
	for (i = 0; i < len; i++) {
		obj = json_object_array_get_idx(Jarray, i);
		if(obj) {
			ZOS_PK_M( "%-6s %-21s %-17s %-30s %-52s\n",
				json_object_get_string(json_object_object_get(obj, "Index")),
				json_object_get_string(json_object_object_get(obj, "TimeStamp")),
				json_object_get_string(json_object_object_get(obj, "Type")),
				json_object_get_string(json_object_object_get(obj, "Status")),
				json_object_get_string(json_object_object_get(obj, "Messages")) );
		}
		obj = NULL;
	}
}

static zcfgRet_t zcfgFeDalOACSOperateResultGet(struct json_object *Jobj, struct json_object *Jarray, char *replyMsg)
{
	zcfgRet_t ret = ZCFG_SUCCESS;
	struct json_object *paramJobj = NULL, *oacsJobj = NULL;
	int count = 1;
	objIndex_t objIid;

	IID_INIT(objIid);
	while(zcfgFeObjJsonGetNextWithoutUpdate(RDM_OID_O_A_C_S_OPERATE_RESULT, &objIid, &oacsJobj) == ZCFG_SUCCESS) {
		paramJobj = json_object_new_object();
		json_object_object_add(paramJobj, "Index", json_object_new_int(count));
		json_object_object_add(paramJobj, "TimeStamp", JSON_OBJ_COPY(json_object_object_get(oacsJobj, "TimeStamp")));
		json_object_object_add(paramJobj, "Type", JSON_OBJ_COPY(json_object_object_get(oacsJobj, "Type")));
		json_object_object_add(paramJobj, "Status", JSON_OBJ_COPY(json_object_object_get(oacsJobj, "Status")));
		json_object_object_add(paramJobj, "Messages", JSON_OBJ_COPY(json_object_object_get(oacsJobj, "Messages")));
		json_object_array_add(Jarray, paramJobj);
		zcfgFeJsonObjFree(oacsJobj);
		count++;
	}
	return ret;
}

zcfgRet_t zcfgFeDalOACSOperateResult(const char *method, struct json_object *Jobj, struct json_object *Jarray, char *replyMsg, size_t replyMsgSize)
{
	zcfgRet_t ret = ZCFG_SUCCESS;

	if (!method || !Jobj)
		return ZCFG_INTERNAL_ERROR;

	if (!strcmp(method, "GET")) {
		ret = zcfgFeDalOACSOperateResultGet(Jobj, Jarray, NULL);
	}

	return ret;
}
