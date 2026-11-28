#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapIventInfo { u8 active; u8 pad1[3]; s16 kind; s16 mapNo; s16 unk8; u8 padA[2]; f32 pos[3]; f32 rot[3]; s32 unk24; s16 unk28; u8 pad2A[2]; s16 unk2C; u8 pad2E[2]; s16 unk30; u8 pad32[2]; s32 unk34[2]; } FmapIventInfo;
typedef struct FmapEncountTeam { u8 unk0; u8 unk1; u16 unk2[5]; s8 unkC; u8 unkD; } FmapEncountTeam;
typedef struct CmmvMainWork { s16 unk0; s16 step; s16 unk4; s16 unk6; s16 unk8; s16 unkA; s16 unkC; s16 mode; u32 flags; FmapIventInfo ivent; FmapEncountTeam encount; u8 pad5E[2]; s16 unk60; s16 unk62; u32 unk64; s32 unk68; s32 unk6C; f32 unk70; s32 unk74; u8 pad78[4]; s16 unk7C; u8 pad7E[8]; s16 unk86; u8 pad88[4]; f32 unk8C; s16 unk90; s16 unk92; } CmmvMainWork;
typedef struct BmapEntryInfo { u16 unk0; u16 unk2; u16 unk4; u8 unk6; s8 unk7; s16 unk8; s16 unkA; } BmapEntryInfo;
extern BmapEntryInfo D_6C2B18;
extern u8 D_00633238[];
extern s32 SWEF_BlurStop(u32 type);
extern void func_00555500(CmmvMainWork *work);
extern void ESEF_LFilterSetDispChunk(s32 chunk);
extern void FMAP_TaskDispOff(void);
extern s32 SWEF_FadeOut(s16 speed, u16 frames, s32 color);
extern s32 SWEF_FadeIn(s16 speed, u16 frames, s32 color);
extern void func_0069B3A0(void);
extern s32 func_0069B410(void);
extern void FMAP_MsReload(void);
extern s32 FMAP_chkMsReloadIsEnd(void);
extern void MNMF_MapMenuMsgSpeed(void);
/* code */
/* Opens the map menu screen: fades out, runs the sub screen, reloads the mobile suits if the team changed and fades back in. */
s32 func_00552438(CmmvMainWork *work)
{
    s32 i;
    u8 *party;
    u8 *saved;
    u8 *src;
    u8 *dst;

    switch (work->step) {
    case 0:
        SWEF_BlurStop(1);
        func_00555500(work);
        work->flags |= 0x80000000;
        ESEF_LFilterSetDispChunk(0);
        FMAP_TaskDispOff();
        work->flags |= 0x20000000;
        SWEF_FadeOut(0xFF, 1, 0);
        /* remember the party slots (fixed game data +0xB89); this pointer/integer form is needed to match */
        dst = D_00633238;
        i = 0;
        src = (u8 *)0x01FDDB89;
        for (; i < 6; i++) {
            *(u8 *)(i + (s32)dst) = *(u8 *)(i + (s32)src);
        }
        work->step++;
        break;
    case 1:
        if (SWEF_FadeSync() != 0) {
            break;
        }
        func_0069B3A0();
        SWEF_FadeIn(0x30, 1, 0);
        work->step++;
    case 2:
        if (func_0069B410() == 1) {
            break;
        }
        SWEF_FadeOut(0xFF, 1, 0);
        saved = D_00633238;
        i = 0;
        party = (u8 *)0x01FDDB89;
        for (; i < 6; i++) {
            if (*(u8 *)(i + (s32)saved) != *(u8 *)(i + (s32)party)) {
                D_6C2B18.unk7 = 1;
            }
        }
        if (D_6C2B18.unk7 != 0) {
            FMAP_MsReload();
        }
        work->step++;
    case 3:
        if (SWEF_FadeSync() != 0) {
            break;
        }
        if (D_6C2B18.unk7 != 0 && FMAP_chkMsReloadIsEnd() == 0) {
            break;
        }
        work->step++;
        break;
    case 4:
        MNMF_MapMenuMsgSpeed();
        if (D_6C2B18.unk0 != 0) {
            work->step = 0;
            work->unk0 = 8;
        } else {
            SWEF_FadeIn(0x30, 1, 0);
            work->unk0 = 2;
            work->step = 0;
            work->flags |= 0x400;
        }
        break;
    }
    return 1;
}
