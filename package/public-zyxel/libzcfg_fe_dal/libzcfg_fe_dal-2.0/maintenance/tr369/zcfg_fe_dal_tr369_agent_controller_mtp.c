#if 0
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

/* PureGet Funciton for those path with 2 {i} array object */
static zcfgRet_t zcfgFeDalPureGetWith2Level(struct json_object *Jarray, char *replyMsg, zcfg_offset_t parentOid, zcfg_offset_t childOid, dal_param_t *pParam)
{
	zcfgRet_t ret = ZCFG_SUCCESS;
	const char *paraName;
	int paraCount;
	struct json_object *paramJobj = NULL, *parentObjJobj = NULL, *childObjJobj = NULL;
	objIndex_t parentObjIid, childObjIid;
	int parentExistList[256] = {0}, currentParentIdx = 0, i = 0;
	int parentIdx = 0, index = 0;

	// check if the parent node exists
	IID_INIT(parentObjIid);
	while (zcfgFeObjJsonGetNextWithoutUpdate(parentOid, &parentObjIid, &parentObjJobj) == ZCFG_SUCCESS) {
		parentExistList[parentObjIid.idx[0] - 1] = 1;
		zcfgFeJsonObjFree(parentObjJobj);
	}

	IID_INIT(childObjIid);
	while(zcfgFeObjJsonGetNextWithoutUpdate(childOid, &childObjIid, &childObjJobj) == ZCFG_SUCCESS) {
		// The index displayed does not contain deleted nodes.
		// Get the correct parentIdx to be displayed.
		if (currentParentIdx < childObjIid.idx[0]) {
			for (i = currentParentIdx; i < childObjIid.idx[0]; i++) {
				if(parentExistList[i] != 0){
					parentIdx++;
				}
			}
			index = 1;
			currentParentIdx = childObjIid.idx[0];
		}

		paraCount = 0;
		paramJobj = json_object_new_object();
		paraName = (const char *)(pParam+(paraCount++))->paraName;
		while (paraName) {
			if (!strcmp(paraName, "Parent_Index")) {
				json_object_object_add(paramJobj, paraName, json_object_new_int(parentIdx));
			}
			else if (!strcmp(paraName, "Index")) {
				json_object_object_add(paramJobj, paraName, json_object_new_int(index));
			}
			else {
				json_object_object_add(paramJobj, paraName, JSON_OBJ_COPY(json_object_object_get(childObjJobj, paraName)));
			}
			paraName = (const char *)(pParam+(paraCount++))->paraName;
		}
		json_object_array_add(Jarray, paramJobj);
		zcfgFeJsonObjFree(childObjJobj);
		index++;
	}

	return ret;
}

/* PureDelete Funciton for those path with 2 {i} array object */
static zcfgRet_t zcfgFeDalPureDeleteWith2Level(struct json_object *Jobj, char *replyMsg, zcfg_offset_t parentOid, zcfg_offset_t childOid)
{
	zcfgRet_t ret = ZCFG_SUCCESS;
	objIndex_t objIid;
	int index = 0, parentIdx = 0;

	parentIdx = json_object_get_int(json_object_object_get(Jobj, "Parent_Index"));
	index = json_object_get_int(json_object_object_get(Jobj, "Index"));

	IID_INIT(objIid);
	//Get the actual index in level 1
	objIid.level = 1;
	ret = convertIndextoIid(parentIdx, &objIid, parentOid, NULL, NULL, replyMsg);
	if(ret != ZCFG_SUCCESS)
		return ret;

	//Get the actual index in level 2
	objIid.level = 2;
	ret = convertIndextoIid(index, &objIid, childOid, NULL, NULL, replyMsg);
	if(ret != ZCFG_SUCCESS)
		return ret;

	ret = zcfgFeObjJsonDel(childOid, &objIid, NULL);
	return ret;
}

/* PureSet Funciton for those path with 2 {i} array object */
static zcfgRet_t zcfgFeDalPureSetWith2Level(struct json_object *paramObj, char *replyMsg, zcfg_offset_t parentOid, zcfg_offset_t childOid, dal_param_t *pParam)
{
	zcfgRet_t ret = ZCFG_SUCCESS;
	const char *paraName;
	objIndex_t objIid;
	struct json_object *objJobj = NULL;
	int index = 0, parentIdx = 0;;
	int paramModified = 0, n = 0;

	IID_INIT(objIid);
	index = json_object_get_int(json_object_object_get(paramObj, "Index"));
	parentIdx = json_object_get_int(json_object_object_get(paramObj, "Parent_Index"));
	//Get the actual index in level 1
	objIid.level = 1;
	ret = convertIndextoIid(parentIdx, &objIid, parentOid, NULL, NULL, replyMsg);
	if(ret != ZCFG_SUCCESS)
		return ret;

	//Get the actual index in level 2
	objIid.level = 2;
	ret = convertIndextoIid(index, &objIid, childOid, NULL, NULL, replyMsg);
	if(ret != ZCFG_SUCCESS)
		return ret;

	if ((ret = zcfgFeObjJsonGet(childOid, &objIid, &objJobj)) != ZCFG_SUCCESS) {
		ZOS_PK_M("%s: Object retrieve fail(oid=%d)\n", __FUNCTION__, childOid);
		return ret;
	}

	paraName = (const char *)(pParam+(n++))->paraName;
	while (paraName) {
		struct json_object *paramValue = json_object_object_get(paramObj, paraName);
		if (!paramValue) {
			paraName = (const char *)(pParam+(n++))->paraName;
			continue;
		}
		else {
			json_object_object_add(objJobj, paraName, JSON_OBJ_COPY(paramValue));
			paramModified = 1;
		}
		paraName = (const char *)(pParam+(n++))->paraName;
	}

	if (paramModified) {
		if((ret = zcfgFeObjJsonSet(childOid, &objIid, objJobj, NULL)) != ZCFG_SUCCESS) {
			ZOS_PK_M("%s: Write object fail (oid = %d)\n", __FUNCTION__, childOid);
		}
	}
	zcfgFeJsonObjFree(objJobj);

	return ret;
}

/*------------------------------------
Path: Device.LocalAgent.Controller.{i}
typedef struct rdm_DevLocalAgentController_s {   // RDM_OID_DEV_LOCAL_AGENT_CONTROLLER 
	char Alias[65];
	char EndpointID[257];
	char ControllerCode[129];
	char ProvisioningCode[65];
	bool Enable;
	char AssignedRole[257];
	char InheritedRole[257];
	char Credential[257];
	uint32_t PeriodicNotifInterval;
	char PeriodicNotifTime[32];
	uint32_t USPNotifRetryMinimumWaitInterval;
	uint32_t USPNotifRetryIntervalMultiplier;
	uint32_t BootParameterNumberOfEntries;
	uint32_t MTPNumberOfEntries;
} rdm_DevLocalAgentController_t;
------------------------------------*/

dal_param_t TR369_LOCAL_AGENT_CONTROLLER_param[] = {
	{"Index", 		dalType_int, 		0,	0,		NULL,	NULL,	dal_Edit | dal_Delete},
	{"Enable", 		dalType_boolean,	0,	0,		NULL,	NULL,	dal_Add_ignore},
	{"Alias",		dalType_string,		0,	0,		NULL,	NULL,	dal_Add_ignore},
	{"EndpointID",	dalType_string,		0,	0,		NULL,	NULL,	dal_Add_ignore},
	{NULL,			0,					0,	0,		NULL,	NULL,	dal_Add_ignore}
};

void zcfgFeDalShowTR369LocalAgentController(struct json_object *Jarray) {
	int i, len = 0;
	struct json_object *obj = NULL;

	if (json_object_get_type(Jarray) != json_type_array) {
		ZOS_PK_M("wrong Jobj format!\n");
		return;
	}

	ZOS_PK_M("%-5s %-6s %-15s %-30s\n",
		"Index", "Enable", "Alias", "EndpointID");

	len = json_object_array_length(Jarray);
	for (i = 0; i < len; i++) {
		obj = json_object_array_get_idx(Jarray, i);

		ZOS_PK_M( "%-5s %-6s %-15s %-30s\n",
			json_object_get_string(json_object_object_get(obj, "Index")),
			json_object_get_string(json_object_object_get(obj, "Enable")),
			json_object_get_string(json_object_object_get(obj, "Alias")),
			json_object_get_string(json_object_object_get(obj, "EndpointID")) );
	}
}

zcfgRet_t zcfgFeDalTR369LocalAgentController(const char *method, struct json_object *Jobj, struct json_object *Jarray, char *replyMsg) {
	zcfgRet_t ret = ZCFG_SUCCESS;
	if (!strcmp(method, "PUT")) {
		ret = zcfgFeDalPureSet(Jobj, replyMsg, RDM_OID_DEV_LOCAL_AGENT_CONTROLLER, (dal_param_t *) &TR369_LOCAL_AGENT_CONTROLLER_param, true);
	}
	else if (!strcmp(method, "GET")) {
		ret = zcfgFeDalPureGet(Jarray, replyMsg, RDM_OID_DEV_LOCAL_AGENT_CONTROLLER, (dal_param_t *) &TR369_LOCAL_AGENT_CONTROLLER_param, true);
	}
	else if (!strcmp(method, "POST")) {
		ret = zcfgFeDalPureAdd(Jobj, replyMsg, RDM_OID_DEV_LOCAL_AGENT_CONTROLLER, 1);
	}
	else if (!strcmp(method, "DELETE")) {
		ret = zcfgFeDalPureDelete(Jobj, replyMsg, RDM_OID_DEV_LOCAL_AGENT_CONTROLLER);
	}
	return ret;
}

/*------------------------------------
Path: Device.LocalAgent.Controller.i.MTP.i
typedef struct rdm_LocalAgentControllerMTP_s {	// RDM_OID_LOCAL_AGENT_CONTROLLER_M_T_P
	char Alias[65];
	bool Enable;
	char Protocol[257];
} rdm_LocalAgentControllerMTP_t;
------------------------------------*/

dal_param_t TR369_LOCAL_AGENT_CONTROLLER_MTP_param[] = {
	{"Parent_Index",	dalType_int,		0,	0,		NULL,	NULL,	dal_Add | dal_Edit | dal_Delete},
	{"Index",			dalType_int,		0,	0,		NULL,	NULL,	dal_Edit | dal_Delete},
	{"Enable",			dalType_boolean,	0,	0,		NULL,	NULL,	dal_Add_ignore},
	{"Alias",			dalType_string,		0,	0,		NULL,	NULL,	dalcmd_Forbid},
	{"Protocol",		dalType_string,		0,	0,		NULL,	NULL,	dal_Add_ignore},
	{NULL,				0,					0,	0,		NULL,	NULL,	0}
};

void zcfgFeDalShowTR369LocalAgentControllerMtp(struct json_object *Jarray)
{
	int i, len = 0;
	struct json_object *obj = NULL;

	if (json_object_get_type(Jarray) != json_type_array) {
		ZOS_PK_M("wrong Jobj format!\n");
		return;
	}

	ZOS_PK_M("%-13s %-6s %-7s %-12s %-10s\n", "Parent_Index", "Index", "Enable", "Alias      ", "Protocol ");
	ZOS_PK_M("%-13s %-6s %-7s %-12s %-10s\n", "============", "=====", "======", "===========", "=========");

	len = json_object_array_length(Jarray);
	for (i = 0; i < len; i++) {
		obj = json_object_array_get_idx(Jarray, i);

		ZOS_PK_M( "%-13s %-6s %-7s %-12s %-10s\n",
			json_object_get_string(json_object_object_get(obj, "Parent_Index")),
			json_object_get_string(json_object_object_get(obj, "Index")),
			json_object_get_string(json_object_object_get(obj, "Enable")),
			json_object_get_string(json_object_object_get(obj, "Alias")),
			json_object_get_string(json_object_object_get(obj, "Protocol")) );
	}
}

zcfgRet_t zcfgFeDalTR369LocalAgentControllerMtp(const char *method, struct json_object *Jobj, struct json_object *Jarray, char *replyMsg) {
	zcfgRet_t ret = ZCFG_SUCCESS;
	if (!strcmp(method, "PUT")) {
		ret = zcfgFeDalPureSetWith2Level(Jobj, replyMsg, RDM_OID_DEV_LOCAL_AGENT_CONTROLLER, RDM_OID_LOCAL_AGENT_CONTROLLER_M_T_P, (dal_param_t *) &TR369_LOCAL_AGENT_CONTROLLER_MTP_param);
	}
	else if (!strcmp(method, "POST")) {
		ret = zcfgFeDalPureAdd(Jobj, replyMsg, RDM_OID_LOCAL_AGENT_CONTROLLER_M_T_P, 2);
	}
	else if (!strcmp(method, "DELETE")) {
		ret = zcfgFeDalPureDeleteWith2Level(Jobj, replyMsg, RDM_OID_DEV_LOCAL_AGENT_CONTROLLER, RDM_OID_LOCAL_AGENT_CONTROLLER_M_T_P);
	}
	else if (!strcmp(method, "GET")) {
		ret = zcfgFeDalPureGetWith2Level(Jarray, replyMsg, RDM_OID_DEV_LOCAL_AGENT_CONTROLLER, RDM_OID_LOCAL_AGENT_CONTROLLER_M_T_P, (dal_param_t *) &TR369_LOCAL_AGENT_CONTROLLER_MTP_param);
	}
	return ret;
}

/*------------------------------------
Path: Device.LocalAgent.Controller.i.MTP.i.MQTT
typedef struct rdm_LocalAgentControllerMTPMQTT_s {	// RDM_OID_LOCAL_AGENT_CONTROLLER_M_T_P_M_Q_T_T
    char Reference[257];
    char Topic[65536];
    bool PublishRetainResponse;
    bool PublishRetainNotify;
} rdm_LocalAgentControllerMTPMQTT_t;
------------------------------------*/
dal_param_t TR369_LOCAL_AGENT_CONTROLLER_MTP_MQTT_param[] = {
	{"Parent_Index",			dalType_int,		0,	0,	NULL,	NULL,	dal_Add | dal_Edit | dal_Delete},
	{"Index",					dalType_int,		0,	0,	NULL,	NULL,	dal_Edit | dal_Delete},
	{"Reference",				dalType_string,		0,	0,	NULL,	NULL,	dal_Add_ignore},
	{"Topic",					dalType_string,		0,	0,	NULL,	NULL,	dal_Add_ignore},
	{NULL,						0,					0,	0,	NULL,	NULL,	0}
};

void zcfgFeDalShowTR369LocalAgentControllerMtpMqtt(struct json_object *Jarray) {
	struct json_object *obj = NULL;
	int i, len = 0;

	if (json_object_get_type(Jarray) != json_type_array) {
		ZOS_PK_M("wrong Jobj format!\n");
		return;
	}

	ZOS_PK_M("%-14s %-6s %-32s %-30s\n", "Parent_Index", "Index", "Reference                     ", "Topic                      ");
	ZOS_PK_M("%-14s %-6s %-32s %-30s\n", "============", "=====", "==============================", "===========================");

	len = json_object_array_length(Jarray);

	for (i = 0; i < len; i++) {
		obj = json_object_array_get_idx(Jarray, i);
		if (obj) {
			ZOS_PK_M("%-14s %-6s %-32s %-30s\n",
				json_object_get_string(json_object_object_get(obj, "Parent_Index")),
				json_object_get_string(json_object_object_get(obj, "Index")),
				json_object_get_string(json_object_object_get(obj, "Reference")),
				json_object_get_string(json_object_object_get(obj, "Topic")) );
		}
		obj = NULL;
	}
}

zcfgRet_t zcfgFeDalTR369LocalAgentControllerMtpMqtt(const char *method, struct json_object *Jobj, struct json_object *Jarray, char *replyMsg)
{
	zcfgRet_t ret = ZCFG_SUCCESS;
	if (!strcmp(method, "PUT")) {
		ret = zcfgFeDalPureSetWith2Level(Jobj, replyMsg, RDM_OID_DEV_LOCAL_AGENT_CONTROLLER, RDM_OID_LOCAL_AGENT_CONTROLLER_M_T_P_M_Q_T_T, (dal_param_t *) &TR369_LOCAL_AGENT_CONTROLLER_MTP_MQTT_param);
	}
	else if (!strcmp(method, "GET")) {
		ret = zcfgFeDalPureGetWith2Level(Jarray, replyMsg, RDM_OID_DEV_LOCAL_AGENT_CONTROLLER, RDM_OID_LOCAL_AGENT_CONTROLLER_M_T_P_M_Q_T_T, (dal_param_t *) &TR369_LOCAL_AGENT_CONTROLLER_MTP_MQTT_param);
	}
	return ret;
}

/*------------------------------------
Path: Device.LocalAgent.Controller.i.MTP.i.STOMP
typedef struct rdm_LocalAgentControllerMTPSTOMP_s {		// RDM_OID_LOCAL_AGENT_CONTROLLER_M_T_P_S_T_O_M_P
	char Reference[257];
	char Destination[257];
} rdm_LocalAgentControllerMTPSTOMP_t;
------------------------------------*/

dal_param_t TR369_LOCAL_AGENT_CONTROLLER_MTP_STOMP_param[] = {
	{"Parent_Index",			dalType_int,		0,	0,	NULL,	NULL,	dal_Add | dal_Edit | dal_Delete},
	{"Index",					dalType_int,		0,	0,	NULL,	NULL,	dal_Edit | dal_Delete},
	{"Reference",				dalType_string,		0,	0,	NULL,	NULL,	dal_Add_ignore},
	{"Destination",				dalType_string,		0,	0,	NULL,	NULL,	dal_Add_ignore},
	{NULL,						0,					0,	0,	NULL,	NULL,	0}
};

void zcfgFeDalShowTR369LocalAgentControllerMtpStomp(struct json_object *Jarray)
{
	struct json_object *obj = NULL;
	int i, len = 0;

	if (json_object_get_type(Jarray) != json_type_array) {
		ZOS_PK_M("%s(): wrong Jobj format!\n",__FUNCTION__);
		return;
	}

	ZOS_PK_M("%-14s %-6s %-32s %-20s\n", "Parent_Index", "Index", "Reference                     ", "Destination          ");
	ZOS_PK_M("%-14s %-6s %-32s %-20s\n", "============", "=====", "==============================", "=====================");

	len = json_object_array_length(Jarray);
	for (i = 0; i < len; i++) {
		obj = json_object_array_get_idx(Jarray,i);
		if(obj) {
			ZOS_PK_M("%-14s %-6s %-32s %-20s\n",
				json_object_get_string(json_object_object_get(obj, "Parent_Index")),
				json_object_get_string(json_object_object_get(obj, "Index")),
				json_object_get_string(json_object_object_get(obj, "Reference")),
				json_object_get_string(json_object_object_get(obj, "Destination")) );
		}
		obj = NULL;
	}
}

zcfgRet_t zcfgFeDalTR369LocalAgentControllerMtpStomp(const char *method, struct json_object *Jobj, struct json_object *Jarray, char *replyMsg)
{
	zcfgRet_t ret = ZCFG_SUCCESS;
	if (!strcmp(method, "PUT")) {
		ret = zcfgFeDalPureSetWith2Level(Jobj, replyMsg, RDM_OID_DEV_LOCAL_AGENT_CONTROLLER, RDM_OID_LOCAL_AGENT_CONTROLLER_M_T_P_S_T_O_M_P, (dal_param_t *) &TR369_LOCAL_AGENT_CONTROLLER_MTP_STOMP_param);
	}
	else if (!strcmp(method, "GET")) {
		ret = zcfgFeDalPureGetWith2Level(Jarray, replyMsg, RDM_OID_DEV_LOCAL_AGENT_CONTROLLER, RDM_OID_LOCAL_AGENT_CONTROLLER_M_T_P_S_T_O_M_P, (dal_param_t *) &TR369_LOCAL_AGENT_CONTROLLER_MTP_STOMP_param);
	}
	return ret;
}

/*------------------------------------
Path: Device.LocalAgent.Controller.i.MTP.i.WebSocket
typedef struct rdm_LocalAgentControllerMTPWebSocket_s {		// RDM_OID_LOCAL_AGENT_CONTROLLER_M_T_P_WEB_SOCKET
	char Host[257];
	uint32_t Port;
	char Path[257];
	bool EnableEncryption;
	uint32_t KeepAliveInterval;
	uint32_t CurrentRetryCount;
	uint32_t SessionRetryMinimumWaitInterval;
	uint32_t SessionRetryIntervalMultiplier;
} rdm_LocalAgentControllerMTPWebSocket_t;
------------------------------------*/
dal_param_t TR369_LOCAL_AGENT_CONTROLLER_MTP_WS_param[] = {
	{"Parent_Index",		dalType_int,		0,	0,	NULL,	NULL,	dal_Add | dal_Edit | dal_Delete},
	{"Index",				dalType_int,		0,	0,	NULL,	NULL,	dal_Edit | dal_Delete},
	{"Host",				dalType_string,		0,	0,	NULL,	NULL,	dal_Add_ignore},
	{"Port",				dalType_int,		0,	0,	NULL,	NULL,	dal_Add_ignore},
	{"Path",				dalType_string,		0,	0,	NULL,	NULL,	dal_Add_ignore},
	{"EnableEncryption",	dalType_boolean,	0,	0,	NULL,	NULL,	dal_Add_ignore},
	{NULL,					0,					0,	0,	NULL,	NULL,	0}
};

void zcfgFeDalShowTR369LocalAgentControllerMtpWS(struct json_object *Jarray)
{
	struct json_object *obj = NULL;
	int i, len = 0;

	if (json_object_get_type(Jarray) != json_type_array) {
		ZOS_PK_M("%s(): wrong Jobj format!\n",__FUNCTION__);
		return;
	}

	ZOS_PK_M("%-14s %-6s %-16s %-8s %-20s %-16s\n", "Parent_Index", "Index", "Host           ", "Port   ", "Path               ", "EnableEncryption");
	ZOS_PK_M("%-14s %-6s %-16s %-8s %-20s %-16s\n", "============", "=====", "===============", "=======", "===================", "================");

	len = json_object_array_length(Jarray);
	for (i = 0; i < len; i++) {
		obj = json_object_array_get_idx(Jarray,i);
		if(obj) {
			ZOS_PK_M("%-14s %-6s %-16s %-8s %-20s %-16s\n",
				json_object_get_string(json_object_object_get(obj, "Parent_Index")),
				json_object_get_string(json_object_object_get(obj, "Index")),
				json_object_get_string(json_object_object_get(obj, "Host")),
				json_object_get_string(json_object_object_get(obj, "Port")),
				json_object_get_string(json_object_object_get(obj, "Path")),
				json_object_get_string(json_object_object_get(obj, "EnableEncryption")) );
		}
		obj = NULL;
	}
}

zcfgRet_t zcfgFeDalTR369LocalAgentControllerMtpWS(const char *method, struct json_object *Jobj, struct json_object *Jarray, char *replyMsg)
{
	zcfgRet_t ret = ZCFG_SUCCESS;
	if (!strcmp(method, "PUT")) {
		ret = zcfgFeDalPureSetWith2Level(Jobj, replyMsg, RDM_OID_DEV_LOCAL_AGENT_CONTROLLER, RDM_OID_LOCAL_AGENT_CONTROLLER_M_T_P_WEB_SOCKET, (dal_param_t *) &TR369_LOCAL_AGENT_CONTROLLER_MTP_WS_param);
	}
	else if (!strcmp(method, "GET")) {
		ret = zcfgFeDalPureGetWith2Level(Jarray, replyMsg, RDM_OID_DEV_LOCAL_AGENT_CONTROLLER, RDM_OID_LOCAL_AGENT_CONTROLLER_M_T_P_WEB_SOCKET, (dal_param_t *) &TR369_LOCAL_AGENT_CONTROLLER_MTP_WS_param);
	}
	return ret;
}
#endif
