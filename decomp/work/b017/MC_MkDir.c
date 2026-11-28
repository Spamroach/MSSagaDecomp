#include "common.h"
#include "game_decls.h"
/* decls */
extern s32 sceMcSync(s32 mode, s32 *cmd, s32 *result);
extern s32 sceMcMkdir(s32 port, s32 slot, const char *name);
extern void FlushCache(s32 mode);
extern s32 D_00285BF8;
extern s32 D_003CAB9C;
extern s32 D_003CABA0;
/* code */
/* Polled memory card mkdir: 1 = created (or exists), negative = error code, 0 while busy. */
s32 MC_MkDir(const char *name)
{
    s32 cmd;
    s32 result;
    s32 sync;

    sync = sceMcSync(1, &cmd, &result);
    switch (D_00285BF8) {
    case 0:
        if (sync == -1) {
            FlushCache(0);
            if (sceMcMkdir(D_003CAB9C, D_003CABA0, name) == 0) {
                D_00285BF8 = 1;
            }
        }
        return 0;
    case 1:
        if (cmd == 0xB) {
            if (sync == 1) {
                D_00285BF8 = 0;
                if (result == 0 || result == -4) {
                    return 1;
                }
                if (result == -2) {
                    return -1;
                }
                if (result == -3) {
                    return -3;
                }
                return -2;
            }
        } else {
            D_00285BF8 = 0;
        }
        break;
    }
    return 0;
}
