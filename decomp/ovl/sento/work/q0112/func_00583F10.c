#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SntResultMember {
    u8 unk0;
    u8 level;
    u8 levelUp;
    u8 pad3;
    s32 state;
    s32 expNext;
} SntResultMember;

typedef struct SntResultMark {
    u8 levelUp;
    u8 pad1[2];
} SntResultMark;

typedef struct SntResultWork {
    u8 step;
    s8 unk1;
    s8 unk2;
    u8 pad3;
    s32 exp;
    s32 unk8;
    s32 unkC;
    u16 items[3];
    u8 pad16[2];
    s32 money;
    u8 pad1C[8];
    SntResultMember member[6];
    s32 totalMoney;
    s8 itemKind[3];
    SntResultMark mark[6];
    u8 pad85[3];
    s32 camera;
    s32 expFrames;
    s32 expRem;
    s32 expQuot;
    s32 expAcc;
    s32 expCount;
    s32 moneyFrames;
    s32 moneyRem;
    s32 moneyQuot;
    s32 moneyAcc;
    s32 moneyCount;
    s32 skillMsgCount;
    s32 skillCount;
    s32 skillMember;
    s32 skillMsgNo;
    s32 expRecalc;
} SntResultWork;
extern u16 D_003C98C0;
extern void func_00583C38(void);
extern void func_005843E8(SntResultWork *work);
extern void func_005845C0(SntResultWork *work);
extern void func_005846D0(SntResultWork *work);
extern void func_00584760(SntResultWork *work);
extern void func_00584798(SntResultWork *work);
extern void func_005851E8(void);
/* code */
/* Battle result task: counts exp/money up, announces learned skills, then fades out. */
void func_00583F10(Task *task)
{
    SntResultWork *work = (SntResultWork *)task->state;
    SntResultMember *member;
    s32 i;
    s32 lv;
    s32 found;
    s16 skill;
    s16 value;
    u8 memberNo;

    switch (work->step) {
    case 0:
        SNTEND_LoadStart();
        FADEIN_Start(6);
        FADE_SetFlag(0);
        INFOW_Open(0x27, NULL);
        work->step = 1;
        /* fall through */
    case 1:
        if (SNTEND_IsEndLoad() != 1) {
            return;
        }
        work->step = 2;
        /* fall through */
    case 2:
        func_00583C38();
        FADE_SetFlag(1);
        work->step = 3;
        break;
    case 3:
        if (FADEIN_IsEnd() != 0) {
            work->step = 4;
            FADE_Reset();
        }
        break;
    case 4:
        if (D_003C98C0 & 0x40) {
            INFOW_ChangeMessage(0x28, NULL);
            func_005845C0(work);
            func_00584760(work);
            work->step = 5;
        } else {
            func_005843E8(work);
            func_005846D0(work);
            if (work->money == 0 && work->exp == 0) {
                INFOW_ChangeMessage(0x28, NULL);
                work->step = 5;
            }
        }
        break;
    case 5:
        work->skillMsgCount = 0;
        work->skillCount = 0;
        for (i = 0; i < 6; i++) {
            member = &work->member[i];
            if (member->level != 0xFF && member->level != member->unk0 && member->state != 1) {
                for (lv = member->unk0 + 1; lv <= member->level; lv++) {
                    if (glb_lvSkTbl[GLB_DATA->unk1880[GLB_DATA->unkB90[GLB_DATA->unkB89[i]].unk0].unk75][lv - 2] != -1) {
                        work->skillCount++;
                    }
                }
            }
        }
        if (work->skillCount != 0) {
            work->skillMember = 0;
            for (i = 0; i < 6; i++) {
                /* empty in the original (left-over loop) */
            }
            EVMF_SetWndPos(7);
            EVMF_SetPriority(0xF0);
            work->step = 6;
        } else {
            work->step = 8;
        }
        break;
    case 6:
        while (work->skillMember < 6) {
            member = &work->member[work->skillMember];
            if (member->level == 0xFF || member->level == member->unk0 || member->state == 1) {
                work->skillMember++;
                continue;
            }
            found = 0;
            member->unk0++;
            for (lv = member->unk0; lv <= member->level; lv++) {
                value = glb_lvSkTbl[GLB_DATA->unk1880[GLB_DATA->unkB90[GLB_DATA->unkB89[work->skillMember]].unk0].unk75][lv - 2];
                if (value != -1) {
                    memberNo = work->skillMember;
                    skill = value;
                    member->unk0 = lv;
                    found = 1;
                    break;
                }
            }
            if (found) {
                break;
            }
            work->skillMember++;
        }
        EVMF_SetInsWord(memberNo, 0);
        if ((u16)skill < 0x6F) {
            EVMF_SetInsWord(skill, 1);
            work->skillMsgNo = 0x127E;
        } else {
            EVMF_SetInsWord(skill - 0x6F, 1);
            work->skillMsgNo = 0x127D;
        }
        work->step = 7;
        work->skillMsgCount++;
        /* fall through */
    case 7:
        if (EVMF_SetMsg(work->skillMsgNo) == 0) {
            if (work->skillCount == work->skillMsgCount) {
                work->step = 8;
            } else {
                work->step = 6;
            }
        }
        break;
    case 8:
        if (D_003C98C0 & 0x40) {
            FADEOUT_Start(6);
            work->step = 9;
        }
        break;
    case 9:
        if (FADEOUT_IsEnd() != 0) {
            INFOW_Close();
            func_005851E8();
            work->step = 10;
        }
        break;
    case 10:
        if (INFOW_IsEnd() != 0) {
            FADE_Reset();
            SYS_DelTask(task);
            D_00602868 = NULL;
        }
        break;
    }
    if (work->step < 10) {
        func_00584798(work);
    }
}
