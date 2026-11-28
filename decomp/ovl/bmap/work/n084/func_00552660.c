#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapIventInfo { u8 active; u8 pad1[3]; s16 kind; s16 mapNo; s16 unk8; u8 padA[2]; f32 pos[3]; f32 rot[3]; s32 unk24; s16 unk28; u8 pad2A[2]; s16 unk2C; u8 pad2E[2]; s16 unk30; u8 pad32[2]; s32 unk34[2]; } FmapIventInfo;
typedef struct FmapEncountTeam { u8 unk0; u8 unk1; u16 unk2[5]; s8 unkC; u8 unkD; } FmapEncountTeam;
typedef struct CmmvMainWork { s16 unk0; s16 step; s16 unk4; s16 unk6; s16 unk8; s16 unkA; s16 unkC; s16 mode; u32 flags; FmapIventInfo ivent; FmapEncountTeam encount; u8 pad5E[2]; s16 unk60; s16 unk62; u32 unk64; s32 unk68; s32 unk6C; f32 unk70; s32 unk74; u8 pad78[4]; s16 unk7C; u8 pad7E[8]; s16 unk86; u8 pad88[4]; f32 unk8C; s16 unk90; s16 unk92; } CmmvMainWork;
extern s32 D_00594DB8;
extern s32 CMMV_hbgm_plane;
extern s32 CMMV_hbgm_map;
extern s32 SWEF_BlurStop(u32 type);
extern void func_00555500(CmmvMainWork *work);
extern void func_00552900(CmmvMainWork *work);
extern void *FMAP_getNpcData(s16 flags, s16 msNo, s16 id);
extern s32 FMAP_getNpcRoteto2(void *npc, f32 *rx, f32 *ry, f32 *rz);
extern s32 FMAP_setNpcMoveOFF(void *npc);
extern s32 FMAP_setNpcFollowOnNpc(void *npc, s16 targetId);
extern s32 FMAP_setNpcLookAtNpc2(void *npc, s16 targetId, f32 rate);
extern void FMAP_setNpcMoveAUTO(void *npc);
extern void FMAP_setNpcFollowOffNpc(void *npc);
extern s32 FMAP_chkNpcLookAtIsEnd(void *npc);
extern s32 FMAP_chkNpcFollowIsEnd(void *npc);
extern void FMAP_playKihonMotionModel(s16 model);
extern void MNMF_MapMenuMainBoot(s32 map, s16 menu, s16 arg8, s16 arg6);
extern s32 MNMF_MapMenuMainQuery(void);
/* code */
/* Opens the in-map menu: turns the partner NPC towards the player, boots the menu with the right BGM and restores the NPC when it closes. */
s32 func_00552660(CmmvMainWork *work)
{
    void *npc;
    s32 bgm;

    switch (work->step) {
    case 0:
        SWEF_BlurStop(1);
        func_00555500(work);
        work->flags |= 0x80000000;
        if (work->unk92 == 0) {
            npc = FMAP_getNpcData(-1, -1, work->unkA);
            FMAP_getNpcRoteto2(npc, NULL, &work->unk70, NULL);
            FMAP_setNpcMoveOFF(npc);
            FMAP_setNpcFollowOnNpc(npc, 1);
            work->step = 2;
            break;
        }
        if (work->unk92 == 1) {
            npc = FMAP_getNpcData(-1, -1, work->unkA);
            FMAP_getNpcRoteto2(npc, NULL, &work->unk70, NULL);
            FMAP_setNpcMoveOFF(npc);
            FMAP_setNpcLookAtNpc2(npc, 1, 1.0f / 6.0f);
            work->step = 2;
            break;
        }
    boot:
        bgm = EvtGetHairetsu(0x5C, 0);
        if (bgm < 0) {
            bgm = *(s32 *)0x01FFF878;
            if (bgm < 0) {
                bgm = CMMV_hbgm_map;
            }
        }
        CMMV_hbgm_plane = bgm;
        MNMF_MapMenuMainBoot(D_00594DB8, work->unk4, work->unk8, work->unk6);
        if (work->unk4 != 5) {
            SNDDRV_StartSound(0x132);
        }
        work->step++;
        break;
    case 1:
        if (MNMF_MapMenuMainQuery() == 1) {
            break;
        }
        if (EvtGetHensu(0x12) != -1) {
            func_00552900(work);
            break;
        }
        if (work->unk92 == 0) {
            npc = FMAP_getNpcData(-1, -1, work->unkA);
            FMAP_setNpcMoveAUTO(npc);
            FMAP_setNpcFollowOffNpc(npc);
        }
        if (work->unk92 == 1) {
            npc = FMAP_getNpcData(-1, -1, work->unkA);
            FMAP_setNpcMoveAUTO(npc);
            FMAP_setNpcFollowOffNpc(npc);
        }
        work->unk0 = 2;
        work->step = 0;
        work->flags |= 0x400;
        break;
    case 2:
        npc = FMAP_getNpcData(-1, -1, work->unkA);
        if (FMAP_chkNpcLookAtIsEnd(npc) == 0) {
            break;
        }
        if (FMAP_chkNpcFollowIsEnd(npc) == 0) {
            break;
        }
        FMAP_playKihonMotionModel(work->unkA);
        work->step = 0;
        goto boot;
    }
    return 1;
}
