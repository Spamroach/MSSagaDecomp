#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct SubBgWork { u8 state; u8 pad1; s16 index; s32 camera; s32 readId; } SubBgWork;
extern Task *D_00633234;
extern s32 D_00594D00[43];
/* code */
/* Frees the sub screen's window and face textures and stops its loader task. */
void SUBGAME_LoadReset(void)
{
    SubBgWork *work;
    s32 i;

    for (i = 0; i < 43; i++) {
        if (win_texHList[D_00594D00[i]] != -1) {
            B3D_DelTexture(win_texHList[D_00594D00[i]]);
            win_texHList[D_00594D00[i]] = -1;
        }
    }
    for (i = 0; i < 6; i++) {
        if (win_texHList[i] != -1) {
            B3D_DelTexture(win_texHList[i]);
            B3D_DelTexture(win_texHList[i + 6]);
            win_texHList[i] = -1;
            win_texHList[i + 6] = -1;
        }
    }
    if (D_00633234 != NULL) {
        work = (SubBgWork *)D_00633234->state;
        if (work->readId != -1) {
            DISC_ReadCancel(work->readId);
            work->readId = -1;
        }
        SYS_DelTask(D_00633234);
        D_00633234 = NULL;
    }
}
