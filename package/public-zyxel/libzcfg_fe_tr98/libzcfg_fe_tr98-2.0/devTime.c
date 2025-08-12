#include <json/json.h>

#include "zcfg_common.h"
#include "zcfg_fe_rdm_access.h"
#include "zcfg_fe_rdm_string.h"
#include "zcfg_fe_rdm_struct.h"
#include "zcmd_schema.h"
#include "zcfg_rdm_oid.h"
#include "zcfg_rdm_obj.h"
#include "zcfg_msg.h"
#include "zcfg_debug.h"
#include "zcfg_fe_tr98.h"
#include "devTime_parameter.h"

extern tr98Object_t tr98Obj[];

#ifdef CONFIG_ACGK_CUSTOMIZATION_TR069
void TimeZoneFormChange(int changetype, char *GMTTZ, char *LocalTZ){
   if(changetype == 0){
	if(strstr(LocalTZ, "+") != NULL){
		if (strcmp(LocalTZ, "IDLW+12")==0)
		    ZOS_STRNCPY(GMTTZ, "-12:00",sizeof(GMTTZ));
		else if(strcmp(LocalTZ, "SST+11")==0)
		    ZOS_STRNCPY(GMTTZ, "-11:00",sizeof(GMTTZ));
		else if(strcmp(LocalTZ, "HST+10")==0)
		    ZOS_STRNCPY(GMTTZ, "-10:00",sizeof(GMTTZ));
		else if(strcmp(LocalTZ, "AKST+9AKDT")==0)
			ZOS_STRNCPY(GMTTZ, "-09:00",sizeof(GMTTZ));
		else if(strcmp(LocalTZ, "PST+8PDT")==0)
			ZOS_STRNCPY(GMTTZ, "-08:00",sizeof(GMTTZ));
		else if(strcmp(LocalTZ, "MST+7")==0)
			ZOS_STRNCPY(GMTTZ, "-07:00",sizeof(GMTTZ));
		else if(strcmp(LocalTZ, "MST+7MDT")==0)
			ZOS_STRNCPY(GMTTZ, "-07:00",sizeof(GMTTZ));
		else if(strcmp(LocalTZ, "MST+7MDT2")==0)
			ZOS_STRNCPY(GMTTZ, "-07:00",sizeof(GMTTZ));
		else if(strcmp(LocalTZ, "CST+6CDT")==0)
			ZOS_STRNCPY(GMTTZ, "-06:00",sizeof(GMTTZ));
		else if(strcmp(LocalTZ, "CST+6CDT2")==0)
			ZOS_STRNCPY(GMTTZ, "-06:00",sizeof(GMTTZ));
		else if(strcmp(LocalTZ, "CST+6CDT3")==0)
			ZOS_STRNCPY(GMTTZ, "-06:00",sizeof(GMTTZ));
		else if(strcmp(LocalTZ, "CST+6")==0)
			ZOS_STRNCPY(GMTTZ, "-06:00",sizeof(GMTTZ));
		else if(strcmp(LocalTZ, "COT+5")==0)
			ZOS_STRNCPY(GMTTZ, "-05:00",sizeof(GMTTZ));
		else if(strcmp(LocalTZ, "EST+5EDT")==0)
			ZOS_STRNCPY(GMTTZ, "-05:00",sizeof(GMTTZ));
		else if(strcmp(LocalTZ, "EST+5EDT2")==0)
			ZOS_STRNCPY(GMTTZ, "-05:00",sizeof(GMTTZ));	
		else if(strcmp(LocalTZ, "AST+4ADT")==0)
			ZOS_STRNCPY(GMTTZ, "-04:00",sizeof(GMTTZ));
		else if(strcmp(LocalTZ, "BOT+4")==0)
			ZOS_STRNCPY(GMTTZ, "-04:00",sizeof(GMTTZ));
		else if(strcmp(LocalTZ, "CLT+4CLST")==0)
			ZOS_STRNCPY(GMTTZ, "-04:00",sizeof(GMTTZ));
		else if(strcmp(LocalTZ, "ART+4")==0)
			ZOS_STRNCPY(GMTTZ, "-04:00",sizeof(GMTTZ));
		else if(strcmp(LocalTZ, "NST+3:30NDT")==0)
			ZOS_STRNCPY(GMTTZ, "-03:30",sizeof(GMTTZ));
		else if(strcmp(LocalTZ, "BRT+3BRST")==0)
			ZOS_STRNCPY(GMTTZ, "-03:00",sizeof(GMTTZ));
		else if(strcmp(LocalTZ, "ART+3")==0)
			ZOS_STRNCPY(GMTTZ, "-03:00",sizeof(GMTTZ));
		else if(strcmp(LocalTZ, "CGT+3")==0)
			ZOS_STRNCPY(GMTTZ, "-03:00",sizeof(GMTTZ));
		else if(strcmp(LocalTZ, "MAT+2")==0)
			ZOS_STRNCPY(GMTTZ, "-02:00",sizeof(GMTTZ));
		else if(strcmp(LocalTZ, "AZOT+1AZOST")==0)
			ZOS_STRNCPY(GMTTZ, "-01:00",sizeof(GMTTZ));
		else if(strcmp(LocalTZ, "CVT+1")==0)
			ZOS_STRNCPY(GMTTZ, "-01:00",sizeof(GMTTZ));
	}
	else if(strstr(LocalTZ, "-") != NULL){
		if(strcmp(LocalTZ, "WET-0WEST")==0)
			ZOS_STRNCPY(GMTTZ, "-00:00",sizeof(GMTTZ));
		else if(strcmp(LocalTZ, "WET-0")==0)
			ZOS_STRNCPY(GMTTZ, "-00:00",sizeof(GMTTZ));
		else if(strcmp(LocalTZ, "GMT-0BST")==0)
			ZOS_STRNCPY(GMTTZ, "-00:00",sizeof(GMTTZ));
		else if(strcmp(LocalTZ, "GMT-0IST")==0)
			ZOS_STRNCPY(GMTTZ, "-00:00",sizeof(GMTTZ));
		else if(strcmp(LocalTZ, "WET-0WEST2")==0)
			ZOS_STRNCPY(GMTTZ, "-00:00",sizeof(GMTTZ));
		else if (strcmp(LocalTZ, "CET-1CEST")==0)
			ZOS_STRNCPY(GMTTZ, "+01:00",sizeof(GMTTZ));
		else if (strcmp(LocalTZ, "CET-1CEST2")==0)
			ZOS_STRNCPY(GMTTZ, "+01:00",sizeof(GMTTZ));
		else if (strcmp(LocalTZ, "CET-1CEST3")==0)
			ZOS_STRNCPY(GMTTZ, "+01:00",sizeof(GMTTZ));
		else if (strcmp(LocalTZ, "CET-1CEST4")==0)
			ZOS_STRNCPY(GMTTZ, "+01:00",sizeof(GMTTZ));
		else if(strcmp(LocalTZ, "WAT-1")==0)
			ZOS_STRNCPY(GMTTZ, "+01:00",sizeof(GMTTZ));
		else if(strcmp(LocalTZ, "EET-2EEST")==0)
			ZOS_STRNCPY(GMTTZ, "+02:00",sizeof(GMTTZ));
		else if(strcmp(LocalTZ, "EET-2EEST2")==0)
			ZOS_STRNCPY(GMTTZ, "+02:00",sizeof(GMTTZ));
		else if(strcmp(LocalTZ, "EET-2EEST3")==0)
			ZOS_STRNCPY(GMTTZ, "+02:00",sizeof(GMTTZ));
		else if(strcmp(LocalTZ, "CAT-2")==0)
			ZOS_STRNCPY(GMTTZ, "+02:00",sizeof(GMTTZ));
		else if(strcmp(LocalTZ, "SAST-2")==0)
			ZOS_STRNCPY(GMTTZ, "+02:00",sizeof(GMTTZ));
		else if(strcmp(LocalTZ, "EET-2EEST4")==0)
			ZOS_STRNCPY(GMTTZ, "+02:00",sizeof(GMTTZ));
		else if(strcmp(LocalTZ, "IST-2IDT")==0)
			ZOS_STRNCPY(GMTTZ, "+02:00",sizeof(GMTTZ));
		else if(strcmp(LocalTZ, "AST-3")==0)
			ZOS_STRNCPY(GMTTZ, "+03:00",sizeof(GMTTZ));
		else if(strcmp(LocalTZ, "AST-3-2")==0)
			ZOS_STRNCPY(GMTTZ, "+03:00",sizeof(GMTTZ));
		else if(strcmp(LocalTZ, "MSK-3MSD")==0)
			ZOS_STRNCPY(GMTTZ, "+03:00",sizeof(GMTTZ));
		else if(strcmp(LocalTZ, "EAT-3")==0)
			ZOS_STRNCPY(GMTTZ, "+03:00",sizeof(GMTTZ));
		else if(strcmp(LocalTZ, "TRT-3")==0)
			ZOS_STRNCPY(GMTTZ, "+03:00",sizeof(GMTTZ));
		else if(strcmp(LocalTZ, "IRST-3:30IRDT")==0)
			ZOS_STRNCPY(GMTTZ, "+03:30",sizeof(GMTTZ));
		else if(strcmp(LocalTZ, "GST-4")==0)
			ZOS_STRNCPY(GMTTZ, "+04:00",sizeof(GMTTZ));
		else if(strcmp(LocalTZ, "AZT-4AZST")==0)
			ZOS_STRNCPY(GMTTZ, "+04:00",sizeof(GMTTZ));
		else if(strcmp(LocalTZ, "AMT-4AMST")==0)
			ZOS_STRNCPY(GMTTZ, "+04:00",sizeof(GMTTZ));
		else if(strcmp(LocalTZ, "GET-4")==0)
			ZOS_STRNCPY(GMTTZ, "+04:00",sizeof(GMTTZ));
		else if(strcmp(LocalTZ, "AFT-4:30")==0)
			ZOS_STRNCPY(GMTTZ, "+04:30",sizeof(GMTTZ));
		else if(strcmp(LocalTZ, "YEKT-5YEKST")==0)
			ZOS_STRNCPY(GMTTZ, "+05:00",sizeof(GMTTZ));
		else if(strcmp(LocalTZ, "PKT-5")==0)
			ZOS_STRNCPY(GMTTZ, "+05:00",sizeof(GMTTZ));
		else if(strcmp(LocalTZ, "UZT-5")==0)
			ZOS_STRNCPY(GMTTZ, "+05:00",sizeof(GMTTZ));
		else if(strcmp(LocalTZ, "IST-5:30")==0)
			ZOS_STRNCPY(GMTTZ, "+05:30",sizeof(GMTTZ));
		else if(strcmp(LocalTZ, "NPT-5:45")==0)
			ZOS_STRNCPY(GMTTZ, "+05:45",sizeof(GMTTZ));
		else if(strcmp(LocalTZ, "ALMT-6")==0)
			ZOS_STRNCPY(GMTTZ, "+06:00",sizeof(GMTTZ));
		else if(strcmp(LocalTZ, "NOVT-6NOVST")==0)
			ZOS_STRNCPY(GMTTZ, "+06:00",sizeof(GMTTZ));
		else if(strcmp(LocalTZ, "BST-6")==0)
			ZOS_STRNCPY(GMTTZ, "+06:00",sizeof(GMTTZ));
		else if(strcmp(LocalTZ, "LKT-6")==0)
			ZOS_STRNCPY(GMTTZ, "+06:00",sizeof(GMTTZ));
		else if(strcmp(LocalTZ, "MMT-6:30")==0)
			ZOS_STRNCPY(GMTTZ, "+06:30",sizeof(GMTTZ));
		else if(strcmp(LocalTZ, "ICT-7")==0)
			ZOS_STRNCPY(GMTTZ, "+07:00",sizeof(GMTTZ));
		else if(strcmp(LocalTZ, "WIB-7")==0)
			ZOS_STRNCPY(GMTTZ, "+07:00",sizeof(GMTTZ));
		else if(strcmp(LocalTZ, "KRAT-7KRAST")==0)
			ZOS_STRNCPY(GMTTZ, "+07:00",sizeof(GMTTZ));
		else if(strcmp(LocalTZ, "HKT-8")==0)
			ZOS_STRNCPY(GMTTZ, "+08:00",sizeof(GMTTZ));
		else if(strcmp(LocalTZ, "CST-8")==0)
			ZOS_STRNCPY(GMTTZ, "+08:00",sizeof(GMTTZ));
		else if(strcmp(LocalTZ, "IRKT-8IRST")==0)
			ZOS_STRNCPY(GMTTZ, "+08:00",sizeof(GMTTZ));
		else if(strcmp(LocalTZ, "LUAT-8")==0)
			ZOS_STRNCPY(GMTTZ, "+08:00",sizeof(GMTTZ));
		else if(strcmp(LocalTZ, "MYT-8")==0)
			ZOS_STRNCPY(GMTTZ, "+08:00",sizeof(GMTTZ));
		else if(strcmp(LocalTZ, "SGT-8")==0)
			ZOS_STRNCPY(GMTTZ, "+08:00",sizeof(GMTTZ));
		else if(strcmp(LocalTZ, "WST-8")==0)
			ZOS_STRNCPY(GMTTZ, "+08:00",sizeof(GMTTZ));
		else if(strcmp(LocalTZ, "CST-8-2")==0)
			ZOS_STRNCPY(GMTTZ, "+08:00",sizeof(GMTTZ));
		else if(strcmp(LocalTZ, "JST-9")==0)
			ZOS_STRNCPY(GMTTZ, "+09:00",sizeof(GMTTZ));
		else if(strcmp(LocalTZ, "KST-9")==0)
			ZOS_STRNCPY(GMTTZ, "+09:00",sizeof(GMTTZ));
		else if(strcmp(LocalTZ, "YAKT-9YAKST")==0)
			ZOS_STRNCPY(GMTTZ, "+09:00",sizeof(GMTTZ));
		else if(strcmp(LocalTZ, "CST-9:30CDT")==0)
			ZOS_STRNCPY(GMTTZ, "+09:30",sizeof(GMTTZ));
		else if(strcmp(LocalTZ, "CST-9:30")==0)
			ZOS_STRNCPY(GMTTZ, "+09:30",sizeof(GMTTZ));
		else if(strcmp(LocalTZ, "EST-10")==0)
			ZOS_STRNCPY(GMTTZ, "+10:00",sizeof(GMTTZ));
		else if(strcmp(LocalTZ, "EST-10EDT")==0)
			ZOS_STRNCPY(GMTTZ, "+10:00",sizeof(GMTTZ));
		else if(strcmp(LocalTZ, "ChST-10")==0)
			ZOS_STRNCPY(GMTTZ, "+10:00",sizeof(GMTTZ));
		else if(strcmp(LocalTZ, "PGT-10")==0)
			ZOS_STRNCPY(GMTTZ, "+10:00",sizeof(GMTTZ));
		else if(strcmp(LocalTZ, "EST-10EDT2")==0)
			ZOS_STRNCPY(GMTTZ, "+10:00",sizeof(GMTTZ));
		else if(strcmp(LocalTZ, "VLAT-10VLAST")==0)
			ZOS_STRNCPY(GMTTZ, "+10:00",sizeof(GMTTZ));
		else if(strcmp(LocalTZ, "MAGT-11MAGST-11")==0)
			ZOS_STRNCPY(GMTTZ, "+11:00",sizeof(GMTTZ));
		else if(strcmp(LocalTZ, "SBT-11")==0)
			ZOS_STRNCPY(GMTTZ, "+11:00",sizeof(GMTTZ));
		else if(strcmp(LocalTZ, "NCT-11")==0)
			ZOS_STRNCPY(GMTTZ, "+11:00",sizeof(GMTTZ));
		else if(strcmp(LocalTZ, "NZST-12NZDT")==0)
			ZOS_STRNCPY(GMTTZ, "+12:00",sizeof(GMTTZ));
		else if(strcmp(LocalTZ, "PETT-12PETST")==0)
			ZOS_STRNCPY(GMTTZ, "+12:00",sizeof(GMTTZ));
		else if(strcmp(LocalTZ, "MHT-12")==0)
			ZOS_STRNCPY(GMTTZ, "+12:00",sizeof(GMTTZ));
		else if(strcmp(LocalTZ, "FJT-12FJST")==0)
			ZOS_STRNCPY(GMTTZ, "+12:00",sizeof(GMTTZ));
	} 		         
   }
   else if(changetype == 1){
	if(strstr(GMTTZ, "-") != NULL){
		if (strcmp(GMTTZ, "-12:00")==0)
			ZOS_STRNCPY(LocalTZ, "IDLW+12",sizeof(LocalTZ));
		else if(strcmp(GMTTZ, "-11:00")==0)
			ZOS_STRNCPY(LocalTZ, "SST+11",sizeof(LocalTZ));
		else if(strcmp(GMTTZ, "-10:00")==0)
			ZOS_STRNCPY(LocalTZ, "HST+10",sizeof(LocalTZ));
		else if(strcmp(GMTTZ, "-09:00")==0)
			ZOS_STRNCPY(LocalTZ, "AKST+9AKDT",sizeof(LocalTZ));
		else if(strcmp(GMTTZ, "-08:00")==0)
			ZOS_STRNCPY(LocalTZ, "PST+8PDT",sizeof(LocalTZ));
		else if(strcmp(GMTTZ, "-07:00")==0)
			ZOS_STRNCPY(LocalTZ, "MST+7",sizeof(LocalTZ));
		else if(strcmp(GMTTZ, "-06:00")==0)
			ZOS_STRNCPY(LocalTZ, "CST+6CDT",sizeof(LocalTZ));
		else if(strcmp(GMTTZ, "-05:00")==0)
			ZOS_STRNCPY(LocalTZ, "COT+5",sizeof(LocalTZ));
		else if(strcmp(GMTTZ, "-04:00")==0)
			ZOS_STRNCPY(LocalTZ, "AST+4ADT",sizeof(LocalTZ));
		else if(strcmp(GMTTZ, "-03:30")==0)
			ZOS_STRNCPY(LocalTZ, "NST+3:30NDT",sizeof(LocalTZ));
		else if(strcmp(GMTTZ, "-03:00")==0)
			ZOS_STRNCPY(LocalTZ, "BRT+3BRST",sizeof(LocalTZ));
		else if(strcmp(GMTTZ, "-02:00")==0)
			ZOS_STRNCPY(LocalTZ, "MAT+2",sizeof(LocalTZ));
		else if(strcmp(GMTTZ, "-01:00")==0)
			ZOS_STRNCPY(LocalTZ, "AZOT+1AZOST",sizeof(LocalTZ));
		else if(strcmp(GMTTZ, "-00:00")==0)
			ZOS_STRNCPY(LocalTZ, "GMT-0BST",sizeof(LocalTZ));
		else
			ZOS_STRNCPY(LocalTZ, "TRT-3",sizeof(LocalTZ));
	}
	else if(strstr(GMTTZ, "+") != NULL){
		if (strcmp(GMTTZ, "+01:00")==0)
			ZOS_STRNCPY(LocalTZ, "CET-1CEST",sizeof(LocalTZ));
		else if(strcmp(GMTTZ, "+02:00")==0)
			ZOS_STRNCPY(LocalTZ, "EET-2EEST",sizeof(LocalTZ));
		else if(strcmp(GMTTZ, "+03:00")==0)
			ZOS_STRNCPY(LocalTZ, "TRT-3",sizeof(LocalTZ));
		else if(strcmp(GMTTZ, "+03:30")==0)
			ZOS_STRNCPY(LocalTZ, "IRST-3:30IRDT",sizeof(LocalTZ));
		else if(strcmp(GMTTZ, "+04:00")==0)
			ZOS_STRNCPY(LocalTZ, "GST-4",sizeof(LocalTZ));
		else if(strcmp(GMTTZ, "+04:30")==0)
			ZOS_STRNCPY(LocalTZ, "AFT-4:30",sizeof(LocalTZ));
		else if(strcmp(GMTTZ, "+05:00")==0)
			ZOS_STRNCPY(LocalTZ, "YEKT-5YEKST",sizeof(LocalTZ));
		else if(strcmp(GMTTZ, "+05:30")==0)
			ZOS_STRNCPY(LocalTZ, "IST-5:30",sizeof(LocalTZ));
		else if(strcmp(GMTTZ, "+05:45")==0)
			ZOS_STRNCPY(LocalTZ, "NPT-5:45",sizeof(LocalTZ));
		else if(strcmp(GMTTZ, "+06:00")==0)
			ZOS_STRNCPY(LocalTZ, "ALMT-6",sizeof(LocalTZ));
		else if(strcmp(GMTTZ, "+06:30")==0)
			ZOS_STRNCPY(LocalTZ, "MMT-6:30",sizeof(LocalTZ));
		else if(strcmp(GMTTZ, "+07:00")==0)
			ZOS_STRNCPY(LocalTZ, "ICT-7",sizeof(LocalTZ));
		else if(strcmp(GMTTZ, "+08:00")==0)
			ZOS_STRNCPY(LocalTZ, "CST-8",sizeof(LocalTZ));
		else if(strcmp(GMTTZ, "+09:00")==0)
			ZOS_STRNCPY(LocalTZ, "JST-9",sizeof(LocalTZ));
		else if(strcmp(GMTTZ, "+09:30")==0)
			ZOS_STRNCPY(LocalTZ, "CST-9:30CDT",sizeof(LocalTZ));
		else if(strcmp(GMTTZ, "+10:00")==0)
			ZOS_STRNCPY(LocalTZ, "EST-10",sizeof(LocalTZ));
		else if(strcmp(GMTTZ, "+11:00")==0)
			ZOS_STRNCPY(LocalTZ, "MAGT-11MAGST-11",sizeof(LocalTZ));
		else if(strcmp(GMTTZ, "+12:00")==0)
			ZOS_STRNCPY(LocalTZ, "NZST-12NZDT",sizeof(LocalTZ));
		else
			ZOS_STRNCPY(LocalTZ, "TRT-3",sizeof(LocalTZ));
	} 	
	else
			ZOS_STRNCPY(LocalTZ, "TRT-3",sizeof(LocalTZ));
   }
}
#endif

/*  TR98 Object Name : InternetGatewayDevice.Time

    Related object in TR181:
    Device.Time
*/
zcfgRet_t timeObjGet(char *tr98FullPathName, int handler, struct json_object **tr98Jobj, bool updateFlag)
{
	zcfgRet_t ret;
	objIndex_t timeIid;
	struct json_object *timeObj = NULL;
	struct json_object *paramValue = NULL;
	tr98Parameter_t *paramList = NULL;
#ifdef CONFIG_ACGK_CUSTOMIZATION_TR069
    char GMTTZ[32] = {0};
    char LocalTZ[32] = {0};
#endif
	char localTimeZone[8] = {0};//+hh:mm
	const char *tmpChar = NULL;
	int i = 0, numStart = 0;
	int timeZoneFlag = 0;


	IID_INIT(timeIid);
	if((ret = feObjJsonGet(RDM_OID_TIME, &timeIid, &timeObj, updateFlag)) != ZCFG_SUCCESS)
		return ret;

	/*fill up tr98 time object*/
	*tr98Jobj = json_object_new_object();
	paramList = tr98Obj[handler].parameter;
	while(paramList->name != NULL) {
		/*special case*/
		if(strcmp(paramList->name, "LocalTimeZoneName") == 0){
			paramValue = json_object_object_get(timeObj, "LocalTimeZone");
			json_object_object_add(*tr98Jobj, paramList->name, JSON_OBJ_COPY(paramValue));
			paramList++;
			continue;		
		}
#if ACDN_CUSTOMIZATION
		else if(strcmp(paramList->name, "LocalTimeZone") == 0){
			paramValue = json_object_object_get(timeObj, "X_ZYXEL_TimeZone");
			tmpChar = json_object_get_string(paramValue);
			numStart = 0;
			timeZoneFlag = 0;
			for(i=0; i<strlen(tmpChar); i++){
				if('0'<=tmpChar[i] && tmpChar[i]<='9'){
					localTimeZone[numStart] = tmpChar[i];
					numStart = numStart +1;
					timeZoneFlag |= 0x02;
				}
				else if('+'== tmpChar[i]){
						if(timeZoneFlag >1)
							break;
					localTimeZone[numStart] = '-';
					numStart += 1;

				}
				else if('-' == tmpChar[i]){
					if(timeZoneFlag >1)
						break;
					localTimeZone[numStart] = '+';
					numStart += +1;
				}
				else if(':' == tmpChar[i]){
					localTimeZone[numStart] = ':';
					numStart += +1;
					timeZoneFlag |= 0x04;
				}
				else{
					if(timeZoneFlag > 1){
						break;
					}
				}
				if(numStart > sizeof(localTimeZone)-1){
					break;
				}
			}
			if(!(timeZoneFlag & 0x04)){
				strncat(localTimeZone, ":00", sizeof(localTimeZone)-1);
			}
			json_object_object_add(*tr98Jobj, paramList->name, json_object_new_string(localTimeZone));
			paramList++;
			continue;		
		}
#else
		else if(strcmp(paramList->name, "LocalTimeZone") == 0){
#ifdef CONFIG_ACGK_CUSTOMIZATION_TR069
            strncpy(LocalTZ, json_object_get_string(json_object_object_get(timeObj, "X_ZYXEL_TimeZone")), sizeof(LocalTZ));
            TimeZoneFormChange(0,GMTTZ,LocalTZ);
            json_object_object_add(*tr98Jobj, paramList->name, json_object_new_string(GMTTZ));
#endif
			paramList++;
			continue;		
		}
#endif
#if 0
		else if(strcmp(paramList->name, "DaylightSavingsUsed") == 0){
			paramValue = json_object_object_get(timeObj, "X_ZYXEL_DaylightSavings");
			json_object_object_add(*tr98Jobj, paramList->name, JSON_OBJ_COPY(paramValue));
			paramList++;
			continue;		
		}
#endif
		paramValue = json_object_object_get(timeObj, paramList->name);
		if(paramValue != NULL) {
			json_object_object_add(*tr98Jobj, paramList->name, JSON_OBJ_COPY(paramValue));
			paramList++;
			continue;
		}
		
		/*Not defined in tr181, give it a default value*/
		zcfgLog(ZCFG_LOG_DEBUG, "Can't find parameter %s in TR181\n", paramList->name);
		paramList++;
	}
	json_object_put(timeObj);

	return ZCFG_SUCCESS;	
}

zcfgRet_t timeObjSet(char *tr98FullPathName, int handler, struct json_object *tr98Jobj, struct json_object *multiJobj, char *paramfault)
{
	zcfgRet_t ret;
	char timeObjName[128] = {0};
	char mapObj[128] = {0};
	uint32_t  timeOid = 0;
	objIndex_t timeIid;
	tr98Parameter_t *paramList = NULL;
	struct json_object *timeObj = NULL;
	struct json_object *paramValue = NULL;
	struct json_object *tr181ParamValue = NULL;
	struct json_object *tmpObj = NULL;
#ifdef CONFIG_ACGK_CUSTOMIZATION_TR069
	char GMTTZ[32] = {0};
	char LocalTZ[32] = {0};
#endif

	zcfgLog(ZCFG_LOG_DEBUG, "Enter %s\n", __FUNCTION__);

	if((ret = zcfgFe98To181MappingNameGet(tr98FullPathName, mapObj, sizeof(mapObj))) != ZCFG_SUCCESS) {
		return ret;
	}

	IID_INIT(timeIid);
	snprintf(timeObjName, sizeof(timeObjName),"Device.%s", mapObj);
	timeOid = zcfgFeObjNameToObjId(timeObjName, &timeIid);
	if((ret = zcfgFeObjJsonGet(timeOid, &timeIid, &timeObj)) != ZCFG_SUCCESS)
		return ret;
	if(multiJobj){
		tmpObj = timeObj;
		timeObj = NULL;
		timeObj = zcfgFeJsonMultiObjAppend(timeOid, &timeIid, multiJobj, tmpObj);
	}

	paramList = tr98Obj[handler].parameter;
	while(paramList->name != NULL) {
		/*Write new parameter value from tr98 object to tr181 objects*/

		paramValue = json_object_object_get(tr98Jobj, paramList->name);
		if(paramValue != NULL) {
			tr181ParamValue = json_object_object_get(timeObj, paramList->name);
			/* __ZyXEL__, Melissa, 20161228, [#32046] The parameter LocalTimeZoneName can't set success. */
			if(strcmp(paramList->name, "LocalTimeZoneName") == 0){
				tr181ParamValue = json_object_object_get(timeObj, "LocalTimeZone");
			}
			if(tr181ParamValue != NULL) {

				/*special case*/
				if(strcmp(paramList->name, "LocalTimeZoneName") == 0){
					json_object_object_add(timeObj, "LocalTimeZone", JSON_OBJ_COPY(paramValue));
					paramList++;
					continue;		
				}
#if 1	
				else if(strcmp(paramList->name, "LocalTimeZone") == 0){
#ifdef CONFIG_ACGK_CUSTOMIZATION_TR069
					strncpy(GMTTZ, json_object_get_string(paramValue), sizeof(GMTTZ));
					TimeZoneFormChange(1,GMTTZ,LocalTZ);
					json_object_object_add(timeObj, "X_ZYXEL_TimeZone", json_object_new_string(LocalTZ));
#endif
					paramList++;
					continue;		
				}
#else /*OBSOLETED*/
				else if(strcmp(paramList->name, "LocalTimeZone") == 0){
					json_object_object_add(timeObj, "X_ZYXEL_TimeZone", JSON_OBJ_COPY(paramValue));
					paramList++;
					continue;		
				}
				else if(strcmp(paramList->name, "DaylightSavingsUsed") == 0){
					json_object_object_add(timeObj, "X_ZYXEL_DaylightSavings", JSON_OBJ_COPY(paramValue));
					paramList++;
					continue;		
				}
#endif
				json_object_object_add(timeObj, paramList->name, JSON_OBJ_COPY(paramValue));
				paramList++;
				continue;
			}
		}
		paramList++;	
	} /*Edn while*/
	
	/*Set Device.Time*/
	if(multiJobj){
		json_object_put(tmpObj);
	}
	else{
		if((ret = zcfgFeObjJsonSet(timeOid, &timeIid, timeObj, NULL)) != ZCFG_SUCCESS ) {
			json_object_put(timeObj);
			return ret;
		}
		json_object_put(timeObj);
	}

	return ZCFG_SUCCESS;	
}
