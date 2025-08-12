#ifndef _LIBZYPRIVATESHM_H_
#define _LIBZYPRIVATESHM_H_

#if defined(ECONET_PLATFORM) || defined(MTK_PLATFORM)
#include "libzyprivateshm_wrapper.h"


/*!------------------------------------------------------------------------------------------------------------------
 * --- PUBLIC API ---
 *-------------------------------------------------------------------------------------------------------------------*/
zcfgRet_t zyPrivateShmKeyGet(char *keyName, char *keyValue, int keyLen);
zcfgRet_t zyPrivateShmKeySet(char *keyName, char *keyValue);
/*!
*  zyPrivateShmInit
*  @param[in]  srcEid       - source EID
*
*  @return   ZCFG_INTERNAL_ERROR   - share memory init fail
*            ZCFG_SUCCESS          - share memory init ok
*
*  @note init share memory for private data
*/
zcfgRet_t zyPrivateShmInit(zcfgEid_t srcEid);

#endif //#if defined(ECONET_PLATFORM) || defined(MTK_PLATFORM)
#endif //_LIBZYPRIVATESHM_H_
