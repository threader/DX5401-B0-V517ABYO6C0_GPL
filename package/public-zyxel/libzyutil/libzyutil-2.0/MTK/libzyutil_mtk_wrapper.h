#ifdef MTK_PLATFORM
#include <ctype.h>
#include <unistd.h>
#include "zcfg_common.h"
#include "zyfwinfo.h"
#include <byteswap.h>

#define HeaderNubmer1 7573
#define HeaderNubmer2 7973

int endian_check();

#if defined (ZYXEL_BOARD_DETECT_BY_GPIO)
#define MTK_COFW_PRODUCT_NAME_PATH "/proc/zyxel/mrd_product_name"
#endif
#endif
