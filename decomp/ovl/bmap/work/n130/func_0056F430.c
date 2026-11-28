#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern s32 D_00598920[];
extern s32 D_00598924;
/* code */
/* Message argument callback: gives the address of the name/value that argument `type` refers to (1 = a number). */
s32 func_0056F430(s32 arg0, s32 arg1, u32 type, s32 arg3, s32 *out)
{
    switch (type) {
    case 0:
    case 7:
        *out = 0x01FDE880;
        return 0;
    case 2:
    case 5:
    case 6:
    case 8:
        *out = 0x01FDE880 + D_00598920[0] * 0x78;
        return 0;
    case 9:
    case 16:
        *out = 0x01FDEDA8 + D_00598924 * 0x7C;
        return 0;
    case 35:
        *out = 0x01FDF2FC + D_00598920[0] * 0x28;
        return 0;
    case 36:
        *out = 0x01FDDBD8 + D_00598920[0] * 0x48;
        return 0;
    case 3:
    case 4:
    case 10:
    case 11:
    case 37:
        *out = (s32)D_00598920;
        return 1;
    }
    return -1;
}
