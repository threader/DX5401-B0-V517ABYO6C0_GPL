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
typedef struct rdm_Stomp_s {   // RDM_OID_STOMP
	uint32_t ConnectionNumberOfEntries;
} rdm_Stomp_t;
Path: Device.STOMP.Connection.{i}
typedef struct rdm_StompConnection_s {   // RDM_OID_STOMP_CONNECTION
	char Alias[65];
	bool Enable;
	char Status[33];
	char LastChangeDate[32];
	char Host[257];
	uint32_t Port;
	char Username[257];
	char Password[257];
	char VirtualHost[257];
	bool EnableHeartbeats;
	uint32_t OutgoingHeartbeat;
	uint32_t IncomingHeartbeat;
	uint32_t ServerRetryInitialInterval;
	uint32_t ServerRetryIntervalMultiplier;
	uint32_t ServerRetryMaxInterval;
	bool EnableEncryption;
} rdm_StompConnection_t;
------------------------------------*/


dal_param_t DEV_STOMP_CONNECT_param[]={
	{"Index",							dalType_int, 	0, 	0,	 	NULL,	NULL,	dal_Edit | dal_Delete},	
	{"Enable",							dalType_boolean,0,	0,		NULL,	NULL,	dal_Add_ignore},
	//{"Status",							dalType_string,	0,	0,		NULL,	NULL,	dal_ReadOnly},	//Not support Status yet!
	{"Host",							dalType_string,	0,	0,		NULL,	NULL,	dal_Add_ignore},
	{"Port",							dalType_int,	0,	0,		NULL,	NULL,	dal_Add_ignore},
	{"VirtualHost",						dalType_string,	0,	0,		NULL,	NULL,	dal_Add_ignore},
	{"Username",						dalType_string,	0,	0,		NULL,	NULL,	dal_Add_ignore},
	{"Password",						dalType_string,	0,	0,		NULL,	NULL,	dal_Add_ignore},
	{"EnableHeartbeats",				dalType_boolean,0,	0,		NULL,	NULL,	dal_Add_ignore},
	{"EnableEncryption",				dalType_boolean,0,	0,		NULL,	NULL,	dal_Add_ignore},
	{NULL,								0,				0,	0,		NULL,	NULL,	0}
};

void zcfgFeDalShowSTOMP(struct json_object *Jarray) {
	int i, len = 0;
	struct json_object *obj = NULL;

	if (json_object_get_type(Jarray) != json_type_array) {
		ZOS_PK_M("%s(): wrong Jobj format!\n",__FUNCTION__);
		return;
	}

	ZOS_PK_M("%-6s %-7s %-25s %-10s %-12s %-10s %-10s %-17s %-17s\n",
		"Index", "Enable", "Host                    ", "Port     ", "VirtualHost", "Username ", "Password ", "EnableHeartbeats", "EnableEncryption");
	ZOS_PK_M("%-6s %-7s %-25s %-10s %-12s %-10s %-10s %-17s %-17s\n",
		"=====", "======", "========================", "=========", "===========", "=========", "=========", "================", "================");

	len = json_object_array_length(Jarray);
	for (i = 0; i < len; i++) {
		obj = json_object_array_get_idx(Jarray, i);
		if(obj) {
			ZOS_PK_M( "%-6s %-7s %-25s %-10s %-12s %-10s %-10s %-17s %-17s\n",
				json_object_get_string(json_object_object_get(obj, "Index")),
				json_object_get_string(json_object_object_get(obj, "Enable")),
				json_object_get_string(json_object_object_get(obj, "Host")),
				json_object_get_string(json_object_object_get(obj, "Port")),
				json_object_get_string(json_object_object_get(obj, "VirtualHost")),
				json_object_get_string(json_object_object_get(obj, "Username")),
				((strlen(json_object_get_string(json_object_object_get(obj, "Password"))) > 0) ? "****":""),
				json_object_get_string(json_object_object_get(obj, "EnableHeartbeats")),
				json_object_get_string(json_object_object_get(obj, "EnableEncryption")) );
		}
		obj = NULL;
	}
}

zcfgRet_t zcfgFeDalSTOMP(const char *method, struct json_object *Jobj, struct json_object *Jarray, char *replyMsg)
{
	zcfgRet_t ret = ZCFG_SUCCESS;

	if (!method || !Jobj)
		return ZCFG_INTERNAL_ERROR;

	if (!strcmp(method, "PUT")) {
		ret = zcfgFeDalPureSet(Jobj, replyMsg, RDM_OID_STOMP_CONNECTION, (dal_param_t *) &DEV_STOMP_CONNECT_param, true);
	}
	else if (!strcmp(method, "GET")) {
		ret = zcfgFeDalPureGet(Jarray, replyMsg, RDM_OID_STOMP_CONNECTION, (dal_param_t *) &DEV_STOMP_CONNECT_param, true);
	}
	else if (!strcmp(method, "POST")) {
		ret = zcfgFeDalPureAdd(Jobj, replyMsg, RDM_OID_STOMP_CONNECTION, 1);
	}
	else if (!strcmp(method, "DELETE")) {
		ret = zcfgFeDalPureDelete(Jobj, replyMsg, RDM_OID_STOMP_CONNECTION);
	}

	return ret;
}
#endif
