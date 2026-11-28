#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct PilotInfoWinWork { u8 state; u8 chara; u8 pad2[2]; s32 readId; s32 textures[3]; s32 prim; } PilotInfoWinWork;
extern Task *D_006C3AB0;
extern void SUBGAMEN_PilotInfoWinReset(void);
extern void func_00689B18(Task *task);
/* code */
/* Opens the pilot info window for a character: registers its task and clears the work. */
void SUBGAMEN_PilotInfoWinOpen(u8 chara)
{
    PilotInfoWinWork *work;
    s32 i;

    if (D_006C3AB0 != NULL) {
        SUBGAMEN_PilotInfoWinReset();
    }
    D_006C3AB0 = SYS_RgstTask(func_00689B18, sizeof(PilotInfoWinWork), 0xFE);
    work = (PilotInfoWinWork *)D_006C3AB0->state;
    work->chara = chara;
    work->readId = -1;
    work->state = 0;
    for (i = 2; i >= 0; i--) {
        work->textures[i] = -1;
    }
    work->prim = 3;
}
