#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapIventInfo { u8 active; u8 pad1[3]; s16 kind; s16 mapNo; s16 unk8; u8 padA[2]; f32 pos[3]; f32 rot[3]; s32 unk24; s16 unk28; u8 pad2A[2]; s16 unk2C; u8 pad2E[2]; s16 unk30; u8 pad32[2]; s32 unk34[2]; } FmapIventInfo;
typedef struct FmapEncountTeam { u8 unk0; u8 unk1; u16 unk2[5]; s8 unkC; u8 unkD; } FmapEncountTeam;
typedef struct CmmvTalkEvent { s16 id; s16 npcId; s16 hairetsuNo; u16 type; u16 msgNo[1]; } CmmvTalkEvent;
typedef struct CmmvBoxEvent { s16 boxId; s8 kind; u8 pad3; s16 itemNo; s16 count; u16 msgNo; s16 needItem; } CmmvBoxEvent;
typedef struct CmmvMainWork { s16 unk0; s16 step; s16 unk4; s16 unk6; s16 unk8; s16 unkA; s16 unkC; s16 mode; u32 flags; FmapIventInfo ivent; FmapEncountTeam encount; u8 pad5E[2]; s16 unk60; s16 unk62; u32 unk64; s32 unk68; CmmvTalkEvent *talk; f32 talkRotY; CmmvBoxEvent *box; s16 eventMsg; u8 pad7A[2]; s16 unk7C; u8 pad7E[8]; s16 unk86; u8 pad88[4]; f32 unk8C; s16 unk90; s16 unk92; } CmmvMainWork;
typedef struct CmmvReturnSave { u8 pad0[0x257A]; s16 mapNo; f32 pos[3]; f32 rot[3]; u8 pad2594[0x1B]; u8 unk25AF; u8 unk25B0; u8 pad25B1[0x2C7]; s32 bgm[2]; u8 pad2880[0x4A1]; u8 unk2D21; u8 unk2D22; } CmmvReturnSave;
#define CMMV_RETURN_SAVE ((CmmvReturnSave *)0x01FFD000)
extern s32 D_00594DBC;
extern void func_00555500(CmmvMainWork *work);
extern void MNMF_GSysMenuMainBoot(s16 arg0, s16 arg1);
extern s32 MNMF_GSysMenuMainQuery(void);
extern s32 MNMF_GSysMenuMainStockIndex(void);
/* code */
/* Main state 13: runs the system menu; when it asks for a map change, sets up the move to the chosen map. */
s32 func_00555140(CmmvMainWork *work)
{
    s32 result;
    s32 stock;

    switch (work->step) {
    case 0:
        if (work->flags & 0x1000) {
            work->step++;
            work->flags &= ~0x1800;
        } else {
            func_00555500(work);
            work->flags |= 0x80000000;
            MNMF_GSysMenuMainBoot(work->unk8, work->unk6);
            SNDDRV_StartSound(0x132);
            work->step++;
        }
        break;
    case 1:
        result = MNMF_GSysMenuMainQuery();
        if (result == 1) {
            break;
        }
        if (result == 2) {
            CMMV_RETURN_SAVE->mapNo = work->unk4;
            SL_LAST_SAVE->unk2870 = -2;
            D_00594DBC = (u16)CMMV_RETURN_SAVE->mapNo;
            work->ivent.active = 1;
            work->ivent.kind = 2;
            work->flags |= 0x11000;
            stock = MNMF_GSysMenuMainStockIndex();
            if (stock >= 0) {
                EvtSetHensu(0, stock + 0x41A);
            }
            work->step = 0;
            work->unk0 = 10;
        } else {
            work->unk0 = 2;
            work->step = 0;
        }
        break;
    }
    return 1;
}
