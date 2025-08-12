#ifdef CONFIG_ZCFG_BE_MODULE_RPORT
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

dal_param_t Rport_param[]={
{"Enable",			dalType_boolean,    0,  0,      NULL},
{"ServerAddress",   dalType_string,     0,  256,    NULL},
{"ServerPort",      dalType_int,        0,  65535,  NULL},
{"Username",		dalType_string,     0,  64,     NULL},
{"Password",		dalType_string,     0,  63,     NULL},
{"ClientId",        dalType_string,     0,  256,    NULL},
{"ClientName",      dalType_string,     0,  64,     NULL},
{"RemoteCommands",  dalType_boolean,    0,  0,      NULL},
{"RemoteScripts",   dalType_boolean,    0,  0,      NULL},
{"Monitoring",      dalType_boolean,    0,  0,      NULL},
{"FileReception",   dalType_boolean,    0,  0,      NULL},
{NULL,              0,                  0,  0,      NULL}
};


void zcfgFeDalShowRport(struct json_object *Jarray)
{
    int i, len = 0;
    struct json_object *obj;
	
    if (json_object_get_type(Jarray) != json_type_array) {
	    printf("wrong Jobj format!\n");
        return;
	}

    len = json_object_array_length(Jarray);
    for (i=0; i<len; i++) {
		obj = json_object_array_get_idx(Jarray, i);

		if (json_object_get_boolean(json_object_object_get(obj, "Enable")))
            printf("%-20s: Enabled\n", "Rport");
        else
            printf("%-20s: Disabled\n", "Rport");
		
        printf("%-20s: %s\n", "ServerAddress", json_object_get_string(json_object_object_get(obj, "ServerAddress")));
        printf("%-20s: %s\n", "ServerPort", json_object_get_string(json_object_object_get(obj, "ServerPort")));
        printf("%-20s: %s\n", "Username", json_object_get_string(json_object_object_get(obj, "Username")));
        printf("%-20s: %s\n", "Password", json_object_get_string(json_object_object_get(obj, "Password")));
        printf("%-20s: %s\n", "ClientId", json_object_get_string(json_object_object_get(obj, "ClientId")));
        printf("%-20s: %s\n", "ClientName", json_object_get_string(json_object_object_get(obj, "ClientName")));
        printf("%-20s: %s\n", "RemoteCommands", json_object_get_string(json_object_object_get(obj, "RemoteCommands")));
        printf("%-20s: %s\n", "RemoteScripts", json_object_get_string(json_object_object_get(obj, "RemoteScripts")));
        printf("%-20s: %s\n", "Monitoring", json_object_get_string(json_object_object_get(obj, "Monitoring")));
        printf("%-20s: %s\n", "FileReception", json_object_get_string(json_object_object_get(obj, "FileReception")));	
    }
    return;
}

zcfgRet_t zcfgFeDal_Rport_Edit(struct json_object *Jobj, char *replyMsg)
{
    struct json_object *rportObj = NULL;
    objIndex_t objIid = {0};
    bool enable = false;
    int port = 0;
    const char *str = NULL;
    zcfgRet_t ret = ZCFG_SUCCESS;

    IID_INIT(objIid);
    if (zcfgFeObjJsonGetWithoutUpdate(RDM_OID_ZY_RPORT, &objIid, &rportObj) != ZCFG_SUCCESS)
		return ZCFG_INTERNAL_ERROR;

    if (json_object_object_get(Jobj, "Enable")) {
        enable = json_object_get_boolean(json_object_object_get(Jobj, "Enable"));
        json_object_object_add(rportObj, "Enable", json_object_new_boolean(enable));
	}

    if (json_object_object_get(Jobj, "ServerAddress")) {
        str = json_object_get_string(json_object_object_get(Jobj, "ServerAddress"));
        json_object_object_add(rportObj, "ServerAddress", json_object_new_string(str));
    }
    
	if (json_object_object_get(Jobj, "ServerPort")) {
        port = json_object_get_int(json_object_object_get(Jobj, "ServerPort"));
        json_object_object_add(rportObj, "ServerPort", json_object_new_int(port));
    }

    if (json_object_object_get(Jobj, "Username")) {
        str = json_object_get_string(json_object_object_get(Jobj, "Username"));
        json_object_object_add(rportObj, "AuthName", json_object_new_string(str));
    }

    if (json_object_object_get(Jobj, "Password")) {
        str = json_object_get_string(json_object_object_get(Jobj, "Password"));
        json_object_object_add(rportObj, "Password", json_object_new_string(str));
    }
    
    if (json_object_object_get(Jobj, "ClientId")) {
        str = json_object_get_string(json_object_object_get(Jobj, "ClientId"));
        json_object_object_add(rportObj, "ClientId", json_object_new_string(str));
    }

    if (json_object_object_get(Jobj, "ClientName")) {
        str = json_object_get_string(json_object_object_get(Jobj, "ClientName"));
        json_object_object_add(rportObj, "ClientName", json_object_new_string(str));
    }

    if (json_object_object_get(Jobj, "RemoteCommands")) {
        enable = json_object_get_boolean(json_object_object_get(Jobj, "RemoteCommands"));
        json_object_object_add(rportObj, "RemoteCommands", json_object_new_boolean(enable));
    }

    if (json_object_object_get(Jobj, "RemoteScripts")) {
        enable = json_object_get_boolean(json_object_object_get(Jobj, "RemoteScripts"));
        json_object_object_add(rportObj, "RemoteScripts", json_object_new_boolean(enable));
    }

    if (json_object_object_get(Jobj, "Monitoring")) {
        enable = json_object_get_boolean(json_object_object_get(Jobj, "Monitoring"));
        json_object_object_add(rportObj, "Monitoring", json_object_new_boolean(enable));
    }

    if (json_object_object_get(Jobj, "FileReception")) {
        enable = json_object_get_boolean(json_object_object_get(Jobj, "FileReception"));
        json_object_object_add(rportObj, "FileReception", json_object_new_boolean(enable));
    }

    ret = zcfgFeObjJsonSet(RDM_OID_ZY_RPORT, &objIid, rportObj, NULL);	
    zcfgFeJsonObjFree(rportObj);
    return ret;
}

zcfgRet_t zcfgFeDal_Rport_Get(struct json_object *Jobj, struct json_object *Jarray, char *replyMsg)
{
    struct json_object *retObj = NULL;
    struct json_object *rportObj = NULL;
    objIndex_t objIid = {0};
	
    IID_INIT(objIid);
    if (zcfgFeObjJsonGetWithoutUpdate(RDM_OID_ZY_RPORT, &objIid, &rportObj) != ZCFG_SUCCESS)
        return ZCFG_INTERNAL_ERROR;

    retObj = json_object_new_object();
    json_object_object_add(retObj, "Enable", JSON_OBJ_COPY(json_object_object_get(rportObj, "Enable")));
    json_object_object_add(retObj, "ServerAddress", JSON_OBJ_COPY(json_object_object_get(rportObj, "ServerAddress")));
    json_object_object_add(retObj, "ServerPort", JSON_OBJ_COPY(json_object_object_get(rportObj, "ServerPort")));
    json_object_object_add(retObj, "Username", JSON_OBJ_COPY(json_object_object_get(rportObj, "AuthName")));
    json_object_object_add(retObj, "Password", JSON_OBJ_COPY(json_object_object_get(rportObj, "Password")));
    json_object_object_add(retObj, "ClientId", JSON_OBJ_COPY(json_object_object_get(rportObj, "ClientId")));
    json_object_object_add(retObj, "ClientName", JSON_OBJ_COPY(json_object_object_get(rportObj, "ClientName")));
    json_object_object_add(retObj, "RemoteCommands", JSON_OBJ_COPY(json_object_object_get(rportObj, "RemoteCommands")));
    json_object_object_add(retObj, "RemoteScripts", JSON_OBJ_COPY(json_object_object_get(rportObj, "RemoteScripts")));
    json_object_object_add(retObj, "Monitoring", JSON_OBJ_COPY(json_object_object_get(rportObj, "Monitoring")));
    json_object_object_add(retObj, "FileReception", JSON_OBJ_COPY(json_object_object_get(rportObj, "FileReception")));
    json_object_array_add(Jarray, retObj);

    zcfgFeJsonObjFree(rportObj);
    return ZCFG_SUCCESS;
}

zcfgRet_t zcfgFeDalRport(const char *method, struct json_object *Jobj, struct json_object *Jarray, char *replyMsg, size_t replyMsgSize)
{
    zcfgRet_t ret = ZCFG_SUCCESS;

    if (!strcmp(method, "PUT"))
	    ret = zcfgFeDal_Rport_Edit(Jobj, NULL);
	else if (!strcmp(method, "GET"))
		ret = zcfgFeDal_Rport_Get(Jobj, Jarray, NULL);
	else
	    printf("Unknown method:%s\n", method);

	return ret;
}
#endif
