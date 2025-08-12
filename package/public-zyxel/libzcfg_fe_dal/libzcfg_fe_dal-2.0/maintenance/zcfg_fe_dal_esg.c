#include <json/json.h>

#include "zcfg_common.h"
#include "zcfg_rdm_oid.h"
#include "zcfg_rdm_obj.h"
#include "zcfg_debug.h"
#include "zcfg_fe_rdm_string.h"
#include "zcfg_fe_dal_common.h"

#ifdef CONFIG_ZCFG_BE_MODULE_ZYXEL_ESG
dal_param_t ESG_SETTING_param[] =
{
	{"ESGEnable",		dalType_boolean,	0,	0,	NULL, 	NULL, 		0}
};

void zcfgFeDalShowESG(struct json_object *Jarray){
	struct json_object *obj;
	if(json_object_get_type(Jarray) != json_type_array){
		ZOS_PK_M("wrong Jobj format!\n");
		return;
	}
	obj = json_object_array_get_idx(Jarray, 0);
	ZOS_PK_M("%-20s %-10s \n", "ESG Setup:", json_object_get_string(json_object_object_get(obj, "ESGEnable")));
}

zcfgRet_t zcfgFeDalESGGet(struct json_object *Jobj, struct json_object *Jarray, char *replyMsg){

	zcfgRet_t ret = ZCFG_SUCCESS;
	objIndex_t esgIid={0};
	struct json_object *esgObj = NULL;
	struct json_object *pramJobj = NULL;

	IID_INIT(esgIid);
	if(zcfgFeObjJsonGet(RDM_OID_ESG_SETTING, &esgIid, &esgObj) != ZCFG_SUCCESS){
		return ret;
	}

	pramJobj = json_object_new_object();
	json_object_object_add(pramJobj, "ESGEnable", JSON_OBJ_COPY(json_object_object_get(esgObj, "Enable")));

	json_object_array_add(Jarray, pramJobj);

	zcfgFeJsonObjFree(esgObj);

	return ret;
}

zcfgRet_t zcfgFeDalESGEdit(struct json_object *Jobj, char *replyMsg)
{
	zcfgRet_t ret = ZCFG_SUCCESS;

	int ESGEnable = false, ESGEnable_ori = false;



	ESGEnable = json_object_get_int(json_object_object_get(Jobj, "ESGEnable"));

	struct json_object *ESGObj = NULL;
	objIndex_t ESGIid;

	IID_INIT(ESGIid);
	if(zcfgFeObjJsonGet(RDM_OID_ESG_SETTING, &ESGIid, &ESGObj) == ZCFG_SUCCESS){
		ESGEnable_ori = json_object_get_int(json_object_object_get(ESGObj, "Enable"));

		if(!strcmp(json_object_get_string(json_object_object_get(Jobj, "cmdtype")), "GUI")){
			if(ESGEnable != ESGEnable_ori )
			{
				json_object_object_add(ESGObj, "Enable", json_object_new_boolean(ESGEnable));
				zcfgFeObjJsonBlockedSet(RDM_OID_ESG_SETTING, &ESGIid, ESGObj, NULL);
			}
		}else if(!strcmp(json_object_get_string(json_object_object_get(Jobj, "cmdtype")), "CLI")){
				json_object_object_add(ESGObj, "Enable", json_object_new_boolean(ESGEnable));
				zcfgFeObjJsonBlockedSet(RDM_OID_ESG_SETTING, &ESGIid, ESGObj, NULL);
		}
		zcfgFeJsonObjFree(ESGObj);
	}
	return ret;
}

zcfgRet_t zcfgFeDalESG(const char *method, struct json_object *Jobj, struct json_object *Jarray, char *replyMsg)
{
	zcfgRet_t ret = ZCFG_SUCCESS;
	if(!method || !Jobj){
		return ZCFG_INTERNAL_ERROR;
	}

	if(!strcmp(method, "GET"))
		ret = zcfgFeDalESGGet(Jobj, Jarray, replyMsg);
	else if(!strcmp(method, "PUT"))
		ret = zcfgFeDalESGEdit(Jobj, NULL);
	else
		ZOS_PK_M("Unknown method:%s\n", method);

	return ret;
}
#endif
