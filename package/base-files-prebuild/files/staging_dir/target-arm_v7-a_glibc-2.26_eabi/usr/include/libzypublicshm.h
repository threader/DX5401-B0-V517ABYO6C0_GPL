#ifndef _LIBZYPUBLICSHM_H_
#define _LIBZYPUBLICSHM_H_
#if defined(ECONET_PLATFORM) || defined(MTK_PLATFORM)

#include "libzypublicshm_wrapper.h"

/*!------------------------------------------------------------------------------------------------------------------
 * --- PUBLIC API ---
 *-------------------------------------------------------------------------------------------------------------------*/
/*!
*  zyPublicShmEnvGetAll
*  @param[in]   shm            public data shm buffer
*  @param[out]  shm            the cpoy of public data ZyPublicShm
*
*  @return      ZCFG_INTERNAL_ERROR   - get shm fail
*               ZCFG_SUCCESS          - get shm ok
*
*
*  @note get the shsare memory data
*/
zcfgRet_t zyPublicShmEnvGetAll(publicDataShm_t *shm);


/*!
*  zyPublicShmEnvSet
*  @param[in]  envName      env name
*              envContent   env content
*
*  @return   ZCFG_INTERNAL_ERROR   - share memory init fail
*            ZCFG_SUCCESS          - share memory init ok
*
*  @note set the env and update share memory data
*/
zcfgRet_t zyPublicShmEnvSet(char *envName, char *envContent);


/*!
*  zyPublicShmInit
*  @param[in]  srcEid       - source EID
*
*  @return   ZCFG_INTERNAL_ERROR   - share memory init fail
*            ZCFG_SUCCESS          - share memory init ok
*
*  @note init share memory for public data
*/
zcfgRet_t zyPublicShmInit(zcfgEid_t srcEid);

#endif //#if defined(ECONET_PLATFORM) || defined(MTK_PLATFORM)
#endif //_LIBZYPUBLICSHM_H_
