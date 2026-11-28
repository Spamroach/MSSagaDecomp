#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapIventInfo { u8 active; u8 pad1[3]; s16 kind; s16 mapNo; s16 unk8; u8 padA[2]; f32 pos[3]; f32 rot[3]; s32 unk24; s16 unk28; u8 pad2A[2]; s16 unk2C; u8 pad2E[2]; s16 unk30; u8 pad32[2]; s32 unk34[2]; } FmapIventInfo;
typedef struct FmapEncountTeam { u8 unk0; u8 unk1; u16 unk2[5]; s8 unkC; u8 unkD; } FmapEncountTeam;
typedef struct CmmvMainWork { s16 unk0; s16 step; s16 unk4; s16 unk6; s16 unk8; s16 unkA; u8 padC[2]; s16 mode; u32 flags; FmapIventInfo ivent; FmapEncountTeam encount; u8 pad5E[2]; s16 unk60; s16 unk62; u32 unk64; s32 unk68; s32 unk6C; u8 pad70[4]; s32 unk74; u8 pad78[4]; s16 unk7C; u8 pad7E[8]; s16 unk86; u8 pad88[4]; f32 unk8C; u8 pad90[2]; s16 unk92; } CmmvMainWork;
extern s32 FMAP_ChkID(s16 id);
/* code */
/* Event handler: stores the id in event variable 0 and clears variable 1; a kind-2 target also marks the work. */
s16 func_00553C20(CmmvMainWork *work, s16 id)
{
    s16 ret;

    ret = 2;
    if (id == 0x2E4 || id == 0x2E5) {
        EvtSetHensu(0, id);
        EvtSetHensu(1, 0);
    } else {
        switch (FMAP_ChkID(id)) {
        case 11:
            EvtSetHensu(0, id);
            EvtSetHensu(1, 0);
            break;
        case 2:
            work->flags |= 0x100000;
            /* fall through */
        default:
            EvtSetHensu(0, id);
            EvtSetHensu(1, 0);
            break;
        }
    }
    return ret;
}
