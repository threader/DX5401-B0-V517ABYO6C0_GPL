#ifndef _LIBZYFLASH_H_
#define _LIBZYFLASH_H_

#include "libzyflash_wrapper.h"
//TODO: Makefie compile flag

zcfgRet_t zyFlashMtdDevGetByName(char *mtdname, char *mtddev);
unsigned int zyFlashMtdDevGetSize(char *devName);
unsigned int zyFlashMtdDevGetPageSize(char *devName);
unsigned int zyFlashMtdDevGetBlockSize(char *devName);
zcfgRet_t zyFlashWriteBufToFlash(char *devName, void *buf, uint32_t buf_size);
int zyFlashReadBufFromFlash(char *devName, void *buf, uint32_t buf_size);
int zyFlashMtdErase(const char *mtd);
int zyFlashUpdateWWANPackage(void);


#define ZY_WWANPACKAGE_MAXSIZE      131072  // (1024*128) bytes
#define WWANPACKAGE_HEADER_LEN      32  // theoretically speaking 31 is match
#define FW_WWANPACKAGE_FILE         "/etc/fw_wwanpackage"
#define RUN_WWANPACKAGE_FILE        "/var/wwan/run_wwanpackage"

#if defined(MTK_PLATFORM)
zcfgRet_t zyFlashReadBufFromVolumn(char *devName, char *buf, uint32_t buf_size);
zcfgRet_t zyFlashWriteBufToVolumn(char *devName, char *path);
zcfgRet_t zyFlashUbiDevGetByName(char *volumeName, char *devName);
int32_t zyFlashGetVolumnLength(char *devName);
zcfgRet_t zyFlashEraseVolumn(char *devName);
#endif

#ifdef ZYXEL_QUICK_STARTUP
/*!
 *  Check romfile partition has TE_config.rom or not
 *
 *  @return                     1: in smt mode ; 0: dosen't.
 */
int zyFlashChkSMTMode(void);
#endif


#endif //_LIBZYFLASH_H_
