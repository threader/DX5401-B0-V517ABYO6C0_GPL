#if defined(ZYXEL_SUPPORT_ROVER_APP_VLan)
#include <json/json.h>

#include "zcfg_common.h"
#include "zcfg_rdm_oid.h"
#include "zcfg_rdm_obj.h"
#include "zcfg_debug.h"
#include "zcfg_fe_rdm_string.h"
#include "zcfg_fe_dal_common.h"


dal_param_t WIFI_VlanCfg_param[]=
{
	{"Enable",						dalType_boolean,	0,	0,	NULL,	NULL,	0},
	{"VLANID",						dalType_int,		0,	0,	NULL,	NULL,	0},
	{"Service",						dalType_string,		0,	0,	NULL,	NULL,	1},
	{"Binding",						dalType_string,		0,	0,	NULL,	NULL,	0},
	{NULL,					        0,					0,	0,	NULL,   NULL, 	0}
};

zcfgRet_t zcfgFeDalWifiAgentVlanCfgGet(struct json_object *Jobj, struct json_object *Jarray, char *replyMsg)
{
	zcfgRet_t ret = ZCFG_SUCCESS;
	objIndex_t objIid;
	struct json_object *vlanCfgObj = NULL;
	struct json_object *paramJobj = NULL;


	IID_INIT(objIid);
	while( zcfgFeObjJsonGetNextWithoutUpdate(RDM_OID_VLAN_CFG, &objIid, &vlanCfgObj) == ZCFG_SUCCESS )
	{
		paramJobj = json_object_new_object();
		json_object_object_add(paramJobj, "Index", json_object_new_int(objIid.idx[0]));
		json_object_object_add(paramJobj, "Enable", JSON_OBJ_COPY(json_object_object_get(vlanCfgObj, "Enable")));
		json_object_object_add(paramJobj, "VLANID", JSON_OBJ_COPY(json_object_object_get(vlanCfgObj, "VLANID")));
		json_object_object_add(paramJobj, "Service", JSON_OBJ_COPY(json_object_object_get(vlanCfgObj, "Service")));
		json_object_object_add(paramJobj, "Binding", JSON_OBJ_COPY(json_object_object_get(vlanCfgObj, "Binding")));
		json_object_array_add(Jarray, paramJobj);
		zcfgFeJsonObjFree(vlanCfgObj);
	}

	return ret;
}

zcfgRet_t zcfgFeDalWifiAgentVlanCfgEdit(struct json_object *Jobj, char *replyMsg)
{
	zcfgRet_t ret = ZCFG_SUCCESS;
	objIndex_t objIid;
	struct json_object *vlanCfgObj = NULL;
	struct json_object *enableObj = NULL;
	struct json_object *vlanIdObj = NULL;
	struct json_object *bindingObj = NULL;
	struct json_object *serviceObj = NULL;
	bool enableVal = false;
	int vlanIdVal = -1;
	char bindingVal[65] = {0};
	char serviceVal[32] = {0};

	if(enableObj = json_object_object_get(Jobj, "Enable"))
	{
		enableVal = json_object_get_boolean(enableObj);
	}

	if(vlanIdObj = json_object_object_get(Jobj, "VLANID"))
	{
		vlanIdVal = json_object_get_int(vlanIdObj);
	}

	if(bindingObj = json_object_object_get(Jobj, "Binding"))
	{
		strncpy(bindingVal, json_object_get_string(bindingObj), sizeof(bindingVal) - 1);
	}

	if(serviceObj = json_object_object_get(Jobj, "Service"))
	{
		strncpy(serviceVal, json_object_get_string(serviceObj), sizeof(serviceVal) - 1);
	}
	
	IID_INIT(objIid);
	while( zcfgFeObjJsonGetNextWithoutUpdate(RDM_OID_VLAN_CFG, &objIid, &vlanCfgObj) == ZCFG_SUCCESS )
	{
		char *tmpService = NULL;
		tmpService = json_object_get_string(json_object_object_get(vlanCfgObj, "Service"));
		if( 0 == strcmp(tmpService, serviceVal) )
		{
			if(enableObj)
				json_object_object_add(vlanCfgObj, "Enable", json_object_new_boolean(enableVal));
			if(vlanIdObj)
				json_object_object_add(vlanCfgObj, "VLANID", json_object_new_int(vlanIdVal));
			if(bindingObj)
				json_object_object_add(vlanCfgObj, "Binding", json_object_new_string(bindingVal));
	
			zcfgFeObjJsonBlockedSet(RDM_OID_VLAN_CFG, &objIid, vlanCfgObj, NULL);
			zcfgFeJsonObjFree(vlanCfgObj);
			break;
		}
		zcfgFeJsonObjFree(vlanCfgObj);
	}

	return ret;
}

void zcfgFeDalShowWifiVlanCfg(struct json_object *Jarray)
{
	struct json_object *obj = NULL, *obj_idx = NULL;
	int len = 0, i;
	if(json_object_get_type(Jarray) != json_type_array)
	{
		ZOS_PK_M("wrong Jobj format!\n");
		return;
	}
	len = json_object_array_length(Jarray);
	printf("%-7s %-7s %-7s %-20s %-20s \n", "Index", "Enable", "VLANID", "Service", "Binding");
	for(i=0;i<len;i++)
	{
		obj = json_object_array_get_idx(Jarray, i);
		printf("%-7u %-7u %-7u %-20s %-20s \n",
			json_object_get_int(json_object_object_get(obj, "Index")),
			json_object_get_boolean(json_object_object_get(obj, "Enable")),
			json_object_get_int(json_object_object_get(obj, "VLANID")),
			json_object_get_string(json_object_object_get(obj, "Service")),
			json_object_get_string(json_object_object_get(obj, "Binding")));
	}


}

zcfgRet_t zcfgFeDalWifiVlanCfg(const char *method, struct json_object *Jobj, struct json_object *Jarray, char *replyMsg)
{
	zcfgRet_t ret = ZCFG_SUCCESS;

	if(!method || !Jobj)
		return ZCFG_INTERNAL_ERROR;

	if(!strcmp(method, "PUT")) {
		ret = zcfgFeDalWifiAgentVlanCfgEdit(Jobj, NULL);
	}
	else if(!strcmp(method, "GET")) {
		ret = zcfgFeDalWifiAgentVlanCfgGet(Jobj, Jarray, NULL);
	}
	else
		printf("Unknown method:%s\n", method);

	return ret;
}
#endif
