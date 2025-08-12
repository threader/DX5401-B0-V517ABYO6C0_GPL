
#ifndef READZYMRDINFO
#define READZYMRDINFO

#include <stddef.h>

#define OFFSET(x) offsetof(ZY_MRD_INFO, x)

#define ENV_SIZE                        0x20000
#define ENV_SERIAL_NUM_LEN              14
#define ENV_GPON_SERIAL_NUM_LEN         8
#define ENV_VENDOR_NAME_LEN             32
#define ENV_PRODUCT_NAME_LEN            32
#define ENV_MAC_ADDR_LEN                18
#define ENV_FEATUREBITS_LEN             61
#define ENV_SN81_LEN                    21
#define ENV_PWD_LEN                     25
#define ENV_D2KEY_LEN                   45

#define MRD_SUPER_PWD_LEN               11
#define MRD_ADMIN_PWD_LEN               11
#define MRD_KEYPASSPHRASE_LEN           17

// reference env_internal.h
typedef struct environment_s {
    uint32_t        crc;            /* CRC32 over data bytes        */
#ifdef CONFIG_SYS_REDUNDAND_ENVIRONMENT
    unsigned char   flags;          /* active/obsolete flags ENVF_REDUND_ */
#endif
    unsigned char   data[ENV_SIZE]; /* Environment data             */
} env_t;

// AES256
#if defined(ZYXEL_SUPPORT_ATCK_ENCRYPTION)
//{key[64],iv[32]}  [Need sync esmd/XXX/exmd_wrapper.c]
zyencrypt_t zyencrypt = {
#if defined(ZYPRJ_WX5600_T0)
	"1072cb4db08f5d59a62094c43c9e1b3963989a4192f39f275b2245a448f86f1a","920e3d8c697bde0a892d0f860687e903"
#elif defined(ZYPRJ_EX5601_T0)
	"b0309ebbc0f05945ffaaf777fdcdfaa4394ca6eade02d4fa66f9507fe14d2081","792cfc177fce19c782938827be73f883"
#else
	"2f9454f48129eec1c640076d723f5bc1268290ceb2eb8cfc03cc3a41a527b6e5","0c3a3c48cac31af16494f870a3d6bec8"
#endif
};
zyencrypt_t *pzyencrypt = &zyencrypt;
#else
zyencrypt_t *pzyencrypt = NULL;
#endif
// AES256

typedef struct {
    unsigned char VendorName[ENV_VENDOR_NAME_LEN];
    unsigned char ProductName[ENV_PRODUCT_NAME_LEN];
    unsigned char ethaddr[ENV_MAC_ADDR_LEN];
    unsigned char countryCode[3];
    unsigned char SerialNumber[ENV_SERIAL_NUM_LEN];
#if defined(CONFIG_XPON_SUPPORT)
    unsigned char GponSerialNumber[ENV_GPON_SERIAL_NUM_LEN];
#endif
    unsigned char nummacaddrs[3];
    unsigned char EngDebugFlag[2];
    unsigned char FeatureBit[2];
    unsigned char FeatureBits[ENV_FEATUREBITS_LEN];
#if defined(BUILD_ZYXEL_VOICE_MTK_D2_VE_SUPPORT)
    unsigned char d2key[ENV_D2KEY_LEN];
#endif
#if defined(ZYXEL_AT_SET_KEY)
    unsigned char WpaPskKey[ENV_PWD_LEN];
    unsigned char admin[ENV_PWD_LEN];
#if defined(ZYXEL_AT_SET_SUPERVISOR_KEY)
    unsigned char supervisor[ENV_PWD_LEN];
#endif
#endif
    unsigned char sn81[ENV_SN81_LEN];
    // new structure member should be added here, and the member name should be synced with u-boot environment
} ZY_MRD_INFO;

typedef struct {
    char *name;
    size_t offset;
    size_t max_length;
} ZY_MRD_INFO_MEMBER;

ZY_MRD_INFO_MEMBER zymrdinfo_member[] =
{
    {"VendorName", OFFSET(VendorName), ENV_VENDOR_NAME_LEN},
    {"ProductName", OFFSET(ProductName), ENV_PRODUCT_NAME_LEN},
    {"ethaddr", OFFSET(ethaddr), ENV_MAC_ADDR_LEN},
    {"countryCode", OFFSET(countryCode), 3},
    {"SerialNumber", OFFSET(SerialNumber), ENV_SERIAL_NUM_LEN},
#if defined(CONFIG_XPON_SUPPORT)
    {"GponSerialNumber", OFFSET(GponSerialNumber), ENV_GPON_SERIAL_NUM_LEN},
#endif
    {"nummacaddrs", OFFSET(nummacaddrs), 3},
    {"EngDebugFlag", OFFSET(EngDebugFlag), 2},
    {"FeatureBit", OFFSET(FeatureBit), 2},
    {"FeatureBits", OFFSET(FeatureBits), ENV_FEATUREBITS_LEN},
#if defined(BUILD_ZYXEL_VOICE_MTK_D2_VE_SUPPORT)
    {"d2key", OFFSET(d2key), ENV_D2KEY_LEN},
#endif
#if defined(ZYXEL_AT_SET_KEY)
    {"WpaPskKey", OFFSET(WpaPskKey), ENV_PWD_LEN},
    {"admin", OFFSET(admin), ENV_PWD_LEN},
#if defined(ZYXEL_AT_SET_SUPERVISOR_KEY)
    {"supervisor", OFFSET(supervisor), ENV_PWD_LEN},
#endif
#endif
    {"sn81", OFFSET(sn81), ENV_SN81_LEN}
    // new structure member should be added here
};

#define ZY_MRD_INFO_NUM_MEMBER (sizeof(zymrdinfo_member) / sizeof(zymrdinfo_member[0]))

#endif
