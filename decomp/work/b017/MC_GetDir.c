#include "common.h"
#include "game_decls.h"
/* decls */
extern s32 sceMcSync(s32 mode, s32 *cmd, s32 *result);
extern s32 sceMcGetDir(s32 port, s32 slot, const char *name, u32 mode, s32 maxent, void *table);
extern void FlushCache(s32 mode);
extern s32 D_00285BF0;
extern s32 D_003CAB9C;
extern s32 D_003CABA0;
/* code */
/* Polled memory card directory listing: returns entry count, negative error code, or 0 while busy. */
s32 MC_GetDir(const char *name, s32 maxent, void *table)
{
    s32 cmd;
    s32 result;
    s32 sync;

    sync = sceMcSync(1, &cmd, &result);
    switch (D_00285BF0) {
    case 0:
        if (sync == -1) {
            FlushCache(0);
            if (sceMcGetDir(D_003CAB9C, D_003CABA0, name, 0, maxent, table) == 0) {
                D_00285BF0 = 1;
            }
        }
        return 0;
    case 1:
        if (cmd == 0xD) {
            if (sync == 1) {
                D_00285BF0 = 0;
                if (result > 0) {
                    return result;
                }
                if (result == 0 || result == -4) {
                    return -3;
                }
                if (result == -6) {
                    return -4;
                }
                if (result == -2) {
                    return -1;
                }
                return -2;
            }
        } else {
            D_00285BF0 = 0;
        }
        break;
    }
    return 0;
}
