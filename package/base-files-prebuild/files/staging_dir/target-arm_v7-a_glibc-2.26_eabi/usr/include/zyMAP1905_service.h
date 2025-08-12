/****************************************************************************
 *
 * Copyright (C) 2013 by ZyXEL
 *
 ****************************************************************************/

/**
 * @file   zyMAP1905_service.h
 * @date   Dec 2018
 * @brief  zy1905 command handler
 */

#ifndef __ZY_VEND_SERVICE_HANDLER_H__
#define __ZY_VEND_SERVICE_HANDLER_H__

#include "zyMAP1905_global.h"

#define PATH_RETURNVALUE 		"/tmp/1905ReturnValue"
#define PATH_RETURNVALUE_COUNT	"/tmp/zy1905/zy1905App_Command_count"
#define MAX_INTF_NUM	30

#define ZY1905APP_CMD_BASE				100
#define ZY1905_SET_DEBUG_LEVEL			ZY1905APP_CMD_BASE + 1
#define ZY1905_NBR_REBOOT_QUERY			ZY1905APP_CMD_BASE + 2
#define ZY1905_CTRL_NBR_INTF_PWR_QUERY	ZY1905APP_CMD_BASE + 3
#define ZY1905_FW_CTRL_QUERY			ZY1905APP_CMD_BASE + 9
#define ZY1905_NBR_RESET_DEFAULT_QUERY	ZY1905APP_CMD_BASE + 10
#define ZY1905_SET_FW_RESULT			ZY1905APP_CMD_BASE + 11
#define ZY1905_FW_CTRL_ST				ZY1905APP_CMD_BASE + 12
#define ZY1905_LED_CTRL_QUERY			ZY1905APP_CMD_BASE + 14
#define ZY1905_NBR_PARTIAL_RESET_DEFAULT_QUERY	ZY1905APP_CMD_BASE + 20
#define ZY1905_SEND_COMMAND_QUERY		ZY1905APP_CMD_BASE + 100
#define ZY1905_SET_SYSLOG_DEBUG			ZY1905APP_CMD_BASE + 101
#define ZY1905_SYNC_CTRL_PWD			ZY1905APP_CMD_BASE + 102
#define ZY1905_SYNC_CTRL_PWD_REQ		ZY1905APP_CMD_BASE + 103
#define ZY1905_SEND_MCAST_CONF_RESP     ZY1905APP_CMD_BASE + 104
#define ZY1905_UPDATE_DEVICE_INFO		ZY1905APP_CMD_BASE + 201
#define ZY1905_SET_BF_ENABLE		    ZY1905APP_CMD_BASE + 202
#define ZY1905_SET_FR_ENABLE		    ZY1905APP_CMD_BASE + 203
#define ZY1905_SET_WPS_ENABLE		    ZY1905APP_CMD_BASE + 204
#define ZY1905_SET_VLAN_CONFIG			ZY1905APP_CMD_BASE + 205
#ifdef ZYXEL_SUPPORT_ROVER_APP_FW_UPGRADE
#define ZY1905_ROVER_FW_CTRL_QUERY		ZY1905APP_CMD_BASE + 206
#define ZY1905_ROVER_FW_SYNC_SER_INFO	ZY1905APP_CMD_BASE + 207
#endif
/* FW result */
typedef struct {
	int 	result;		/**< result value */
	UINT8	retCode;	/**< Return code */
} FWresultReqData;

#if 0
typedef struct {
	int	level;
} DebugLEVELReq;
#endif

typedef struct {
	int syslog_output;	/* bit 0:console; bit 1:local; bit 2:remote */
	int syslog_cat;	/* bit 0:1905; bit 1:AP-config; bit 2:Steering Logic */
	int syslog_level; /* syslog level */
} DebugSyslogReqData;

unsigned char* string2MacAddr(const char *string, unsigned char *macAddr);

void zyMAP1905_VendSpecCmd_handle(void *cmdMsg, int cmdType);

void output_ReturnValue(UINT8 ReturnValue);

#endif
