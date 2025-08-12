#include "zcfg_fe_dal_dm_generic.h"

zcfgRet_t zcfgFeDalDMGenericActionGet(struct json_object *Jobj, struct json_object *Jarray, char *replyMsg,Customized_Action_Function CustomizedAction)
{
	zcfgRet_t ret = ZCFG_SUCCESS;
    char  ObjPath[DM_OBJ_PATH_FILTER_RULE_MAX] = {0};
    char  RespObjName[DM_OBJ_NAME_MAX] = {0};
    char *pObjList=NULL;
    struct json_object *pjResultObj = NULL,*pjRespObj = NULL;
    if ( NULL != json_object_object_get(Jobj, "ObjList") ){
		pObjList = (char*)json_object_get_string(json_object_object_get(Jobj, "ObjList"));
		if(strlen(pObjList) > 0){
		 int get_obj_cnt = 0;
		 pjRespObj = json_object_new_object();
		    do{
				 pObjList = DMUtilApi_FindObjectPath(pObjList,ObjPath,';');
				 if(pObjList != NULL){
					 char  ObjCmdPath[DM_OBJ_PATH_MAX] = {0};
					 char  ObjCmd[DM_OBJ_NAME_MAX] = {0};
					 if(DMUtilApi_ParserObjCmd(ObjPath,ObjCmdPath,ObjCmd)){
						if(DMUtilApi_IsObjCmdSupport(ObjCmdPath,ObjCmd)){
							 ret = DMFeApiObjectCommand(ObjCmdPath,ObjCmd,NULL,&pjResultObj);
							 if(ret == ZCFG_SUCCESS){
								 DMUtilApi_GetRespObjName(get_obj_cnt,RespObjName);
								 json_object_object_add(pjRespObj,RespObjName,pjResultObj);
								 pjResultObj = NULL;
								 get_obj_cnt++;
							 }
						}else { //for implement customer command
							if(CustomizedAction != NULL){
								ret = CustomizedAction(ObjCmdPath,ObjCmd,NULL,&pjResultObj);
								if(ret == ZCFG_SUCCESS){
									DMUtilApi_GetRespObjName(get_obj_cnt,RespObjName);
									json_object_object_add(pjRespObj,RespObjName,pjResultObj);
									pjResultObj = NULL;
									get_obj_cnt++;
								}
							}else{
								ret =  ZCFG_INVALID_OBJECT;
							}
						}
					 }else{
						 ret = DMFeApiObjectGet(ObjPath,&pjResultObj);
						 if(ret == ZCFG_SUCCESS){
							 DMUtilApi_GetRespObjName(get_obj_cnt,RespObjName);
							 json_object_object_add(pjRespObj,RespObjName,pjResultObj);
							 pjResultObj = NULL;
							 get_obj_cnt++;
						 }else{
							 if(CustomizedAction != NULL){
								ret = CustomizedAction(ObjPath,"GET",NULL,&pjResultObj);
								if(ret == ZCFG_SUCCESS){
									DMUtilApi_GetRespObjName(get_obj_cnt,RespObjName);
									json_object_object_add(pjRespObj,RespObjName,pjResultObj);
									pjResultObj = NULL;
									get_obj_cnt++;
								}
							}else{
								ret =  ZCFG_INTERNAL_ERROR;
							}
						 }
					 }
				 }
				 if(ret != ZCFG_SUCCESS)
				 	break;
			 }while( pObjList != NULL);
		}else{
			ret =  ZCFG_INTERNAL_ERROR;
		}
    }else{
    	ret =  ZCFG_INTERNAL_ERROR;
    }
    if(ret ==  ZCFG_SUCCESS){
    	json_object_array_add(Jarray, pjRespObj);
    }else{
		if(pjRespObj != NULL){
			json_object_put(pjRespObj);
		}
    }
    return ret;
}

zcfgRet_t zcfgFeDalDMGenericActionPut(struct json_object *Jobj, char *replyMsg,Customized_Action_Function CustomizedAction)
{
	zcfgRet_t ret = ZCFG_SUCCESS;
	char *pObjPath = NULL;
	struct json_object *pjDataObj = NULL;
	struct json_object *pjParamObj = NULL;
	//ZLOG_INFO("input --- %s \n ",json_object_to_json_string(Jobj));
	pjDataObj =  json_object_object_get(Jobj, "data");
	if(pjDataObj != NULL){
		int ObjectType;
		ObjectType = json_object_get_type(pjDataObj);
		if(ObjectType == json_type_array){ //Array objects set
			int obj_cnt = 0;
			int obj_total = json_object_array_length(pjDataObj);
			for(obj_cnt = 0;obj_cnt < obj_total;obj_cnt++){
				pjParamObj = json_object_array_get_idx(pjDataObj,obj_cnt);
				pObjPath = (char*)json_object_get_string(json_object_object_get(pjParamObj, "_path"));
				if(pObjPath != NULL){
					ret = DMFeApiObjectSet(pObjPath,(char*)json_object_to_json_string(pjParamObj),NULL);
					if(ret != ZCFG_SUCCESS){
						if(CustomizedAction != NULL){
							ret = CustomizedAction(pObjPath,"PUT",pjParamObj,NULL);
						}
					}
				}else{
					ret =  ZCFG_INTERNAL_ERROR;
				}
				if(ret != ZCFG_SUCCESS)
					break;
			}
		}else{ // Single-Object Set
			if ( NULL != json_object_object_get(pjDataObj, "_path") ){
				pObjPath = (char*)json_object_get_string(json_object_object_get(pjDataObj, "_path"));
				char  ObjCmdPath[DM_OBJ_PATH_MAX] = {0};
				char  ObjCmd[DM_OBJ_NAME_MAX] = {0};
				if(DMUtilApi_ParserObjCmd(pObjPath,ObjCmdPath,ObjCmd)){
					if(DMUtilApi_IsObjCmdSupport(ObjCmdPath,ObjCmd)){
						ret = DMFeApiObjectCommand(ObjCmdPath,ObjCmd,(char*)json_object_to_json_string(pjDataObj),NULL);
					}else{
						if(CustomizedAction != NULL){
							ret = CustomizedAction(ObjCmdPath,ObjCmd,pjDataObj,NULL);
						}else{
							ret =  ZCFG_INVALID_OBJECT;
						}
					}
				}else{
					ret = DMFeApiObjectSet(pObjPath,(char*)json_object_to_json_string(pjDataObj),NULL);
					if(ret != ZCFG_SUCCESS){
						if(CustomizedAction != NULL){
							ret = CustomizedAction(pObjPath,"PUT",pjDataObj,NULL);
						}
					}
				}
			}else{ //Multi-Objects Set data.objectX._path
				char  ObjName[DM_OBJ_NAME_MAX] = {0};
				int obj_cnt = 0;
				int obj_total = json_object_object_length(pjDataObj);
				if(obj_total > 0){
					for(obj_cnt = 0;obj_cnt < obj_total;obj_cnt++){
						snprintf(ObjName,DM_OBJ_NAME_MAX,"object%d",obj_cnt);
						pjParamObj = json_object_object_get(pjDataObj,ObjName);
						if(pjParamObj != NULL){
							if ( NULL != json_object_object_get(pjParamObj, "_path") ){
								pObjPath = (char*)json_object_get_string(json_object_object_get(pjParamObj, "_path"));
								char  ObjCmdPath[DM_OBJ_PATH_MAX] = {0};
								char  ObjCmd[DM_OBJ_NAME_MAX] = {0};
								if(DMUtilApi_ParserObjCmd(pObjPath,ObjCmdPath,ObjCmd)){
									if(DMUtilApi_IsObjCmdSupport(ObjCmdPath,ObjCmd)){
										ret = DMFeApiObjectCommand(ObjCmdPath,ObjCmd,(char*)json_object_to_json_string(pjParamObj),NULL);
									}else{ //for implement customer command
										if(CustomizedAction != NULL){
											ret = CustomizedAction(ObjCmdPath,ObjCmd,pjParamObj,NULL);
										}else{
											ret =  ZCFG_INVALID_OBJECT;
										}
									}
								}else{
									ret = DMFeApiObjectSet(pObjPath,(char*)json_object_to_json_string(pjParamObj),NULL);
									if(ret != ZCFG_SUCCESS){
										if(CustomizedAction != NULL){
											ret = CustomizedAction(pObjPath,"PUT",pjParamObj,NULL);
										}
									}
								}
							}else{
								ret =  ZCFG_INTERNAL_ERROR;
							}
						}else{
							ret =  ZCFG_INTERNAL_ERROR;
						}
						if(ret != ZCFG_SUCCESS)
							break;
					}
				}else{
					ret =  ZCFG_INTERNAL_ERROR;
				}
			}
		}
	}else{
		 ret =  ZCFG_INTERNAL_ERROR;
	}
	return ret;
}

zcfgRet_t zcfgFeDalDMGenericActionPost(struct json_object *Jobj, char *replyMsg, size_t replyMsgSize ,Customized_Action_Function CustomizedAction)
{
	zcfgRet_t ret = ZCFG_SUCCESS;
	char *pObjPath = NULL;
	struct json_object *pjDataObj = NULL;
	struct json_object *pjResultObj = NULL;
	struct json_object *pjParamObj = NULL;
	//ZLOG_INFO("input --- %s \n ",json_object_to_json_string(Jobj));
	pjDataObj =  json_object_object_get(Jobj, "data");
	if(pjDataObj != NULL){
		if ( NULL != json_object_object_get(pjDataObj, "_path") ){
			pObjPath = (char*)json_object_get_string(json_object_object_get(pjDataObj, "_path"));
			char  ObjCmdPath[DM_OBJ_PATH_MAX] = {0};
			char  ObjCmd[DM_OBJ_NAME_MAX] = {0};
			if(DMUtilApi_ParserObjCmd(pObjPath,ObjCmdPath,ObjCmd)){
				if(DMUtilApi_IsObjCmdSupport(ObjCmdPath,ObjCmd)){
					ret = DMFeApiObjectCommand(ObjCmdPath,ObjCmd,(char*)json_object_to_json_string(pjDataObj),NULL);
				}else{ //for implement customer command
					if(CustomizedAction != NULL){
						ret = CustomizedAction(ObjCmdPath,ObjCmd,pjDataObj,NULL);
					}else{
						ret =  ZCFG_INVALID_OBJECT;
					}
				}
			}else{
				ret =  DMFeApiObjectAdd(pObjPath,(char*)json_object_to_json_string(pjDataObj),&pjResultObj);
				if(ret == ZCFG_SUCCESS){
					if(pjResultObj != NULL){
						struct json_object *pjObjValue;
						pjObjValue = json_object_object_get(pjResultObj, "add_object");
						if(pjObjValue != NULL){
							snprintf(replyMsg, replyMsgSize,"%s",json_object_get_string(pjObjValue));
						}
						json_object_put(pjResultObj);
					}
				}else{
					if(CustomizedAction != NULL){
						ret = CustomizedAction(pObjPath,"POST",pjDataObj,&pjResultObj);
						if(ret == ZCFG_SUCCESS){
							struct json_object *pjObjValue;
							pjObjValue = json_object_object_get(pjResultObj, "add_object");
							if(pjObjValue != NULL){
								snprintf(replyMsg, replyMsgSize,"%s",json_object_get_string(pjObjValue));
							}
							json_object_put(pjResultObj);
						}
					}
				}
			}
		}else{ //Multi-Objects add data.objectX._path
			char  ObjAddPath[DM_OBJ_PATH_MAX] = {0};
			char  ObjName[DM_OBJ_NAME_MAX] = {0};
			int obj_cnt = 0;
			int obj_total = json_object_object_length(pjDataObj);
			if(obj_total > 0){
				for(obj_cnt = 0;obj_cnt < obj_total;obj_cnt++){
					snprintf(ObjName, sizeof(ObjName),"object%d",obj_cnt);
					pjParamObj = json_object_object_get(pjDataObj,ObjName);
					if(pjParamObj != NULL){
						if ( NULL != json_object_object_get(pjParamObj, "_path") ){
							pObjPath = (char*)json_object_get_string(json_object_object_get(pjParamObj, "_path"));
							char  ObjCmdPath[DM_OBJ_PATH_MAX] = {0};
							char  ObjCmd[DM_OBJ_NAME_MAX] = {0};
							if(DMUtilApi_ParserObjCmd(pObjPath,ObjCmdPath,ObjCmd)){
								if(DMUtilApi_IsObjCmdSupport(ObjCmdPath,ObjCmd)){
									ret = DMFeApiObjectCommand(ObjCmdPath,ObjCmd,(char*)json_object_to_json_string(pjParamObj),NULL);
								}else{ //for implement customer command
									if(CustomizedAction != NULL){
										ret = CustomizedAction(ObjCmdPath,ObjCmd,pjParamObj,NULL);
									}else{
										ret =  ZCFG_INVALID_OBJECT;
									}
								}
							}else{
								ret =  DMFeApiObjectAdd(pObjPath,(char*)json_object_to_json_string(pjParamObj),&pjResultObj);
								if(ret == ZCFG_SUCCESS){
									if(pjResultObj != NULL){
										struct json_object *pjObjValue;
										pjObjValue = json_object_object_get(pjResultObj, "add_object");
										if(pjObjValue != NULL){
											snprintf(ObjAddPath, sizeof(ObjAddPath),"%s",json_object_get_string(pjObjValue));
										}
										json_object_put(pjResultObj);
									}
								}else{
									if(CustomizedAction != NULL){
										ret = CustomizedAction(pObjPath,"POST",pjParamObj,&pjResultObj);
										if(ret == ZCFG_SUCCESS){
											struct json_object *pjObjValue;
											pjObjValue = json_object_object_get(pjResultObj, "add_object");
											if(pjObjValue != NULL){
												snprintf(ObjAddPath, sizeof(ObjAddPath),"%s",json_object_get_string(pjObjValue));
											}
											json_object_put(pjResultObj);
										}
									}
								}
							}
						}else{
							ret =  ZCFG_INTERNAL_ERROR;
						}
					}else{
						ret =  ZCFG_INTERNAL_ERROR;
					}
					if(ret != ZCFG_SUCCESS)
						break;
				}
			}else{
				ret =  ZCFG_INTERNAL_ERROR;
			}
		}
	}else{
		ret =  ZCFG_INTERNAL_ERROR;
	}
    return ret;
}
zcfgRet_t zcfgFeDalDMGenericActionDelete(struct json_object *Jobj, char *replyMsg,Customized_Action_Function CustomizedAction)
{
	zcfgRet_t ret = ZCFG_SUCCESS;
	char *pObjPath = NULL;
	//ZLOG_INFO("input --- %s \n ",json_object_to_json_string(Jobj));
	if ( NULL != json_object_object_get(Jobj, "_path") ){
		pObjPath = (char*)json_object_get_string(json_object_object_get(Jobj, "_path"));
		ret =  DMFeApiObjectDelete(pObjPath,NULL);
		if(ret != ZCFG_SUCCESS){
			if(CustomizedAction != NULL){
				ret = CustomizedAction(pObjPath,"DELETE",NULL,NULL);
			}
		}
	}else{
		 ret =  ZCFG_INTERNAL_ERROR;
	}
	return ret;

}

zcfgRet_t zcfgFeDalDMGenericAction(const char *method, struct json_object *Jobj, struct json_object *Jarray, char *replyMsg, size_t replyMsgSize)
{
    zcfgRet_t ret = ZCFG_SUCCESS;
	if (!method || !Jobj)
	{
		return ZCFG_INTERNAL_ERROR;
	}
	if (!strcmp(method, "PUT")){
		ret = zcfgFeDalDMGenericActionPut(Jobj, replyMsg,NULL);
	}
	else if (!strcmp(method, "GET")){
		ret = zcfgFeDalDMGenericActionGet(Jobj, Jarray, replyMsg,NULL);
	}
	else if (!strcmp(method, "POST")){
		ret = zcfgFeDalDMGenericActionPost(Jobj, replyMsg, replyMsgSize, NULL);
	}
	else if (!strcmp(method, "DELETE")){
		ret = zcfgFeDalDMGenericActionDelete(Jobj, replyMsg,NULL);
	}
    return ret;
}
