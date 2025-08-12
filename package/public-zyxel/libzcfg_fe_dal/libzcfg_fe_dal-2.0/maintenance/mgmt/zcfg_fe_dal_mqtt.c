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
Path: Device.MQTT.Client.{i}.
typedef struct rdm_MqttClient_s {   // RDM_OID_MQTT_CLIENT
	char Alias[65];
	char Name[65];
	bool Enable;
	char Status[33];
	char ProtocolVersion[33];
	char BrokerAddress[257];
	uint32_t BrokerPort;
	char BindAddress[257];
	char BindInterfaceName[257];
	bool EnableEncryption;
	char TransportProtocol[33];
	bool CleanSession;
	bool CleanStart;
	bool WillEnable;
	uint32_t WillQoS;
	bool WillRetain;
	uint32_t KeepAliveTime;
	bool ForceReconnect;
	uint32_t SessionExpiryInterval;
	uint32_t ReceiveMaximum;
	uint32_t MaximumPacketSize;
	uint32_t TopicAliasMaximum;
	bool RequestResponseInfo;
	bool RequestProblemInfo;
	char AuthenticationMethod[257];
	char ClientID[24];
	uint32_t WillDelayInterval;
	uint32_t WillMessageExpiryInterval;
	char WillContentType[257];
	char WillResponseTopic[257];
	char WillTopic[257];
	char WillValue[257];
	char Username[257];
	char Password[257];
	uint32_t PublishMessageExpiryInterval;
	uint32_t MessageRetryTime;
	uint32_t ConnectRetryTime;
	uint32_t ConnectRetryIntervalMultiplier;
	uint32_t ConnectRetryMaxInterval;
	char ResponseInformation[257];
	uint32_t SubscriptionNumberOfEntries;
} rdm_MqttClient_t;
------------------------------------*/

dal_param_t DEV_MQTT_CLIENT_param[]={
	{"Index", 					dalType_int, 	0, 	0,	 	NULL,	NULL,	dal_Edit | dal_Delete},	
	{"Enable", 					dalType_boolean,0,	0,		NULL,	NULL,	dal_Add_ignore},
	{"Status", 					dalType_string,0,	0,		NULL,	NULL,	dalcmd_Forbid},
	{"BrokerAddress", 			dalType_string,	0,	0,		NULL,	NULL,	dal_Add_ignore},
	{"BrokerPort", 				dalType_int,	0,	0,		NULL,	NULL,	dal_Add_ignore},
	{"ClientID", 		        dalType_string,	0,	0,		NULL,	NULL,	dal_Add_ignore},
	{"Username", 				dalType_string,	0,	0,		NULL,	NULL,	dal_Add_ignore},
	{"Password", 				dalType_string,	0,	0,		NULL,	NULL,	dal_Add_ignore},
	{"TransportProtocol", 		dalType_string,	0,	0,		NULL,	NULL,	dalcmd_Forbid},
	{"ForceReconnect", 			dalType_boolean,0,	0,		NULL,	NULL,	dalcmd_Forbid},
	{NULL,						0,				0,	0,		NULL,	NULL,	0}
};

void zcfgFeDalShowMQTT(struct json_object *Jarray)
{
	int i, len = 0;
	struct json_object *obj = NULL;
	
	if(json_object_get_type(Jarray) != json_type_array){
		ZOS_PK_M("%s(): wrong Jobj format!\n",__FUNCTION__);
		return;
	}

	ZOS_PK_M("%-6s %-7s %-15s %-11s %-16s %-10s %-10s %-10s %-10s\n",
			"Index", "Enable", "BrokerAddress ", "BrokerPort", "TransportProto ", "ClientID ", "Username ", "Password ", "Status   ");
	ZOS_PK_M("%-6s %-7s %-15s %-11s %-16s %-10s %-10s %-10s %-10s\n",
			"=====", "======", "==============", "==========", "===============", "=========", "=========", "=========", "=========");

	len = json_object_array_length(Jarray);
	for(i=0;i<len;i++) {
		obj = json_object_array_get_idx(Jarray,i);
		if(obj) {
			ZOS_PK_M("%-6s %-7s %-15s %-11s %-16s %-10s %-10s %-10s %-10s\n",
			json_object_get_string(json_object_object_get(obj, "Index")),
			json_object_get_string(json_object_object_get(obj, "Enable")),
			json_object_get_string(json_object_object_get(obj, "BrokerAddress")),
			json_object_get_string(json_object_object_get(obj, "BrokerPort")),
			json_object_get_string(json_object_object_get(obj, "TransportProtocol")),
			json_object_get_string(json_object_object_get(obj, "ClientID")),
			json_object_get_string(json_object_object_get(obj, "Username")),
			((strlen(json_object_get_string(json_object_object_get(obj, "Password"))) > 0) ? "****":""),
			json_object_get_string(json_object_object_get(obj, "Status")));
		}
		obj = NULL;
	}
}

zcfgRet_t zcfgFeDalMQTT(const char *method, struct json_object *Jobj, struct json_object *Jarray, char *replyMsg){
	zcfgRet_t ret = ZCFG_SUCCESS;
	if(!strcmp(method, "PUT")) {
		ret = zcfgFeDalPureSet(Jobj, replyMsg, RDM_OID_MQTT_CLIENT, (dal_param_t *) &DEV_MQTT_CLIENT_param, true);
	}
	else if(!strcmp(method, "GET")) {
		ret = zcfgFeDalPureGet(Jarray, replyMsg, RDM_OID_MQTT_CLIENT, (dal_param_t *) &DEV_MQTT_CLIENT_param, true);
	}
	else if(!strcmp(method, "POST")) {
		ret = zcfgFeDalPureAdd(Jobj, replyMsg, RDM_OID_MQTT_CLIENT, 1);
	}
	else if(!strcmp(method, "DELETE")) {
		ret = zcfgFeDalPureDelete(Jobj, replyMsg, RDM_OID_MQTT_CLIENT);
	}
	return ret;
}
#endif
