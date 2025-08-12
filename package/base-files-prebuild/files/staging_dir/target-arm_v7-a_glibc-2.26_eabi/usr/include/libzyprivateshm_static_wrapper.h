#ifndef _LIBZYPRIVATESHM_STATIC_WRAPPER_H_
#define _LIBZYPRIVATESHM_STATIC_WRAPPER_H_

/*!------------------------------------------------------------------------------------------------------------------
 * --- PRIAVATE API ---
 *-------------------------------------------------------------------------------------------------------------------*/
//supervisor
zcfgRet_t _zySupervisorPwdSet(char *key);
//admin
zcfgRet_t _zyAdminPwdSet(char *key);
//wpapsk
zcfgRet_t _zyWpaPskSet(char *key);
//all
zcfgRet_t _zyPwdGetAll(char *key);
zcfgRet_t _zyPwdSetAll(char *key);

zcfgRet_t _zyPrivateDataShmInitSet(char *shm);


zcfgRet_t _zyEncrypt(char *in, char *out);
zcfgRet_t _zyDecrypt(char *in, char *out);

#endif //_LIBZYPRIVATESHM_STATIC_WRAPPER_H_
