#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
/* code */
/* Map menu save mode (shop variant): stores the player position in the save data, runs the save screen and returns to the menu. */
s32 func_0056C240(MnmfMapMenuWork *work)
{
    FmapPlayerWork *player;
    s16 fmapNo;
    u16 kind;
    GlbData *glb;

    switch (work->step) {
    case 0:
        if (SWEF_FadeSync() == 0) {
            if (!(work->unk40 & 0x40)) {
                func_0056D7C8(work, 1);
                ESEF_LFilterSetDispChunk(0);
                FMAP_TaskDispOff();
            }
            work->unk40 &= ~0x40;
            player = FMAP_PlayerWorkGet();
            glb = GLB_DATA;
            *(f32 *)&glb->unk2257C[0] = player->pos[0];
            *(f32 *)&glb->unk2257C[1] = player->pos[1];
            *(f32 *)&glb->unk2257C[2] = player->pos[2];
            *(f32 *)&glb->unk22588[0] = player->rot[0];
            *(f32 *)&glb->unk22588[1] = player->rot[1];
            *(f32 *)&glb->unk22588[2] = player->rot[2];
            FMAP_getMapAreaNo(glb->unk2257A, &fmapNo, NULL, (s16 *)&kind);
            SL_StartGameDataSave(kind, fmapNo);
            SL_GameDataSavePadOn();
            SWEF_FadeIn(0xFF, 1, 0);
            work->step = 1;
        }
        break;
    case 1:
        if (SL_GetGameDataSaveStat() != 0) {
            SL_EndGameDataSave();
            FMAP_TaskDispOn();
            SWEF_FadeIn(0x30, 1, 0);
            ESEF_LFilterSetDispChunk(1);
            func_0056D748(work, 1);
            ShopMenu_Bright(100);
            func_6A9B10(D_00598FA8[work->menu].msg[work->unkC], NULL);
            work->step = 2;
        }
        break;
    case 2:
        if (SWEF_FadeSync() == 0) {
            work->step = 0;
            work->mode = 0x11;
        }
        break;
    }
    return 1;
}
