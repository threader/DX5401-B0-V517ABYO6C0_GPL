#ifndef ZCFG_FE_QOS_H
#define ZCFG_FE_QOS_H

#define QOS_DAL_DEBUG 0

#define QOS_MAX_SHAPING_RATE 10000000

typedef enum e_ActionType {
	e_ActionType_ADD = 0,
	e_ActionType_EDIT,
	e_ActionType_DELETE
}e_ActionType;
#endif