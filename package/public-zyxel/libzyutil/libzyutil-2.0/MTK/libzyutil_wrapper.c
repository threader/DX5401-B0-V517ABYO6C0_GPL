#ifdef MTK_PLATFORM

#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <fcntl.h>

#include "libzyutil_wrapper.h"
#include "libzyutil_mtk_wrapper.h"
#include "libzyflash.h"
#include "zcfg_msg.h"
#include "libzypublicshm.h"
#ifdef ZYXEL_MULTI_PROVINCE_VENDOR
#include "zyxel_province.h"
#endif

#if defined (ZYXEL_BOARD_DETECT_BY_GPIO)
int zyUtilGetCoFwProductName(char *prname, int prnameLen);
#endif

static zcfgRet_t zyUtilReqSendWithResponse(uint32_t msgType, zcfgEid_t srcEid, zcfgEid_t dstEid, int payloadLen, const char *payload, char **returnStr)
    {
        zcfgRet_t ret;
        void *sendBuf = NULL;
        void *recvBuf = NULL;
        zcfgMsg_t *sendMsgHdr = NULL;
        char *recv_str = NULL;
        int buf_size = 0;
    
        //printf("atsh payload length %d\n", payloadLen);
    
        buf_size = sizeof(zcfgMsg_t)+payloadLen+1;
        sendBuf = (char *)ZOS_MALLOC(buf_size);
        sendMsgHdr = (zcfgMsg_t*)sendBuf;
    
        sendMsgHdr->type = msgType;
        sendMsgHdr->length = payloadLen;
        sendMsgHdr->srcEid = srcEid; //eid defined at zcfg_eid.h
        sendMsgHdr->dstEid = dstEid;
    
        if(payload != NULL)
            memcpy(sendBuf+sizeof(zcfgMsg_t), payload, payloadLen);
    
        ret = zcfgMsgSendAndGetReply(sendMsgHdr, (zcfgMsg_t **)&recvBuf, 0);
    
        if(ret == ZCFG_SUCCESS) {
            recv_str = (char *)recvBuf+sizeof(zcfgMsg_t);
            //printf("Receive message : %s\n", recv_str);
    
            *returnStr = recv_str;
            /*switch(msgType){
                case ZCFG_MSG_FAKEROOT_SYS_ATSH:
                    //printf("reply msgType = %d\n", msgType);
                    break;
            }*/
        }
    
        //free(sendBuf);
        return ret;
    }

unsigned long _simple_strtoul(const char *cp,char **endp,unsigned int base)
{
	unsigned long result = 0,value;

	if (!base) {
		base = 10;
		if (*cp == '0') {
			base = 8;
			cp++;
			if ((*cp == 'x') && isxdigit(cp[1])) {
				cp++;
				base = 16;
			}
		}
	}
	while (isxdigit(*cp) &&
	       (value = isdigit(*cp) ? *cp-'0' : toupper(*cp)-'A'+10) < base) {
		result = result*base + value;
		cp++;
	}
	if (endp)
		*endp = (char *)cp;
	return result;
}

int ahex2int(char a, char b)
{
    a = (a <= '9') ? a - '0' : (a & 0x7) + 9;
    b = (b <= '9') ? b - '0' : (b & 0x7) + 9;

    return (a << 4) + b;
}

#ifdef ZYXEL_L_ENDIAN
#define ZY_HOST_TO_TARGET16(x)  bswap_16(x)
#else
#define ZY_HOST_TO_TARGET16(x) (x)
#endif

uint16_t zyxelChecksum(uint8_t *start, uint32_t len)
{
    uint8_t *ptr;
    uint32_t i;
    uint32_t checksum = 0;
    uint16_t result;

    ptr = start;

    for ( i=0 ; i<len ; i++)
    {
        checksum += *ptr;
        ptr++;
    }

    result = (checksum & 0xffff) + (checksum >>16 );
    return result;
}

int mtd_open(const char *mtd, int flags)
{
	FILE *fp = NULL;
	char dev[256] = {0};
	int i;

	if ((fp = ZOS_FOPEN("/proc/mtd", "r"))) {
		while (fgets(dev, sizeof(dev), fp)) {
			if (sscanf(dev, "mtd%d:", &i) && strstr(dev, mtd)) {
				snprintf(dev, sizeof(dev), "/dev/mtd%d", i);
				ZOS_FCLOSE(fp);
				return open(dev, flags);
			}
		}
		ZOS_FCLOSE(fp);
	}

	return open(mtd, flags);
}

/*-------------------------------------------------
 * eraseRomdPartition() :
 *-------------------------------------------------
int eraseRomdPartition(void)
{
	int ret = 0;
	char mtddev[16];

	if( zyFlashMtdDevGetByName(ROMD_PARTITON_NAME, mtddev) == ZCFG_SUCCESS){
		if (zyFlashMtdErase(mtddev) != ZCFG_SUCCESS)
			return ZCFG_INTERNAL_ERROR;
	}
	else
		return ZCFG_INTERNAL_ERROR;
	return ZCFG_SUCCESS;
}*/

#if defined (ZYXEL_BOARD_DETECT_BY_GPIO)
int zyUtilGetCoFwProductName(char *prname, int prnameLen)
{
    FILE *pf = fopen(MTK_COFW_PRODUCT_NAME_PATH, "r");
    int n = -1;

    if (!pf || !prname)
    {
	return -1;
    }

    n = fread(prname, 1, prnameLen-1, pf);

    fclose(pf);

    return n;
}
#endif

#ifdef SUPPORT_LANVLAN
zcfgRet_t zyUtilISetIfState(char *ifName, bool up)
{
	/*Todo*/
	return ZCFG_SUCCESS;
}
#endif

void filter_string(char *tempstr,char *remove, int size)
{
    int count = 0;
    int len = strlen(tempstr);
    char *str2=(char *)malloc(sizeof(char)*len+1);
    char *str1 = tempstr;
    char *strx = str2;

    while(*str1 != '\0')
    {
        if (*str1 == *remove)
        {
            count++;
        }else{
            *str2 = *str1;
            str2++;
        }
        str1++;
    }
    *str2 = '\0';
    strncpy(tempstr, strx, size+1);
    free(strx);
}


zcfgRet_t zyUtilIGetBaseMAC(char *mac)
{
	publicDataShm_t shm;

    if (zyPublicShmEnvGetAll(&shm) != ZCFG_SUCCESS)
    {
        return ZCFG_INTERNAL_ERROR;
    }
    zos_snprintf(mac , MAC_ADDRESS_LEN, "%02X%02X%02X%02X%02X%02X",
                    shm.etherAddr[0],
                    shm.etherAddr[1],
                    shm.etherAddr[2],
                    shm.etherAddr[3],
                    shm.etherAddr[4],
                    shm.etherAddr[5]);

	return ZCFG_SUCCESS;
}

zcfgRet_t zyUtilIGetBaseMACwithColon(char *mac)
{
    publicDataShm_t shm;
    if (zyPublicShmEnvGetAll(&shm) != ZCFG_SUCCESS)
    {
        return ZCFG_INTERNAL_ERROR;
    }
    zos_snprintf(mac , MAC_ADDRESS_WITH_COLON, "%02X:%02X:%02X:%02X:%02X:%02X",
                shm.etherAddr[0],
                shm.etherAddr[1],
                shm.etherAddr[2],
                shm.etherAddr[3],
                shm.etherAddr[4],
                shm.etherAddr[5]);

	return ZCFG_SUCCESS;
}

zcfgRet_t zyUtilIGetOnuType(int *num)
{
	
	return ZCFG_SUCCESS;
}

zcfgRet_t zyUtilIGetNumberOfMAC(int *num)
{
    publicDataShm_t shm;
    if (zyPublicShmEnvGetAll(&shm) != ZCFG_SUCCESS)
    {
        return ZCFG_INTERNAL_ERROR;
    }

    if(num) *num =  shm.numMacAddrs;

	return ZCFG_SUCCESS;
}

/*!
 *  Get Nth MAC base on base MAC and GDM MASK.
 *  Let MAC`s increment can in the range og GDM MASK.
 *  For example: when GDM MASK is 0xf8, MAC can be x2,x3,x4,x5,x6,x7,x0,x1
 *
 *  @param[inout]  pucaMacAddr   input Base MAC and out N`th MAC, should be 6 bytes.
 *  @param[in]     n             Get N`th MAC.
 *  @param[in]     _macQuantity  Mac quantity.
 *
 *  @note  The MAC length should be 6 bytes.
 */
static void getNthMacAddr_special( unsigned char *pucaMacAddr, unsigned long n, unsigned char _gdm_mask)
{
}

/*!
 *  Get Nth MAC.
 *
 *  @param[out]    pucaMacAddr   out N`th MAC, should be 6 bytes.
 *  @param[in]     n             Get N`th MAC.
 *
 *  @note  The MAC length should be 6 bytes.
 */
zcfgRet_t zyUtilIGetNthMAC(char *mac, int nth)
{
    int i = 0;
    unsigned long cal = 0;
    char mac_tmp[ZCFG_MAC_ADDRESS_LEN] = {0};
    int  val[6] = {0};

    zyUtilIGetBaseMAC(mac_tmp);

    for( i = 0; i < 6; ++i)
    {
        val[i] = ahex2int(*(mac_tmp+(i*2)),*(mac_tmp+((i*2)+1)));
    }

    cal = (val[3]  << 16) | (val[4]  << 8) | val[5] ;
    cal = (cal + nth) & 0xffffff;
    val[3] = (cal >> 16) & 0xff;
    val[4] = (cal >> 8) & 0xff;
    val[5] = (cal ) & 0xff;

    for (i=0; i<6 ; i++)
    {
        mac[i] = val[i];
    }
	return ZCFG_SUCCESS;
}

zcfgRet_t zyUtilIGetNthMACwithColon(char *mac, int nth)
{
    int i = 0;
    unsigned long cal = 0;
    char mac_tmp[ZCFG_MAC_ADDRESS_LEN] = {0};
    int  val[6] = {0};

    zyUtilIGetBaseMAC(mac_tmp);

    for( i = 0; i < 6; ++i)
    {
        val[i] = ahex2int(*(mac_tmp+(i*2)),*(mac_tmp+((i*2)+1)));
    }

    cal = (val[3]  << 16) | (val[4]  << 8) | val[5] ;
    cal = (cal + nth) & 0xffffff;
    val[3] = (cal >> 16) & 0xff;
    val[4] = (cal >> 8) & 0xff;
    val[5] = (cal ) & 0xff;

    zos_snprintf(mac , ZCFG_MAC_ADDRESS_LEN+5, "%02X:%02X:%02X:%02X:%02X:%02X",
        val[0],
        val[1],
        val[2],
        val[3],
        val[4],
        val[5]
    );

	return ZCFG_SUCCESS;
}

zcfgRet_t zyUtilSetSoftwareLedState(ZYLED_INDEX index ,ZYLED_ACTION action, ZYLED_RATE blink_rate)
{
    char led_file_name[128] = {0}, sysCmd[128] = {0};

    switch(index) {
        case ZYLED_POWER_GREEN:
#if defined(ZYXEL_SUPPORT_LED_STATUS_MANAGEMENT)
            if (action  == ZYLED_ACTION_OFF)
            {
                ZOS_SYSTEM("zyled_client POWER_G off");
                return ZCFG_SUCCESS;
            }
            else if (action  == ZYLED_ACTION_ON)
            {
                ZOS_SYSTEM("zyled_client POWER_G on");
                return ZCFG_SUCCESS;
            }
            else
            {
               return ZCFG_INTERNAL_ERROR;
            }
#else
            ZOS_STRNCPY(led_file_name, "zyled-green-pwr", sizeof(led_file_name));
#endif
            break;
        case ZYLED_POWER_RED:
#if defined(ZYXEL_SUPPORT_LED_STATUS_MANAGEMENT)
            if (action  == ZYLED_ACTION_OFF)
            {
                ZOS_SYSTEM("zyled_client POWER_R off");
                return ZCFG_SUCCESS;
            }
            else if (action  == ZYLED_ACTION_ON)
            {
                ZOS_SYSTEM("zyled_client POWER_R on");
                return ZCFG_SUCCESS;
            }
            else
            {
                return ZCFG_INTERNAL_ERROR;
            }
#else
            ZOS_STRNCPY(led_file_name, "zyled-red-pwr", sizeof(led_file_name));
#endif
            break;
#if defined(ZYXEL_OPAL_EXTENDER) || defined(ZYXEL_ECONET_OPERATION_MODE) || defined(ZYXEL_MTK_OPERATION_MODE)
#if defined(ZYXEL_OPERATION_MODE_WIFI_LED_TYPE1)
        case ZYLED_LINKQUALITY_GREEN:
            ZOS_SYSTEM("echo on > /sys/kernel/zyinetled/mode");
            return ZCFG_SUCCESS;
        case ZYLED_LINKQUALITY_RED:
            ZOS_SYSTEM("echo off > /sys/kernel/zyinetled/mode");
            return ZCFG_SUCCESS;
        case ZYLED_LINKQUALITY_AMBER:
            return ZCFG_INTERNAL_ERROR;
        case ZYLED_5GWPS_BLINKING:
            ZOS_SYSTEM("echo 1 > /sys/class/leds/zyled-amber-wps5g/brightness");
            ZOS_SYSTEM("echo timer > /sys/class/leds/zyled-amber-wps5g/trigger");
            ZOS_SYSTEM("echo 250 > /sys/class/leds/zyled-amber-wps5g/delay_on");
            ZOS_SYSTEM("echo 250 > /sys/class/leds/zyled-amber-wps5g/delay_off");
            return ZCFG_SUCCESS;
#else
        case ZYLED_LINKQUALITY_GREEN:
#if defined(ZYXEL_SUPPORT_LED_STATUS_MANAGEMENT)
            if (action  == ZYLED_ACTION_OFF)
            {
                ZOS_SYSTEM("zyled_client Quality_G off");
                return ZCFG_SUCCESS;
            }
            else if (action  == ZYLED_ACTION_ON)
            {
                ZOS_SYSTEM("zyled_client Quality_G on");
                return ZCFG_SUCCESS;
            }
            else
            {
                return ZCFG_INTERNAL_ERROR;
            }
#else
            ZOS_STRNCPY(led_file_name, "zyled-green-signal", sizeof(led_file_name));;
#endif
            break;
        case ZYLED_LINKQUALITY_RED:
#if defined(ZYXEL_SUPPORT_LED_STATUS_MANAGEMENT)
            if (action  == ZYLED_ACTION_OFF)
            {
                ZOS_SYSTEM("zyled_client Quality_R off");
                return ZCFG_SUCCESS;
            }
            else if (action  == ZYLED_ACTION_ON)
            {
                ZOS_SYSTEM("zyled_client Quality_R on");
                return ZCFG_SUCCESS;
            }
            else
            {
                return ZCFG_INTERNAL_ERROR;
            }
#else
            ZOS_STRNCPY(led_file_name, "zyled-red-signal", sizeof(led_file_name));
#endif
            break;
        case ZYLED_LINKQUALITY_AMBER:
            return ZCFG_INTERNAL_ERROR;
#endif
#endif
        default:
            break;
    }
#if !defined(ZYXEL_SUPPORT_LED_STATUS_MANAGEMENT)
    zos_snprintf(sysCmd, sizeof(sysCmd), "echo %d > /sys/class/leds/%s/brightness", action, led_file_name);
	ZOS_SYSTEM_S(sysCmd);
#endif

    return ZCFG_SUCCESS;
}

zcfgRet_t zyUtilIGetFeatureBits(char *featurebits)
{
    publicDataShm_t shm;
    int tmp;
    int i=0;

    if (zyPublicShmEnvGetAll(&shm) != ZCFG_SUCCESS)
    {
        return ZCFG_INTERNAL_ERROR;
    }

    char buf[3] = {0};
    for(i=0;i<PUBLIC_SHM_FEATUREBITS_LEN;i++)
    {
        zos_snprintf(buf, sizeof(buf), "%02x",shm.featureBits[i]);
        ZOS_STRNCPY(featurebits+(i*2), buf, 3);
    }
    return ZCFG_SUCCESS;
}

zcfgRet_t zyUtilIGetModelID(char *model_id)
{
    publicDataShm_t shm;
    if (zyPublicShmEnvGetAll(&shm) != ZCFG_SUCCESS)
    {
        return ZCFG_INTERNAL_ERROR;
    }
    memcpy(model_id, shm.featureBits, 4);

	return ZCFG_SUCCESS;
}

zcfgRet_t zyUtilIGetProductName(char *pdname)
{
    publicDataShm_t shm;
    if (zyPublicShmEnvGetAll(&shm) != ZCFG_SUCCESS)
    {
        return ZCFG_INTERNAL_ERROR;
    }

    ZOS_STRNCPY(pdname, shm.productName, PUBLIC_SHM_PRODUCT_NAME_LEN);
	return ZCFG_SUCCESS;
}
zcfgRet_t zyUtilIGetDSLVersion(char *DSLversion)
{
    return ZCFG_SUCCESS;
}

zcfgRet_t zyUtilIGetWiFiDriverVersion(char *wifidriverversion)
{
	return ZCFG_SUCCESS;
}

zcfgRet_t zyUtilIGetBootVersion(char *bootversion)
{
    publicDataShm_t shm;
    if (zyPublicShmEnvGetAll(&shm) != ZCFG_SUCCESS)
    {
        return ZCFG_INTERNAL_ERROR;
    }
    zos_snprintf(bootversion, sizeof(bootversion), "V%s", shm.bootBuildVersion);

	return ZCFG_SUCCESS;
}
	
zcfgRet_t zyUtilIGetFirmwareVersion(char *fwversion)
{
    publicDataShm_t shm;
    if (zyPublicShmEnvGetAll(&shm) != ZCFG_SUCCESS)
    {
        return ZCFG_INTERNAL_ERROR;
    }
    ZOS_STRNCPY(fwversion, shm.firmwareVersion, PUBLIC_SHM_FIRMWAREVERSION_LEN);

	return ZCFG_SUCCESS;
}

zcfgRet_t zyUtilIGetExternalFirmwareVersion(char *fwversion)
{
    publicDataShm_t shm;
    if (zyPublicShmEnvGetAll(&shm) != ZCFG_SUCCESS)
    {
        return ZCFG_INTERNAL_ERROR;
    }
    ZOS_STRNCPY(fwversion, shm.firmwareVersionEx, PUBLIC_SHM_FIRMWAREVERSION_LEN);

	return ZCFG_SUCCESS;
}

/*
 * The input string must have the length, "SUB_SERIAL_NUM_STR_LEN+1".
 */
zcfgRet_t zyUtilIGetSubSerialNumber(char *sub_serialnumber)
{
#ifdef CONFIG_ZYXEL_OPAL_EXTENDER_WITH_NPACK
    publicDataShm_t shm;
    if (zyPublicShmEnvGetAll(&shm) != ZCFG_SUCCESS)
    {
        return ZCFG_INTERNAL_ERROR;
    }

    if( zyUtilIsAlphanumericString(shm.featureBits+FEATUREBITS_SUB_SERIAL_NUM_OFFSET, FEATUREBITS_SUB_SERIAL_NUM_LEN) != 0 )
        return ZCFG_INTERNAL_ERROR;

    memcpy(sub_serianumber, shm.featureBits+MRD_FEATUREBITS_SUB_SERIAL_NUM_OFFSET, FEATUREBITS_SUB_SERIAL_NUM_LEN);

#endif
	return ZCFG_SUCCESS;
}

/*
 * The input string must have the length, "SERIAL_NUM_STR_LEN+1".
 */
zcfgRet_t zyUtilIGetSerialNumber(char *serialnumber)
{
    publicDataShm_t shm;
#ifdef CONFIG_ZYXEL_OPAL_EXTENDER_WITH_NPACK
    char sub_serialnumber[2] = {'\0'};
#endif
    if (zyPublicShmEnvGetAll(&shm) != ZCFG_SUCCESS)
    {
        return ZCFG_INTERNAL_ERROR;
    }
    memcpy(serialnumber, shm.serialNumber, PUBLIC_SHM_SERIAL_NUM_LEN);

#ifdef CONFIG_ZYXEL_OPAL_EXTENDER_WITH_NPACK
	if(zyUtilIGetSubSerialNumber(sub_serialnumber) == ZCFG_SUCCESS)
		strncat(serialnumber, sub_serialnumber, FEATUREBITS_SUB_SERIAL_NUM_LEN);
	else
		return ZCFG_INTERNAL_ERROR;
#endif

	return ZCFG_SUCCESS;
}

zcfgRet_t zyUtilIGetGponSerialNumber(char *gpon_serialnumber)
{
    publicDataShm_t shm;
    if (zyPublicShmEnvGetAll(&shm) != ZCFG_SUCCESS)
    {
        return ZCFG_INTERNAL_ERROR;
    }
    memcpy(gpon_serialnumber, shm.gponSerialNumber, PUBLIC_SHM_GPON_SERIAL_NUM_LEN);

	return ZCFG_SUCCESS;
}

zcfgRet_t zyUtilIGetCountryCode(char *country_code)
{
    publicDataShm_t shm;
    char value[ZCFG_COUNTRYCODE_HEX_LEN] = {0};
    if (zyPublicShmEnvGetAll(&shm) != ZCFG_SUCCESS)
    {
        return ZCFG_INTERNAL_ERROR;
    }

    zos_snprintf(value, sizeof(value) ,"%02X", shm.countryCode);
    memcpy(country_code, value, ZCFG_COUNTRYCODE_HEX_LEN);

	return ZCFG_SUCCESS;
}

zcfgRet_t zyUtilIGetFeatureBit(char *featurebit)
{
    publicDataShm_t shm;
    char value[ZCFG_FEATUREBIT_LEN] = {0};
    if (zyPublicShmEnvGetAll(&shm) != ZCFG_SUCCESS)
    {
        return ZCFG_INTERNAL_ERROR;
    }
    zos_snprintf(value, sizeof(value) ,"%02X", shm.mainFeatureBit);
    memcpy(featurebit, value, ZCFG_FEATUREBIT_LEN);

	return ZCFG_SUCCESS;
}

#if defined(BUILD_ZYXEL_VOICE_MTK_D2_VE_SUPPORT)
zcfgRet_t zyUtilIGetD2Key(char *d2_key)
{
    publicDataShm_t shm;
    char value[ZCFG_FEATUREBIT_LEN] = {0};
    if (zyPublicShmEnvGetAll(&shm) != ZCFG_SUCCESS)
    {
        return ZCFG_INTERNAL_ERROR;
    }
    ZOS_STRNCPY(d2_key, shm.d2Key, D2KEY_LENGTH+1);

	return ZCFG_SUCCESS;
}
#endif

#ifdef MOS_SUPPORT
//zcfgRet_t zyUtilGetImageHeaderByImgIndex(int imgIndex, struct trx_header *imgHeader)
zcfgRet_t zyUtilGetImageHeaderByImgIndex(int imgIndex, void *imgHeader)
{

	return ret;
}

//zcfgRet_t zyUtilSetImageHeaderByImgIndex(int imgIndex, struct trx_header *imgHeader)
zcfgRet_t zyUtilSetImageHeaderByImgIndex(int imgIndex, void *imgHeader)
{

	return ret;
}
#endif

zcfgRet_t zyUtilIGetBootingFlag(int *boot_flag)
{
    char mtd_dev_ubi[16] = {'\0'};
    char mtd_dev_ubi2[16] = {'\0'};
    int mtd_num_ubi = 0;
    int mtd_num_ubi2 = 0;
    int mtd_num = 0;
    FILE *fp = NULL;
    if( (zyFlashMtdDevGetByName("ubi", mtd_dev_ubi)) == ZCFG_SUCCESS )
    {
       sscanf(mtd_dev_ubi, "/dev/mtd%d", &mtd_num_ubi);
    }
    else
    {
        printf("Failed to get mtd device ubi\n");
        return ZCFG_INTERNAL_ERROR;
    }

    if( (zyFlashMtdDevGetByName("ubi2", mtd_dev_ubi2)) == ZCFG_SUCCESS )
    {
       sscanf(mtd_dev_ubi2, "/dev/mtd%d", &mtd_num_ubi2);
    }
    else
    {
        printf("Failed to get mtd device ubi2\n");
        return ZCFG_INTERNAL_ERROR;
    }

	fp = fopen("/sys/devices/virtual/ubi/ubi0/mtd_num", "r");
	if (fp == NULL) {
		printf("ERROR : fopen fail\n");
		return ZCFG_INTERNAL_ERROR;
	}

	fscanf(fp, "%d", &mtd_num);
	fclose(fp);

    if(mtd_num == mtd_num_ubi)
        *boot_flag = 1;
    else if(mtd_num == mtd_num_ubi2)
        *boot_flag = 2;

    return ZCFG_SUCCESS;
}

zcfgRet_t zyUtilISetBootingFlag(int boot_flag, bool usingfakeRootcommn)
{
    ZY_FW_INFO zyFwInfo_nonboot;
    ZY_FW_INFO zyFwInfo_current;
    int index = 0;

    if ( zyFwInfoGet(&zyFwInfo_current) == ZCFG_INTERNAL_ERROR )
        return ZCFG_INTERNAL_ERROR;

    if ( zyFwInfoNonBootGet(&zyFwInfo_nonboot, &index) == ZCFG_INTERNAL_ERROR )
        return ZCFG_INTERNAL_ERROR;

    if( zyFwInfo_nonboot.seq_num  == ZYFWINFI_MAX_SEQNUM )
        zyFwInfo_nonboot.seq_num = 0;
    else
        zyFwInfo_nonboot.seq_num = zyFwInfo_current.seq_num + 1;

    if ( zyFwInfoNonBootSet((&zyFwInfo_nonboot), index) == ZCFG_INTERNAL_ERROR )
    {
        printf("Failed to setzyfwinfoNonboot\n");
        return ZCFG_INTERNAL_ERROR;;
    }

	return ZCFG_SUCCESS;
}

zcfgRet_t zyUtilGetBootImageHeader(void *booting_header)
{

	return ZCFG_SUCCESS;
}

zcfgRet_t zyUtilGetSpecifiedBootImageHeader(int bootFlag, void *booting_header)
{

	return ZCFG_SUCCESS;
}

#if defined(ZYXEL_SUPPORT_EXT_FW_VER) || defined(ZYXEL_SUPPORT_BACKUP_FW_VER)
zcfgRet_t zyUtilGetDualImageExtInfo(bool bBackup, char *fwversion)
{
	ZY_FW_INFO zyFwInfo_nonboot;
	ZY_ATSH_INFO buf = {0};
	int index = 0;
	publicDataShm_t shm;

	if (zyPublicShmEnvGetAll(&shm) != ZCFG_SUCCESS)
	{
	    return ZCFG_INTERNAL_ERROR;
	}

	if(bBackup == true)
	{
		if ( zyFwInfoNonBootGet(&zyFwInfo_nonboot, &index) == ZCFG_INTERNAL_ERROR )
			return ZCFG_INTERNAL_ERROR;

		ZOS_STRNCPY(fwversion, zyFwInfo_nonboot.firmwareVersionEx, ZYFWINFO_FIRMWAREVERSION_LEN);
	}
	else if(bBackup == false)
	{
	    ZOS_STRNCPY(fwversion, shm.firmwareVersionEx, PUBLIC_SHM_FIRMWAREVERSION_LEN);
	}
	else
	{
		zyutil_dbg_printf("ERROR : bBackup == NULL\n");
		return 0;
	}
	
	return ZCFG_SUCCESS;
}
#endif


zcfgRet_t zyUtilGetDualImageInfo(int bootFlag, char *fwversion)
{

	
	return ZCFG_SUCCESS;
}

int zyUtilGetGPIO(int gpioNum)
{
	/*This function is only used to check VMG3926-B10A and VMG8924-B10B, so Cross Platform is not need*/
	return 0;
}

int zyUtilSetGPIOoff(int gpioNum)
{
	/*This function is only used to check VMG3926-B10A and VMG8924-B10B, so Cross Platform is not need*/
	return 0;
}

int zyUtilSetGPIOon(int gpioNum)
{
	/*This function is only used to check VMG3926-B10A and VMG8924-B10B, so Cross Platform is not need*/
	return 0;
}


float transferOpticalTemperature(int input_value)
{
	int i;
	int lsb = 0;
	int msb = 0;
	float MSByte = 0.0;
	float LSByte = 0.0;
	float resultValue = 0.0;

	lsb = (0xff & input_value);
	msb = (0xff & (input_value >> 8));

	/* LSB */
	for ( i = 0 ; i < 8 ; i++ )
	{
		LSByte += ((1.0/256)*(lsb&(1<<i)));
	}

	if ( 0x80 & msb ) {
		MSByte = ((msb^0xff) + 1)*(-1);
	} else {
		MSByte = msb;
	}

	resultValue = MSByte + LSByte;

	return resultValue;
}


float logFunction(float x, int base, int decimalplaces)
{
	int integer = 0;
	float return_value = 0.0;
	float decimalplaces_count = 0.1;
	if (x <= 0.0)
		return -40;  //assume it is x = 1 when x is 0.

	while(x < 1)
	{
		integer = integer -1;
		x = x*base;
	}
	while(x >= base)
	{
		integer = integer + 1;
		x = x/base;
	}
	return_value = integer;
	while(decimalplaces > 0)
	{
		x = x*x*x*x*x*x*x*x*x*x;
		int digit = 0;
		while (x >= base)
		{
			digit = digit + 1;
			x = x/base;
		}

		return_value = return_value + (digit * decimalplaces_count);
		decimalplaces = decimalplaces - 1;
		decimalplaces_count = decimalplaces_count * 0.1;
	}

	return return_value;
}

float transferOpticalPower(float input_value)
{
	float return_value = 0.0;

	return_value = 10*logFunction(input_value, 10, 4);

	return return_value;
}

zcfgRet_t zyUtilGetWlanReserveAreaOffset(char *ifName, unsigned int *offset)
{
	return ZCFG_SUCCESS;
}

/*!
 *  get size of rootfs
 *
 *  @return     size of rootfs (byte)
 *
 *  @note If get rootfs fail, popen fail, or fgets fail, return 0.
 */
int ras_size(void)
{
	FILE *fptr = NULL;
	char size[128] = {'\0'};
	char sysCmd[128] = {0};
	zos_snprintf(sysCmd, sizeof(sysCmd), "ubinfo -d 0 | grep Total | awk  {'print $7'}");

	if((fptr = popen(sysCmd, "r")) == NULL)
	{
		zyutil_dbg_printf("Can't fopen %s\n", sysCmd);
		return ZCFG_INTERNAL_ERROR;
	}

	if(fgets(size, sizeof(size) - 1, fptr) == NULL)
	{
		zyutil_dbg_printf("Can't fgets %s\n", sysCmd);
		pclose(fptr);
		return ZCFG_INTERNAL_ERROR;
	}
	if(size[strlen(size) - 1] == '\n')
		size[strlen(size) - 1] = '\0';
	pclose(fptr);

	return atoi(size + 1) - (5*1024*1024);
}

/*!
 *  check endian by c code
 *
 *  @return     0 - invalid cpu type
 *              1 - mips : big endian
 *              2 - arm : little endian
 *
 *  @note If the invalid cpu type, return 0.
 */
int endian_check_bycode(void)
{
	typedef union {
	  unsigned long l;
	  unsigned char c[4];
	} EndianTest;
	EndianTest et;
	  et.l = 0x12345678;
	  if (et.c[0] == 0x78 && et.c[1] == 0x56 && et.c[2] == 0x34 && et.c[3] == 0x12) {
		printf("Little Endiann\n");
		return 2;
	  } else if (et.c[0] == 0x12 && et.c[1] == 0x34 && et.c[2] == 0x56 && et.c[3] == 0x78) {
		printf("Big Endiann\n");
		return 1;
	  } else {
		printf("Unknown Endiann\n");
		return 0;
	  }
	 /* 
	 for (int i = 0; i < 4; i++)
	 {
		printf("%p : 0x%02Xn", &et.c[i], et.c[i]);
	 }
	 */
}

/*!
 *  check endian
 *
 *  @return     0 - invalid cpu type
 *              1 - mips : big endian
 *              2 - arm : little endian
 *
 *  @note If the invalid cpu type, popen fail, or fgets fail, return 0.
 */
int endian_check(void)
{
	FILE *fp = NULL;
	char buffer[64] = {0};
	char cpu[64] = {0};

	fp = popen("uname -m", "r");
	if (fp == NULL)
	{
	    zyutil_dbg_printf("ERROR : popen uname -m fail\n");
		return 0;
	}

	if (fgets(buffer, 64, fp) == NULL)
	{
	    zyutil_dbg_printf("ERROR : fgets fail\n");
	    pclose(fp);
		return 0;
	}

	sscanf(buffer, "%s", cpu);
	pclose(fp);

	if (strstr(cpu, "mips") != NULL)//big endian
	{
#ifdef	TCSUPPORT_LITTLE_ENDIAN 
		return 2;
#else
		return 1;
#endif
	}
	else if (strstr(cpu, "arm") != NULL)//little endian
	{
		return 2;
	}
	else
	{
		zyutil_dbg_printf("ERROR : invalid cpu type : %s\n", cpu);
		return 0;
	}
}

/*!
 *  check upload file (FW) magic number check
 *
 *  @param[in]  uploadfilename	the name of upload file
 *
 *  @return     0 - non-match
 *              1 - match
 *
 *  @note If uploadfilename is NULL, popen fail, fgets fail, or invalid cpu_type return 0.
 */
int magic_number_check(char *uploadfilename)
{
	int header_number1=-1;
	int header_number2=-1;
	int cpu_type=-1;
	FILE *fp = NULL;
	char buffer[64] = {0};
	char cmd[256] = {0};

	if (uploadfilename == NULL)
	{
	    zyutil_dbg_printf("ERROR : uploadfilename == NULL\n");
		return 0;
	}

	zos_snprintf(cmd, sizeof(cmd), "hexdump -n 4 /var/fw/%s", uploadfilename);
	fp = popen(cmd, "r");
	if (fp == NULL)
	{
	    zyutil_dbg_printf("ERROR : popen hexdump -n 4 /var/fw/%s fail\n", uploadfilename);
		return 0;
	}

	if (fgets(buffer, 64, fp) == NULL)
	{
	    zyutil_dbg_printf("ERROR : fgets fail\n");
	    pclose(fp);
		return 0;
	}

	sscanf(buffer, "0000000 %d %d", &header_number1, &header_number2);
	pclose(fp);

	//cpu_type = endian_check();
#if 1 //for special cpu architecture	
	cpu_type = endian_check_bycode();
#else
	cpu_type = endian_check();
#endif

	switch(cpu_type)
	{
		case 1 : //mips : big endian
		{
			if (header_number1 == HeaderNubmer1 && header_number2 == HeaderNubmer2)
			{
				return 1;
			}
			else
			{
				return 0;
			}
		}

		case 2: //arm : little endian
		{
			if (header_number1 == HeaderNubmer2 && header_number2 == HeaderNubmer1)
			{
				return 1;
			}
			else
			{
				return 0;
			}
		}

		default:
		{
			zyutil_dbg_printf("ERROR : invalid cpu_type : %d\n", cpu_type);
			return 0;
		}
	}
}

//-----------------------------------------------------
//mapping broadcom/libzyutil_wrapper.c.
//Avoid mistakes, So given the empty function
int zyzigbeereset_get(void)
{
    return -1;
}

int zyzigbeereset_set(void)
{
    return -1;
}

int zyupsstate_get(void)
{
    return -1;
}

int zysfpoperation(int val ,int input)
{
    return -1;
}

// convert hex digit asc as hex
// return 0xff while asc not hex
static uint8_t ascHexValue(char asc)
{
	//printf("asc: %hhu\n", asc);

	if (asc >= 0x30 && asc < 0x3a)
		return asc-0x30;
	else if (asc >= 0x41 && asc <= 0x46)
		return 10+(asc-0x41);
	else if (asc >= 0x61 && asc <= 0x66)
		return 10+(asc-0x61);
	else return 0xff;

}

// convert hex as hex asc digit
// return 0xff while hex not hex value
static uint8_t hexAscValue(uint8_t hex)
{
	//printf("hex: %hhu\n", hex);

	if (hex >= 0x0 && hex < 0x0a)
		return hex+0x30;
	else if (hex >= 0x0a && hex <= 0x0f)
		return (hex-0x0a)+0x61;
	else return 0xff;

}

// vu: 4 bit value, '0'/'1': not set/set, not '0'/'1': keep
static void set4bitValue(uint8_t *rgvHex, char vu[])
{
	uint8_t n = 0, v = *rgvHex, p;

	while(n != 4) {
		p = 3-n;
		v = (vu[n] == '0') ? (v & ~(1 << p)) :
			((vu[n] == '1') ? (v | (1 << p)) : v);

		n++;
	}

	*rgvHex = v;
}

// Set 32 rg specific digit value
// ug: unsigned char rg addr
// sq: specific digit seq
// vu: 4 bit value, '0'/'1': not set/set, not '0'/'1': keep
void zyUtilSetRgDigitValue(const uint8_t *ug, uint8_t sq, char vu[])
{
	char cmd[300] = {0}, buf[300] = {0};
	char rgv[30] = {0};
	FILE *p = NULL;
	uint8_t rgvHex = 0xff, rgvAsc, rst;

	if(!ug || sq >= 8 || strlen(vu) >= 5)
		return;

	snprintf(cmd, sizeof(cmd), "switch reg d %s | sed -n 1p | awk '{print $2}'", ug);
	p = popen((const char *)cmd, "r");
	if(p) {
		fgets(buf, sizeof(buf), p);
		printf("%s: dump: %s\n", __func__, buf);
		pclose(p);
	}else {
		printf("%s: %s   fail\n", __func__, cmd);
		return;
	}

	if(!strlen(buf))
		return;

	if(strlen(buf) > 10)
		buf[10] = '\0';

	if(strlen(buf) == 10 && sscanf(buf, "0x%s", rgv)) {
		printf("%s: rgv %s\n", __func__, rgv);
		rgvHex = ascHexValue(rgv[sq]);
	}

	if(rgvHex != 0xff) {
		set4bitValue(&rgvHex, vu);
		rgvAsc = ((rst=hexAscValue(rgvHex)) != 0xff) ? rst : rgv[sq];
		if(rgvAsc != rgv[sq]) {
			rgv[sq] = rgvAsc;
			snprintf(cmd, sizeof(cmd), "switch reg w %s 0x%s", ug, rgv);
			//snprintf(cmd, sizeof(cmd), "switch reg w 0x0000001c 0x%s", rgv);
			printf("%s: %s\n", __func__, cmd);
			ZOS_SYSTEM_S(cmd);
		}
		else
			printf("%s: keep\n", __func__);
	} else {
		printf("%s: keep\n", __func__);
	}

	return;
}

//-----------------------------------------------------

#ifdef ZYXEL_DETECT_PRODUCT_TYPE
int zyUtilAskBoardFeaturesStringBits(char *bits, int bitsLen)
{

   return 0;
}

int zyUtilAskProductName(char *prname, int prnameLen)
{

   return 0;
}

/*
*/
// return: -1: err, 1: has dsl, 0: dsl not on board
int zyUtilAskBoardDslSupport(const char *bits)
{
     return 1;
}

// return: -1: err, 1: has voip, 0: voip not on board
int zyUtilAskBoardVoIPSupport(const char *bits)
{
     return 1;
}
#endif

int zyGet81sn(char *buf, int len)
{
    publicDataShm_t shm;
    if (zyPublicShmEnvGetAll(&shm) != ZCFG_SUCCESS)
    {
        return ZCFG_INTERNAL_ERROR;
    }

    ZOS_STRNCPY(buf, shm.serialNumber81, len);
    return ZCFG_SUCCESS;
}

#if defined(ZYXEL_BOARD_DETECT_BY_GPIO)
/******* 
   dummy function, 
   prevent BRCM API compile failed in ECONET platform in esmd.c 
********/
zcfgRet_t zyUtilIGetScratchPadSetting(char *psp_wantype, char *psp_wanrate)
{
    return ZCFG_SUCCESS;
}
#endif //defined(ZYXEL_BOARD_DETECT_BY_GPIO)

#ifdef ZYXEL_MULTI_PROVINCE_VENDOR

zcfgRet_t zyUtilICheckModelName(struct PROVINCE_INFO_T *pro_info_t)
{
	return ZCFG_SUCCESS;
}


zcfgRet_t zyUtilGetProvinceInfo(struct PROVINCE_INFO_T *province_t)
{
	return ZCFG_SUCCESS;
}
#endif  //end ZYXEL_MULTI_PROVINCE_VENDOR

/*-----------------------------------
 *  zyUtilGetEngDebugFlag
 *
 *-----------------------------------*/
int zyUtilGetEngDebugFlag(int *EngDebugFlagValue)
{
    publicDataShm_t shm;
    if (zyPublicShmEnvGetAll(&shm) != ZCFG_SUCCESS)
    {
       return ZCFG_INTERNAL_ERROR;
    }
    *EngDebugFlagValue = shm.engDebugFlag;

    return ZCFG_SUCCESS;
}

#endif	//end MTK_PLATFORM
