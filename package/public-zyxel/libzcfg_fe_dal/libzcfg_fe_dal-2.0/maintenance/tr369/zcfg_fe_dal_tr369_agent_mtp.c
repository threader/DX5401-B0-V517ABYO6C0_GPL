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

/*------------------------------------
Path: Device.LocalAgent.MTP.i
typedef struct rdm_DevLocalAgentMtp_s {		// RDM_OID_DEV_LOCAL_AGENT_M_T_P
	char Alias[65];
	bool Enable;
	char Status[33];
	char Protocol[257];
	bool EnableMDNS;
} rdm_DevLocalAgentMtp_t;
------------------------------------*/

dal_param_t TR369_LOCAL_AGENT_MTP_param[] = {
	{"Index",		dalType_int,		0,	0,		NULL,	NULL,	dal_Edit | dal_Delete},
	{"Enable",		dalType_boolean,	0,	0,		NULL,	NULL,	dal_Add_ignore},
	{"Alias",		dalType_string,		0,	0,		NULL,	NULL,	dal_Add_ignore},
	{"Protocol",	dalType_string,		0,	0,		NULL,	NULL,	dal_Add_ignore},
	{NULL,			0,					0,	0,		NULL,	NULL,	0}
};

void zcfgFeDalShowTR369LocalAgentMtp(struct json_object *Jarray) {
	int i, len = 0;
	struct json_object *obj = NULL;

	if (json_object_get_type(Jarray) != json_type_array) {
		ZOS_PK_M("wrong Jobj format!\n");
		return;
	}

	ZOS_PK_M("%-6s %-7s %-13s %-10s\n", "Index", "Enable", "Alias       ", "Protocol ");
	ZOS_PK_M("%-6s %-7s %-13s %-10s\n", "=====", "======", "============", "=========");

	len = json_object_array_length(Jarray);
	for (i = 0; i < len; i++) {
		obj = json_object_array_get_idx(Jarray, i);
		ZOS_PK_M( "%-6s %-7s %-13s %-10s\n",
			json_object_get_string(json_object_object_get(obj, "Index")),
			json_object_get_string(json_object_object_get(obj, "Enable")),
			json_object_get_string(json_object_object_get(obj, "Alias")),
			json_object_get_string(json_object_object_get(obj, "Protocol")) );
	}
}

zcfgRet_t zcfgFeDalTR369LocalAgentMtp(const char *method, struct json_object *Jobj, struct json_object *Jarray, char *replyMsg)
{
	zcfgRet_t ret = ZCFG_SUCCESS;

	if (!strcmp(method, "PUT")) {
		ret = zcfgFeDalPureSet(Jobj, replyMsg, RDM_OID_DEV_LOCAL_AGENT_M_T_P, (dal_param_t *)&TR369_LOCAL_AGENT_MTP_param, true);
	}
	else if (!strcmp(method, "GET")) {
		ret = zcfgFeDalPureGet(Jarray, replyMsg, RDM_OID_DEV_LOCAL_AGENT_M_T_P, (dal_param_t *)&TR369_LOCAL_AGENT_MTP_param, true);
	}
	else if (!strcmp(method, "POST")) {
		ret = zcfgFeDalPureAdd(Jobj, replyMsg, RDM_OID_DEV_LOCAL_AGENT_M_T_P, 1);
	}
	else if (!strcmp(method, "DELETE")) {
		ret = zcfgFeDalPureDelete(Jobj, replyMsg, RDM_OID_DEV_LOCAL_AGENT_M_T_P);
	}

	return ret;
}


/*------------------------------------
Path: Device.LocalAgent.MTP.i.MQTT
typedef struct rdm_DevLocalAgentMTPMQTT_s {		// RDM_OID_DEV_LOCAL_AGENT_M_T_P_M_Q_T_T 
	char Reference[257];
	char ResponseTopicConfigured[257];
	char ResponseTopicDiscovered[257];
	uint32_t PublishQoS;
} rdm_DevLocalAgentMTPMQTT_t;
------------------------------------*/

dal_param_t TR369_LOCAL_AGENT_MTP_MQTT_param[] = {
	{"Index",					dalType_int,		0,	0,	NULL,	NULL,	dal_Edit | dal_Delete},
	{"Reference",				dalType_string,		0,	0,	NULL,	NULL,	dal_Add_ignore},
	{"ResponseTopicConfigured",	dalType_string,		0,	0,	NULL,	NULL,	dal_Add_ignore},
	{"ResponseTopicDiscovered",	dalType_string,		0,	0,	NULL,	NULL,	dal_ReadOnly},
	{"PublishQoS",				dalType_int,		0,	0,	NULL,	NULL,	dalcmd_Forbid},
	{NULL,						0,					0,	0,	NULL,	NULL,	0}
};

void zcfgFeDalShowTR369LocalAgentMtpMqtt(struct json_object *Jarray)
{
	struct json_object *obj = NULL;
	int i, len = 0;

	if (json_object_get_type(Jarray) != json_type_array) {
		ZOS_PK_M("%s(): wrong Jobj format!\n",__FUNCTION__);
		return;
	}

	ZOS_PK_M("%-6s %-32s %-30s %-10s\n", "Index", "Reference                     ", "ResponseTopicConfigured    ", "PublishQoS");
	ZOS_PK_M("%-6s %-32s %-30s %-10s\n", "=====", "==============================", "===========================", "==========");

	len = json_object_array_length(Jarray);
	for (i = 0; i < len; i++) {
		obj = json_object_array_get_idx(Jarray,i);
		if(obj) {
			ZOS_PK_M("%-6s %-32s %-30s %-10s\n",
				json_object_get_string(json_object_object_get(obj, "Index")),
				json_object_get_string(json_object_object_get(obj, "Reference")),
				json_object_get_string(json_object_object_get(obj, "ResponseTopicConfigured")),
				json_object_get_string(json_object_object_get(obj, "PublishQoS")) );
		}
		obj = NULL;
	}
}

zcfgRet_t zcfgFeDalTR369LocalAgentMtpMqtt(const char *method, struct json_object *Jobj, struct json_object *Jarray, char *replyMsg)
{
	zcfgRet_t ret = ZCFG_SUCCESS;
	if (!method || !Jobj)
		return ZCFG_INTERNAL_ERROR;

	if (!strcmp(method, "PUT")) {
		ret = zcfgFeDalPureSet(Jobj, replyMsg, RDM_OID_DEV_LOCAL_AGENT_M_T_P_M_Q_T_T, (dal_param_t *)&TR369_LOCAL_AGENT_MTP_MQTT_param, true);
	}
	else if (!strcmp(method, "GET")) {
		ret = zcfgFeDalPureGet(Jarray, replyMsg, RDM_OID_DEV_LOCAL_AGENT_M_T_P_M_Q_T_T, (dal_param_t *)&TR369_LOCAL_AGENT_MTP_MQTT_param, true);
	}
	else if (!strcmp(method, "POST")) {
		ret = zcfgFeDalPureAdd(Jobj, replyMsg, RDM_OID_DEV_LOCAL_AGENT_M_T_P_M_Q_T_T, 1);
	}
	else if (!strcmp(method, "DELETE")) {
		ret = zcfgFeDalPureDelete(Jobj, replyMsg, RDM_OID_DEV_LOCAL_AGENT_M_T_P_M_Q_T_T);
	}
	return ret;
}


/*------------------------------------
Path: Device.LocalAgent.MTP.i.STOMP
typedef struct rdm_DevLocalAgentMTPSTOMP_s {	// RDM_OID_DEV_LOCAL_AGENT_M_T_P_S_T_O_M_P
	char Reference[257];
	char Destination[257];
	char DestinationFromServer[257];
} rdm_DevLocalAgentMTPSTOMP_t;
------------------------------------*/
dal_param_t TR369_LOCAL_AGENT_MTP_STOMP_param[] = {
	{"Index",					dalType_int,		0,	0,	NULL,	NULL,	dal_Edit | dal_Delete},
	{"Reference",				dalType_string,		0,	0,	NULL,	NULL,	dal_Add_ignore},
	{"Destination",				dalType_string,		0,	0,	NULL,	NULL,	dal_Add_ignore},
	{"DestinationFromServer",	dalType_string,		0,	0,	NULL,	NULL,	dal_ReadOnly},
	{NULL,						0,					0,	0,	NULL,	NULL,	0}
};

void zcfgFeDalShowTR369LocalAgentMtpStomp(struct json_object *Jarray) {
	struct json_object *obj = NULL;
	int i, len = 0;

	if (json_object_get_type(Jarray) != json_type_array) {
		ZOS_PK_M("%s(): wrong Jobj format!\n",__FUNCTION__);
		return;
	}

	ZOS_PK_M("%-6s %-32s %-20s %-20s\n", "Index", "Reference                     ", "Destination          ", "DestinationFromServer");
	ZOS_PK_M("%-6s %-32s %-20s %-20s\n", "=====", "==============================", "=====================", "=====================");

	len = json_object_array_length(Jarray);
	for (i = 0; i < len; i++) {
		obj = json_object_array_get_idx(Jarray,i);
		if(obj) {
			ZOS_PK_M("%-6s %-32s %-20s %-20s\n",
				json_object_get_string(json_object_object_get(obj, "Index")),
				json_object_get_string(json_object_object_get(obj, "Reference")),
				json_object_get_string(json_object_object_get(obj, "Destination")),
				json_object_get_string(json_object_object_get(obj, "DestinationFromServer")) );
		}
		obj = NULL;
	}
}

zcfgRet_t zcfgFeDalTR369LocalAgentMtpStomp(const char *method, struct json_object *Jobj, struct json_object *Jarray, char *replyMsg) {
	zcfgRet_t ret = ZCFG_SUCCESS;

	if (!strcmp(method, "PUT")) {
		ret = zcfgFeDalPureSet(Jobj, replyMsg, RDM_OID_DEV_LOCAL_AGENT_M_T_P_S_T_O_M_P, (dal_param_t *)&TR369_LOCAL_AGENT_MTP_STOMP_param, true);
	}
	else if (!strcmp(method, "GET")) {
		ret = zcfgFeDalPureGet(Jarray, replyMsg, RDM_OID_DEV_LOCAL_AGENT_M_T_P_S_T_O_M_P, (dal_param_t *)&TR369_LOCAL_AGENT_MTP_STOMP_param, true);
	}
	else if (!strcmp(method, "POST")) {
		ret = zcfgFeDalPureAdd(Jobj, replyMsg, RDM_OID_DEV_LOCAL_AGENT_M_T_P_S_T_O_M_P, 1);
	}
	else if (!strcmp(method, "DELETE")) {
		ret = zcfgFeDalPureDelete(Jobj, replyMsg, RDM_OID_DEV_LOCAL_AGENT_M_T_P_S_T_O_M_P);
	}

	return ret;
}

/*------------------------------------
Path: Device.LocalAgent.MTP.i.WebSocket
typedef struct rdm_DevLocalAgentMTPWebSocket_s {	// RDM_OID_DEV_LOCAL_AGENT_M_T_P_WEB_SOCKET
	char Interfaces[257];
	uint32_t Port;
	char Path[257];
	bool EnableEncryption;
} rdm_DevLocalAgentMTPWebSocket_t;
------------------------------------*/
dal_param_t TR369_LOCAL_AGENT_MTP_WS_param[] = {
	{"Index",				dalType_int,		0,	0,	NULL,	NULL,	dal_Edit | dal_Delete},
	{"Interfaces",			dalType_string,		0,	0,	NULL,	NULL,	dalcmd_Forbid},
	{"Port",				dalType_int,		0,	0,	NULL,	NULL,	dal_Add_ignore},
	{"Path",				dalType_string,		0,	0,	NULL,	NULL,	dal_Add_ignore},
	{"EnableEncryption",	dalType_boolean,	0,	0,	NULL,	NULL,	dal_Add_ignore},
	{NULL,					0,					0,	0,	NULL,	NULL,	dal_Add_ignore}
};

void zcfgFeDalShowTR369LocalAgentMtpWS(struct json_object *Jarray) {
	struct json_object *obj = NULL;
	int i, len = 0;

	if (json_object_get_type(Jarray) != json_type_array) {
		ZOS_PK_M("%s(): wrong Jobj format!\n",__FUNCTION__);
		return;
	}

	ZOS_PK_M("%-6s %-8s %-20s %-16s %-16s\n", "Index", "Port   ", "Path               ", "Interfaces     ", "EnableEncryption");
	ZOS_PK_M("%-6s %-8s %-20s %-16s %-16s\n", "=====", "=======", "===================", "===============", "================");

	len = json_object_array_length(Jarray);
	for (i = 0; i < len; i++) {
		obj = json_object_array_get_idx(Jarray,i);
		if(obj) {
			ZOS_PK_M("%-6s %-8s %-20s %-16s %-16s\n",
				json_object_get_string(json_object_object_get(obj, "Index")),
				json_object_get_string(json_object_object_get(obj, "Port")),
				json_object_get_string(json_object_object_get(obj, "Path")),
				json_object_get_string(json_object_object_get(obj, "Interfaces")),
				json_object_get_string(json_object_object_get(obj, "EnableEncryption")) );
		}
		obj = NULL;
	}
}

zcfgRet_t zcfgFeDalTR369LocalAgentMtpWS(const char *method, struct json_object *Jobj, struct json_object *Jarray, char *replyMsg) {
	zcfgRet_t ret = ZCFG_SUCCESS;

	if (!strcmp(method, "PUT")) {
		ret = zcfgFeDalPureSet(Jobj, replyMsg, RDM_OID_DEV_LOCAL_AGENT_M_T_P_WEB_SOCKET, (dal_param_t *)&TR369_LOCAL_AGENT_MTP_WS_param, true);
	}
	else if (!strcmp(method, "GET")) {
		ret = zcfgFeDalPureGet(Jarray, replyMsg, RDM_OID_DEV_LOCAL_AGENT_M_T_P_WEB_SOCKET, (dal_param_t *)&TR369_LOCAL_AGENT_MTP_WS_param, true);
	}
	else if (!strcmp(method, "POST")) {
		ret = zcfgFeDalPureAdd(Jobj, replyMsg, RDM_OID_DEV_LOCAL_AGENT_M_T_P_WEB_SOCKET, 1);
	}
	else if (!strcmp(method, "DELETE")) {
		ret = zcfgFeDalPureDelete(Jobj, replyMsg, RDM_OID_DEV_LOCAL_AGENT_M_T_P_WEB_SOCKET);
	}

	return ret;
}
#endif
