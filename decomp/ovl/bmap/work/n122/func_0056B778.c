#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct MnmfMapMenuWork { union { s32 active; struct { s16 mode; s16 step; }; }; s16 map; s16 menu; s16 unk8; s16 unkA; s16 unkC; u8 padE[2]; s16 unk10; u8 pad12[0xC]; s16 unk1E; s32 unk20; s32 unk24; s32 unk28; u8 pad2C[0x14]; u16 unk40; u16 unk42; s32 unk44; s32 unk48; u8 pad4C[2]; s16 unk4E; u8 pad50[4]; s16 unk54; s16 unk56; u16 unk58; u8 pad5A[2]; } MnmfMapMenuWork;
typedef struct BmapShopMsgTbl { s16 *msg; s32 unk4; } BmapShopMsgTbl;
extern BmapShopMsgTbl D_00598FA8[];
extern void func_0056D748(MnmfMapMenuWork *work, s32 arg1);
extern void func_0056D7C8(MnmfMapMenuWork *work, s32 arg1);
extern s32 ShopMenu_Bright(s32 bright);
extern s32 SWEF_FadeIn(s16 speed, u16 frames, s32 color);
extern s32 ESEF_LFilterSetDispChunk(s32 chunk);
extern void FMAP_TaskDispOff(void);
extern void FMAP_TaskDispOn(void);
typedef struct FmapPlayerWork { u8 pad0[4]; s16 unk4; s16 unk6; s16 unk8; u8 padA[0x16]; f32 pos[4]; f32 rot[4]; } FmapPlayerWork;
extern FmapPlayerWork *FMAP_PlayerWorkGet(void);
extern void FMAP_getMapAreaNo(s16 mapNo, s16 *fmapNo, s16 *areaNo, s16 *kind);
/* code */
/* Map menu game-save mode: stores the player position in the save data, runs the save screen and returns to the menu. */
s32 func_0056B778(MnmfMapMenuWork *work)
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
            } else {
                work->unk40 |= 8;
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
            if (!(work->unk40 & 8)) {
                func_0056D748(work, 1);
                ShopMenu_Bright(100);
                func_6A9B10(D_00598FA8[work->menu].msg[work->unkC], NULL);
            }
            work->step = 2;
        }
        break;
    case 2:
        if (SWEF_FadeSync() == 0) {
            work->step = 0;
            work->mode = 11;
        }
        break;
    }
    return 1;
}
