#include "common.h"
#include "game_decls.h"
/* decls */
extern s32 sceMcSync(s32 mode, s32 *cmd, s32 *result);
extern s32 sceMcSetFileInfo(s32 port, s32 slot, const char *name, const char *info, u32 valid);
extern void FlushCache(s32 mode);
extern s32 D_00285C00;
extern s32 D_003CAB9C;
extern s32 D_003CABA0;
/* code */
/* Polled memory card file-info update: 1 on success, -1 on failure, 0 while busy. */
s32 MC_SetFileInfo(const char *name, const char *info, u32 valid)
{
    s32 cmd;
    s32 result;
    s32 sync;

    sync = sceMcSync(1, &cmd, &result);
    switch (D_00285C00) {
    case 0:
        if (sync == -1) {
            FlushCache(0);
            if (sceMcSetFileInfo(D_003CAB9C, D_003CABA0, name, info, valid) == 0) {
                D_00285C00 = 1;
            }
        }
        return 0;
    case 1:
        if (cmd == 0xE) {
            if (sync == 1) {
                D_00285C00 = 0;
                return (result == 0) ? 1 : -1;
            }
        } else {
            D_00285C00 = 0;
        }
        break;
    }
    return 0;
}
