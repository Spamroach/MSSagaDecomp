#include "common.h"
#include "game_decls.h"
/* decls */
extern s32 sceMcSync(s32 mode, s32 *cmd, s32 *result);
extern s32 sceMcGetInfo(s32 port, s32 slot, s32 *type, s32 *free, s32 *format);
extern s32 D_003CAB9C;
extern s32 D_003CABA0;
extern s32 D_00285BE8;
/* code */
/* Polled memory card info query: starts sceMcGetInfo on the selected port/slot, then returns 1 once it
 * has finished with a card present (result not -1/-2), 0 while busy or otherwise. */
s32 MC_GetInfo(s32 *type, s32 *free, s32 *format)
{
    s32 cmd;
    s32 result;
    s32 state;

    state = sceMcSync(1, &cmd, &result);
    switch (D_00285BE8) {
    case 0:
        if (state == -1 && sceMcGetInfo(D_003CAB9C, D_003CABA0, type, free, format) == 0) {
            D_00285BE8 = 1;
        }
        break;
    case 1:
        if (cmd != 1) {
            D_00285BE8 = 0;
            break;
        }
        if (state == cmd) {
            D_00285BE8 = 0;
            if (result == -1 || result == -2) {
                return 0;
            }
            return 1;
        }
        break;
    }
    return 0;
}
