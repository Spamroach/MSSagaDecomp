#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapIventInfo { u8 active; u8 pad1[3]; s16 kind; s16 mapNo; s16 unk8; u8 padA[2]; f32 pos[3]; f32 rot[3]; s32 unk24; s16 unk28; u8 pad2A[2]; s16 unk2C; u8 pad2E[2]; s16 unk30; u8 pad32[2]; s32 unk34[2]; } FmapIventInfo;
typedef struct FmapEncountTeam { u8 unk0; u8 unk1; u16 unk2[5]; s8 unkC; u8 unkD; } FmapEncountTeam;
typedef struct CmmvTalkEvent { s16 id; s16 npcId; s16 hairetsuNo; u16 type; u16 msgNo[1]; } CmmvTalkEvent;
typedef struct CmmvBoxEvent { s16 boxId; s8 kind; u8 pad3; s16 itemNo; s16 count; u16 msgNo; s16 needItem; } CmmvBoxEvent;
typedef struct CmmvMainWork { s16 unk0; s16 step; s16 unk4; s16 unk6; s16 unk8; s16 unkA; s16 unkC; s16 mode; u32 flags; FmapIventInfo ivent; FmapEncountTeam encount; u8 pad5E[2]; s16 unk60; s16 unk62; u32 unk64; s32 unk68; CmmvTalkEvent *talk; f32 talkRotY; CmmvBoxEvent *box; s16 eventMsg; u8 pad7A[2]; s16 unk7C; u8 pad7E[8]; s16 unk86; u8 pad88[4]; f32 unk8C; s16 unk90; s16 unk92; } CmmvMainWork;
extern s32 ESEF_ScreenEffectQuery(s32 id);
extern void FMAP_TaskDispOff(void);
extern void ESEF_LFilterRemove(void);
/* code */
/* Main state 11: waits for screen effect 11 to end, hides the field map and goes back to main state 1. */
s32 func_005550B8(CmmvMainWork *work)
{
    if (work->step != 0) {
        return 1;
    }
    if (ESEF_ScreenEffectQuery(0xB) != 0) {
        return 1;
    }
    FMAP_TaskDispOff();
    ESEF_LFilterRemove();
    work->step = 0;
    work->unk0 = 1;
    return 0;
}
