#include <json/json.h>
#include <fcntl.h>

#include "zcfg_common.h"
#include "zcfg_fe_rdm_string.h"
#include "zcfg_fe_rdm_struct.h"
#include "zcfg_rdm_oid.h"
#include "zcfg_rdm_obj.h"
#include "zcfg_debug.h"
#include "zcfg_msg.h"
#include "zcfg_fe_dal_common.h"

/*------------------------------------
Path: DDevice.LocalAgent
typedef struct rdm_LocalAgent_s {   // RDM_OID_LOCAL_AGENT
	bool X_ZYXEL_Enable;
	char EndpointID[257];
	char SoftwareVersion[65];
	uint32_t UpTime;
	char SupportedProtocols[258];
	char SupportedFingerprintAlgorithms[258];
	char SupportedThresholdOperator[258];
	char AdvertisedDeviceSubtypes[258];
	uint32_t MaxSubscriptionChangeAdoptionTime;
	uint32_t MTPNumberOfEntries;
	char X_ZYXEL_ActiveBoundInterface[33];
	uint32_t SubscriptionNumberOfEntries;
	uint32_t RequestNumberOfEntries;
	uint32_t CertificateNumberOfEntries;
	uint32_t ControllerNumberOfEntries;
} rdm_LocalAgent_t;
------------------------------------*/

dal_param_t TR369_LOCAL_AGENT_param[] = {
	{"X_ZYXEL_Enable",	dalType_boolean,	0,	0,		NULL,	NULL,	0},
	{"EndpointID",		dalType_string,		0,	0,		NULL,	NULL,	dal_ReadOnly},
	{"X_ZYXEL_ActiveBoundInterface",	dalType_string,		0,	0,		NULL,	NULL,	dalcmd_Forbid},
	{"Enable_prototrace",	dalType_boolean,	0,	0,		NULL,	NULL,	0},
	{"Enable_debuglog",		dalType_boolean,	0,	0,		NULL,	NULL,	0},	//TODO: add it until logs are readable
	{NULL,			0,					0,	0,		NULL,	NULL,	0}
};

void zcfgFeDalShowTR369LocalAgent(struct json_object *Jarray)
{
	struct json_object *Jobj = NULL;
	const char *paraName;
	int n = 0;

	if (json_object_get_type(Jarray) != json_type_array) {
		ZOS_PK_M("%s(): Wrong Jobj format!\n", __FUNCTION__);
		return;
	}

	ZOS_PK_M("TR-369 Local Agent Basic Information:\n");
	ZOS_PK_M("==========================\n");

	Jobj = json_object_array_get_idx(Jarray, 0);
	paraName = (const char *)TR369_LOCAL_AGENT_param[(n++)].paraName;
	while (paraName) {
		const char *paraVal = NULL;
		if(strcmp(paraName,"Enable_prototrace") == 0) {
			if(access(USP_PROTOTRACE_MARK, F_OK) == 0) {
				paraVal = "true";
			}
			else {
				paraVal = "false";
			}
		}
		else if(strcmp(paraName,"Enable_debuglog") == 0) {
			if(access(USP_DEBUGLOG_MARK, F_OK) == 0) {
				paraVal = "true";
			}
			else {
				paraVal = "false";
			}
		}
		else {
			paraVal = json_object_get_string(json_object_object_get(Jobj, paraName));
		}

		ZOS_PK_M("%-45s %s\n", paraName, paraVal);
		paraName = (const char *)TR369_LOCAL_AGENT_param[(n++)].paraName;
	}
}

static void zcfgFeLocalAgentSet(struct json_object *paramObj)
{
	struct json_object *paramValue = NULL;
	FILE *fp;

	//Enable_prototrace
	paramValue = json_object_object_get(paramObj, "Enable_prototrace");
	if (paramValue) {
		if(json_object_get_boolean(paramValue)) {
			if(access(USP_PROTOTRACE_MARK, F_OK) != 0) {
				fp = NULL;
				fp  = fopen (USP_PROTOTRACE_MARK, "w");
				if (fp) {
					fclose (fp);
				}
			}
		}
		else {
			if(access(USP_PROTOTRACE_MARK, F_OK) == 0) {
				remove(USP_PROTOTRACE_MARK);
			}
		}
	}

	//Enable_prototrace
	paramValue = NULL;
	paramValue = json_object_object_get(paramObj, "Enable_debuglog");
	if (paramValue) {
		if(json_object_get_boolean(paramValue)) {
			if(access(USP_DEBUGLOG_MARK, F_OK) != 0) {
				fp = NULL;
				fp  = fopen (USP_DEBUGLOG_MARK, "w");
				if (fp) {
					fclose (fp);
				}
			}
		}
		else {
			if(access(USP_DEBUGLOG_MARK, F_OK) == 0) {
				remove(USP_DEBUGLOG_MARK);
			}
		}
	}

	return;
}

zcfgRet_t zcfgFeDalTR369LocalAgent(const char *method, struct json_object *Jobj, struct json_object *Jarray, char *replyMsg)
{
	zcfgRet_t ret = ZCFG_SUCCESS;

	if (!method || !Jobj)
		return ZCFG_INTERNAL_ERROR;

	if (!strcmp(method, "PUT")) {
		zcfgFeLocalAgentSet(Jobj);
		ret = zcfgFeDalPureSet(Jobj, replyMsg, RDM_OID_LOCAL_AGENT, (dal_param_t *)&TR369_LOCAL_AGENT_param, false, NULL);
	}
	else if (!strcmp(method, "GET")) {
		ret = zcfgFeDalPureGet(Jarray, replyMsg, RDM_OID_LOCAL_AGENT, (dal_param_t *)&TR369_LOCAL_AGENT_param, false);
	}

	return ret;
}
