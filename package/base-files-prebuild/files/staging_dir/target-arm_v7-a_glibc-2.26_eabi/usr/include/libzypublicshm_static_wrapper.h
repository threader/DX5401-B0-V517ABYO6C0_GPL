#ifndef _LIBZYPUBLICSHM_STATIC_WRAPPER_H_
#define _LIBZYPUBLICSHM_STATIC_WRAPPER_H_

/*!------------------------------------------------------------------------------------------------------------------
 * --- PRIAVATE API ---
 *-------------------------------------------------------------------------------------------------------------------*/
zcfgRet_t _zyPublicDataShmInitSet(publicDataShm_t *shm);
zcfgRet_t _zyEnvSet(char *envName, char *value);
zcfgRet_t _publicShmEnvUpdate(char *envName, char *envContent, publicDataShm_t *shm);

#endif //_LIBZYPUBLICSHM_STATIC_WRAPPER_H_
