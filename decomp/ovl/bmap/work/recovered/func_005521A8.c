#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapIventInfo { u8 active; u8 pad1[3]; s16 kind; s16 mapNo; s16 unk8; u8 padA[2]; f32 pos[3]; f32 rot[3]; s32 unk24; s16 unk28; u8 pad2A[2]; s16 unk2C; u8 pad2E[2]; s16 unk30; u8 pad32[2]; s32 unk34[2]; } FmapIventInfo;
typedef struct FmapEncountTeam { u8 unk0; u8 unk1; u16 unk2[5]; s8 unkC; u8 unkD; } FmapEncountTeam;
typedef struct CmmvMainWork { s16 unk0; s16 step; s16 unk4; s16 unk6; s16 unk8; s16 unkA; s16 unkC; s16 mode; u32 flags; FmapIventInfo ivent; FmapEncountTeam encount; u8 pad5E[2]; s16 unk60; s16 unk62; u32 unk64; s32 unk68; s32 unk6C; f32 unk70; s32 unk74; u8 pad78[4]; s16 unk7C; u8 pad7E[8]; s16 unk86; u8 pad88[4]; f32 unk8C; s16 unk90; s16 unk92; } CmmvMainWork;
extern s32 D_00594DB8;
extern s32 FMAP_IventChk(FmapIventInfo *info);
extern s32 FMAP_EncountChk(FmapEncountTeam *team);
extern void func_00555348(FmapIventInfo *info);
extern void func_005553A8(FmapEncountTeam *team);
extern void func_00555770(void);
extern void func_00555658(s16 *arg);
/* code */
/* Checks for a pending map event, an encounter or a menu request; returns 1 when the main loop must switch state. */
s32 func_005521A8(CmmvMainWork *work)
{
    s32 encount;
    s16 map;
    u32 flags;
    u32 id;

    if (work->flags & 0x2800000) {
        work->step = 0;
        work->unk0 = 7;
        return 1;
    }
    if (FMAP_IventChk(&work->ivent) == 1) {
        if (work->ivent.active & 1) {
            func_00555348(&work->ivent);
            map = work->ivent.kind;
            if (map == D_00594DB8) {
                work->step = 0;
                work->unk0 = 7;
                work->flags |= 0x200000;
            } else {
                if (map == 0) {
                    work->mode = 1;
                } else if (map == 1) {
                    work->mode = 2;
                } else {
                    work->mode = 3;
                }
                work->step = 0;
                work->unk0 = 7;
                work->flags |= 0x400000;
            }
        } else if (work->ivent.active & 0xE) {
            work->unk68 = 1;
            work->unk0 = 7;
            work->step = 0;
        }
        return 1;
    }
    encount = FMAP_EncountChk(&work->encount);
    if (encount != 0) {
        if (SWEF_FadeSync() != 0) {
            return 0;
        }
        func_005553A8(&work->encount);
        if (encount == 1) {
            func_00555770();
            flags = work->unk64 | 0xDF80;
            __asm__ ("" : "+r"(flags));
            id = *(u8 *)0x01FEFF52;
            work->unk62 = 0;
            work->unk60 = id;
            work->unk64 = flags;
            func_00555658(&work->unk60);
            return 0;
        }
        work->unk0 = 1;
        work->mode = 0;
        work->step = 0;
        return 1;
    }
    if (!(*(s8 *)0x01FFFD20 & 0x80)) {
        return 0;
    }
    *(u8 *)0x01FFFD20 &= 0x7F;
    work->unk0 = 9;
    work->step = 0;
    return 1;
}
