#include "common.h"
#include "game_decls.h"
/* decls */
extern s32 sceMcSync(s32 mode, s32 *cmd, s32 *result);
extern s32 sceMcGetInfo(s32 port, s32 slot, s32 *type, s32 *free, s32 *format);
extern s32 D_003CAB9C;
extern s32 D_003CABA0;
extern s32 D_00285BEC;
/* code */
/* Polled check for a memory card change on the selected port/slot: 1 = same card, -1 = new card,
 * -2 = no card, 0 while the query is still running. */
s32 MC_CheckConnect(void)
{
    s32 cmd;
    s32 result;
    s32 state;

    state = sceMcSync(1, &cmd, &result);
    switch (D_00285BEC) {
    case 0:
        if (state == -1 && sceMcGetInfo(D_003CAB9C, D_003CABA0, NULL, NULL, NULL) == 0) {
            D_00285BEC = 1;
        }
        break;
    case 1:
        if (cmd == 1) {
            if (state == cmd) {
            D_00285BEC = 0;
            if (result == 0) {
                return 1;
            }
            if (result == -1 || result == -2) {
                return -1;
            }
            return -2;
            }
        } else {
            D_00285BEC = 0;
        }
        break;
    }
    return 0;
}
