#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct CmmvMainWork { s16 unk0; s16 step; s16 unk4; s16 unk6; s16 unk8; s16 unkA; s16 unkC; s16 mode; u32 flags; FmapIventInfo ivent; FmapEncountTeam encount; u8 pad5E[2]; s16 unk60; s16 unk62; u32 unk64; s32 unk68; s32 unk6C; f32 partnerRotationY; s32 unk74; s16 eventMsg; s16 msgNo; s16 unk7C; s16 bgFileId; s16 sceneFileId; s16 bgReadId; s16 sceneReadId; s16 unk86; u16 loadFlags; u8 pad8A[2]; f32 unk8C; s16 unk90; s16 unk92; } CmmvMainWork;
#define CMMV_TALK(work) ((CmmvTalkEvent *)(work)->unk6C)
#define CMMV_BOX(work) ((CmmvBoxEvent *)(work)->unk74)
extern s32 func_69B458(s32 *itemNo);
/* code */
/* Main state 9: talks to an NPC, opens an item box (with its key-item check) or shows the search message. */
s32 func_00554728(CmmvMainWork *work)
{
    s16 boxState;
    s32 itemNo;
    s32 count;
    s32 value;
    CmmvTalkEvent *talk;
    CmmvBoxEvent *box;
    void *npc;
    s32 index;
    s32 boxNo;
    s32 bit;
    s32 hairetsu;
    s32 i;
    u16 *item;
    s32 found;
    s32 msg;
    s32 step;
    s32 result;
    s32 tmp;
    s8 kind;

    switch (work->step) {
    case 0:
        func_00555500(work);
        work->flags |= 0x80000000;
        if (work->flags & 0x8000) {
            index = CMMV_TALK(work)->hairetsuNo;
            if (index < 0) {
                index = 0;
            } else {
                index = EvtGetHairetsu(0x5F, index);
            }
            talk = CMMV_TALK(work);
            work->eventMsg = talk->msgNo[index];
            if (talk->type == 0) {
                npc = FMAP_getNpcData(-1, -1, talk->npcId);
                FMAP_getNpcRoteto2(npc, NULL, &work->partnerRotationY, NULL);
                FMAP_setNpcMoveOFF(npc);
                ((s32 (*)(FmapNpc *, s16))FMAP_setNpcFollowOnNpc)(npc, 1);
                work->step = 2;
            } else if (talk->type == 1) {
                npc = FMAP_getNpcData(-1, -1, talk->npcId);
                FMAP_getNpcRoteto2(npc, NULL, &work->partnerRotationY, NULL);
                FMAP_setNpcMoveOFF(npc);
                FMAP_setNpcLookAtNpc2(npc, 1, 0.16666667f);
                work->step = 2;
            } else {
                work->step = 1;
            }
        } else if (work->flags & 0x4000) {
        open_box:
            index = CMMV_BOX(work)->boxId - 2000;
            hairetsu = index / 256;
            bit = index % 256;
            if (hairetsu == 0) {
                hairetsu = 0x60;
            } else if (hairetsu == 1) {
                hairetsu = 0x61;
            } else {
                hairetsu = 0x62;
            }
            if (EvtGetHairetsu(hairetsu, bit) != 0) {
                goto close;
            }
            tmp = (s32)CMMV_BOX(work);
            kind = ((CmmvBoxEvent *)tmp)->kind;
            box = (CmmvBoxEvent *)tmp;
            if (kind < 0) {
                goto close;
            }
            tmp = work->step;
            if (tmp != 3 && box->needItem >= 0) {
                found = 0;
                i = 0;
                item = GLB_DATA->unk4;
                for (; i < 983; i++, item++) {
                    itemNo = *item;
                    if (itemNo == 0xFFFF) {
                        continue;
                    }
                    if (CMMV_BOX(work)->needItem == itemNo && (s8)GLB_DATA->unk7B2[CMMV_BOX(work)->needItem] > 0) {
                        found = 1;
                        break;
                    }
                }
                EVMF_SetInsVal(CMMV_BOX(work)->needItem, 0);
                if (found == 0) {
                    msg = 0x1277;
                    step = 1;
                } else {
                    msg = 0x1278;
                    step = 3;
                }
                work->eventMsg = msg;
                work->step = step;
                break;
            }
            itemNo = box->itemNo;
            count = CMMV_BOX(work)->count;
            result = func_00554C08(CMMV_BOX(work)->kind, &itemNo, &count);
            work->eventMsg = CMMV_BOX(work)->msgNo;
            EVMF_SetInsVal(itemNo, 0);
            EVMF_SetInsVal(count, 1);
            if (FMAP_IventOpenBox(CMMV_BOX(work)->boxId, &boxState) == 0) {
                goto close;
            }
            if (result >= 0) {
                work->eventMsg = result;
                work->step = 4;
                break;
            }
            EvtSetHairetsu(hairetsu, bit, 1);
            if (work->step == 3) {
                MMSF_ApplyItemCount(CMMV_BOX(work)->needItem, -1);
            }
            work->step = 1;
        } else {
            bit = func_69B458(&value);
            EVMF_SetInsVal(value, 0);
            work->eventMsg = (bit == 1) ? 0x127C : 0x127B;
            work->step = 1;
        }
        break;
    case 1:
    case 4:
        if (work->flags & 0x8000) {
            if (EVMF_SetMsg(work->eventMsg) == 1) {
                break;
            }
            if (CMMV_TALK(work)->type == 0) {
                npc = FMAP_getNpcData(-1, -1, CMMV_TALK(work)->npcId);
                FMAP_setNpcMoveAUTO(npc);
                FMAP_setNpcFollowOffNpc(npc);
            }
            if (CMMV_TALK(work)->type == 1) {
                npc = FMAP_getNpcData(-1, -1, CMMV_TALK(work)->npcId);
                FMAP_setNpcMoveAUTO(npc);
                FMAP_setNpcFollowOffNpc(npc);
            }
        } else if (EVMF_SetMsg(work->eventMsg) == 1) {
            break;
        }
    close:
        work->flags &= ~0xC000;
        if (work->step == 4) {
            FMAP_IventCloseBox(CMMV_BOX(work)->boxId);
        }
        work->step = 0;
        work->unk0 = 2;
        break;
    case 2:
        npc = FMAP_getNpcData(-1, -1, CMMV_TALK(work)->npcId);
        if (FMAP_chkNpcLookAtIsEnd(npc) == 0) {
            break;
        }
        if (FMAP_chkNpcFollowIsEnd(npc) == 0) {
            break;
        }
        FMAP_playKihonMotionModel(CMMV_TALK(work)->npcId);
        work->step = 1;
        break;
    case 3:
        if (EVMF_SetMsg(work->eventMsg) == 1) {
            break;
        }
        if (EvtGetHensu(7) == 0) {
            goto open_box;
        }
        goto close;
    }
    return 1;
}
