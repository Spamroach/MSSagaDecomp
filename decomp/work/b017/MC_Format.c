#include "common.h"
#include "game_decls.h"
/* decls */
extern s32 sceMcSync(s32 mode, s32 *cmd, s32 *result);
extern s32 sceMcFormat(s32 port, s32 slot);
extern s32 D_00285BF4;
extern s32 D_003CAB9C;
extern s32 D_003CABA0;
/* code */
/* Polled memory card format: starts sceMcFormat, then returns 1 on success, -1 on failure, 0 while busy. */
s32 MC_Format(void)
{
    s32 cmd;
    s32 result;
    s32 sync;

    sync = sceMcSync(1, &cmd, &result);
    switch (D_00285BF4) {
    case 0:
        if (sync == -1 && sceMcFormat(D_003CAB9C, D_003CABA0) == 0) {
            D_00285BF4 = 1;
        }
        return 0;
    case 1:
        if (cmd == 0x10) {
            if (sync == 1) {
                D_00285BF4 = 0;
                return (result == 0) ? 1 : -1;
            }
        } else {
            D_00285BF4 = 0;
        }
        break;
    }
    return 0;
}
