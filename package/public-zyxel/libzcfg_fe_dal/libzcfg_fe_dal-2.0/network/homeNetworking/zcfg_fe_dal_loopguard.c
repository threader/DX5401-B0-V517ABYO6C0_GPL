#include <ctype.h>
#include <json/json.h>
//#include <json/json_object.h>
#include <time.h>

#include "zcfg_common.h"
#include "zcfg_fe_rdm_string.h"
#include "zcfg_fe_rdm_struct.h"
#include "zcfg_rdm_oid.h"
#include "zcfg_rdm_obj.h"
#include "zcfg_debug.h"
#include "zcfg_eid.h"
#include "zcfg_msg.h"
#include "zcfg_fe_dal_common.h"

dal_param_t LOOPGUARD_param[] = {
    {"loopGuard_Enable", dalType_boolean, 0, 0, NULL},
    {"loopGuard_Recovery_Time", dalType_int, 15, 300, NULL},
    {"loopGuard_Status", dalType_int, 0, 0, NULL, NULL, dal_ReadOnly},
    {NULL, 0, 0, 0, NULL},
};

void zcfgFeDalShowLoopGuard(struct json_object *Jarray){
   struct json_object *obj = NULL;
   if(json_object_get_type(Jarray) != json_type_array){
      printf("wrong Jobj format!\n");
      return;
   }

   obj = json_object_array_get_idx(Jarray, 0);
   printf("Loop Guard Info.\n");
   printf("LoopGuard: %d \n", json_object_get_boolean(json_object_object_get(obj, "loopGuard_Enable")));
   printf("LoopGuard Recovery Time: %lld \n", json_object_get_int(json_object_object_get(obj, "loopGuard_Recovery_Time")));
   printf("LoopGuard Status: 0x%llX \n", json_object_get_int(json_object_object_get(obj, "loopGuard_Status")));
}

/* zcfgFeDal_LoopGuard_GET()
 * Purpose: Getting the LoopGuard parameter from the database
 **/
zcfgRet_t zcfgFeDal_LoopGuard_GET(struct json_object *Jobj, struct json_object *Jarray, char *replyMsg){
   zcfgRet_t ret = ZCFG_SUCCESS;
   struct json_object *loopGuardObj = NULL, *paramJobj = NULL;
   objIndex_t loopguardIid = {0};


   IID_INIT(loopguardIid);
   if(ZCFG_SUCCESS == zcfgFeObjJsonGet(RDM_OID_ZY_LOOP_GUARD, &loopguardIid, &loopGuardObj)){
      paramJobj = json_object_new_object();
      if(json_object_object_get(loopGuardObj, "Enable")){
         json_object_object_add(paramJobj, "loopGuard_Enable", JSON_OBJ_COPY(json_object_object_get(loopGuardObj, "Enable")));
      }

      if(json_object_object_get(loopGuardObj, "RecoveryTime")){
         json_object_object_add(paramJobj, "loopGuard_Recovery_Time", JSON_OBJ_COPY(json_object_object_get(loopGuardObj, "RecoveryTime")));
      }

      if(json_object_object_get(loopGuardObj, "LoopStatus")){
         json_object_object_add(paramJobj, "loopGuard_Status", JSON_OBJ_COPY(json_object_object_get(loopGuardObj, "LoopStatus")));
      }
   }else{
      //printf("-- %s %d, zcfgFeObjJsonGetWithoutUpdate RDM_OID_ZY_LOOP_GUARD Fail.\n");
      return ZCFG_INTERNAL_ERROR;
   }

   json_object_array_add(Jarray, paramJobj);
   zcfgFeJsonObjFree(loopGuardObj);
   return ret;
}

/* zcfgFeDal_LoopGuard_Edit()
 * TODO:
 * 	1. Send the parameter value received from the webgui to the database so beloopguard could utilize
 * 
 **/
zcfgRet_t zcfgFeDal_LoopGuard_Edit(struct json_object *Jobj, char *replyMsg){
   zcfgRet_t ret = ZCFG_SUCCESS;
   struct json_object *loopGuardObj = NULL;
   objIndex_t loopguardIid = {0};
   int loopguard_recovery_time = 30;   // Default is 30 seconds,
   bool loopguard_enable = false;

   IID_INIT(loopguardIid);

   if((ret = zcfgFeObjJsonGet(RDM_OID_ZY_LOOP_GUARD, &loopguardIid, &loopGuardObj)) == ZCFG_SUCCESS){
      //printf("-- %s %d, Editing Loop Guard\n", __FUNCTION__, __LINE__);
      if(json_object_object_get(Jobj, "loopGuard_Enable")){
         loopguard_enable = json_object_get_boolean(json_object_object_get(Jobj, "loopGuard_Enable"));
         json_object_object_add(loopGuardObj, "Enable", json_object_new_boolean(loopguard_enable));
      }

      if(json_object_object_get(Jobj, "loopGuard_Recovery_Time")){
         loopguard_recovery_time = json_object_get_int(json_object_object_get(Jobj, "loopGuard_Recovery_Time"));
         // loopguard_recovery_time valid interval is within [15,300].
         if(loopguard_recovery_time < 15){
            json_object_object_add(loopGuardObj, "RecoveryTime", json_object_new_int(15));    
         }else if(loopguard_recovery_time > 300){
            json_object_object_add(loopGuardObj, "RecoveryTime", json_object_new_int(300));
         }else{
            json_object_object_add(loopGuardObj, "RecoveryTime", json_object_new_int(loopguard_recovery_time));
         }
      }

      ret = zcfgFeObjJsonSet(RDM_OID_ZY_LOOP_GUARD, &loopguardIid, loopGuardObj, NULL);
      zcfgFeJsonObjFree(loopGuardObj);
   }

   return ret;
}

zcfgRet_t zcfgFeDalLoopGuard(const char *method, struct json_object *Jobj, struct json_object *Jarray, char *replyMsg){
   zcfgRet_t ret = ZCFG_SUCCESS;

   if(!strcmp(method, "PUT")){
      ret = zcfgFeDal_LoopGuard_Edit(Jobj, replyMsg);
   }else if(!strcmp(method, "GET")){
      ret = zcfgFeDal_LoopGuard_GET(Jobj, Jarray, NULL);
   }else{
      printf("%s, Unknown method: %s\n", __FUNCTION__, method);
      //return ZCFG_INVALID_PARAM_VALUE;
   }
   return ret;
}
