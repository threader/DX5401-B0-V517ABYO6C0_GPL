
#ifndef READZYFWINFO
#define READZYFWINFO

#include <stddef.h>

#define OFFSET(x) offsetof(ZY_FW_INFO, x)

typedef struct {
    char *name;
    size_t offset;
    char *type;
} ZY_FW_INFO_MEMBER;

ZY_FW_INFO_MEMBER zyfwinfo_member[] =
{
    {"magic", OFFSET(magic), "uint32_t"},
    {"version", OFFSET(version), "uint16_t"},
    {"seq_num", OFFSET(seq_num), "uint16_t"},
    {"length", OFFSET(length), "uint16_t"},
    {"buildInfo", OFFSET(buildInfo), "char *"},
    {"productName", OFFSET(productName), "char *"},
    {"firmwareVersion", OFFSET(firmwareVersion), "char *"},
    {"firmwareVersionEx", OFFSET(firmwareVersionEx), "char *"},
    {"kernelChecksum", OFFSET(kernelChecksum), "uint16_t"},
    {"rootFSChecksum", OFFSET(rootFSChecksum), "uint16_t"},
    {"modelId", OFFSET(modelId), "char *"},
    {"zy_checksum", OFFSET(zy_checksum), "uint16_t"}
    // new structure member should be added here
};

#define ZY_FW_INFO_NUM_MEMBER (sizeof(zyfwinfo_member) / sizeof(zyfwinfo_member[0]))

#endif
