#ifndef _ZOS_API_H
#define _ZOS_API_H
//==============================================================================
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include <sys/ioctl.h>
#include "zlog_api.h"

//==============================================================================
#define ZOS_MAX_PROCESS_TIME       2000 // milli-second
#define BUFFER_SIZE         2048
#define SYNC_TYPE                0
#define NORMAL_TYPE              1

#ifdef ZCFG_MEMORY_LEAK_DETECT
#define ZCFG_ALLOC_RECORD_LEN 64
void dumpZcfgAllocRecord();
extern void dumpZcfgAllocFrontendRecord();
void dumpAllocRecord();
void recordAllocData(char *, char *, int);
void recordZcfgAllocData(void *, const char *, int, int);
void _ZOS_FREE(void*);
void* _ZOS_MALLOC(int, const char *, int);
#endif

//==============================================================================
/*
    Public MACRO
*/
#ifdef ZCFG_MEMORY_LEAK_DETECT
#define ZOS_MALLOC(_size_) _ZOS_MALLOC(_size_, __FILE__, __LINE__)
#else
#define ZOS_MALLOC(_size_) \
    ({\
        void *_p_ = NULL; \
        do \
        { \
            _p_ = calloc(1, (size_t)(_size_)); \
            if (_p_ == NULL) \
            { \
                ZLOG_ERROR("fail to calloc memory, size = %zu", (size_t)(_size_)); \
            } \
        } \
        while (0); \
        _p_; \
    })
#endif

#ifdef ZCFG_MEMORY_LEAK_DETECT
#define ZOS_FREE(_p_) do{_ZOS_FREE((void *)_p_);_p_=NULL;}while(0)
#else
#define ZOS_FREE(_p_) \
    {\
        do \
        { \
            if ((_p_) == NULL) \
            { \
                ZLOG_DEBUG("Free NULL pointer"); \
            } \
            else \
            { \
                free((void *)(_p_)); \
                (_p_) = NULL; \
            } \
        } \
        while (0); \
    }
#endif

#define ZOS_SUCCESS	0
#define ZOS_FAIL	-1

/*
    use system()
*/
#define ZOS_SYSTEM(_cmd_) \
    ({ \
        int    zb = zos_formsys(true, _cmd_); \
        if (zb == ZOS_FAIL) \
        { \
            ZLOG_ERROR("fail to run system()"); \
        } \
        zb; \
    })

/*
    use _zcfg_formsys() for security
*/
#define ZOS_SYSTEM_S(_cmd_) \
    ({ \
        int    zb = zos_formsys(false, _cmd_); \
        if (zb == ZOS_FAIL) \
        { \
            ZLOG_ERROR("fail to run system()"); \
        } \
        zb; \
    })


//===========================================>>>
//For replace complex system(), local testing...
int _renewsysfun(const char *cmd); //for replace complex system()

/*
#ifdef system
#undef system
#endif
#ifndef system
#define system(cmd) _renewsysfun(cmd)
#endif
*/
//===========================================<<<

#ifdef CONFIG_ZYXEL_COMPILE_CHECK

#define ZOS_STRDUP strdup
#define ZOS_STRNDUP strndup

#define ZOS_STRNCPY strncpy
#define ZOS_STRCAT strncat
#define ZOS_SNPRINTF snprintf

/*
    !!!!!! WARNNING !!!!!!
    "DO NOT" use these macro when writing new code.
	It's a interim solution for skipping insecure checking,
      to remind the code owner to fix these unsafe function.
*/
//interim solution macro -->
#define ZOS_STRCPY_M strcpy
#define ZOS_STRCAT_M strcat
//interim solution macro <--

#define ZOS_PRINTF_M(fromat, ...) zos_pk(fromat, ##__VA_ARGS__)
#ifdef ZOS_FPRINTF_M
#undef ZOS_FPRINTF_M
#endif
#define ZOS_FPRINTF_M fprint
#define ZOS_SPRINTF_M sprintf
#define ZOS_PK_M printf
#define ZOS_FPK_M fprintf


#define ZOS_SYSTEM system
#define ZOS_SYSTEM_S system
#define ZOS_SYSTEM_ORIG system

#else
#define ZOS_STRDUP(str) _zos_strdup(str, __FILE__, __LINE__)
#define ZOS_STRNDUP(str,n) _zos_strndup(str, n)

#define ZOS_STRNCPY(d, s, l) do{strncpy(d, s, l-1);*(d+l-1) = '\0';}while(0)
#define ZOS_STRCAT(dst, src, bufferSize) zos_strcat(dst, src, bufferSize)
#define ZOS_SNPRINTF(dst,size,format,arg...)  zos_snprintf(dst,size,format,##arg)
/*
    !!!!!! WARNNING !!!!!!
    "DO NOT" use these macro when writing new code.
	It's a interim solution for skipping insecure checking,
      to remind the code owner to fix these unsafe function.
*/
//interim solution macro -->
/* Interim testing function. */
//char *zos_strcpy(char *dest, const char *src);
int zos_pk( const char * format, ... ); //printf
int zos_fpk( FILE * stream, const char * format, ... ); //fprintf
int zos_spk( char * str, const char * format, ... ); //sprintf

#define ZOS_STRCPY_M(dst, src) strcpy(dst, src)
#define ZOS_STRCAT_M(dst, src) strcat(dst, src)
//new define for weak/unsafe function checking
#define ZOS_PRINTF_M(fromat, ...) zos_pk(fromat, ##__VA_ARGS__)
#ifdef ZOS_FPRINTF_M
#undef ZOS_FPRINTF_M
#endif
#define ZOS_FPRINTF_M(stream, fromat, ...) zos_fpk(stream, fromat, ##__VA_ARGS__)
#define ZOS_SPRINTF_M(str, fromat, ...) zos_spk(str, fromat, ##__VA_ARGS__)
#define ZOS_PK_M(fromat, ...) zos_pk(fromat, ##__VA_ARGS__)
#define ZOS_FPK_M(stream, fromat, ...) zos_fpk(stream, fromat, ##__VA_ARGS__)
//Do not use this macro unless necessary:
#define ZOS_SYSTEM_ORIG system
//interim solution macro <--

#endif


#define ZOS_MOVE_FILE(dst, src)       zos_copyFile(dst, src, MOVE)
#define ZOS_COPY_FILE(dst, src)       zos_copyFile(dst, src, COPY)
#define ZOS_COPY_LINK_FILE(dst, src)  zos_copyFile(dst, src, COPY_LINK)
#define ZOS_REMOVE_DIR(dirPath)       zos_removeDir(dirPath)
#define ZOS_MKDIR(dirPath)            zos_mkdir(dirPath)
#define ZOS_TOUCH_FILE(fileName)      zos_touchFile(fileName)
#define ZOS_FCLOSE_S(fp)              zos_fclose(fp, SYNC_TYPE)
#define ZOS_FCLOSE(fp)                zos_fclose(fp, NORMAL_TYPE)
#define ZOS_FOPEN(fileName, mode)     fopen(fileName, mode)

#define ZOS_ECHO_ACCOUNT_INFO(fileName, strValue, strLength, mode)    zos_echoAccountInfo(fileName, strValue, strLength, mode, __FUNCTION__, __LINE__)
#define ZOS_ECHO_STR_TO_FILE(fileName, strValue, strLength, mode)    zos_echoStrToFile(fileName, strValue, strLength, mode, __FUNCTION__, __LINE__)
#define ZOS_IFCONFIG_UP(intfName)                 zos_ifconfigUp(intfName, __FUNCTION__, __LINE__)
#define ZOS_IFCONFIG_DOWN(intfName)               zos_ifconfigDown(intfName, __FUNCTION__, __LINE__)
#define ZOS_IFCONFIG_SET_FLAGS(intfName, flags)       zos_ifconfigSetFlags(intfName, flags, __FUNCTION__, __LINE__)

#define ZOS_IFCONFIG_SET_MTU(intfName, mtu)       zos_ifconfigSetMtu(intfName, mtu, __FUNCTION__, __LINE__)
#define ZOS_IFCONFIG_SET_MAC(intfName, mac)       zos_ifconfigSetMac(intfName, mac, __FUNCTION__, __LINE__)
#define ZOS_IFCONFIG_SET_IP(intfName, ip, netmask, broadcast, ifconfig_action) \
                                                  zos_ifconfigSetIPAddr(intfName, ip, netmask, broadcast, ifconfig_action, __FUNCTION__, __LINE__)


typedef enum
{
    MOVE,
    COPY,
	COPY_LINK,
} file_action;

typedef enum
{
    IFCONFIG_NONE=0,
    IFCONFIG_UP,
    IFCONFIG_DOWN

} ifconfig_action;

//==============================================================================
/*!
 *  system command
 *
 *  @param [in] b_linux     if true then use linux system() else use _zcfg_formsys()
 *  @param [in] cmd         the input command
 *
 *  @return ZOS_SUCCESS  - command executed successful
 *          ZOS_FAIL     - fail to execute command
 */
//original zos_system()
bool zos_formsys(
    bool        b_linux,
    const char *cmd
);

/*!
 *  system command - use linux system()
 *
 *  @param [in] cmd   The input command
 *
 *  @return	ZOS_SUCCESS - command executed successful
 *			return_value - non-zero return value of system command
 */
//original zos_system_cmd()
int zos_formsys_cmd(
    const char *cmd
);

/*!
 *  get my pid which is shown in top command.
 *
 *  @return uint32_t      my pid
 */
uint32_t zos_pid_get();

/*!
 *  get monotonic time in milli-second.
 *
 *  @return uint32_t    milli-second
 *                      0: failed
 */
uint32_t zos_mtime_get();

#ifdef CONFIG_ZYXEL_COMPILE_CHECK
#define zos_snprintf snprintf
#define zos_strcat strncat
#define _zos_strdup strndup
#define _zos_strndup strndup

#else
/*!
 *  work as snprintf(), avoid the issue from man page
 *      "However, the standards explicitly note that the results are undefined
 *      if source and destination buffers overlap when calling sprintf(),
 *      snprintf(), vsprintf(), and vsnprintf()."
 *
 *  @param [in] buf          string buffer to print to
 *  @param [in[ size         maximum size of the string
 *  @param [in] format       string format of command
 *  @param [in] ...          arguments required by the format
 *
 *  @return >= 0 - successful, the number of characters printed
 *          <  0 - failed
 */
int zos_snprintf(
    char        *buf,
    size_t      size,
    const char  *format,
    ...
);

/*!
 *  
 * Appends a copy of the source string to the destination string.
 * The terminating null character in destination is overwritten by the first character of source,
 * and a null-character is included at the end of the new string formed by the concatenation of both in destination.
 * Destination and source shall not overlap.
 *  
 *  @param[in] char *destination         Pointer to the destination array, which should contain a C string, and be large enough to contain the concatenated resulting string.
 *  @param[in] const char *source      C string to be appended. This should not overlap destination.
 *  @param[in] bufferSize                   Size of the destination array.
 *  @return                           ZOS_SUCCESS: 0, ZOS_FAIL: -1
 */
int zos_strcat(char *destination, const char *source, size_t bufferSize);

/*!
 *  The same function to strdup, but able to trace memory allocation record
 *  Need use macro ZOS_STRDUP, but not _zos_strdup
 */
char *_zos_strdup(const char *, const char *, int);

char *_zos_strndup(const char *str, size_t n);

#endif



/*!
 *  Move or copy the source to destination.
 *  Both source and destination should be files.
 *  If the source file is a symbolic link, COPY will copy the file it points to,
 *  and COPY_LINK will copy the symbolic link itself.
 *
 *  @param[in] const char *dst        Destination file name.
 *  @param[in] const char *src        Source file name.
 *  @param[in] file_action action     MOVE, COPY or COPY_LINK.
 *  @return                           ZOS_SUCCESS: 0, ZOS_FAIL: -1
 */
int zos_copyFile(char *dst, char *src, file_action action);

/*!
 *  Remove the directory.
 *
 *  @param[in] const char *dirPath    Path of the directory.
 *  @return                           ZOS_SUCCESS: 0, ZOS_FAIL: -1
 */
int zos_removeDir(const char *dirPath);

/*!
 *  Create a directory.
 *
 *  @param[in] const char *dirPath    Path of the directory.
 *  @return                           ZOS_SUCCESS: 0, ZOS_FAIL: -1
 */
int zos_mkdir(const char *dirPath);

/*!
 *  Create a file.
 *
 *  @param[in] char *fileName         Name of the file.
 *  @return                           ZOS_SUCCESS: 0, ZOS_FAIL: -1
 */
int zos_touchFile(char *fileName);

/*!
 *  If the type is SYNC, ensure the buffered data are written into the file and disk then do fclose.
 *  If the type is NORMAL, just do fclose.
 *
 *  @param[in] FILE *fp               Pointer to a FILE structure.
 *  @param[in] int type               SYNC_TYPE or NORMAL_TYPE.
 *  @return                           ZOS_SUCCESS: 0, ZOS_FAIL: -1
 */
int zos_fclose(FILE *fp, int type);


/*!!!!!!!!!!!!!!!!!!!!!!!!!*/
/*System Replacement--Start*/
/*!!!!!!!!!!!!!!!!!!!!!!!!!*/

/*!
 *  Echo account info to /var/passwd, /var/shadow, /var/group...
 *
 *  For the security consideration,
 *  please note that do not print the password info
 *  even if in zlog debug mode
 *
 *  @param[in] char *file        File Name
 *  @param[in] char *strValue    string that will be written in the file
 *  @param[in] char *strLength   string length that will be written in the file
 *  @param[in] char *opentype    open file with mode "w","a","w+","a+"
 *  @param[in] char *funcName    the caller's function name
 *  @param[in] int   line        the caller's line
 *
 *  @return                      ZOS_SUCCESS: 0, ZOS_FAIL: -1
 */
int zos_echoAccountInfo(char *fileName, char *strValue, int strLength , char* opentype, const char *funcName, int line);

/*!
 *  Echo string to file : echo XXX > FILE
 *
 *  @param[in] char *file        File Name
 *  @param[in] char *strValue    string that will be written in the file
 *  @param[in] char *strLength   string length that will be written in the file
 *  @param[in] char *opentype    open file with mode "w","a","w+","a+"
 *  @param[in] char *funcName    the caller's function name
 *  @param[in] int   line        the caller's line
 *
 *  @return                      ZOS_SUCCESS: 0, ZOS_FAIL: -1
 */
int zos_echoStrToFile(char *fileName, char *strValue, int strLength , char* opentype, const char *funcName, int line);

/*!
 *  Set interface up
 *  For the command: ifconfig %s up
 *
 *  @param[in] char *interfaceName    the interface name
 *  @param[in] char *funcName         the caller's function name
 *  @param[in] int   line             the caller's line
 *
 *  @return                           ZOS_SUCCESS: 0, ZOS_FAIL: -1
 */
int zos_ifconfigUp(char *interfaceName, const char *funcName, int line);

/*!
 *  Set interface down
 *  For the command: ifconfig %s down
 *
 *  @param[in] char *interfaceName    the interface name
 *  @param[in] char *funcName         the caller's function name
 *  @param[in] int   line             the caller's line
 *
 *  @return                           ZOS_SUCCESS: 0, ZOS_FAIL: -1
 */
int zos_ifconfigDown(char *interfaceName, const char *funcName, int line);

/*!
 *  Set interface flag
 *  For the command: ifconfig %s promisc...
 *
 *  @param[in] char *interfaceName    the interface name
 *  @param[in] short int  flags       the flags in ifreq
 *  @param[in] char *funcName         the caller's function name
 *  @param[in] int   line             the caller's line
 *
 *  @return                           ZOS_SUCCESS: 0, ZOS_FAIL: -1
 */
int zos_ifconfigSetFlags(char *interfaceName, short int flags, const char *funcName, int line);

/*!
 *  Set MTU
 *  For the command: ifconfig %s mtu
 *
 *  @param[in] char *interfaceName    the interface name
 *  @param[in] char *macStr           mac address "xx:xx:xx:xx:xx:xx"
 *  @param[in] char *funcName         the caller's function name
 *  @param[in] int   line             the caller's line
 *
 *  @return                           ZOS_SUCCESS: 0, ZOS_FAIL: -1
 */
int zos_ifconfigSetMtu(char *interfaceName, int mtu, const char *funcName, int line);

/*!
 *  Set Mac Address
 *  For the command: ifconfig %s hw ether %s
 *
 *  @param[in] char *interfaceName    the interface name
 *  @param[in] char *macStr           mac address "xx:xx:xx:xx:xx:xx"
 *  @param[in] char *funcName         the caller's function name
 *  @param[in] int   line             the caller's line
 *
 *  @return                           ZOS_SUCCESS: 0, ZOS_FAIL: -1
 */
int zos_ifconfigSetMac(char *interfaceName, char *macStr, const char *funcName, int line);

/*!
 *  Set IP Address, Netmask, Broadcast 
 *  For the command: ifconfig %s %s netmask %s
 *                   ifconfig %s %s netmask %s broadcast %s
 *                   ifconfig %s:%d %s
 *                   +up/down
 *
 *  @param[in] char *interfaceName    the interface name
 *  @param[in] char *ip               ip address "x.x.x.x"
 *  @param[in] char *netmask          netmask address "x.x.x.x" (optional)
 *  @param[in] char *broadcast        broadcast address "x.x.x.x"(optional)
 *  @param[in] char *funcName         the caller's function name
 *  @param[in] int   line             the caller's line
 *
 *  @return                           ZOS_SUCCESS: 0, ZOS_FAIL: -1
 */
int zos_ifconfigSetIPAddr(char *interfaceName, char *ip, char *netmask, char *broadcast, ifconfig_action action, const char *funcName, int line);

/*!!!!!!!!!!!!!!!!!!!!!!!*/
/*System Replacement--End*/
/*!!!!!!!!!!!!!!!!!!!!!!!*/

//==============================================================================
#endif /* _ZOS_API_H */
