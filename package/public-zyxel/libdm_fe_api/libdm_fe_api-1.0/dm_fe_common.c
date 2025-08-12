#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "dm_fe_define.h"
#include "dm_fe_common.h"
int ParserObjPathAndFilterRule(char *pInObjPath,char *pOutObjPath,char *pOutFilterRule){
	int err = ZCFG_SUCCESS;
	char *pfiter_S,*pfiter_E;
	if(pInObjPath != NULL && pOutObjPath != NULL){
		pfiter_S = strchr(pInObjPath,'{');
		pfiter_E = strrchr(pInObjPath,'}');
		if(pfiter_S != NULL && pfiter_E != NULL){
			if(pOutFilterRule != NULL){
				if((pfiter_E-pfiter_S) + 1 < DM_OBJ_FILTER_RULE_MAX){
					strncpy(pOutFilterRule,pfiter_S,(pfiter_E-pfiter_S)+1);
				}else{
					strncpy(pOutFilterRule,pfiter_S,DM_OBJ_FILTER_RULE_MAX -1);
				}
			}
			if((pfiter_S-pInObjPath) < DM_OBJ_PATH_MAX){
				strncpy(pOutObjPath,pInObjPath,(pfiter_S-pInObjPath));
			}else{
				strncpy(pOutObjPath,pInObjPath,DM_OBJ_PATH_MAX-1);
			}

		}else{
			strncpy(pOutObjPath,pInObjPath,DM_OBJ_PATH_MAX-1);
		}
	}else
		err = ZCFG_INTERNAL_ERROR;
	return err;
}
int GetFilterParams(char *pInFilterRule,char *pOutFilterName){
	char *pfiter_S,*pfiter_E;
	char filter_rule[DM_OBJ_FILTER_RULE_MAX] = {0};
	char out_filter_name[DM_OBJ_FILTER_NAME_MAX] = {0};
	if(pInFilterRule != NULL && pOutFilterName != NULL){
		if(strlen(pInFilterRule) > 0){
			pfiter_S = strchr(pInFilterRule,'{');
			pfiter_E = strrchr(pInFilterRule,'}');
			if(pfiter_S != NULL && pfiter_E != NULL){
				if((pfiter_E-pfiter_S) < DM_OBJ_FILTER_RULE_MAX){
					strncpy(filter_rule,pfiter_S+1,(pfiter_E-pfiter_S)-1);
				}else{
					strncpy(filter_rule,pfiter_S+1,DM_OBJ_FILTER_RULE_MAX-1);
				}
				char *pch;
				char Name[DM_OBJ_PARAM_NAME_MAX] ={0};
				int name_offset = 0;
				int brackets_cnt = 0; // []
				int braces_cnt = 0; // {}
				pch = filter_rule;
				while( *pch != '\0' ) {
					 if(*pch != ' '){ // skip space
						 if(*pch == '{') {
							 braces_cnt++;
						 }else if(*pch == '['){
							 brackets_cnt++;
						 }
						 if(braces_cnt > 0 || brackets_cnt > 0){
							Name[name_offset] = *pch;
							if(*pch == '}') {
								braces_cnt--;
							}else if(*pch == ']'){
								brackets_cnt--;
							}
							name_offset++;
							if(name_offset >= DM_OBJ_PARAM_NAME_MAX){
								name_offset = 0;
							}
						 } else {
							 if(*pch != ','){
								 Name[name_offset] = *pch;
								 name_offset++;
								 if(name_offset >= DM_OBJ_PARAM_NAME_MAX){
									name_offset = 0;
								 }
							 }else{
								 Name[name_offset] = '\0';
								 if(strchr(Name,'{') == NULL && strchr(Name,'[') == NULL){
									 if(strlen(out_filter_name) > 0){
										 strncat(out_filter_name,",",1);
										 strncat(out_filter_name,Name,strlen(Name));
									 }else{
										 strncat(out_filter_name,"{",1);
										 strncat(out_filter_name,Name,strlen(Name));
									 }
								 }
								 memset(Name,0,sizeof(Name));
								 name_offset = 0;
							 }
						 }
					 }
					 pch++;
				}
				if(strlen(Name) > 0){
					if(strchr(Name,'{') == NULL && strchr(Name,'[') == NULL){
						 if(strlen(out_filter_name) > 0){
							 strncat(out_filter_name,",",1);
							 strncat(out_filter_name,Name,strlen(Name));
						 }else{
							 strncat(out_filter_name,"{",1);
							 strncat(out_filter_name,Name,strlen(Name));
						 }
					}
					strncat(out_filter_name,"}",1);
				}
				if(strlen(out_filter_name) > 1){
					snprintf(pOutFilterName,DM_OBJ_FILTER_NAME_MAX,"%s",out_filter_name);
				}
				return strlen(pOutFilterName);
			}
		}
	}
	return -1;
}
int GetFilterObjects(char *pInFilterRule,char *pOutFilterName){
	char *pfiter_S,*pfiter_E;
	char filter_rule[DM_OBJ_FILTER_RULE_MAX] = {0};
	char out_filter_name[DM_OBJ_FILTER_NAME_MAX] = {0};
	if(pInFilterRule != NULL && pOutFilterName != NULL){
		if(strlen(pInFilterRule) > 0){
			pfiter_S = strchr(pInFilterRule,'{');
			pfiter_E = strrchr(pInFilterRule,'}');
			if(pfiter_S != NULL && pfiter_E != NULL){
				if((pfiter_E-pfiter_S) < DM_OBJ_FILTER_RULE_MAX){
					strncpy(filter_rule,pfiter_S+1,(pfiter_E-pfiter_S)-1);
				}else{
					strncpy(filter_rule,pfiter_S+1,DM_OBJ_FILTER_RULE_MAX-1);
				}
				char *pch;
				char *pstr_end;
				char check_char = 0;
				char Name[DM_OBJ_NAME_MAX] ={0};
				int name_offset = 0;
				int brackets_cnt = 0; // []
				int braces_cnt = 0; // {}
				pch = filter_rule;
				while( *pch != '\0' ) {
					 if(*pch != ' '){ // skip space
						 if(*pch == '{') {
							 braces_cnt++;
							 if(check_char == 0){
								 check_char = *pch;
							 }
						 }else if(*pch == '['){
							 brackets_cnt++;
							 if(check_char == 0){
								 check_char = *pch;
							 }
						 }
						 if(braces_cnt > 0 || brackets_cnt > 0){
							Name[name_offset] = *pch;
							if(*pch == '}') {
								braces_cnt--;
							}else if(*pch == ']'){
								brackets_cnt--;
							}
							name_offset++;
							if(name_offset >= DM_OBJ_NAME_MAX){
								name_offset = 0;
							}
						 } else {
							 if(*pch != ','){
								 Name[name_offset] = *pch;
								 name_offset++;
								 if(name_offset >= DM_OBJ_NAME_MAX){
									name_offset = 0;
								 }
							 }else{
								 Name[name_offset] = '\0';
								 if(check_char == '{'){
									 pstr_end = strchr(Name,'{');
									 if(pstr_end != NULL && strrchr(Name,'}') != NULL){
										 *pstr_end = '\0';
										 if(strlen(out_filter_name) > 0){
											 strncat(out_filter_name,",",1);
											 strncat(out_filter_name,Name,strlen(Name));
										 }else{
											 strncat(out_filter_name,"{",1);
											 strncat(out_filter_name,Name,strlen(Name));
										 }
									 }
								 }
								 if(check_char == '['){
									 pstr_end = strchr(Name,'[');
									 if(pstr_end != NULL && strrchr(Name,']') != NULL){
										 *pstr_end = '\0';
										 if(strlen(out_filter_name) > 0){
											 strncat(out_filter_name,",",1);
											 strncat(out_filter_name,Name,strlen(Name));
										 }else{
											 strncat(out_filter_name,"{",1);
											 strncat(out_filter_name,Name,strlen(Name));
										 }
									 }
								 }
								 check_char = 0;
								 memset(Name,0,sizeof(Name));
								 name_offset = 0;
							 }
						 }
					 }
					 pch++;
				}
				if(strlen(Name) > 0){
					if(check_char == '{'){
						pstr_end = strchr(Name,'{');
						if(pstr_end != NULL && strrchr(Name,'}') != NULL){
							 *pstr_end = '\0';
							 if(strlen(out_filter_name) > 0){
								 strncat(out_filter_name,",",1);
								 strncat(out_filter_name,Name,strlen(Name));
							 }else{
								 strncat(out_filter_name,"{",1);
								 strncat(out_filter_name,Name,strlen(Name));
							 }
						}
					}
					if(check_char == '['){
						pstr_end = strchr(Name,'[');
						if(pstr_end != NULL && strrchr(Name,']') != NULL){
							 *pstr_end = '\0';
							 if(strlen(out_filter_name) > 0){
								 strncat(out_filter_name,",",1);
								 strncat(out_filter_name,Name,strlen(Name));
							 }else{
								 strncat(out_filter_name,"{",1);
								 strncat(out_filter_name,Name,strlen(Name));
							 }
						}

				   }
				   strncat(out_filter_name,"}",1);
				}
				if(strlen(out_filter_name) > 1){
					snprintf(pOutFilterName,DM_OBJ_FILTER_NAME_MAX,"%s",out_filter_name);
				}
				return strlen(pOutFilterName);
			}
		}
	}
	return -1;
}

int GetFilterRuleByObjName(char *pInFilterRule,char *pInObjName,char *pOutFilterRule){
	char *pfiter_S,*pfiter_E;
	char filter_rule[DM_OBJ_FILTER_RULE_MAX] = {0};
	char out_filter_rule[DM_OBJ_FILTER_RULE_MAX] = {0};
	if(pInFilterRule != NULL && pOutFilterRule != NULL){
		if(strlen(pInFilterRule) > 0){
			pfiter_S = strchr(pInFilterRule,'{');
			pfiter_E = strrchr(pInFilterRule,'}');
			if(pfiter_S != NULL && pfiter_E != NULL){
				strncat(out_filter_rule,"{",1);
				if((pfiter_E-pfiter_S) < DM_OBJ_FILTER_RULE_MAX){
					strncpy(filter_rule,pfiter_S+1,(pfiter_E-pfiter_S)-1);
				}else{
					strncpy(filter_rule,pfiter_S+1,DM_OBJ_FILTER_RULE_MAX-1);
				}
				char *pch;
				char Name[DM_OBJ_FILTER_NAME_MAX] ={0};
				int name_offset = 0;
				char check_char = 0;
				int brackets_cnt = 0; // []
				int braces_cnt = 0; // {}
				pch = filter_rule;
				while( *pch != '\0' ) {
					 if(*pch != ' '){ // skip space
						 if(*pch == '{') {
							 braces_cnt++;
							 if(check_char == 0){
								 check_char = *pch;
							 }
						 }else if(*pch == '['){
							 brackets_cnt++;
							 if(check_char == 0){
								 check_char = *pch;
							 }
						 }
						 if(braces_cnt > 0 || brackets_cnt > 0){
							Name[name_offset] = *pch;
							if(*pch == '}') {
								braces_cnt--;
							}else if(*pch == ']'){
								brackets_cnt--;
							}
							name_offset++;
							if(name_offset >= DM_OBJ_FILTER_NAME_MAX){
								name_offset = 0;
							}
						 } else {
							 if(*pch != ','){
								 Name[name_offset] = *pch;
								 name_offset++;
								 if(name_offset >= DM_OBJ_FILTER_NAME_MAX){
									name_offset = 0;
								 }
							 }else{
								 Name[name_offset] = '\0';
								 if(strncmp(Name,pInObjName,strlen(pInObjName)) == 0){
									 break;
								 }else{
									 check_char = 0;
									 memset(Name,0,sizeof(Name));
									 name_offset = 0;
								 }
							 }
						 }
					 }
					 pch++;
				}
				if(strlen(Name) > 0){
					char *prule_s,*prule_e;
					int len;
					if(check_char == '{'){
						prule_s = strchr(Name,'{');
						prule_e = strrchr(Name,'}');
						if(prule_s != NULL && prule_e != NULL){
							 len = prule_e - prule_s;
							 if(len > 1){
								len--;
								strncat(out_filter_rule,prule_s+1,len);
							 }
							 strncat(out_filter_rule,"}",1);
						}
					}
					if(check_char == '['){
					   prule_s = strchr(Name,'[');
					   prule_e = strrchr(Name,']');
					   if(prule_s != NULL && prule_e != NULL){
						  len = prule_e - prule_s;
						  if(len > 1){
							  len--;
							  strncat(out_filter_rule,prule_s+1,len);
						  }
						  strncat(out_filter_rule,"}",1);
					   }
					}
				}
				if(strlen(out_filter_rule) > 1){
					snprintf(pOutFilterRule,DM_OBJ_FILTER_RULE_MAX,"%s",out_filter_rule);
				}
				return strlen(pOutFilterRule);
			}
		}
	}
	return -1;
}

bool IsFilterName(char *pInFilterRule,char *pInName){
	bool ret = false;
	char *pfiter_S,*pfiter_E;
	char filter_rule[DM_OBJ_FILTER_RULE_MAX] = {0};
	if(pInFilterRule != NULL){
		if(strlen(pInFilterRule) > 0){
			pfiter_S = strchr(pInFilterRule,'{');
			pfiter_E = strrchr(pInFilterRule,'}');
			if(pfiter_S != NULL && pfiter_E != NULL){
				if((pfiter_E-pfiter_S) < DM_OBJ_FILTER_RULE_MAX){
					strncpy(filter_rule,pfiter_S+1,(pfiter_E-pfiter_S)-1);
				}else{
					strncpy(filter_rule,pfiter_S+1,DM_OBJ_FILTER_RULE_MAX-1);
				}
				char *pName = NULL;
				pName = strtok(filter_rule, ",");
				while( pName != NULL ) {
					 if(strcmp(pName,pInName) == 0){
						 ret = true;
						 break;
					 }
					 pName = strtok(NULL, ",");
				}
			}
		}
	}
	return ret;
}
int ParserRootPath(char *pInObjPath,char *pOutObjPath){
	int err = ZCFG_SUCCESS;
	char *pdot;
	if(pInObjPath != NULL && pOutObjPath != NULL){
		if (strncmp(pInObjPath, "Device.", 7) != 0){
			if(strcmp(pInObjPath,"Device") == 0){
				snprintf(pOutObjPath,DM_OBJ_PATH_MAX, "%s", pInObjPath);
			}else {
				snprintf(pOutObjPath,DM_OBJ_PATH_MAX, "%s.%s", "Device", pInObjPath);
			}
		}else{
			snprintf(pOutObjPath,DM_OBJ_PATH_MAX, "%s", pInObjPath);
		}
		pdot = pOutObjPath + strlen(pOutObjPath)-1;
		if(*pdot == '.'){
			*pdot = '\0';
		}
	}else
		err = ZCFG_INTERNAL_ERROR;
	return err;
}
bool IsObjectIndex(char *pObjPath){
	bool ret = false;
	int oid;
	objIndex_t objIid;
	IID_INIT(objIid);
	oid = zcfgFeEnhanceObjNameToObjId(pObjPath, &objIid);
	if(!RDM_OID_IS_INVALID(oid)){
		int attrVal = zcfgFeObjAttrGet(oid);
		if(attrVal & ATTR_INDEXNODE){
			ret = true;
			char *pobj_i;
			pobj_i= strrchr(pObjPath,'.') + 1;
			if(*pobj_i == 'i' && *(pobj_i-1) == '.'){
				ret = true;
			}else{
				int num;
				num = atoi(pobj_i);
				if(num > 0 && *(pobj_i-1) == '.'){
					ret = false;
				}
			}

		}
	}
	return ret;
}

int ParserObjectPath(char *pInObjPath,char *pOutObjPath,char *pOutObjName,objIndex_t *pobjIndex){
	int err = ZCFG_SUCCESS;
	char *pParamName = NULL;
	char *pObjName = NULL;
	int num;
	char obj_path[DM_OBJ_PATH_MAX] = {0};
	strncpy(obj_path,pInObjPath,DM_OBJ_PATH_MAX-1);
	pParamName = strrchr(obj_path,'.');
	if(pParamName != NULL){
		strncpy(pOutObjName,pParamName+1,DM_OBJ_PARAM_NAME_MAX-1);
		*pParamName = '\0';
		pObjName = strtok(obj_path, ".");
		while( pObjName != NULL ) {
			 num = atoi(pObjName);
			 if(num > 0){
				 pobjIndex->idx[pobjIndex->level] = num;
				 pobjIndex->level++;
			 }
			 strncat(pOutObjPath,pObjName,strlen(pObjName));
			 pObjName = strtok(NULL, ".");
			 if(pObjName != NULL){
				 strncat(pOutObjPath,".",strlen(".")+1);
			 }
		}
	}else{
		err = ZCFG_INTERNAL_ERROR;
	}
	return err;
}

int ParserObjectParamName(char *pInObjPath,char *pOutParamName){
	int err = ZCFG_SUCCESS;
	char *pParamName = NULL;
	char obj_path[DM_OBJ_PATH_MAX] = {0};
	strncpy(obj_path,pInObjPath,DM_OBJ_PATH_MAX-1);
	pParamName = strrchr(obj_path,'.');
	if(pParamName != NULL){
		strncpy(pOutParamName,pParamName+1,DM_OBJ_PARAM_NAME_MAX-1);
		*pParamName = '\0';
	}else{
		err = ZCFG_INTERNAL_ERROR;
	}
	return err;
}

int GetObjectNumOfEntries(char *pObjPath){
	int number = 0;
	int oid;
	char obj_path[DM_OBJ_PATH_MAX] = {0};
	char param_name[DM_OBJ_PARAM_NAME_MAX] = {0};
	objIndex_t objIid;
	IID_INIT(objIid);
	ParserObjectPath(pObjPath,obj_path,param_name,&objIid);
	oid = zcfgFeEnhanceObjNameToObjId(obj_path, &objIid);
	if(!RDM_OID_IS_INVALID(oid)){
		strncat(param_name,"NumberOfEntries",strlen("NumberOfEntries"));
		struct json_object *pjObj = NULL;
		struct json_object *pjParamValue = NULL;
		int ParamType;
		if(zcfgFeObjJsonGetWithoutUpdate(oid, &objIid, &pjObj) == ZCFG_SUCCESS){
			pjParamValue = json_object_object_get(pjObj, param_name);
			if(pjParamValue != NULL){
				ParamType = json_object_get_type(pjParamValue);
				if(ParamType == json_type_int){
					number = json_object_get_int(pjParamValue);
				}
			}
			json_object_put(pjObj);
		}
	}
	return number;
}
int GetObjectUpperPath(char *pIn_obj_path,char *pOut_obj_path,int upper_cnt){
	int err = ZCFG_SUCCESS;
	char *pdot = NULL;
	int cnt = 0;
	char out_obj_path[DM_OBJ_PATH_MAX] = {0};
	strncpy(out_obj_path,pIn_obj_path,DM_OBJ_PATH_MAX-1);
	do{
		pdot = strrchr(out_obj_path,'.');
		if(pdot != NULL){
			*pdot = '\0';
			cnt++;
		}else{
			break;
		}
	}while(cnt < upper_cnt);
	if(cnt == upper_cnt){
		strncpy(pOut_obj_path,out_obj_path,DM_OBJ_PATH_MAX-1);
	}else{
		return ZCFG_INTERNAL_ERROR;
	}
	return err;
}
bool IsGetObjectALL(char *pObjPath){
	bool ret = false;
	char *pdot;
	pdot = pObjPath + strlen(pObjPath)-1;
	if(*pdot == '.'){
		ret = true;
	}
	return ret;
}


int GetObjectIdxByAlias(char *pjObjPath,char *pAliasName,char *pOutNumIdx){
	int err = ZCFG_SUCCESS;
	int number = 0;
	char obj_path[DM_OBJ_PATH_MAX] ={0};
	number = GetObjectNumOfEntries(pjObjPath);
	if(number > 0){
		int num_cnt = 0;
		int index;
		int oid = 0;
		objIndex_t objIid;
		for(index=1;index <= NUMBER_OF_ENTRIES_MAX;index++){
			if(num_cnt < number){
				snprintf(obj_path,DM_OBJ_PATH_MAX,"%s.%d",pjObjPath,index);
				IID_INIT(objIid);
				oid = zcfgFeEnhanceObjNameToObjId(obj_path, &objIid);
				if(!RDM_OID_IS_INVALID(oid)){
					struct json_object *pjobj = NULL;
					struct json_object *pjvalue = NULL;
					err = zcfgFeObjJsonGetWithoutUpdate(oid, &objIid, &pjobj);
					if(err == ZCFG_SUCCESS){
						pjvalue = json_object_object_get(pjobj, "Alias");
						if(pjvalue != NULL){
							if(strcmp(json_object_get_string(pjvalue),pAliasName) == 0){
								snprintf(pOutNumIdx,32,"%d",index);
								json_object_put(pjobj);
								break;
							}
						}
						json_object_put(pjobj);
						pjobj = NULL;
						num_cnt++;
					}
				}
			}else{
				break;
			}
		}
		if(strlen(pOutNumIdx) <= 0){
			err = ZCFG_INTERNAL_ERROR;
		}
	}
	return err;
}
int ParserAliasPath(char *pInObjPath,char *pOutObjPath){
	int  err = ZCFG_SUCCESS;
	char in_obj_path[DM_OBJ_PATH_MAX] = {0};
	char out_obj_path[DM_OBJ_PATH_MAX] = {0};
	char *pobj_next_path = NULL;
	char *pobj_name = NULL;
	char *psearch_dot;

	strncpy(in_obj_path,pInObjPath,DM_OBJ_PATH_MAX-1);
	pobj_next_path = in_obj_path;
	psearch_dot = strchr(pobj_next_path,'.');
	do {
		if(psearch_dot != NULL){
			pobj_name = pobj_next_path;
			*psearch_dot = '\0';
			psearch_dot++;
			pobj_next_path = psearch_dot;
		}else{
			pobj_name = pobj_next_path;
		}
		strncat(out_obj_path,pobj_name,strlen(pobj_name));
		if(strcmp(out_obj_path,"Device") != 0){
			if(IsObjectIndex(out_obj_path)){
				char *palias_name = NULL;
				int num;
				char num_idx[32] = {0};
				psearch_dot = strchr(pobj_next_path,'.');
				if(psearch_dot != NULL){
					 palias_name = pobj_next_path;
					*psearch_dot = '\0';
					 psearch_dot++;
					 pobj_next_path = psearch_dot;
				}else{
					 palias_name = pobj_next_path;
					 pobj_next_path = NULL;
				}
				if(strlen(palias_name) > 0){
					num = atoi(palias_name);
					if(num > 0){
						 strncat(out_obj_path,".",1);
						 strncat(out_obj_path,palias_name,strlen(palias_name));
					}else{
						 err = GetObjectIdxByAlias(out_obj_path,palias_name,num_idx);
						 if(err == ZCFG_SUCCESS){
							strncat(out_obj_path,".",1);
							strncat(out_obj_path,num_idx,strlen(num_idx));
						 }else
							 break;
					}
				}
			}
		}else{
			if(psearch_dot == NULL){
				break;
			}
		}
		if(err == ZCFG_SUCCESS){
			if(pobj_next_path != NULL){
				psearch_dot = strchr(pobj_next_path,'.');
				if(psearch_dot != NULL){
					strncat(out_obj_path,".",1);
				}else{
					pobj_name = pobj_next_path;
					if(strlen(pobj_name) > 0){
						strncat(out_obj_path,".",1);
						strncat(out_obj_path,pobj_name,strlen(pobj_name));
					}
				}
			}
		}
	}while(psearch_dot != NULL);

	if(err == ZCFG_SUCCESS){
		snprintf(pOutObjPath,DM_OBJ_PATH_MAX,"%s",out_obj_path);
	}
	return err;
}

int  CopyObjectValue(json_object *pjSrcValue,json_object **pjDstValue){
	int err = ZCFG_SUCCESS;
	int type;
	if(pjSrcValue != NULL  && pjDstValue != NULL){
		*pjDstValue = json_tokener_parse(json_object_to_json_string(pjSrcValue));
		if(*pjDstValue == NULL){
			err = ZCFG_INTERNAL_ERROR;
		}
	}else{
		err = ZCFG_INTERNAL_ERROR;
	}
	return err;
}

int GetObjectParamAttr(char *pObjPath,char *pParamName){
	int attrVal = 0;
	int oid;
	objIndex_t objIid;
	IID_INIT(objIid);
	oid = zcfgFeEnhanceObjNameToObjId(pObjPath, &objIid);
	if(!RDM_OID_IS_INVALID(oid)){
		attrVal = zcfgFeParamAttrGetByName(oid, pParamName);
	}
	return attrVal;
}

bool SetCompareObjectValue(json_object *pjValue,char *pNewValue){
	bool ret = false;
	int type;
	type = json_object_get_type(pjValue);
	switch(type){
		case json_type_boolean:{
			bool old_bool,new_bool;
			old_bool = json_object_get_boolean(pjValue);
			if(strncasecmp(pNewValue,"true",4) == 0){
				new_bool = true;
			}else if(strncasecmp(pNewValue,"false",5) == 0){
				new_bool = false;
			}else{
				int int_new_bool;
				int_new_bool = atoi(pNewValue);
				if(int_new_bool == 1){
					new_bool = true;
				}else{
					new_bool = false;
				}
			}
			if(old_bool != new_bool){
				json_object_set_boolean(pjValue,new_bool);
				ret = true;
			}
		}
		break;
		case json_type_time:
		case json_type_base64:
		case json_type_hex:
		case json_type_string:{
			char *pold_str;
			pold_str =(char*)json_object_get_string(pjValue);
			if(strcmp(pNewValue,pold_str) != 0){
				json_object_set_string_len(pjValue,pNewValue,strlen(pNewValue)+1);
				ret = true;
			}
		}
		break;
		case json_type_int:{
			int int_old_value;
			int int_new_value;
			int_old_value =(int)json_object_get_int(pjValue);
			int_new_value = atoi(pNewValue);
			if(int_new_value != int_old_value){
				json_object_set_int(pjValue,int_new_value);
				ret = true;
			}
		}
		break;
		case json_type_uint8:
		case json_type_uint16:
		case json_type_uint32:{
			unsigned int uint_old_value;
			unsigned int uint_new_value;
			uint_old_value =(unsigned int)json_object_get_int(pjValue);
			uint_new_value = strtoul(pNewValue, NULL, 10);
			if(uint_new_value != uint_old_value){
				json_object_set_int(pjValue,uint_new_value);
				ret = true;
			}
		}
		break;
		case json_type_ulong:{
			unsigned long long ull_old_value;
			unsigned long long ull_new_value;
			ull_old_value =(unsigned long long)json_object_get_int64(pjValue);
			ull_new_value = strtoull(pNewValue, NULL, 10);
			if(ull_new_value != ull_old_value){
				json_object_set_int64(pjValue,ull_new_value);
				ret = true;
			}
		}
		break;
		default:
			break;
	}
	return ret;
}
