#if defined(ZYXEL_ECONET_OPERATION_MODE) || defined(ZYXEL_MTK_OPERATION_MODE)
#include <json/json.h>

#include "zcfg_common.h"
#include "zcfg_rdm_oid.h"
#include "zcfg_rdm_obj.h"
#include "zcfg_debug.h"
#include "zcfg_fe_rdm_string.h"
#include "zcfg_fe_dal_common.h"

#define CWMP_SOAP_MSG_DEBUG (1 << 1)

int var_OPM = 0;
int var_Band = 0;
int var_Connect = 0;
int flag_scan = 0;

dal_param_t WIFI_Opm_param[]=
{
	{"operationMode",				dalType_int,		0,	0,	NULL,	NULL,	0},
	{"Band",						dalType_int,		0,	0,	NULL,	NULL,	0},
	{"SSID",						dalType_string,		0,	0,	NULL,	NULL,	0},
	{"FrequencyBand",				dalType_string,		0,	0,	NULL,	NULL,	0},
	{"Encryption",					dalType_string,		0,	0,	NULL,	NULL,	0},
	{"wifiStrength",				dalType_string,		0,	0,	NULL,	NULL,	0},
	{"Connect",						dalType_boolean,	0,	0,	NULL,	NULL,	0},
	{NULL,					        0,					0,	0,	NULL,   NULL, 	0}

};

#ifdef ABZQ_CUSTOMIZATION_WAN_SWITCH_LAN
dal_param_t WanSwitchLan_param[]=
{
	{"Enable",						dalType_boolean,	0,	0,	NULL,	NULL,	NULL}
};
#endif

/* Remove header and trailing space  */
static char* ltrim(char *s)
{
    while(isspace(*s)) s++;
    return s;
}

static char* rtrim(char *s)
{
    char* back = s + strlen(s);
    while(isspace(*--back));
    *(back+1) = '\0';
    return s;
}

char* trim(char *s)
{
    return rtrim(ltrim(s));
}

int zcfgFeDalWifiOpmUpdateApClient(char* ssid, size_t ssidSize){
	int connect = 0;
	FILE *fp = NULL;
	char buff[64];
	char SSID[32]={0};
	int SSIDStatus = 0;

	/* load /tmp/apclistatus get wifi ssid */
	fp = fopen("/tmp/apclistatus","r");
	if(fp != NULL){
		while(fgets(buff, 64, fp) != NULL){
			if (sscanf( buff, "apcli0 status %d %s", &SSIDStatus, SSID))
			{
				connect = SSIDStatus;
				if(SSIDStatus)
					ZOS_STRNCPY(ssid, SSID, ssidSize);
			}
		}
		fclose(fp);
	}

	return connect;
}

zcfgRet_t zcfgFeDalWifiOpmGet(struct json_object *Jobj, struct json_object *Jarray, char *replyMsg){
	zcfgRet_t ret = ZCFG_SUCCESS;
	objIndex_t objIid;
	struct json_object *operationMode = NULL;
	struct json_object *band = NULL;
	struct json_object *connect = NULL;
	struct json_object *pramJobj = NULL;
	struct json_object *pramJobj1 = NULL;
	struct json_object *pramJobj2 = NULL;
	struct json_object *pramJobj3 = NULL;
	struct json_object *allobj = NULL;
	struct json_object *wifiListtmpObj = NULL;
	allobj = json_object_new_object();
	wifiListtmpObj = json_object_new_array();
	char connectSSID[32] = {0};

	IID_INIT(objIid);
	if(zcfgFeObjJsonGet(RDM_OID_OPERATION_MODE, &objIid, &operationMode) == ZCFG_SUCCESS) {
		var_OPM = json_object_get_int(json_object_object_get(operationMode, "Mode"));
		var_Band = json_object_get_int(json_object_object_get(operationMode, "Band"));
		flag_scan = json_object_get_int(json_object_object_get(operationMode, "Scan"));
		zcfgFeJsonObjFree(operationMode);
	}

	if(var_OPM==2)
	{
		var_Connect = zcfgFeDalWifiOpmUpdateApClient(connectSSID, sizeof(connectSSID));
		//ZOS_PK_M("zcfgFeDalWifiOpmGet: var_Connect=%d\n",var_Connect);
		/*if(var_Connect)
			ZOS_PK_M("zcfgFeDalWifiOpmGet: connectSSID=%s\n",connectSSID);*/
	}

	operationMode = json_object_new_int(var_OPM);
	band = json_object_new_int(var_Band);
	connect = json_object_new_int(var_Connect);

	pramJobj = json_object_new_object();
	json_object_object_add(pramJobj, "operationMode", operationMode);
	if(var_OPM == 2){
		json_object_object_add(pramJobj, "Band", band);
	}
	json_object_object_add(allobj, "OP_Mode", pramJobj);
#if defined(CONFIG_ZYXEL_WEB_GUI_OPERATION_MODE_REPEATER_SCANNING)
	/* load /tmp/apcliWireless get wifi ssid */
	{
		FILE *fp = NULL;
		char buff[256];
		int No=0, Ch=0;
		char SSID[33]={0}, Security[32]={0}, Siganl[16]={0};
		char SSIDStr[33]={0}, SecurityStr[32]={0}, SiganlStr[16]={0};
		char BandStr[32]={0}, BandBuf[32]={0};
		char *SSIDPtr = NULL;
		char *SecurityPtr = NULL;
		char *SiganlPtr = NULL;

		if(var_Band==0)
		{
			ZOS_STRNCPY(BandStr,"2.4GHz", sizeof(BandStr));
			ZOS_STRNCPY(BandBuf,"11b/g/n", sizeof(BandBuf));
		}
		else
		{
			ZOS_STRNCPY(BandStr,"5GHz", sizeof(BandStr));
			ZOS_STRNCPY(BandBuf,"11a/n", sizeof(BandBuf));
		}
		fp = fopen("/tmp/apcliWireless","r");
		if(fp != NULL){
			while(fgets(buff, 256, fp) != NULL)
			{
				if(strstr(buff, BandBuf))
				{
					strncpy(SSID,buff+8,32);
					SSIDPtr = trim(SSID);
					ZOS_STRNCPY(SSIDStr,SSIDPtr, sizeof(SSIDStr));
					strncpy(Security,buff+61,22);
					SecurityPtr = trim(Security);
					ZOS_STRNCPY(SecurityStr,SecurityPtr, sizeof(SecurityStr));
					strncpy(Siganl,buff+91,8);
					SiganlPtr = trim(Siganl);
					ZOS_STRNCPY(SiganlStr,SiganlPtr, sizeof(SiganlStr));
					if (strcmp(SSIDStr,""))
					{
						pramJobj1 = json_object_new_object();
						json_object_object_add(pramJobj1, "SSID", json_object_new_string(SSIDStr));
						json_object_object_add(pramJobj1, "FrequencyBand", json_object_new_string(BandStr));
						json_object_object_add(pramJobj1, "Encryption", json_object_new_string(SecurityStr));
						json_object_object_add(pramJobj1, "wifiStrength", json_object_new_string(SiganlStr));
						json_object_array_add(wifiListtmpObj, pramJobj1);
			        }

				}
			}
			fclose(fp);
		}
		json_object_object_add(allobj, "wifiList", wifiListtmpObj);
	}

	pramJobj3 = json_object_new_object();
	json_object_object_add(pramJobj3, "Connect", connect);
	json_object_object_add(pramJobj3, "Connect_SSID", json_object_new_string(connectSSID));
	json_object_object_add(allobj, "currentconnect", pramJobj3);
#endif
	json_object_array_add(Jarray, allobj);

	return ret;
}

void zcfgFeDalWifiOpmWanSwitchLan(int *var_OPM){
	zcfgRet_t ret = ZCFG_SUCCESS;
	objIndex_t objIid;
	struct json_object *wanswitchlan = NULL;

	IID_INIT(objIid);
	if(zcfgFeObjJsonGet(RDM_OID_WAN_SWITCH_LAN, &objIid, &wanswitchlan) == ZCFG_SUCCESS){
		if(var_OPM != 0){
			json_object_object_add(wanswitchlan, "Enable", json_object_new_boolean(true));
			zcfgFeObjJsonBlockedSet(RDM_OID_WAN_SWITCH_LAN, &objIid, wanswitchlan, NULL);
		}else{
			json_object_object_add(wanswitchlan, "Enable", json_object_new_boolean(false));
			zcfgFeObjJsonBlockedSet(RDM_OID_WAN_SWITCH_LAN, &objIid, wanswitchlan, NULL);
		}
		zcfgFeJsonObjFree(wanswitchlan);
	}
}

zcfgRet_t zcfgFeDalWifiOpmEdit(struct json_object *Jobj, char *replyMsg){
	zcfgRet_t ret = ZCFG_SUCCESS;
	objIndex_t objIid;
	struct json_object *operationMode = NULL;
	struct json_object *band = NULL;
	struct json_object *currentconnect = NULL;
	struct json_object *scan = NULL;
	struct json_object *WifiApOpmJobj = NULL;
	char *var_SSID = NULL;
	char *var_Encryption = NULL;
	char *password = NULL;
	char authMode[32]={0};
	char encrypType[32]={0};

	if(operationMode = json_object_object_get(Jobj, "operationMode")){
		var_OPM = json_object_get_int(operationMode);
	}
	if(band = json_object_object_get(Jobj, "Band")){
		var_Band = json_object_get_int(band);
	}
	/*if(currentconnect = json_object_object_get(json_object_object_get(Jobj, "Connect"),"Index")){
		var_Connect = json_object_get_int(currentconnect);
	}
	else{
		var_Connect = 0;
	}*/
#ifdef ABZQ_CUSTOMIZATION_WAN_SWITCH_LAN
	zcfgFeDalWifiOpmWanSwitchLan(var_OPM);
#endif

#if defined(CONFIG_ZYXEL_WEB_GUI_OPERATION_MODE_REPEATER_SCANNING)
	if(scan = json_object_object_get(Jobj, "scan")){
		flag_scan = json_object_get_int(scan);
	}
	else {
		flag_scan = 0;
	}

	password = json_object_get_string(json_object_object_get(Jobj, "password"));
	var_SSID = json_object_get_string(json_object_object_get(json_object_object_get(Jobj, "Connect"),"SSID"));
	var_Encryption = json_object_get_string(json_object_object_get(json_object_object_get(Jobj, "Connect"),"Encryption"));

	if(var_Encryption!=NULL)
	{
		char *tocken = NULL;
		char tmp[32]={0};
		memcpy(tmp, var_Encryption, sizeof(tmp));
		tocken = strtok(tmp, "/");
		ZOS_STRNCPY(authMode,tocken, sizeof(authMode));
		if(tocken){
			tocken = strtok(NULL, "/");
			ZOS_STRNCPY(encrypType,tocken, sizeof(encrypType));
		}
	}
#endif
	IID_INIT(objIid);
	if(zcfgFeObjJsonGet(RDM_OID_OPERATION_MODE, &objIid, &operationMode) == ZCFG_SUCCESS) {

		json_object_object_add(operationMode, "Mode", json_object_new_int(var_OPM));
		json_object_object_add(operationMode, "Band", json_object_new_int(var_Band));
#if defined(CONFIG_ZYXEL_WEB_GUI_OPERATION_MODE_REPEATER_SCANNING)
		json_object_object_add(operationMode, "Scan", json_object_new_int(flag_scan));
		if(var_SSID!=NULL && var_Encryption!=NULL)
		{
			json_object_object_add(operationMode, "SSID", json_object_new_string(var_SSID));
			json_object_object_add(operationMode, "AuthMode", json_object_new_string(authMode));
			json_object_object_add(operationMode, "EncrypType", json_object_new_string(encrypType));
			json_object_object_add(operationMode, "WpaPskKey", json_object_new_string(password));
		}
#endif
		ret = zcfgFeObjJsonBlockedSet(RDM_OID_OPERATION_MODE, &objIid, operationMode, NULL);
		if(operationMode) zcfgFeJsonObjFree(operationMode);
	}

	return ret;
}

zcfgRet_t zcfgFeDalWifiOpm(const char *method, struct json_object *Jobj, struct json_object *Jarray, char *replyMsg, size_t replyMsgSize)
{
	zcfgRet_t ret = ZCFG_SUCCESS;

	if(!method || !Jobj)
		return ZCFG_INTERNAL_ERROR;

	if(!strcmp(method, "PUT")) {
		ret = zcfgFeDalWifiOpmEdit(Jobj, NULL);
	}
	else if(!strcmp(method, "GET")) {
		ret = zcfgFeDalWifiOpmGet(Jobj, Jarray, NULL);
	}
	else
		ZOS_PK_M("Unknown method:%s\n", method);

	return ret;
}
#endif
