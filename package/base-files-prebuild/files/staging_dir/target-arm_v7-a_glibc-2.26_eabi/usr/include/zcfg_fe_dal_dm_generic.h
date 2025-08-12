#ifndef _ZCFG_FE_DAL_DM_GENERIC_H
#define _ZCFG_FE_DAL_DM_GENERIC_H
#include "zcfg_common.h"
#include "dm_fe_api.h"

typedef zcfgRet_t (*Customized_Action_Function)(char *pObjPath, char *pObjName,struct json_object *pParams,struct json_object **pResult);

extern zcfgRet_t zcfgFeDalDMGenericAction(const char *method, struct json_object *Jobj, struct json_object *Jarray, char *replyMsg, size_t replyMsgSize);

extern zcfgRet_t zcfgFeDalDMGenericActionGet(struct json_object *Jobj, struct json_object *Jarray, char *replyMsg,Customized_Action_Function CustomizedAction);
extern zcfgRet_t zcfgFeDalDMGenericActionPut(struct json_object *Jobj, char *replyMsg,Customized_Action_Function CustomizedAction);
extern zcfgRet_t zcfgFeDalDMGenericActionPost(struct json_object *Jobj, char *replyMsg, size_t replyMsgSize ,Customized_Action_Function CustomizedAction);
extern zcfgRet_t zcfgFeDalDMGenericActionDelete(struct json_object *Jobj, char *replyMsg,Customized_Action_Function CustomizedAction);

#endif
