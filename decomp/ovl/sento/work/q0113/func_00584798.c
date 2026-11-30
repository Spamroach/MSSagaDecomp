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
    u8 padB4[0x10];
    s32 expRecalc;
} SntResultWork;

extern void func_00584CD8(SntResultWork *work);
extern void func_00584FE0(s32 index, u8 level, s32 expNext, s32 exp, s32 state, f32 x, f32 y);
/* code */
/* Draws the battle result window: experience, credits, salvaged items and the party's experience gauges. */
void func_00584798(SntResultWork *work)
{
    SntResultMember *m;
    s32 camera;
    s32 i;

    FSF_SetDispArea(0x10, 0x3F, 0x1DA, 0x72, 0);
    FSF_SetFont(1);
    FSF_SetCanning(-1);
    FSF_SetPriority(0x82);
    FSF_SetFontColor(0xFF, 0xFF, 0xFF, 0xFF);
    camera = FSF_ChangeCamera(work->camera);
    FSF_MoveFocus(1, 15.0f, 5.0f);
    FSF_SetFontColor(0xF7, 0xE8, 0x11, 0xFF);
    FSF_Print("Experience");
    FSF_SetFontColor(0xFF, 0xFF, 0xFF, 0xFF);
    FSF_FlagOn(0x8000);
    FSF_SetRegion(0x16, 0x60, 1);
    FSF_MoveFocus(1, 22.0f, 34.0f);
    FSF_PrintNum(work->unk8, 0x4000);
    FSF_SetRegion(0, 0, 0);
    FSF_FlagOff(0x8000);
    FSF_MoveFocus(1, 126.0f, 34.0f);
    FSF_Print("EXP");
    FSF_MoveFocus(1, 15.0f, 63.0f);
    FSF_SetFontColor(0xF7, 0xE8, 0x11, 0xFF);
    FSF_Print("Credit");
    FSF_SetFontColor(0xFF, 0xFF, 0xFF, 0xFF);
    FSF_FlagOn(0x8000);
    FSF_SetRegion(0x16, 0x60, 1);
    FSF_MoveFocus(1, 22.0f, 92.0f);
    FSF_PrintNum(work->unkC, 0x4000);
    FSF_SetRegion(0, 0, 0);
    FSF_FlagOff(0x8000);
    FSF_MoveFocus(1, 126.0f, 92.0f);
    FSF_Print("Ct");
    FSF_MoveFocus(1, 186.0f, 5.0f);
    FSF_SetFontColor(0xF7, 0xE8, 0x11, 0xFF);
    FSF_Print("Salvage");
    FSF_SetFontColor(0xFF, 0xFF, 0xFF, 0xFF);
    for (i = 0; i < 3 && work->items[i] != 0xFFFF; i++) {
        FSF_MoveFocus(1, 179.0f, (f32)(30 + i * 24));
        if (work->itemKind[i] >= 2) {
            /* "%s x %d" with a Shift-JIS multiplication sign */
            FSF_Print("<CL=$efda55>%s</CL> \201~ <CL=$efda55>%d</CL>", (char *)0x1FDF2FC + work->items[i] * 0x28, work->itemKind[i]);
        } else if (work->itemKind[i] == 1) {
            FSF_Print("<CL=$efda55>%s</CL>", (char *)0x1FDF2FC + work->items[i] * 0x28);
        } else {
            FSF_Print("<CL=$efda55>%s</CL>: maximum carried!", (char *)0x1FDF2FC + work->items[i] * 0x28);
        }
    }
    for (i = 0; i < work->unk1 + work->unk2; i++) {
        m = &work->member[i];
        if (m->level != 0xFF) {
            func_00584FE0(i, m->level, m->expNext, work->exp, m->state, 16.0f, (f32)(195 + i * 32));
            if (m->levelUp != 0) {
                work->mark[i].levelUp = 1;
                m->levelUp = 0;
            }
        }
    }
    FSF_ChangeCamera(camera);
    FSF_SetDispArea(0x10, 0xC3, 0x1E0, 0xE2, 0);
    FSF_SetFont(0);
    FSF_SetCanning(-1);
    FSF_SetPriority(0x82);
    FSF_SetFontColor(0xFF, 0xFF, 0xFF, 0xFF);
    camera = FSF_ChangeCamera(work->camera);
    FSF_MoveFocus(1, 304.0f, 198.0f);
    FSF_SetFontColor(0xFF, 0xFA, 0x80, 0xFF);
    FSF_Print("Credit");
    FSF_SetFontColor(0xFF, 0xFF, 0xFF, 0xFF);
    FSF_SetRegion(0x183, 0x30, 1);
    FSF_MoveFocus(1, 387.0f, 198.0f);
    FSF_PrintNum(work->totalMoney, 0x4000);
    FSF_SetRegion(0, 0, 0);
    FSF_MoveFocus(1, 439.0f, 198.0f);
    FSF_Print("Ct");
    func_00584CD8(work);
    FSF_ChangeCamera(camera);
}
