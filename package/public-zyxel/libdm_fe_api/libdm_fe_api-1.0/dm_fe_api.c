#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <unistd.h>

#include "dm_fe_common.h"
#include "dm_fe_api.h"
#include "zos_api.h"

typedef enum {
  OUTPUT_RESULT_OBJECT,
  OUTPUT_RESULT_ARRARY,
  OUTPUT_RESULT_PARAMETER,
} OUTPUT_RESULT_TYPE;


void OutputObjectResult(json_object *pjObjResult,char *pObjPath,char *pParamName,struct json_object *pjValue,OUTPUT_RESULT_TYPE type){
	int ObjectType;
	struct json_object *pjNewValue = NULL;
	if(pjObjResult != NULL && pjValue != NULL){
		ObjectType = json_object_get_type(pjObjResult);
		 if(type == OUTPUT_RESULT_PARAMETER){
				CopyObjectValue(pjValue,&pjNewValue);
				json_object_object_add(pjObjResult,pParamName,pjNewValue);
		 }else if(type == OUTPUT_RESULT_OBJECT){
				 json_object_object_add(pjObjResult,pParamName,pjValue);
		 }else if(type == OUTPUT_RESULT_ARRARY){
			 if(ObjectType == json_type_array){
				json_object_array_add(pjObjResult,pjValue);
			 }else{
				 json_object_object_add(pjObjResult,pParamName,pjValue);
			 }
		 }
	}
}
char* DMUtilApi_FindObjectPath(char *pObjPathList, char *pOutObjPath, char end_char){
	char *pstart_pos = pObjPathList;
	char *pend_pos;
	int len = 0;
	if(strlen(pObjPathList) > 0){
		pend_pos = strchr(pObjPathList, end_char);
		if(pend_pos != NULL){
			len = pend_pos-pstart_pos;
		}else{
			len = strlen(pObjPathList);
		}
		if(len > 0 && len < DM_OBJ_PATH_FILTER_RULE_MAX){
			if(pend_pos != NULL){
				strncpy(pOutObjPath,pObjPathList,len);
				pOutObjPath[len] = '\0';
				return pObjPathList+len+1;
			}else{
				strncpy(pOutObjPath,pObjPathList,len);
				pOutObjPath[len] = '\0';
				return pObjPathList+len;
			}
		}
	}
	return NULL;
}
int DMUtilApi_GetRespObjName(int index, char *pOutRespName){
	int err = ZCFG_SUCCESS;
	if(pOutRespName != NULL){
		 snprintf(pOutRespName,DM_OBJ_NAME_MAX,"Result%d",index);
	}else{
		err = ZCFG_INTERNAL_ERROR;
	}
    return err;
}
bool DMUtilApi_ParserObjCmd(char *pObjPath, char *pOutObjPath,char *pOutCmdName){
	bool ret = false;
	char ObjPath[DM_OBJ_PATH_MAX] ={0};
	char *pObjName_S,*pObjName_E;
	if(pOutObjPath != NULL && pOutCmdName != NULL){
		if(ParserObjPathAndFilterRule(pObjPath,ObjPath,NULL) == ZCFG_SUCCESS){
			pObjName_S = strrchr(ObjPath, '.');
			if(pObjName_S != NULL){
				*pObjName_S = '\0';
				pObjName_S++;
				pObjName_E = strstr(pObjName_S, "()");
				if(pObjName_E != NULL){
					strncpy(pOutCmdName,pObjName_S,pObjName_E-pObjName_S);
					snprintf(pOutObjPath,DM_OBJ_PATH_MAX,"%s",ObjPath);
					ret = true;
				}
			}
		}
	}
    return ret;
}

bool DMUtilApi_IsObjCmdSupport(char *pObjPath, char *pCmdName){
   return false;
}

int GetNextDMObjectValue(char *pObjPath,char *pObjFilterRule,bool IsGetAll,json_object **pjNextResultObj){
	int err = ZCFG_SUCCESS;
	char sub_obj_path_next[384] = {0};
	char sub_obj_path[DM_OBJ_PATH_MAX] = {0};
	char get_obj_path[DM_OBJ_PATH_MAX] ={0};
	char param_name[DM_OBJ_PARAM_NAME_MAX]={0};
	struct json_object *pjResultObj = NULL;
	struct json_object *pjSubResultObj = NULL,*pjSubNextResultObj = NULL;
	ParserRootPath(pObjPath,get_obj_path);
	int oid = 0;
	objIndex_t objIid;
	IID_INIT(objIid);
	char obj_path[DM_OBJ_PATH_MAX] ={0};
	oid = zcfgFeEnhanceObjNameToObjId(get_obj_path, &objIid);
	if(!RDM_OID_IS_INVALID(oid)){
		if(IsGetAll){
			if(IsObjectIndex(get_obj_path)){
				int number = 0;
				GetObjectUpperPath(get_obj_path,obj_path,1);
				number = GetObjectNumOfEntries(obj_path);
				if(number > 0){
					int i, num_cnt = 0;
					pjSubResultObj = json_object_new_array();
					for(i=1;i <= NUMBER_OF_ENTRIES_MAX;i++){
						if(num_cnt < number){
							snprintf(sub_obj_path_next,DM_OBJ_PATH_MAX,"%s.%d",obj_path,i);
							err = GetNextDMObjectValue(sub_obj_path_next,pObjFilterRule,IsGetAll,&pjSubNextResultObj);
							if(err == ZCFG_SUCCESS){
								num_cnt++;
								if(pjSubNextResultObj != NULL){
									OutputObjectResult(pjSubResultObj,sub_obj_path_next,param_name,pjSubNextResultObj,OUTPUT_RESULT_ARRARY);
									pjSubNextResultObj = NULL;
								}
							}else{
								 ZOS_PK_M("[Warning] The %s Object not exist to skip\n",sub_obj_path_next);
							 }
						}else{
							break;
						}
					}
					if(num_cnt == number){
						 pjResultObj = pjSubResultObj;
					}else{
						 json_object_put(pjSubResultObj);
						 pjSubResultObj = NULL;
						 err = ZCFG_INTERNAL_ERROR;
						 ZOS_PK_M(" get Object list fail\n");
					}
				}
			}else{
				pjResultObj = json_object_new_object();
				char FilterObjects[256] = {0};
				bool FliterFlag = false;
				if(GetFilterObjects(pObjFilterRule,FilterObjects) > 0){
					FliterFlag = true;
				}else{
					 if(strcmp(pObjFilterRule,"{}") != 0 && strlen(pObjFilterRule) > 0){
						 FliterFlag = true;
					 }
				}
				zcfgSubObjNameList_t *psub_objects = NULL,*pcurr_sub_objects = NULL;
				psub_objects = zcfgFeSubObjNameListGet(oid);
				pcurr_sub_objects = psub_objects;
				while(pcurr_sub_objects != NULL) {
					 char *pdot;
					 char ObjNextFilterRule[DM_OBJ_FILTER_RULE_MAX] = {0};
					 char ObjName[DM_OBJ_NAME_MAX] ={0};
					 bool IsGetObjectFlag = true;
					 snprintf(ObjName,DM_OBJ_NAME_MAX,"%s",pcurr_sub_objects->objName);
					 pdot = strchr(ObjName, '.');
					 if(pdot != NULL){
						 *pdot='\0';
					 }
					 if(FliterFlag){
						 IsGetObjectFlag = IsFilterName(FilterObjects,ObjName);
						 if(IsGetObjectFlag){
							 memset(ObjNextFilterRule,0,DM_OBJ_FILTER_RULE_MAX);
							 GetFilterRuleByObjName(pObjFilterRule,ObjName,ObjNextFilterRule);
						 }
					}
					if(IsGetObjectFlag){
						snprintf(sub_obj_path_next,DM_OBJ_PATH_MAX,"%s.%s",get_obj_path,pcurr_sub_objects->objName);
						err = GetNextDMObjectValue(sub_obj_path_next,ObjNextFilterRule,IsGetAll,&pjSubNextResultObj);
						if(err == ZCFG_SUCCESS){
							 if(pjSubNextResultObj != NULL){
								 if(IsObjectIndex(sub_obj_path_next)){
									memset(obj_path,0,sizeof(obj_path));
									GetObjectUpperPath(sub_obj_path_next,obj_path,1);
									ParserObjectParamName(obj_path,param_name);
									OutputObjectResult(pjResultObj,obj_path,param_name,pjSubNextResultObj,OUTPUT_RESULT_OBJECT);
								}else{
									ParserObjectParamName(sub_obj_path_next,param_name);
									OutputObjectResult(pjResultObj,sub_obj_path_next,param_name,pjSubNextResultObj,OUTPUT_RESULT_OBJECT);
								}
								 pjSubNextResultObj = NULL;
							 }
						}else
							break;
					}
					pcurr_sub_objects = pcurr_sub_objects->next;
				}
				if(psub_objects != NULL){
					zcfgFeSubObjListFree(psub_objects);
				}
			}
		}
		if(err == ZCFG_SUCCESS){
			struct json_object *pjObj = NULL;
			if(IsObjectIndex(get_obj_path) == false){
				if(pjResultObj == NULL){
					pjResultObj = json_object_new_object();
				}
				err = zcfgFeObjJsonGet(oid, &objIid, &pjObj);
				if(err == ZCFG_SUCCESS){
					//ZOS_PK_M("%s\n",json_object_to_json_string(pjObj));
					bool add_path = false;
					char FilterParams[DM_OBJ_FILTER_NAME_MAX] = {0};
					bool FliterParamsFlag = false;
					if(GetFilterParams(pObjFilterRule,FilterParams) > 0){
							FliterParamsFlag = true;
					}else{
						 if(strcmp(pObjFilterRule,"{}") != 0 && strlen(pObjFilterRule) > 0){
							 FliterParamsFlag = true;
						 }
					}
					json_object_object_foreach(pjObj,pname,pjval) {
						bool IsGetParamsFlag = true;
						if(FliterParamsFlag){
							IsGetParamsFlag = IsFilterName(FilterParams,pname);
						}
						if(IsGetParamsFlag){
							if(add_path == false){
								json_object_object_add(pjResultObj,"_path",json_object_new_string(get_obj_path));
								add_path = true;
							}
							OutputObjectResult(pjResultObj,get_obj_path,pname,pjval,OUTPUT_RESULT_PARAMETER);
						}
					}
					json_object_put(pjObj);
				}else{
					//ZOS_PK_M("get Object %s fail\n",get_obj_path);
				}
			}
		}
		if(err == ZCFG_SUCCESS){
			*pjNextResultObj= pjResultObj;
		}else{
			if(pjResultObj != NULL){
				 json_object_put(pjResultObj);
			}
		}
	}else{
		ZOS_PK_M("[Warning] Invalid Object [%s] OID \n",get_obj_path);
	}
	return err;
}

int DMFeApiObjectGet(char *pObjPath,json_object **ppjResult){
	int err = ZCFG_SUCCESS;
	char sub_obj_path_next[384] = {0};
	char ObjPath[DM_OBJ_PATH_MAX] ={0};
	char ObjFilterRule[DM_OBJ_FILTER_RULE_MAX] ={0};
	char get_root_path[DM_OBJ_PATH_MAX] ={0};
	char get_obj_path[DM_OBJ_PATH_MAX] ={0};
	char param_name[DM_OBJ_PARAM_NAME_MAX]={0};
	bool IsGetAll = false;
	bool IsFilter = false;
	struct json_object *pjResultObj = NULL;
	struct json_object *pjSubResultObj = NULL,*pjSubNextResultObj = NULL;
	struct json_object *pjObjListInfo = NULL;
	if(ppjResult != NULL){
		ParserObjPathAndFilterRule(pObjPath,ObjPath,ObjFilterRule);
		IsGetAll = IsGetObjectALL(ObjPath);
		ParserRootPath(ObjPath,get_root_path);
		err = ParserAliasPath(get_root_path,get_obj_path);
		if(err != ZCFG_SUCCESS){
			return err;
		}
		int oid = 0;
		objIndex_t objIid;
		IID_INIT(objIid);
		char obj_path[DM_OBJ_PATH_MAX] ={0};
		oid = zcfgFeEnhanceObjNameToObjId(get_obj_path, &objIid);
		if(!RDM_OID_IS_INVALID(oid)){
			pjResultObj = json_object_new_object();
			if(IsGetAll){
				if(IsObjectIndex(get_obj_path)){
					int number = 0;
					number = GetObjectNumOfEntries(get_obj_path);
					if(number > 0){
						int i, num_cnt = 0;
						pjSubResultObj = json_object_new_array();

						for(i=1;i <= NUMBER_OF_ENTRIES_MAX;i++){
							if(num_cnt < number){
								snprintf(sub_obj_path_next,DM_OBJ_PATH_MAX,"%s.%d",get_obj_path,i);
								err = GetNextDMObjectValue(sub_obj_path_next,ObjFilterRule,IsGetAll,&pjSubNextResultObj);
								if(err == ZCFG_SUCCESS){
									num_cnt++;
									if(pjSubNextResultObj != NULL){
										OutputObjectResult(pjSubResultObj,sub_obj_path_next,param_name,pjSubNextResultObj,OUTPUT_RESULT_ARRARY);
										pjSubNextResultObj = NULL;
									}
								}else{
									 ZOS_PK_M("[Warning] The %s Object not exist to skip\n",sub_obj_path_next);
								}
							}else{
								break;
							}
						}
						if(num_cnt == number){
							ParserObjectParamName(get_obj_path,param_name);
							OutputObjectResult(pjResultObj,get_obj_path,param_name,pjSubResultObj,OUTPUT_RESULT_ARRARY);
						}else{
							json_object_put(pjSubResultObj);
							ZOS_PK_M(" get Object list fail\n");
							err = ZCFG_INTERNAL_ERROR;
						}
					}
				}else{
					 char FilterObjects[DM_OBJ_FILTER_NAME_MAX] = {0};
					 bool FliterFlag = false;
					 if(GetFilterObjects(ObjFilterRule,FilterObjects) > 0){
						 FliterFlag = true;
					 }else{
						 if(strcmp(ObjFilterRule,"{}") != 0 && strlen(ObjFilterRule) > 0){
							 FliterFlag = true;
						 }
					 }
					zcfgSubObjNameList_t *psub_objects = NULL,*pcurr_sub_objects = NULL;
					psub_objects = zcfgFeSubObjNameListGet(oid);
					pcurr_sub_objects = psub_objects;
					while(pcurr_sub_objects != NULL) {
						 char *pdot;
						 char ObjNextFilterRule[DM_OBJ_FILTER_RULE_MAX] = {0};
						 char ObjName[DM_OBJ_NAME_MAX] ={0};
						 bool IsGetObjectFlag = true;
						 snprintf(ObjName,DM_OBJ_NAME_MAX,"%s",pcurr_sub_objects->objName);
						 pdot = strchr(ObjName, '.');
						 if(pdot != NULL){
							 *pdot='\0';
						 }
						 if(FliterFlag){
							 IsGetObjectFlag = IsFilterName(FilterObjects,ObjName);
							 if(IsGetObjectFlag){
								memset(ObjNextFilterRule,0,DM_OBJ_FILTER_RULE_MAX);
								GetFilterRuleByObjName(ObjFilterRule,ObjName,ObjNextFilterRule);
							 }
						 }
						 if(IsGetObjectFlag){
							snprintf(sub_obj_path_next,DM_OBJ_NAME_MAX,"%s.%s",get_obj_path,pcurr_sub_objects->objName);
							err = GetNextDMObjectValue(sub_obj_path_next,ObjNextFilterRule,IsGetAll,&pjSubNextResultObj);
							if(err == ZCFG_SUCCESS){
								if(pjSubNextResultObj != NULL){
									if(IsObjectIndex(sub_obj_path_next)){
										memset(obj_path,0,sizeof(obj_path));
										GetObjectUpperPath(sub_obj_path_next,obj_path,1);
										ParserObjectParamName(obj_path,param_name);
										OutputObjectResult(pjResultObj,obj_path,param_name,pjSubNextResultObj,OUTPUT_RESULT_OBJECT);
									}else{
										ParserObjectParamName(sub_obj_path_next,param_name);
										OutputObjectResult(pjResultObj,sub_obj_path_next,param_name,pjSubNextResultObj,OUTPUT_RESULT_OBJECT);
									}
									pjSubNextResultObj = NULL;
								}
							}else
								break;
						 }
						 pcurr_sub_objects = pcurr_sub_objects->next;
					}
					if(psub_objects != NULL){
						zcfgFeSubObjListFree(psub_objects);
					}
				}
			}
			if(err == ZCFG_SUCCESS){
				if(IsObjectIndex(get_obj_path) == false){
					struct json_object *pjObj = NULL;
					err = zcfgFeObjJsonGet(oid, &objIid, &pjObj);
					if(err == ZCFG_SUCCESS){
						bool add_path = false;
						char FilterParams[DM_OBJ_FILTER_NAME_MAX] = {0};
						bool FliterParamsFlag = false;
						if(GetFilterParams(ObjFilterRule,FilterParams) > 0){
							FliterParamsFlag = true;
						}else{
							 if(strcmp(ObjFilterRule,"{}") != 0 && strlen(ObjFilterRule) > 0){
								 FliterParamsFlag = true;
							 }
						}
						json_object_object_foreach(pjObj,pname,pjval) {
							bool IsGetParamsFlag = true;
							if(FliterParamsFlag){
								IsGetParamsFlag = IsFilterName(FilterParams,pname);
							}
							if(IsGetParamsFlag){
								if(add_path == false){
									json_object_object_add(pjResultObj,"_path",json_object_new_string(get_obj_path));
									add_path = true;
								}
								OutputObjectResult(pjResultObj,get_obj_path,pname,pjval,OUTPUT_RESULT_PARAMETER);
							}
						}
						json_object_put(pjObj);
					}else{
						//ZOS_PK_M("get Object %s fail\n",get_obj_path);
					}
				}else{
					if(IsGetAll == false){
						int number = 0;
						number = GetObjectNumOfEntries(get_obj_path);
						if(number > 0){
							int i, num_cnt = 0;
							pjSubResultObj = json_object_new_array();
							for(i=1;i <= NUMBER_OF_ENTRIES_MAX;i++){
								if(num_cnt < number){
									snprintf(sub_obj_path_next,DM_OBJ_NAME_MAX,"%s.%d",get_obj_path,i);
									err = GetNextDMObjectValue(sub_obj_path_next,ObjFilterRule,IsGetAll,&pjSubNextResultObj);
									if(err == ZCFG_SUCCESS){
										num_cnt++;
										if(pjSubNextResultObj != NULL){
											OutputObjectResult(pjSubResultObj,sub_obj_path_next,param_name,pjSubNextResultObj,OUTPUT_RESULT_ARRARY);
											pjSubNextResultObj = NULL;
										}
									}else{
										 ZOS_PK_M("[Warning] The %s Object not exist to skip\n",sub_obj_path_next);
									}
								}else{
									break;
								}
							}
							if(num_cnt == number){
								ParserObjectParamName(get_obj_path,param_name);
								OutputObjectResult(pjResultObj,get_obj_path,param_name,pjSubResultObj,OUTPUT_RESULT_ARRARY);
							}else{
								json_object_put(pjSubResultObj);
								ZOS_PK_M(" get Object list fail\n");
								err = ZCFG_INTERNAL_ERROR;
							}
						}
					}
				}
			}
			if(err == ZCFG_SUCCESS){
				if(ppjResult != NULL){
					*ppjResult  = pjResultObj;
				}else{
					if(pjResultObj != NULL)
						json_object_put(pjResultObj);
				}
			}else{
				if(pjResultObj != NULL)
					json_object_put(pjResultObj);
			}
		}else{
			char obj_path[DM_OBJ_PATH_MAX] ={0};
			char param_name[DM_OBJ_PARAM_NAME_MAX] = {0};
			if(ParserObjectPath(get_obj_path,obj_path,param_name,&objIid) == ZCFG_SUCCESS){
				struct json_object *pjObj = NULL;
				struct json_object *pjParamValue = NULL;
				oid = zcfgFeEnhanceObjNameToObjId(obj_path, &objIid);
				if(!RDM_OID_IS_INVALID(oid)){
					err = zcfgFeObjJsonGet(oid, &objIid, &pjObj);
					if(err == ZCFG_SUCCESS){
						pjParamValue = json_object_object_get(pjObj, param_name);
						if(pjParamValue != NULL){
							CopyObjectValue(pjParamValue,&pjResultObj);
						}else{
							err = ZCFG_INTERNAL_ERROR;
						}
						json_object_put(pjObj);
					}else{
						ZOS_PK_M("get Object %s fail\n",obj_path);
					}
				}else{
					ZOS_PK_M("Invalid Object [%s] OID \n",obj_path);
					err = ZCFG_INTERNAL_ERROR;
				}
			}else{
				ZOS_PK_M("Invalid Parameters\n");
				err = ZCFG_INTERNAL_ERROR;
			}
			if(err == ZCFG_SUCCESS){
				if(*ppjResult == NULL){
					*ppjResult  = pjResultObj;
				}else{
					json_object_object_add(*ppjResult,get_root_path,pjResultObj);
				}
			}else{
				if(pjResultObj != NULL)
					json_object_put(pjResultObj);
			}
		}
		
	}else{
		ZOS_PK_M("Invalid Input Parameters\n");
		err = ZCFG_INTERNAL_ERROR;
	}
	return err;
}
int SetNextDMObjectValue(char *pObjPath,json_object *pjMultiObjValue,json_object **ppjResult){
	int err = ZCFG_SUCCESS;
	int oid = 0;
	objIndex_t objIid;
	IID_INIT(objIid);
	char sub_obj_path_next[DM_OBJ_PATH_MAX] = {0};
	char obj_path[DM_OBJ_PATH_MAX] = {0};
	char set_obj_path[DM_OBJ_PATH_MAX] = {0};
	char set_root_path[DM_OBJ_PATH_MAX] = {0};
	struct json_object *pjResultObj = NULL;
	struct json_object *pjObj = NULL;
	ParserRootPath(pObjPath,set_root_path);
	err = ParserAliasPath(set_root_path,set_obj_path);
	if(err != ZCFG_SUCCESS){
		return err;
	}
	snprintf(obj_path,DM_OBJ_PATH_MAX,"%s",set_obj_path);
	oid = zcfgFeEnhanceObjNameToObjId(obj_path, &objIid);
	if(!RDM_OID_IS_INVALID(oid)){
		err = zcfgFeObjJsonGetWithoutUpdate(oid, &objIid, &pjObj);
	}else{
		err = ZCFG_INTERNAL_ERROR;
	}
	if(pjObj != NULL){
			struct json_object *pjObjValue = NULL,*pjSetObj = NULL;
			struct json_object *pjParamValue = NULL;
			int param_attr = 0;
			bool setflag = false;
			pjResultObj = json_object_new_object();
			json_object_object_foreach(pjMultiObjValue,param_name,pjparam_value){
				int ObjectType;
				struct json_object *pjSubNextResultObj = NULL;
				ObjectType = json_object_get_type(pjparam_value);
				if(ObjectType == json_type_object){
					snprintf(sub_obj_path_next,DM_OBJ_PATH_MAX,"%s.%s",obj_path,param_name);
					err = SetNextDMObjectValue(sub_obj_path_next,pjparam_value,&pjSubNextResultObj);
					if(err == ZCFG_SUCCESS){
						OutputObjectResult(pjResultObj,sub_obj_path_next,param_name,pjSubNextResultObj,OUTPUT_RESULT_OBJECT);
					}
				}else if (ObjectType == json_type_array){
					int obj_cnt = 0;
					struct json_object *pjSubResultObj = NULL;
					char *pArrayObjPath = NULL;
					struct json_object *pjArrayObjValue = NULL;
					int obj_total = json_object_array_length(pjparam_value);
					if(obj_total > 0){
						pjSubResultObj = json_object_new_array();
						for(obj_cnt = 0;obj_cnt < obj_total;obj_cnt++){
							pjArrayObjValue = json_object_array_get_idx(pjparam_value,obj_cnt);
							pArrayObjPath = (char*)json_object_get_string(json_object_object_get(pjArrayObjValue, "_path"));
							if(pArrayObjPath != NULL){
								snprintf(sub_obj_path_next,DM_OBJ_PATH_MAX,"%s",pArrayObjPath);
								err = SetNextDMObjectValue(sub_obj_path_next,pjArrayObjValue,&pjSubNextResultObj);
								if(err == ZCFG_SUCCESS){
									OutputObjectResult(pjSubResultObj,sub_obj_path_next,NULL,pjSubNextResultObj,OUTPUT_RESULT_ARRARY);
									if(pjSubNextResultObj != NULL){
										pjSubNextResultObj = NULL;
									}
								}else{
									ZOS_PK_M("[Warning]Set %s Object to skip\n",sub_obj_path_next);
									break;
								}
							}else{
								ZOS_PK_M("Don't Get _path parameter from [%s] object of arrary\n",obj_path);
								err = ZCFG_INTERNAL_ERROR;
								break;
							}
						}
						if(err == ZCFG_SUCCESS){
							if(json_object_array_length(pjSubResultObj) > 0){
								OutputObjectResult(pjResultObj,sub_obj_path_next,param_name,pjSubResultObj,OUTPUT_RESULT_ARRARY);
							}else{
								json_object_put(pjSubResultObj);
							}
						}else{
							json_object_put(pjSubResultObj);
						}

					}
				}else{
					pjObjValue = json_object_object_get(pjObj, param_name);
					if(pjObjValue != NULL){
						if(SetCompareObjectValue(pjObjValue,(char*)json_object_get_string(pjparam_value))){
							OutputObjectResult(pjResultObj,obj_path,param_name,pjObjValue,OUTPUT_RESULT_PARAMETER);
							setflag = true;
						}
					}else{
						//ZOS_PK_M("Invalid Parameters %s\n",param_name);
					}
				}
			}
			if(setflag){
				err = zcfgFeObjJsonSet(oid,&objIid,pjObj,NULL);
				if(err == ZCFG_SUCCESS || err == ZCFG_DELAY_APPLY){
					err = ZCFG_SUCCESS;
				}else{
					ZOS_PK_M("Object set fail [%d]\n",err);
				}
			}
			if(pjSetObj != NULL){
				json_object_put(pjSetObj);
			}
			if(err == ZCFG_SUCCESS){
				if(setflag){
					if(ppjResult != NULL){
						if(*ppjResult == NULL){
							*ppjResult  = pjResultObj;
						}
					}
				}else{
					if(pjResultObj != NULL){
						if(json_object_object_length(pjResultObj) > 0){
							if(ppjResult != NULL){
								if(*ppjResult == NULL){
									*ppjResult  = pjResultObj;
								}
							}
						}else{
							json_object_put(pjResultObj);
						}
					}
				}
			}else{
				if(pjResultObj != NULL){
					json_object_put(pjResultObj);
				}
			}
		    json_object_put(pjObj);
	}else{
		ZOS_PK_M("Invalid Parameters\n");
		err = ZCFG_INTERNAL_ERROR;
	}
	return err;
}
int DMFeApiObjectSet(char *pObjPath,char *pParamValue,json_object **ppjResult){
	int err = ZCFG_SUCCESS;
	int oid = 0;
	int number = 0;
	char sub_obj_path_next[DM_OBJ_PATH_MAX] = {0};
	char set_obj_path[DM_OBJ_PATH_MAX] = {0};
	char set_root_path[DM_OBJ_PATH_MAX] = {0};
	char obj_path[DM_OBJ_PATH_MAX] = {0};
	char param_name[DM_OBJ_PARAM_NAME_MAX] = {0};
	char out_obj_path[DM_OBJ_PATH_MAX] = {0};
	objIndex_t objIid;
	IID_INIT(objIid);
	struct json_object *pjResultObj = NULL;
	struct json_object *pjmulti_obj_value = NULL;
	struct json_object *pjObj = NULL;
	ParserRootPath(pObjPath,set_root_path);
	err = ParserAliasPath(set_root_path,set_obj_path);
	if(err != ZCFG_SUCCESS){
		return err;
	}
	if((strchr(pParamValue,'{') != NULL) && (strrchr(pParamValue,'}') != NULL)){
		pjmulti_obj_value = json_tokener_parse(pParamValue);
		if(pjmulti_obj_value == NULL){
			err = ZCFG_INTERNAL_ERROR;
		}else{
			snprintf(obj_path,DM_OBJ_PATH_MAX,"%s",set_obj_path);
		}
	}else{
		err = ParserObjectPath(set_obj_path,obj_path,param_name,&objIid);
	}
	oid = zcfgFeEnhanceObjNameToObjId(obj_path, &objIid);
	if(!RDM_OID_IS_INVALID(oid)){
		err = zcfgFeObjJsonGetWithoutUpdate(oid, &objIid, &pjObj);
	}else{
		err = ZCFG_INTERNAL_ERROR;
	}
	if(pjObj != NULL){
			struct json_object *pjObjValue = NULL,*pjSetObj = NULL;
			struct json_object *pjParamValue = NULL;
			int param_attr = 0;
			bool setflag = false;
			pjResultObj = json_object_new_object();
			if(pjmulti_obj_value != NULL){
				strncpy(out_obj_path,set_root_path,DM_OBJ_PATH_MAX-1);
				json_object_object_foreach(pjmulti_obj_value,param_name,pjparam_value){
					int ObjectType;
					struct json_object *pjSubNextResultObj = NULL;
					ObjectType = json_object_get_type(pjparam_value);
					if(ObjectType == json_type_object){
						snprintf(sub_obj_path_next,DM_OBJ_PATH_MAX,"%s.%s",pObjPath,param_name);
						err = SetNextDMObjectValue(sub_obj_path_next,pjparam_value,&pjSubNextResultObj);
						if(err == ZCFG_SUCCESS){
							OutputObjectResult(pjResultObj,sub_obj_path_next,param_name,pjSubNextResultObj,OUTPUT_RESULT_OBJECT);
						}
					}else if (ObjectType == json_type_array){
						int obj_cnt = 0;
						struct json_object *pjSubResultObj = NULL;
						char *pArrayObjPath = NULL;
						struct json_object *pjArrayObjValue = NULL;
						int obj_total = json_object_array_length(pjparam_value);
						if(obj_total > 0){
							pjSubResultObj = json_object_new_array();
							for(obj_cnt = 0;obj_cnt < obj_total;obj_cnt++){
								pjArrayObjValue = json_object_array_get_idx(pjparam_value,obj_cnt);
								pArrayObjPath = (char*)json_object_get_string(json_object_object_get(pjArrayObjValue, "_path"));
								if(pArrayObjPath != NULL){
									snprintf(sub_obj_path_next,DM_OBJ_PATH_MAX,"%s",pArrayObjPath);
									err = SetNextDMObjectValue(sub_obj_path_next,pjArrayObjValue,&pjSubNextResultObj);
									if(err == ZCFG_SUCCESS){
										OutputObjectResult(pjSubResultObj,sub_obj_path_next,NULL,pjSubNextResultObj,OUTPUT_RESULT_ARRARY);
										if(pjSubNextResultObj != NULL){
											pjSubNextResultObj = NULL;
										}
									}else{
										ZOS_PK_M("[Warning]Set %s Object to skip\n",sub_obj_path_next);
										break;
									}
								}else{
									ZOS_PK_M("Don't Get _path parameter from [%s] object of arrary\n",obj_path);
									err = ZCFG_INTERNAL_ERROR;
									break;
								}
							}
							if(err == ZCFG_SUCCESS){
								if(json_object_array_length(pjSubResultObj) > 0){
									OutputObjectResult(pjResultObj,sub_obj_path_next,param_name,pjSubResultObj,OUTPUT_RESULT_ARRARY);
								}else{
									json_object_put(pjSubResultObj);
								}
							}else{
								json_object_put(pjSubResultObj);
							}
						}
					}else{
						pjObjValue = json_object_object_get(pjObj, param_name);
						if(pjObjValue != NULL){
							if(SetCompareObjectValue(pjObjValue,(char*)json_object_get_string(pjparam_value))){
								OutputObjectResult(pjResultObj,obj_path,param_name,pjObjValue,OUTPUT_RESULT_PARAMETER);
								setflag = true;
							}
						}else{
							//ZOS_PK_M("Invalid Parameters %s\n",param_name);
						}
					}
				}
			}else{
				GetObjectUpperPath(set_root_path,out_obj_path,1);
				pjObjValue = json_object_object_get(pjObj, param_name);
				if(pjObjValue != NULL){
					if(SetCompareObjectValue(pjObjValue,pParamValue)){
						OutputObjectResult(pjResultObj,obj_path,param_name,pjObjValue,OUTPUT_RESULT_PARAMETER);
						setflag = true;
					}
				}else{
					ZOS_PK_M("Invalid Parameters\n");
					err = ZCFG_INTERNAL_ERROR;
				}

			}
			if(setflag){
				err = zcfgFeObjJsonSet(oid,&objIid,pjObj,NULL);
				if(err == ZCFG_SUCCESS || err == ZCFG_DELAY_APPLY){
					err = ZCFG_SUCCESS;
				}else{
					ZOS_PK_M("Object set fail [%d]\n",err);
				}
			}
			if(pjSetObj != NULL){
				json_object_put(pjSetObj);
			}
			if(err == ZCFG_SUCCESS){
				if(setflag){
					if(ppjResult != NULL){
						if(*ppjResult == NULL){
							*ppjResult  = pjResultObj;
						}
						json_object_object_add(*ppjResult,out_obj_path,pjResultObj);
					}
				}else{
					if(pjResultObj != NULL){
						if(json_object_object_length(pjResultObj) > 0){
							if(ppjResult != NULL){
								if(*ppjResult == NULL){
									*ppjResult  = pjResultObj;
								}
							}
						}else{
							json_object_put(pjResultObj);
						}
					}
				}
			}else{
				if(pjResultObj != NULL){
					json_object_put(pjResultObj);
				}
			}
		    json_object_put(pjObj);
	}else{
		ZOS_PK_M("Invalid Parameters\n");
		err = ZCFG_INTERNAL_ERROR;
	}
	if(pjmulti_obj_value != NULL){
		json_object_put(pjmulti_obj_value);
	}
	return err;
}
int DMFeApiObjectAdd(char *pObjPath,char *pParamValue,json_object **ppjResult){
	int err = ZCFG_SUCCESS;
	int oid = 0;
	char add_obj_path[DM_OBJ_PATH_MAX] = {0};
	char add_root_path[DM_OBJ_PATH_MAX] = {0};
	struct json_object *pjparam_value = NULL;
	struct json_object *pjAddObjParams = NULL;
	ParserRootPath(pObjPath,add_root_path);
	err = ParserAliasPath(add_root_path,add_obj_path);
	if(err != ZCFG_SUCCESS){
		return err;
	}
	if(pParamValue != NULL){
		if((strchr(pParamValue,'{') != NULL) && (strrchr(pParamValue,'}') != NULL)){
			pjparam_value = json_tokener_parse(pParamValue);
			if(pjparam_value == NULL){
				err = ZCFG_INTERNAL_ERROR;
			}else{
				if(json_object_object_get(pjparam_value, "_path") != NULL){
					json_object_object_del(pjparam_value,"_path");
				}
				int obj_total;
				struct json_object *pjObjValue = NULL;
				obj_total = json_object_object_length(pjparam_value);
				if(obj_total > 0){
					json_object_object_foreach(pjparam_value,param_name,pjparamv){
						int ObjectType;
						ObjectType = json_object_get_type(pjparamv);
						if(ObjectType != json_type_object && ObjectType != json_type_array){
							CopyObjectValue(pjparamv,&pjObjValue);
							if(pjAddObjParams == NULL){
								pjAddObjParams = json_object_new_object();
							}
							json_object_object_add(pjAddObjParams,param_name,pjObjValue);
						}
					}
				}
			}
		}
	}
	objIndex_t objIid;
	IID_INIT(objIid);
	struct json_object *pjObj = NULL;
	oid = zcfgFeEnhanceObjNameToObjId(add_obj_path, &objIid);
	if(!RDM_OID_IS_INVALID(oid)){
		if(zcfgFeObjJsonGetWithoutUpdate(oid, &objIid, &pjObj) == ZCFG_SUCCESS){
			json_object_put(pjObj);
		}else {
			if(objIid.level > 0){
				objIid.level = objIid.level - 1;
				objIid.idx[objIid.level] = 0;
			}
			if(pjparam_value != NULL){
				if(pjAddObjParams != NULL){
					err = zcfgFeObjJsonAdd(oid, &objIid,NULL);
				}else{
					err = zcfgFeObjJsonAdd(oid, &objIid,NULL);
				}
			}else{
				err = zcfgFeObjJsonAdd(oid, &objIid,NULL);
			}
			if(err == ZCFG_SUCCESS){
				char out_add_obj_path[DM_OBJ_PATH_MAX] = {0};
				snprintf(out_add_obj_path,DM_OBJ_PATH_MAX,"%s.%d",add_obj_path,objIid.idx[objIid.level-1]);
				if(ppjResult != NULL){;
					if(*ppjResult == NULL){
						*ppjResult = json_object_new_object();
					}
					json_object_object_add(*ppjResult,"add_object",json_object_new_string(out_add_obj_path));
				}
				if(pjparam_value != NULL){
					if(DMFeApiObjectSet(out_add_obj_path,(char*)json_object_to_json_string(pjparam_value),NULL) != ZCFG_SUCCESS){
						ZOS_PK_M("[Warning]Please check update parameters [%s]\n",(char*)json_object_to_json_string(pjparam_value));
					}
				}
			}else{
				ZOS_PK_M("Add object fail\n");
				err = ZCFG_INTERNAL_ERROR;
			}
		}
	}else{
		ZOS_PK_M("Invalid Parameters\n");
		err = ZCFG_INTERNAL_ERROR;
	}
	if(pjAddObjParams != NULL){
		json_object_put(pjAddObjParams);
	}
	if(pjparam_value != NULL){
		json_object_put(pjparam_value);
	}
	return err;
}
int DMFeApiObjectDelete(char *pObjPath,json_object **ppjResult){
	int err = ZCFG_SUCCESS;
	char del_obj_path[DM_OBJ_PATH_MAX] = {0};
	char del_root_path[DM_OBJ_PATH_MAX] = {0};
	ParserRootPath(pObjPath,del_root_path);
	err = ParserAliasPath(del_root_path,del_obj_path);
	if(err != ZCFG_SUCCESS){
		return err;
	}
	int oid = 0;
	objIndex_t objIid;
	struct json_object *pjObj = NULL;
	IID_INIT(objIid);
	oid = zcfgFeEnhanceObjNameToObjId(del_obj_path, &objIid);
	if(!RDM_OID_IS_INVALID(oid)){
		if(zcfgFeObjJsonGetWithoutUpdate(oid, &objIid, &pjObj) == ZCFG_SUCCESS){
			if(zcfgFeObjJsonDel(oid, &objIid,NULL) == ZCFG_SUCCESS){
				if(ppjResult != NULL){
					if(*ppjResult == NULL){
						*ppjResult = json_object_new_object();
					}
					json_object_object_add(*ppjResult,"del_object",json_object_new_string(del_obj_path));
				}
			}else{
				ZOS_PK_M("Delete object fail\n");
				err = ZCFG_INTERNAL_ERROR;
			}
			json_object_put(pjObj);
		}
	}else{
		ZOS_PK_M("Invalid Parameters\n");
		err = ZCFG_INTERNAL_ERROR;
	}
	return err;
}

int DMFeApiObjectCommand(char *pObjPath,char *pCommand,char *pParamValue,json_object **ppjResult){
	int err = ZCFG_SUCCESS;
	char cmd_obj_path[DM_OBJ_PATH_MAX] = {0};
	char cmd_root_path[DM_OBJ_PATH_MAX] = {0};
	struct json_object *pjparam_value = NULL;
	ParserRootPath(pObjPath,cmd_root_path);
	err = ParserAliasPath(cmd_root_path,cmd_obj_path);
	if(err != ZCFG_SUCCESS){
		return err;
	}
	ZOS_PK_M("Not support %s %s\n",cmd_obj_path,pCommand);
	err = ZCFG_INTERNAL_ERROR;
	return err;
}

json_object* FindNextDMObject(json_object *pjObj,char *pObjectPath){
	char *Find = NULL;
	char *pFindNext = NULL;
	json_object *pjFindObj = NULL;
	int type = json_object_get_type(pjObj);
	if(type == json_type_object ){
		json_object_object_foreach(pjObj,pname,pjval) {
			int object_type = json_object_get_type(pjval);
			if(object_type == json_type_object || object_type == json_type_array ){
				Find = strstr(pObjectPath,pname);
				if(Find != NULL){
					pFindNext = Find + strlen(pname) + 1;
					if(strlen(pFindNext) > 0){
						pjFindObj = FindNextDMObject(pjval,pFindNext);
						if(pjFindObj != NULL){
							break;
						}
					}else{
						pjFindObj = pjval;
					}
				}
			}else{
				if(strcmp(pObjectPath,pname) == 0){
					pjFindObj = pjval;
					break;
				}
			}
		}
    }else if(type == json_type_array){
		int array_cnt;
		int idx;
		char *pdot;
		char *pObjIdxName;
		char ObjPath[DM_OBJ_PATH_MAX] = {0};
		json_object *pjArrayObj = NULL;
		bool IsFindFlag = false;
		strncpy(ObjPath,pObjectPath,sizeof(ObjPath)-1);
		pdot = strchr(ObjPath,'.');
		if(pdot != NULL){
			*pdot = '\0';
			pdot++;
			pFindNext = pdot;
		}else{
			pFindNext = NULL;
		}
		pObjIdxName = ObjPath;
		array_cnt = json_object_array_length(pjObj);
		for(idx = 0; idx < array_cnt;idx++){
			char *pObjIdx = NULL,*pAlisa=NULL,*pPath=NULL;
			pjArrayObj = json_object_array_get_idx(pjObj,idx);
			pPath = (char*)json_object_get_string(json_object_object_get(pjArrayObj,"_path"));
			pAlisa = (char*)json_object_get_string(json_object_object_get(pjArrayObj,"Alias"));
			if(pPath != NULL){
				pObjIdx = strrchr(pPath,'.');
				if(strcmp(pObjIdx,pObjIdxName) == 0){
					IsFindFlag = true;
					break;
				}
			}
			if(pAlisa != NULL){
				if(strcmp(pAlisa,pObjIdxName) == 0){
					IsFindFlag = true;
					break;
				}
			}
		}
		if(IsFindFlag){
			if(pFindNext != NULL){
				pjFindObj = FindNextDMObject(pjArrayObj,pFindNext);
			}else{
				pjFindObj = pjArrayObj;
			}
		}
	}
	if(pjFindObj != NULL){
		return pjFindObj;
	}
	return NULL;
}
json_object* DMFeApiObjectFind(json_object *pjObj,const char *pObjPath, ...){
	char ObjPath[DM_OBJ_PATH_MAX] = {0};
	char *Find = NULL;
	char *pFindNext = NULL;
	json_object *pjFindObj = NULL;
	va_list ap;
	va_start(ap, pObjPath);
	vsnprintf(ObjPath,DM_OBJ_PATH_MAX, pObjPath, ap);
	if(pjObj && strlen(ObjPath) > 0){
		json_object_object_foreach(pjObj,pname,pjval) {
			bool IsDevice = false;
			int type = json_object_get_type(pjval);
			if(type == json_type_object  || type == json_type_array){
				char *pName;
				if(strstr(pname,"Device.") != NULL){
					pName = pname + strlen("Device.");
					IsDevice = true;
				}else{
					pName = pname;
				}
				Find = strstr(ObjPath,pName);
				if(Find != NULL){
					pFindNext = Find + strlen(pName) + 1;
					if(strlen(pFindNext) > 0){
						pjFindObj = FindNextDMObject(pjval,pFindNext);
						if(pjFindObj != NULL){
							break;
						}
					}else{
						pjFindObj = pjval;
					}
				}else{
					if(IsDevice){
						pFindNext = ObjPath;
						pjFindObj = FindNextDMObject(pjval,pFindNext);
						if(pjFindObj != NULL){
							break;
						}
					}
				}
			}else{
				if(strcmp(ObjPath,pname) == 0){
					pjFindObj = pjval;
					break;
				}
			}
		}
	}
	va_end(ap);
	if(pjFindObj != NULL){
		return pjFindObj;
	}
	return NULL;
}
int DMFeApiObjectUpdate(json_object *pjObj,char *pObjPath,char *pParamValue){
	int err = ZCFG_SUCCESS;
	char ObjPath[DM_OBJ_PATH_MAX] = {0};
	char *Find = NULL;
	char *pFindNext = NULL;
	json_object *pjmulti_obj_value = NULL;
	json_object *pjFindObj = NULL;
	strncpy(ObjPath,pObjPath,DM_OBJ_PATH_MAX-1);
	if((strchr(pParamValue,'{') != NULL) && (strrchr(pParamValue,'}') != NULL)){
		pjmulti_obj_value = json_tokener_parse(pParamValue);
		if(pjmulti_obj_value == NULL){
			err = ZCFG_INTERNAL_ERROR;
			return err;
		}
	}
	pjFindObj = DMFeApiObjectFind(pjObj,ObjPath);
	if(pjFindObj != NULL){
		if(pjmulti_obj_value != NULL){
			json_object *pjObjValue = NULL;
			json_object_object_foreach(pjmulti_obj_value,pname,pjnewval) {
				pjObjValue = json_object_object_get(pjFindObj,pname);
				if(pjObjValue != NULL){
					if(SetCompareObjectValue(pjObjValue,(char*)json_object_get_string(pjnewval))){

					}
				}else{
					err = ZCFG_INTERNAL_ERROR;
					break;
				}
			}
		}else{
			if(SetCompareObjectValue(pjFindObj,pParamValue)){

			}
		}
	}else{
		err = ZCFG_INTERNAL_ERROR;
	}
	return err;
}


