#ifdef CONFIG_PACKAGE_memtester
#include <ctype.h>
#include <json/json.h>

#include <time.h>

#include "zcfg_common.h"
#include "zcfg_fe_rdm_string.h"
#include "zcfg_fe_rdm_struct.h"
#include "zcfg_rdm_oid.h"
#include "zcfg_rdm_obj.h"
#include "zcfg_debug.h"
#include "zos_api.h"

#include "zcfg_msg.h"
#include "zcfg_fe_dal_common.h"

#define MEMTESTER_WATCHDOG_PATH "/var/log/memtester_watchdog.log"

dal_param_t DDRBurnIn_param[] = {
	{"Enable", 			dalType_boolean, 	0,  0,  NULL, NULL, 0},
	{"GPIONum", 		dalType_int,		0,  0,  NULL, NULL, 0},
	{"MemorySize", 		dalType_int,		0,  0,  NULL, NULL, 0},
	{"Time", 			dalType_int,		0,  0,  NULL, NULL, 0},
	{"LogPath", 		dalType_string, 	0,  0,  NULL, NULL, 0},
	{"Status", 			dalType_string, 	0,  0,  NULL, NULL, 0},
	{"ResultStatus", 	dalType_int, 		0,  0,  NULL, NULL, 0},
	{"Number", 			dalType_int, 		0,  0,  NULL, NULL, 0},
	{NULL,				0,					0,	0,	NULL, NULL, 0}
};

zcfgRet_t zcfgFeDalDDRBurnInGet(struct json_object *Jobj, struct json_object *Jarray, char *replyMsg){
	zcfgRet_t ret = ZCFG_SUCCESS;
	struct json_object *DDRBurnInObj = NULL; //RDM_OID_DDR_BURN_IN
	struct json_object *pramJobj = NULL;
	objIndex_t DDRBurnInIid = {0};
	char LogPath[128] = {0};
	char sysCmd[128] = {0};

	IID_INIT(DDRBurnInIid);
	if(zcfgFeObjJsonGet(RDM_OID_DDR_BURN_IN, &DDRBurnInIid, &DDRBurnInObj) == ZCFG_SUCCESS){
		json_object_array_add(Jarray, JSON_OBJ_COPY(DDRBurnInObj));
		zos_snprintf(LogPath, sizeof(LogPath), json_object_get_string(json_object_object_get(DDRBurnInObj, "LogPath")));
		zcfgFeJsonObjFree(DDRBurnInObj);
	}

	ZOS_PK_M("[%s][%d]: WatchDogLogPath:%s\n Memtester watchdog log: \n",__FUNCTION__, __LINE__, MEMTESTER_WATCHDOG_PATH);
	zos_snprintf(sysCmd, sizeof(sysCmd), "cat %s", MEMTESTER_WATCHDOG_PATH);
	ZOS_SYSTEM_S(sysCmd);

	ZOS_PK_M("[%s][%d]: LogPath:%s\n Memtester log: \n",__FUNCTION__, __LINE__, LogPath);
	zos_snprintf(sysCmd, sizeof(sysCmd), "cat %s", LogPath);
	ZOS_SYSTEM_S(sysCmd);

	return ret;
}

void zcfgFeDalShowDDRBurnIN(struct json_object *Jarray){
	struct json_object *obj = NULL;
	int len = 0, i;
	if(json_object_get_type(Jarray) != json_type_array)
	{
		ZOS_PK_M("wrong Jobj format!\n");
		return;
	}
	len = json_object_array_length(Jarray);
	ZOS_PK_M("\n%-7s %-12s %-12s %-7s %-20s %-12s %-12s %-12s \n", "Enable", "GPIONum", "MemorySize", "Time", "LogPath", "Status", "ResultStatus", "Number");
	for(i=0;i<len;i++)
	{
		obj = json_object_array_get_idx(Jarray, i);
		ZOS_PK_M("%-7u %-12lu %-12lu %-7u %-20s %-12s %-12lu %-12lu \n",
			json_object_get_boolean(json_object_object_get(obj, "Enable")),
			json_object_get_int(json_object_object_get(obj, "GPIONum")),
			json_object_get_int(json_object_object_get(obj, "MemorySize")),
			json_object_get_int(json_object_object_get(obj, "Time")),
			json_object_get_string(json_object_object_get(obj, "LogPath")),
			json_object_get_string(json_object_object_get(obj, "Status")),
			json_object_get_int(json_object_object_get(obj, "ResultStatus")),
			json_object_get_int(json_object_object_get(obj, "Number")));
	}
}


zcfgRet_t zcfgFeDalDDRBurnIn(const char *method, struct json_object *Jobj, struct json_object *Jarray, char *replyMsg){
	zcfgRet_t ret = ZCFG_SUCCESS;

	if(!strcmp(method, "GET")) {
		ret = zcfgFeDalDDRBurnInGet(Jobj, Jarray, NULL);
	}
	else
		ZOS_PK_M("Unknown method:%s\n", method);

	return ret;
}
#endif