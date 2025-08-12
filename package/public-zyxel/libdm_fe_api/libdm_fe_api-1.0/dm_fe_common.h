#ifndef DM_FE_COMMON_H_
#define DM_FE_COMMON_H_

#define NUMBER_OF_ENTRIES_MAX 80

#include <stdbool.h>
#include <json-c/json.h>

#include "zcfg_msg.h"
#include "zcfg_rdm_oid.h"
#include "zcfg_fe_schema.h"
#include "zcfg_fe_rdm_string.h"
#include "zcfg_fe_rdm_access.h"
#include "zcmd_schema.h"

bool IsGetObjectALL(char *pObjPath);
bool IsObjectIndex(char *pObjPath);
bool IsObjectIndexPath(char *pObjPath);

extern int GetObjectUpperPath(char *pIn_obj_path,char *pOut_obj_path,int upper_cnt);
extern int GetObjectNumOfEntries(char *pObjPath);
extern int GetObjectNextPath(char *pObjPath,json_object *pjObj,int index,char *pOutObjPath );
extern int GetObjectName(json_object *pjObj,int index,char *pOutObjName );


extern int ParserRootPath(char *pInObjPath,char *pOutObjPath);
extern int ParserObjectPath(char *pInObjPath,char *pOutObjPath,char *pOutObjName,objIndex_t *pobjIndex);
extern int ParserObjectParamName(char *pInObjPath,char *pOutParamName);
extern int ParserAliasPath(char *pInObjPath,char *pOutObjPath);

extern int CopyObjectValue(json_object *pjSrcValue,json_object **pjDstValue);
extern int GetObjectParamAttr(char *pObjPath,char *pParamName);
extern bool SetCompareObjectValue(json_object *pjValue,char *pNewValue);


extern int ParserObjPathAndFilterRule(char *pInObjPath,char *pOutObjPath,char *pOutFilterRule);
extern int GetFilterParams(char *pInFilterRule,char *pOutFilterParams);
extern int GetFilterObjects(char *pInFilterRule,char *pOutFilterObjects);
extern int GetFilterRuleByObjName(char *pInFilterRule,char *pInObjName,char *pOutFilterRule);
extern bool IsFilterName(char *pInFilterRule,char *pInName);

#endif /* DM_FE_COMMON_H_ */
