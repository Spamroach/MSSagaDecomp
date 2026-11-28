#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapIventInfo { u8 active; u8 pad1[3]; s16 kind; s16 mapNo; s16 unk8; u8 padA[2]; f32 pos[3]; f32 rot[3]; s32 unk24; s16 unk28; u8 pad2A[2]; s16 unk2C; u8 pad2E[2]; s16 unk30; u8 pad32[2]; s32 unk34[2]; } FmapIventInfo;
typedef struct FmapEncountTeam { u8 unk0; u8 unk1; u16 unk2[5]; s8 unkC; u8 unkD; } FmapEncountTeam;
typedef struct CmmvMainWork { s16 unk0; s16 step; s16 unk4; s16 unk6; s16 unk8; s16 unkA; s16 unkC; s16 mode; u32 flags; FmapIventInfo ivent; FmapEncountTeam encount; u8 pad5E[2]; s16 unk60; s16 unk62; u32 unk64; s32 unk68; s32 unk6C; f32 unk70; s32 unk74; u8 pad78[4]; s16 unk7C; u8 pad7E[8]; s16 unk86; u8 pad88[4]; f32 unk8C; s16 unk90; s16 unk92; } CmmvMainWork;
extern s32 D_00594DB8;
extern u16 D_003C98C0;
extern void FMAP_DisebleKorijyon(void);
extern s32 CMMF_CMapMainSetVisitFlag(void);
extern s32 FMAP_IventStatElevator(void);
/* code */
/* Marks the map visited once, then opens the menu or the map screen on a button press; returns 1 when switching state. */
s32 func_00552360(CmmvMainWork *work)
{
    if (!(work->flags & 0x2000)) {
        if (*(u8 *)0x01FFFD22 != 0) {
            *(u8 *)0x01FFFD22 = 0;
            FMAP_DisebleKorijyon();
        }
        CMMF_CMapMainSetVisitFlag();
        work->flags |= 0x2000;
    }
    if (FMAP_IventStatElevator() != 1) {
        if (D_003C98C0 & 0x10) {
            SNDDRV_StartSound(0x132);
            work->step = 0;
            work->unk0 = 3;
            return 1;
        }
        if ((D_003C98C0 & 0x100) && (D_00594DB8 == 0 || D_00594DB8 == 2)) {
            SNDDRV_StartSound(0x132);
            work->step = 0;
            work->unk0 = 6;
            return 1;
        }
    }
    return 0;
}
