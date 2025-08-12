#ifndef _ZYSHM_COMMON_H_
#define _ZYSHM_COMMON_H_


#include "zcfg_common.h"
#include "zcfg_eid.h"
#include "zcfg_msg.h"
#include "zos_api.h"


#define SHM_MAX_CONTENT_BUF_SIZE         128
#define SHM_MAX_CMD_BUF_SIZE             128

int xtoi(const char *dest);
void *memdup(const void* mem, size_t size);
zcfgRet_t isPrintableString(char *tmp, int len);

zcfgRet_t zyShmReqSendWithResponse(uint32_t msgType, zcfgEid_t srcEid, zcfgEid_t dstEid, int payloadLen, const char *payload, char **returnStr);
int zyAskProductName(char *prname, int prnameLen);
int zyGetCoFwProductName(char *prname, int prnameLen);


#endif //_ZYSHM_COMMON_H_
