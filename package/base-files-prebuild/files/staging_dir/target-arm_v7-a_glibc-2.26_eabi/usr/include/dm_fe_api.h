#ifndef _DM_FE_API_H
#define _DM_FE_API_H

#include <json-c/json.h>
#include "dm_fe_define.h"

extern int DMFeApiObjectSet(char *pObjPath,char *pParamValue,json_object **ppjResult);
extern int DMFeApiObjectGet(char *pObjPath,json_object **ppjOutValue);
extern int DMFeApiObjectAdd(char *pObjPath,char *pParamValue,json_object **ppjResult);
extern int DMFeApiObjectDelete(char *pObjPath,json_object **ppjResult);
extern int DMFeApiObjectCommand(char *pObjPath,char *pCommand,char *pParamValue,json_object **ppjResult);

extern json_object* DMFeApiObjectFind(json_object *pjObj,const char *pObjPath, ...);
extern int DMFeApiObjectUpdate(json_object *pjObj,char *pObjPath,char *pParamValue);

// DM Utility API
extern char* DMUtilApi_FindObjectPath(char *pObjPathList, char *pOutObjPath, char end_char);
extern int DMUtilApi_GetRespObjName(int index, char *pOutRespName);
extern bool DMUtilApi_ParserObjCmd(char *pObjPath, char *pOutObjPath,char *pOutCmdName);
extern bool DMUtilApi_IsObjCmdSupport(char *pObjPath, char *pCmdName);
#endif
