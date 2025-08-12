#ifndef _LIBZYPUBLICSHM__WRAPPER_H_
#define _LIBZYPUBLICSHM__WRAPPER_H_


#include <fcntl.h>           /* For O_* constants */
#include <sys/stat.h>        /* For mode constants */
#include <sys/mman.h>
#include <semaphore.h>
#include <errno.h>
#include "zcfg_common.h"


#ifdef BROADCOM_PLATFORM

#endif


#ifdef ECONET_PLATFORM
#include "mrd.h"
#endif


#ifdef MTK_PLATFORM
#include "libzyflash.h"
#endif

#if defined(ZYXEL_SECURE_UPGRADE)
#include "zy_check_fit_sign.h"
#endif

/*!------------------------------------------------------------------------------------------------------------------
 * --- PLATFORM DEPENDCY DEFINE ---
 *-------------------------------------------------------------------------------------------------------------------*/
#ifdef BROADCOM_PLATFORM

#endif

#ifdef ECONET_PLATFORM
#define PUBLIC_SHM_VENDOR_NAME_LEN           MRD_VENDOR_NAME_LEN
#define PUBLIC_SHM_PRODUCT_NAME_LEN          MRD_PRODUCT_NAME_LEN

#define PUBLIC_SHM_MAC_ADDR_LEN              MRD_MAC_ADDR_LEN
#define PUBLIC_SHM_FEATUREBITS_LEN           MRD_FEATUREBITS_LEN
#define PUBLIC_SHM_SERIAL_NUM_LEN            MRD_SERIAL_NUM_LEN
#define PUBLIC_SHM_SN81_LEN                  MRD_SN81_LEN
#define PUBLIC_SHM_GPON_SERIAL_NUM_LEN       MRD_GPON_SERIAL_NUM_LEN

#ifdef ZYXEL_MULTI_PROVINCE_VENDOR
#define PUBLIC_SHM_PROVINCE_NAME_LEN         MRD_PROVINCE_NAME_LEN
#endif

#if defined(CONFIG_TC_SDK_7_3_257_150)
#define PUBLIC_SHM_BOSA_SN_LEN               MRD_BOSA_SN_LEN
#endif

#ifndef TCSUPPORT_UBOOT
//follow UBOOT environments
#define ENV_VENDOR_NAME             "VendorName"
#define ENV_PRODUCT_NAME            "ProductName"
#define ENV_SERIAL_NUMBER           "SerialNumber"
#define ENV_SERIAL_NUMBER_81        "sn81"
#define ENV_GPON_SERIAL_NUMBER      "GponSerialNumber"
#define ENV_MAC_ADDRESS             "ethaddr"
#define ENV_MAC_ADDRESS_QUANTITY    "NumMacAddrs"
#define ENV_COUNTRY_CODE            "country_code"
#define ENV_DEBUGFLAG               "EngDebugFlag"
#define ENV_MAINFEATUREBIT          "MainFeatureBit"
#define ENV_ONU_TYPE                "onu_type"
#define ENV_FEATUREBITS             "FeatureBits"
#define ENV_SERIAL_NUMBER_81        "sn81"
#define ENV_ZLD_VERSION             "zld_ver"
#define ENV_ZLD_DATE                "zld_date"
#define ENV_ZLD_TIME                "zld_time"
#define ENV_PROVINCE_NAME           "provincename"
#define ENV_BOSA_SN_NAME            "bosasn"
#endif //#ifndef TCSUPPORT_UBOOT

#endif //#ifdef ECONET_PLATFORM


#ifdef MTK_PLATFORM

#define MTK_VENDOR_NAME_LEN         32
#define MTK_PRODUCT_NAME_LEN        32
#define MTK_MAC_ADDR_LEN            6
#define MTK_FEATUREBITS_LEN         30
#define MTK_SERIAL_NUM_LEN          14
#define MTK_GPON_SERIAL_NUM_LEN     8

#define MTK_81SN_LEN                21 // 20 + '\0'
#define MTK_ENGDEBUGFLAG_LEN        3  // 2  + '\0'

#define PUBLIC_SHM_VENDOR_NAME_LEN           MTK_VENDOR_NAME_LEN
#define PUBLIC_SHM_PRODUCT_NAME_LEN          MTK_PRODUCT_NAME_LEN

#define PUBLIC_SHM_MAC_ADDR_LEN              MTK_FEATUREBITS_LEN
#define PUBLIC_SHM_FEATUREBITS_LEN           MTK_FEATUREBITS_LEN
#define PUBLIC_SHM_SERIAL_NUM_LEN            MTK_SERIAL_NUM_LEN
#define PUBLIC_SHM_SN81_LEN                  MTK_81SN_LEN
#define PUBLIC_SHM_GPON_SERIAL_NUM_LEN       MTK_GPON_SERIAL_NUM_LEN
#define PUBLIC_SHM_FIRMWAREVERSION_LEN       ZYFWINFI_FIRMWAREVERSION_LEN
#define PUBLIC_SHM_BOOT_BUILD_VERSION_LEN    ZCFG_BUILD_VERSION_LEN
#define PUBLIC_SHM_BOOT_BUILD_DATE_LEN       ZCFG_BUILD_DATE_LEN
#define PUBLIC_SHM_BOOT_BUILD_TIME_LEN       ZCFG_BUILD_TIME_LEN

#ifdef ZYXEL_MULTI_PROVINCE_VENDOR
#define PUBLIC_SHM_PROVINCE_NAME_LEN         MRD_PROVINCE_NAME_LEN
#endif

#if defined(BUILD_ZYXEL_VOICE_MTK_D2_VE_SUPPORT)
#define D2KEY_LENGTH                         44
#define PUBLIC_SHM_D2_KEY                    D2KEY_LENGTH
#endif


/* Uboot environments */
#define ENV_VENDOR_NAME             "VendorName"
#define ENV_PRODUCT_NAME            "ProductName"
#define ENV_SERIAL_NUMBER           "SerialNumber"
#define ENV_GPON_SERIAL_NUMBER      "gponsn"
#define ENV_MAC_ADDRESS             "ethaddr"
#define ENV_MAC_ADDRESS_QUANTITY    "nummacaddrs"
#define ENV_WPAPSKKEY               "WpaPskKey"
#define ENV_COUNTRY_CODE            "countryCode"
#define ENV_DEBUGFLAG               "EngDebugFlag"
#define ENV_MAINFEATUREBIT          "FeatureBit"
#define ENV_FEATUREBITS             "FeatureBits"
#define ENV_SERIAL_NUMBER_81        "sn81"
#define ENV_ZLD_VERSION             "zld_ver"
#define ENV_ZLD_DATE                "zld_date"
#define ENV_ZLD_TIME                "zld_time"

#if defined(BUILD_ZYXEL_VOICE_MTK_D2_VE_SUPPORT)
#define ENV_D2KEY                   "d2key"
#endif

#endif//#ifdef MTK_PLATFORM

/*!------------------------------------------------------------------------------------------------------------------
 * --- NORMAL DEFINE ---
 *-------------------------------------------------------------------------------------------------------------------*/
#define ZYUTIL_SHM_INIT_STATUS_LEN          8
#define ZYUTIL_UBOOT_ENV_NAME_LEN           64
#define ZYUTIL_UBOOT_ENV_CONTENT_LEN        128
#define ZYUTIL_SHM_OK_CODE                 "OK"
#define ZYUTIL_SHM_ERROR_CODE              "ERROR"
#define ZYUTIL_UBOOT_ENV_GETALL            "GETALL"
#define PUBLIC_SHM_FILE_OPEN_MODE           (S_IRUSR | S_IRGRP | S_IROTH | S_IWUSR | S_IWGRP | S_IWOTH | S_IXUSR | S_IXGRP | S_IXOTH)
#define PUBLIC_DATA_SHM_STRUCT_SIZE         sizeof(publicDataShm_t)
#define PUBLIC_SHM_BUILDDATE_LEN             4
#define PUBLIC_SHM_BUILDTIME_LEN             3
/*!------------------------------------------------------------------------------------------------------------------
 * --- STRUCT ---
 *-------------------------------------------------------------------------------------------------------------------*/
#if defined(ECONET_PLATFORM)
typedef struct publicDataShm_s
{
    unsigned char vendorName[PUBLIC_SHM_VENDOR_NAME_LEN];
    unsigned char productName[PUBLIC_SHM_PRODUCT_NAME_LEN];
    unsigned char numMacAddrs;
    unsigned char etherAddr[PUBLIC_SHM_MAC_ADDR_LEN];
    unsigned char countryCode;
    unsigned char engDebugFlag;
    unsigned char mainFeatureBit;
    unsigned char featureBits[PUBLIC_SHM_FEATUREBITS_LEN];
    unsigned char serialNumber[PUBLIC_SHM_SERIAL_NUM_LEN];
    unsigned char serialNumber81[PUBLIC_SHM_SN81_LEN];
    unsigned char gponSerialNumber[PUBLIC_SHM_GPON_SERIAL_NUM_LEN];
    unsigned char onuType;
    unsigned char BM_VER_MAJ;
    unsigned char BM_VER_MIN;
    unsigned char BM_VER_ECO;
    unsigned char buildDate[PUBLIC_SHM_BUILDDATE_LEN];
    unsigned char buildTime[PUBLIC_SHM_BUILDTIME_LEN]; //byte 0~72
#ifdef ZYXEL_MULTI_PROVINCE_VENDOR
    unsigned char provinceName[PUBLIC_SHM_PROVINCE_NAME_LEN];
#endif
#if defined(CONFIG_TC_SDK_7_3_257_150)
    unsigned char bosaSN[PUBLIC_SHM_BOSA_SN_LEN];
#endif
#if defined(BUILD_ZYXEL_VOICE_MTK_D2_VE_SUPPORT)
    unsigned char d2Key[PUBLIC_SHM_D2_KEY];
#endif
    unsigned char initStatus[ZYUTIL_SHM_INIT_STATUS_LEN]; /*STRUCT END*/
}publicDataShm_t;

#elif defined(MTK_PLATFORM)

typedef struct publicDataShm_s
{
    unsigned char vendorName[PUBLIC_SHM_VENDOR_NAME_LEN];
    unsigned char productName[PUBLIC_SHM_PRODUCT_NAME_LEN];
    unsigned char numMacAddrs;
    unsigned char etherAddr[PUBLIC_SHM_MAC_ADDR_LEN];
    unsigned char countryCode;
    unsigned char engDebugFlag;
    unsigned char mainFeatureBit;
    unsigned char featureBits[PUBLIC_SHM_FEATUREBITS_LEN];
    unsigned char serialNumber[PUBLIC_SHM_SERIAL_NUM_LEN];
    unsigned char serialNumber81[PUBLIC_SHM_SN81_LEN];
    unsigned char gponSerialNumber[PUBLIC_SHM_GPON_SERIAL_NUM_LEN];
    unsigned char onuType;
    unsigned char bootBuildVersion[PUBLIC_SHM_BOOT_BUILD_VERSION_LEN];
    unsigned char bootBuildDate[PUBLIC_SHM_BOOT_BUILD_DATE_LEN];
    unsigned char bootBuildTime[PUBLIC_SHM_BOOT_BUILD_TIME_LEN];
    unsigned char firmwareVersion[PUBLIC_SHM_FIRMWAREVERSION_LEN];
    unsigned char firmwareVersionEx[PUBLIC_SHM_FIRMWAREVERSION_LEN];
    uint16_t seqNum;
    uint16_t kernelChecksum;
    uint16_t rootFSChecksum;
#ifdef ZYXEL_MULTI_PROVINCE_VENDOR
    unsigned char provinceName[PUBLIC_SHM_PROVINCE_NAME_LEN];
#endif
#if defined(BUILD_ZYXEL_VOICE_MTK_D2_VE_SUPPORT)
    unsigned char d2Key[PUBLIC_SHM_D2_KEY];
#endif
    unsigned char initStatus[ZYUTIL_SHM_INIT_STATUS_LEN]; /*STRUCT END*/
}publicDataShm_t;

#else

typedef struct publicDataShm_s
{
    unsigned char initStatus[ZYUTIL_SHM_INIT_STATUS_LEN]; /*STRUCT END*/
}publicDataShm_t;

#endif //#if defined(ECONET_PLATFORM) || defined(MTK_PLATFORM)

typedef struct publicEnv_s {
    char envName[64];
    char envContent[128];
} publicEnv_t;

#define MMAP_DEV_INFO_SIZE sizeof(publicDataShm_t)

#endif //_LIBZYPUBLICSHM__WRAPPER_H_
