#ifndef _LIBZYPRIVATESHM_WRAPPER_H_
#define _LIBZYPRIVATESHM_WRAPPER_H_


#include <fcntl.h>           /* For O_* constants */
#include <sys/stat.h>        /* For mode constants */
#include <sys/mman.h>
#include <semaphore.h>
#include <errno.h>


#ifdef BROADCOM_PLATFORM

#endif

#ifdef ECONET_PLATFORM
#include "mrd.h"
#endif

#ifdef MTK_PLATFORM
#endif


/*!------------------------------------------------------------------------------------------------------------------
 * --- PLATFORM DEPENDCY DEFINE ---
 *-------------------------------------------------------------------------------------------------------------------*/
#ifdef BROADCOM_PLATFORM

#endif

#ifdef ECONET_PLATFORM
#ifdef ZYXEL_AT_SET_KEY
#define PRIV_SHM_SUPERVISOR_KEY_LEN           (MRD_SUPER_PWD_LEN+1)
#define PRIV_SHM_ADMIN_KEY_LEN                (MRD_ADMIN_PWD_LEN+1)
#define PRIV_SHM_WPAPSK_LEN                   (MRD_KEYPASSPHRASE_LEN+1)
#else
#define PRIV_SHM_SUPERVISOR_KEY_LEN           11
#define PRIV_SHM_ADMIN_KEY_LEN                11
#define PRIV_SHM_WPAPSK_LEN                   2
#endif

#ifndef TCSUPPORT_UBOOT
#define ENV_WPAPSKKEY                         "WpaPskKey"
#define ENV_ADMIN                             "admin"
#define ENV_SUPERVISOR                        "supervisor"
#endif

#endif //#ifdef ECONET_PLATFORM


#ifdef MTK_PLATFORM

#define MTK_KEYPASSPHRASE_LEN                 17 //16  + '\0'
#define MTK_SUPER_PWD_LEN                     11 //10  + '\0'
#define MTK_ADMIN_PWD_LEN                     11 //10  + '\0'

#define PRIV_SHM_SUPERVISOR_KEY_LEN           MTK_SUPER_PWD_LEN
#define PRIV_SHM_ADMIN_KEY_LEN                MTK_ADMIN_PWD_LEN
#define PRIV_SHM_WPAPSK_LEN                   MTK_KEYPASSPHRASE_LEN
#define ENV_WPAPSKKEY                         "WpaPskKey"
#define ENV_ADMIN                             "admin"
#define ENV_SUPERVISOR                        "supervisor"

#endif


/*!------------------------------------------------------------------------------------------------------------------
 * --- NORMAL DEFINE ---
 *-------------------------------------------------------------------------------------------------------------------*/
#define PRIVATE_SHM_KEY_SUPERVISOR_NAME       "supervisor"
#define PRIVATE_SHM_KEY_ADMIN_NAME            "admin"
#define PRIVATE_SHM_KEY_WPAPSK_NAME           "wpapsk"
#define PRIVATE_SHM_KEY_ALL_NAME              "all"
#define PRIVATE_SHM_OK_CODE                   "OK"
#define PRIVATE_SHM_ERROR_CODE                "ERROR"
#define PRIVATE_SHM_INIT_STATUS_LEN           8
#define PRIVATE_DATA_SHM_STRUCT_SIZE          sizeof(privateDataShm_t)

#define PRIV_SHM_SUPERVISOR_KEY_ENCRYPT_LEN   129//128+1
#define PRIV_SHM_ADMIN_KEY_ENCRYPT_LEN        129//128+1
#define PRIV_SHM_WPAPSK_ENCRYPT_LEN           129//128+1

#define PRIVATE_SHM_FILE_OPEN_MODE            (S_IRUSR | S_IRGRP | S_IWUSR | S_IWGRP | S_IXUSR | S_IXGRP)


/*!------------------------------------------------------------------------------------------------------------------
 * --- STRUCT ---
 *-------------------------------------------------------------------------------------------------------------------*/

#if defined(ECONET_PLATFORM) || defined(MTK_PLATFORM)
#if defined(ZYXEL_SUPPORT_ATCK_ENCRYPTION)
typedef struct privateDataShm_s
{
    unsigned char supervisor[PRIV_SHM_SUPERVISOR_KEY_ENCRYPT_LEN];
    unsigned char admin[PRIV_SHM_ADMIN_KEY_ENCRYPT_LEN];
    unsigned char wpapsk[PRIV_SHM_WPAPSK_ENCRYPT_LEN];
    unsigned char initStatus[PRIVATE_SHM_INIT_STATUS_LEN];
}privateDataShm_t;
#else
typedef struct privateDataShm_s
{
    unsigned char supervisor[PRIV_SHM_SUPERVISOR_KEY_LEN];
    unsigned char admin[PRIV_SHM_ADMIN_KEY_LEN];
    unsigned char wpapsk[PRIV_SHM_WPAPSK_LEN];
    unsigned char initStatus[PRIVATE_SHM_INIT_STATUS_LEN];
}privateDataShm_t;
#endif //#if defined(ZYXEL_SUPPORT_ATCK_ENCRYPTION)

#else

typedef struct privateDataShm_s
{
    unsigned char initStatus[PRIVATE_SHM_INIT_STATUS_LEN];
}privateDataShm_t;
#endif

typedef struct privateEnv_s {
    char envName[16];
    char envContent[PRIVATE_DATA_SHM_STRUCT_SIZE];
    int  envContentLen;
} privateEnv_t;

#endif //_LIBZYPRIVATESHM_WRAPPER_H_
