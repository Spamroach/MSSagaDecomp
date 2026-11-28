#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct PilotInfoWinWork { u8 state; u8 chara; u8 pad2[2]; s32 readId; s32 textures[3]; s32 prim; } PilotInfoWinWork;
extern Task *D_006C3AB0;
/* code */
/* Switches the pilot info window to another character: drops the loaded textures and pending read, hides the prims and restarts loading. */
void SUBGAMEN_PilotInfoWinChangeChara(u8 chara)
{
    PilotInfoWinWork *work;
    s32 i;

    work = (PilotInfoWinWork *)D_006C3AB0->state;
    if (work->state != 0) {
        if (work->chara != chara) {
            for (i = 0; i < 3; i++) {
                if (work->textures[i] != -1) {
                    B3D_DelTexture(work->textures[i]);
                    work->textures[i] = -1;
                }
            }
            if (work->readId != -1) {
                DISC_ReadCancel(work->readId);
                work->readId = -1;
            }
            for (i = 0; i < 3; i++) {
                B3D_Get2DDrawPrim(i + 0x2D5)->unk8 &= 0xFFFE;
            }
        }
        work->chara = chara;
        work->state = 1;
    }
}
