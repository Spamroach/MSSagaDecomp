#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct LdbaState { u8 active; u8 request; s8 readId; } LdbaState;
extern Task *D_0028606C;
extern u8 D_00286070;
extern s32 LDBA_RemoveBtlAnm(void);
/* code */
/* Cancels a battle animation load, removing an already loaded animation. */
s32 LDBA_LoadCancel(void)
{
    LdbaState *state;

    if (D_0028606C == 0) {
        if (D_00286070 == 1) {
            LDBA_RemoveBtlAnm();
        }
    } else {
        state = (LdbaState *)D_0028606C->state;
        if (D_00286070 == 1) {
            LDBA_RemoveBtlAnm();
            state->request = 3;
        } else {
            state->request = 2;
        }
    }
    return 1;
}
