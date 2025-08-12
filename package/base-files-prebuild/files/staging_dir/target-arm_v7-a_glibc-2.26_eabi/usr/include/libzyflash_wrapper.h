#ifndef _LIBZYFLASH_WRAPPER_H_
#define _LIBZYFLASH_WRAPPER_H_
#include <ctype.h>
#include <unistd.h>
#include <sys/syscall.h>
#include "zcfg_common.h"
#include "zos_api.h"

#if defined(MTK_PLATFORM)
#include "zyfwinfo.h"
#endif


#if defined(ECONET_PLATFORM)
#endif

#if defined(MTK_PLATFORM)
zcfgRet_t zyFwInfoGet(PZY_FW_INFO pzyFwInfo);
int zyFwInfoNonBootGet(PZY_FW_INFO pzyFwInfo, int *index);
int zyFwInfoNonBootSet(PZY_FW_INFO pzyFwInfo, int index);
#endif
#endif
