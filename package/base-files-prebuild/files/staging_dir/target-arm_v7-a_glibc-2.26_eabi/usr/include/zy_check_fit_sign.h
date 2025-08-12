#ifndef _ZCMD_CHECK_FIT_SIGN_H_
#define _ZCMD_CHECK_FIT_SIGN_H_

#include <libfdt.h>
#include <libfdt_env.h>
#include <fdt.h>
#define FIP_FILE_PATH "/tmp/fip"
#define DTB_FILE_PATH "/tmp/dt.dtb"
#define FIT_SIGN_NODE "/configurations/config-1/signature"

//reference to firmware_image_package.h and uuid.h from atf
#define  _UUID_NODE_LEN          6
typedef struct uuid {
    uint8_t time_low[4];
    uint8_t time_mid[2];
    uint8_t time_hi_and_version[2];
    uint8_t clock_seq_hi_and_reserved;
    uint8_t clock_seq_low;
    uint8_t node[_UUID_NODE_LEN];
} uuid_t;

#define UUID_NON_TRUSTED_FIRMWARE_BL33 \
	{{0xd6,  0xd0, 0xee, 0xa7}, {0xfc, 0xea}, {0xd5, 0x4b}, 0x97, 0x82, {0x99, 0x34, 0xf2, 0x34, 0xb6, 0xe4} }
static const uuid_t bl33_uuid = UUID_NON_TRUSTED_FIRMWARE_BL33;
static const uuid_t uuid_null = { {0} };

typedef struct fip_toc_header {
    uint32_t name;
    uint32_t serial_number;
    uint64_t flags;
} fip_toc_header_t;

typedef struct fip_toc_entry {
    uuid_t uuid;
    uint64_t offset_address;
    uint64_t size;
    uint64_t flags;
} fip_toc_entry_t;

int fit_check_sign(char *boardName);
#endif
