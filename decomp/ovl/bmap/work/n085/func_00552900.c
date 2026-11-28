#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapIventInfo { u8 active; u8 pad1[3]; s16 kind; s16 mapNo; s16 unk8; u8 padA[2]; f32 pos[3]; f32 rot[3]; s32 unk24[6]; } FmapIventInfo;
typedef struct FmapEncountTeam { u8 unk0; u8 unk1; u16 unk2[5]; s8 unkC; u8 unkD; } FmapEncountTeam;
typedef struct CmmvMainWork { s16 unk0; s16 step; u8 pad4[0xA]; s16 mode; u32 flags; FmapIventInfo ivent; FmapEncountTeam encount; u8 pad5E[2]; s16 unk60; s16 unk62; u32 unk64; s32 unk68; u8 pad6C[0x10]; s16 unk7C; u8 pad7E[0xE]; f32 unk8C; } CmmvMainWork;
extern s32 D_00594DB8;
extern void FMAP_getMapAreaNo(s16 mapNo, s16 *fmapNo, s16 *areaNo, s16 *kind);
extern void func_00555348(FmapIventInfo *info);
extern void FMAP_TaskDispOff(void);
extern void ESEF_LFilterSetDispChunk(s32 chunk);
/* code */
/* Moves to the map stored in event variable 0x12 (an inn stay or save point return) and picks the next main state. */
void func_00552900(CmmvMainWork *work)
{
    s32 mapNo;
    s16 kind;

    mapNo = EvtGetHensu(0x12);
    EvtSetHensu(0x12, -1);
    FMAP_getMapAreaNo(mapNo, NULL, NULL, &kind);
    work->ivent.mapNo = mapNo;
    work->ivent.active = 1;
    work->ivent.unk8 = -2;
    work->ivent.kind = kind;
    func_00555348(&work->ivent);
    EvtSetHensu(0x13, *(u16 *)0x01FFF57A);
    FMAP_TaskDispOff();
    if (work->ivent.kind == D_00594DB8) {
        work->step = 0;
        work->unk0 = 10;
        work->flags |= 0x10000;
        return;
    }
    ESEF_LFilterSetDispChunk(0);
    if (work->ivent.kind == 0) {
        work->mode = 4;
    } else if (work->ivent.kind == 1) {
        work->mode = 5;
    } else {
        work->mode = 6;
    }
    work->step = 0;
    work->unk0 = 1;
}
