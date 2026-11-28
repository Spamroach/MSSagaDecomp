#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapIventInfo { u8 active; u8 pad1[3]; s16 kind; s16 mapNo; s16 unk8; u8 padA[2]; f32 pos[3]; f32 rot[3]; s32 unk24[6]; } FmapIventInfo;
typedef struct FmapEncountTeam { u8 unk0; u8 unk1; u16 unk2[5]; s8 unkC; u8 unkD; } FmapEncountTeam;
typedef struct CmmvMainWork { s16 unk0; s16 step; u8 pad4[0xA]; s16 mode; u32 flags; FmapIventInfo ivent; FmapEncountTeam encount; u8 pad5E[2]; s16 unk60; s16 unk62; u32 unk64; s32 unk68; u8 pad6C[0x10]; s16 unk7C; u8 pad7E[0xE]; f32 unk8C; } CmmvMainWork;
extern s32 D_00594DB8;
extern void FMAP_TaskDispOff(void);
extern void ESEF_LFilterSetDispChunk(s32 chunk);
extern s32 SWEF_FadeIn(s16 speed, u16 frames, s32 color);
extern s32 SWEF_BlurStop(u32 type);
extern void func_00555500(CmmvMainWork *work);
extern void GM_OpenBigFGMap(void);
extern void GM_OpenBigDGMap(s32 mapNo);
extern s32 GM_GetJotaiBigFGMap(void);
extern s32 GM_GetJotaiBigDGMap(void);
extern void GM_SetPadBigFGMap(void);
extern void GM_SetPadBigDGMap(void);
extern void GM_CloseBigFGMap(void);
extern void GM_CloseBigDGMap(void);
/* code */
/* Big map screen sequence: fades out the field, opens the field or dungeon big map, waits for it to close and returns. */
s32 func_00552CC0(CmmvMainWork *work)
{
    switch (work->step) {
    case 0:
        SWEF_BlurStop(1);
        func_00555500(work);
        work->flags |= 0x80000000;
        ESEF_LFilterSetDispChunk(0);
        FMAP_TaskDispOff();
        work->flags |= 0x20000000;
        SWEF_FadeOut(0xFF, 1, 0);
        work->step++;
        break;
    case 1:
        if (D_00594DB8 == 0) {
            GM_OpenBigFGMap();
        } else if (D_00594DB8 == 2) {
            GM_OpenBigDGMap(*(u16 *)0x01FFF57A);
        }
        work->step++;
        break;
    case 2:
        if (D_00594DB8 == 0) {
            if (GM_GetJotaiBigFGMap() != 1) {
                break;
            }
        } else if (D_00594DB8 == 2) {
            if (GM_GetJotaiBigDGMap() != 1) {
                break;
            }
        }
        SWEF_FadeIn(0x30, 1, 0);
        work->step++;
    case 3:
        if (SWEF_FadeSync() != 0) {
            break;
        }
        if (D_00594DB8 == 0) {
            GM_SetPadBigFGMap();
        } else if (D_00594DB8 == 2) {
            GM_SetPadBigDGMap();
        }
        work->step++;
    case 4:
        if (D_00594DB8 == 0) {
            if (GM_GetJotaiBigFGMap() != 4) {
                break;
            }
        } else if (D_00594DB8 == 2) {
            if (GM_GetJotaiBigDGMap() != 4) {
                break;
            }
        }
        SWEF_FadeOut(0xFF, 1, 0);
        work->step++;
        break;
    case 5:
        if (SWEF_FadeSync() != 0) {
            break;
        }
        if (D_00594DB8 == 0) {
            GM_CloseBigFGMap();
        } else if (D_00594DB8 == 2) {
            GM_CloseBigDGMap();
        }
        SWEF_FadeIn(0x30, 1, 0);
        work->unk0 = 2;
        work->step = 0;
        work->flags |= 0x400;
        break;
    }
    return 1;
}
