
#ifndef ZYFWINFO
#define ZYFWINFO

#include <stdint.h>

#define ZYFWINFI_PRODUCTNAME_LEN           32
#define ZYFWINFI_BUILDINFO_LEN             10
#define ZYFWINFI_FIRMWAREVERSION_LEN       30
#define ZYFWINFI_MODELID_LEN               4
#define ZYFWINFI_SIGNATURE_LEN             256

#define DEFAULT_ZLOADER_VER_MAJ  1
#define DEFAULT_ZLOADER_VER_MIN  0
#define DEFAULT_ZLOADER_VER_ECO  0

#define ZYXEL_MAGIC	0x5a595845	// 'Z', 'Y', 'X', 'E'
#if defined(CONFIG_ZYXEL_FW_SIGNATURE_SUPPORT) || defined(FW_SIGNATURE_SUPPORT)
#define ZY_FW_INFO ZY_FW_INFO_V3
#define PZY_FW_INFO PZY_FW_INFO_V3
#define ZYFWINFI_VERSION 3
#else
#define ZY_FW_INFO ZY_FW_INFO_V2
#define PZY_FW_INFO PZY_FW_INFO_V2
#define ZYFWINFI_VERSION 2
#endif

#define ZYFWINFI_MAX_SEQNUM 9999
#define ZYFWINFI_MIN_SEQNUM 0

typedef struct
{
	uint32_t magic;
	uint16_t version;
	uint16_t seq_num; // sequence number, should be 0 ~ 9999
	uint16_t length;
	char buildInfo[ZYFWINFI_BUILDINFO_LEN];
	char productName[ZYFWINFI_PRODUCTNAME_LEN];
	char firmwareVersion[ZYFWINFI_FIRMWAREVERSION_LEN];
	char firmwareVersionEx[ZYFWINFI_FIRMWAREVERSION_LEN];
	uint16_t kernelChecksum;
	uint16_t rootFSChecksum;
	char modelId[ZYFWINFI_MODELID_LEN];
	uint32_t rootFSSize;
	char chUnused[130];
	uint16_t zy_checksum; // only check sizeof(ZY_FW_INFO_V2) bytes
	char signature[ZYFWINFI_SIGNATURE_LEN];
	char chUnused_1[510];
} ZY_FW_INFO_V3, *PZY_FW_INFO_V3;

typedef struct
{
	uint32_t magic;
	uint16_t version;
	uint16_t seq_num; // sequence number, should be 0 ~ 9999
	uint16_t length;
	char buildInfo[ZYFWINFI_BUILDINFO_LEN];
	char productName[ZYFWINFI_PRODUCTNAME_LEN];
	char firmwareVersion[ZYFWINFI_FIRMWAREVERSION_LEN];
	char firmwareVersionEx[ZYFWINFI_FIRMWAREVERSION_LEN];
	uint16_t kernelChecksum;
	uint16_t rootFSChecksum;
	char modelId[ZYFWINFI_MODELID_LEN];
#ifdef ZYXEL_PACKAGE_RAS_BIN_BACKUP_ONBOARD
	uint32_t kernel_length;
	uint32_t rootfs_length;
	char chUnused[126];
#else
	char chUnused[134];
#endif
	uint16_t zy_checksum; // only check sizeof(ZY_FW_INFO_V2) bytes
} ZY_FW_INFO_V2, *PZY_FW_INFO_V2;

#define ZY_FW_INFO_SIZE sizeof(ZY_FW_INFO)	//should be 256 or 1024 bytes

#define OPT_LEN_IS_VALID(_maxLen) ( strlen(optarg) < (_maxLen) )

#endif
