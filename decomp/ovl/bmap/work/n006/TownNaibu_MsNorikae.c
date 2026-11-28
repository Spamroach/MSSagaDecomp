#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct GlbPartEntry { u16 type; u16 part; } GlbPartEntry;
typedef struct GlbRecB90 { u8 unk0; u8 unk1; u16 unk2; u16 unk4; u16 unk6; s32 unk8; } GlbRecB90;
typedef struct GlbRecBD8 { u8 unk0; u8 pad1[0x11]; u8 unk12; u8 unk13; u8 unk14; u8 unk15; u16 unk16[5]; u16 unk20[10]; u8 unk34[11]; u8 pad3F; s32 unk40; s32 unk44; } GlbRecBD8;
typedef struct GlbRec1880 { u8 unk0; u8 pad1[0xD]; u8 unkE; u8 unkF; s32 unk10; u16 unk14[6]; u16 unk20[28]; u16 unk58[14]; u8 unk74; u8 unk75; u16 unk76; } GlbRec1880;
typedef struct GlbRec1DA8 { u8 unk0; u8 pad1[0x11]; u8 unk12; u8 unk13; u8 unk14; u8 unk15; u16 unk16[5]; u8 unk20; u8 unk21; GlbPartEntry unk22[6]; GlbPartEntry unk3A[6]; u16 unk52[10]; u8 unk66[11]; u8 pad71[3]; s32 unk74; s32 unk78; } GlbRec1DA8;
typedef struct GlbRec22FC { u8 unk0; u8 pad1[0x1D]; u8 unk1E; u8 unk1F; u16 unk20; u8 pad22[2]; s32 unk24; } GlbRec22FC;
typedef struct GlbRecBC94 { u8 unk0; u8 unk1; u8 unk2; u8 unk3[2]; u8 unk5; } GlbRecBC94;
typedef struct GlbRecBFA8 { u8 unk0; u8 pad1; u16 unk2; u8 unk4; u8 unk5; u8 unk6; u8 unk7; u16 unk8; u16 unkA; u16 unkC; u8 unkE; u8 unkF; s32 unk10; u8 unk14; u8 pad15; u16 unk16; u16 unk18; u8 unk1A; u8 unk1B; u8 unk1C; u8 pad1D[3]; } GlbRecBFA8;
typedef struct GlbRecF6A8 { u8 unk0; u8 unk1; u16 unk2; u8 unk4; u8 pad5; u16 unk6; u16 unk8; u16 unkA; u16 unkC; u16 unkE; s32 unk10; } GlbRecF6A8;
typedef struct GlbRec116D8 { u8 unk0; u8 pad1[0x17]; u8 unk18; u8 unk19; u8 unk1A; u8 unk1B; u8 unk1C[3]; u8 unk1F; u8 unk20; u8 unk21; } GlbRec116D8;
typedef struct GlbRec12024 { u8 unk0; u8 pad1[0x17]; u8 unk18; u8 unk19; u8 unk1A; u8 unk1B; u8 unk1C[3]; u8 unk1F; u8 unk20; u8 unk21; u8 unk22; } GlbRec12024;
typedef struct GlbRec12F60 { u16 unk0; u16 unk2; s32 unk4; u8 unk8; u8 pad9; u16 unkA; s32 unkC; } GlbRec12F60;
typedef struct GlbRec12FB0 { u16 unk0; u16 unk2; u16 unk4; u16 unk6; u16 unk8; u8 unkA; u8 unkB; u16 unkC; u16 unkE; u8 unk10; u8 unk11; u8 unk12; u8 unk13; } GlbRec12FB0;
typedef struct GlbRec144C8 { u8 unk0; u8 pad1[0xD]; u8 unkE; u8 padF; u16 unk10[6]; u16 unk1C[28]; u16 unk54[14]; } GlbRec144C8;
typedef struct GlbRec1BAE8 { u8 unk0; u8 pad1[0x11]; u8 unk12; u8 unk13; s32 unk14; u16 unk18[4]; u16 unk20; GlbPartEntry unk22[6]; u16 unk3A[10]; u8 unk4E[11]; u8 pad59[3]; s32 unk5C; s32 unk60; } GlbRec1BAE8;
typedef struct GlbRec22B34 { s32 unk0; s32 unk4; s32 unk8; } GlbRec22B34;
typedef struct GlbData { s32 unk0; u16 unk4[983]; u8 unk7B2[983]; u8 unkB89[6]; u8 unkB8F; GlbRecB90 unkB90[6]; GlbRecBD8 unkBD8[45]; GlbRec1880 unk1880[11]; GlbRec1DA8 unk1DA8[11]; GlbRec22FC unk22FC[983]; GlbRecBC94 unkBC94[131]; u8 padBFA6[2]; GlbRecBFA8 unkBFA8[440]; GlbRecF6A8 unkF6A8[412]; GlbRec116D8 unk116D8[70]; GlbRec12024 unk12024[111]; u8 pad12F51; u8 unk12F52; u8 unk12F53; u16 unk12F54[4]; u16 unk12F5C; u8 unk12F5E; u8 pad12F5F; GlbRec12F60 unk12F60[5]; GlbRec12FB0 unk12FB0[270]; GlbRec144C8 unk144C8[270]; GlbRec1BAE8 unk1BAE8[270]; u8 playHour; u8 playMinute; u8 playSecond; u8 unk22463[270]; u8 unk22571; u8 unk22572; u8 unk22573; u8 unk22574; u8 unk22575; u8 unk22576; u8 unk22577; u8 unk22578; u8 pad22579; u16 unk2257A; s32 unk2257C[3]; s32 unk22588[3]; s32 unk22594[3]; s32 unk225A0[3]; u8 unk225AC; u8 unk225AD; u8 unk225AE; u8 unk225AF; u8 unk225B0; u8 pad225B1[3]; s32 unk225B4[175]; u16 unk22870; u16 unk22872; u16 unk22874; u8 pad22876[2]; s32 unk22878; s32 unk2287C; u8 unk22880[683]; u8 pad22B2B; s32 unk22B2C; s32 unk22B30; GlbRec22B34 unk22B34[27]; u8 unk22C78; u8 unk22C79[6]; u8 unk22C7F[6][2]; u8 pad22C8B; u16 unk22C8C[6][2]; u16 unk22CA4[6][2]; u16 unk22CBC[6][2]; u16 unk22CD4[6][2]; u16 unk22CEC[2]; u16 unk22CF0[6][2]; u16 unk22D08[2]; u16 unk22D0C[2]; u16 unk22D10[2]; u16 unk22D14[2]; u8 unk22D18; u8 pad22D19; u16 unk22D1A; u16 unk22D1C; u16 unk22D1E; u8 unk22D20; u8 unk22D21; u8 unk22D22; u8 unk22D23; u16 unk22D24; u8 pad22D26[2]; s32 unk22D28; s8 unk22D2C; u8 unk22D2D[6]; u8 pad22D33; s32 unk22D34[3]; } GlbData;
#define GLB_DATA ((GlbData *)0x01FDD000)
extern char *strcpy(char *dst, const char *src);
extern s32 func_699198(s32 base, s32 level, s32 kind);
extern void func_697B40(s16 msNo, s32 arg1);
extern void func_698348(u8 no, s32 *flags);
extern s32 func_698DB8(u16 msNo);
extern u8 glb_wset[][2];
/* code */
/* Changes the MS of a party unit: mode 0 swaps the MS data of two units (and their party slots' data), otherwise the unit's MS goes to stock slot otherNo and the stocked MS (with its stats recomputed for the stock) is mounted instead. */
void TownNaibu_MsNorikae(s16 msNo, s8 mode, s16 otherNo)
{
    GlbRec1DA8 msA;
    GlbRec1DA8 msB;
    GlbRecBD8 oldMs;
    s32 parts[6];
    s32 options[4];
    GlbRec1DA8 *ms;
    GlbRecBD8 *stock;
    u16 slotA;
    u16 slotB;
    s32 partNum;
    s32 optionNum;
    s32 sum0;
    s32 sum1;
    s32 sum2;
    s32 sum3;
    s32 sum4;
    s32 base0;
    s32 base1;
    s32 base2;
    s32 base4;
    s32 i;
    s32 tmp;
    u16 wsetNo;
    u8 wset0;
    u8 wset1;

    if (mode == 0) {
        /* 0x01FDEDA8 = &GLB_DATA->unk1DA8[0]: the swap copies address the MS table directly */
        msA = ((GlbRec1DA8 *)0x01FDEDA8)[msNo];
        msB = ((GlbRec1DA8 *)0x01FDEDA8)[otherNo];
        ((GlbRec1DA8 *)0x01FDEDA8)[otherNo] = msA;
        ((GlbRec1DA8 *)0x01FDEDA8)[msNo] = msB;
        for (i = 0; i < 6; i++) {
            if (GLB_DATA->unkB90[i].unk0 != 0xFF) {
                if (GLB_DATA->unkB90[i].unk0 == msNo) {
                    slotA = i;
                } else if (GLB_DATA->unkB90[i].unk0 == otherNo) {
                    slotB = i;
                }
            }
        }
        tmp = (s16)GLB_DATA->unkB90[slotA].unk4;
        GLB_DATA->unkB90[slotA].unk4 = GLB_DATA->unkB90[slotB].unk4;
        GLB_DATA->unkB90[slotB].unk4 = tmp;
        GLB_DATA->unkB90[slotA].unk1 = msB.unk15;
        GLB_DATA->unkB90[slotB].unk1 = msA.unk15;
        tmp = GLB_DATA->unkB90[slotA].unk6;
        GLB_DATA->unkB90[slotA].unk6 = GLB_DATA->unkB90[slotB].unk6;
        GLB_DATA->unkB90[slotB].unk6 = tmp;
        tmp = GLB_DATA->unkB90[slotA].unk8;
        GLB_DATA->unkB90[slotA].unk8 = GLB_DATA->unkB90[slotB].unk8;
        GLB_DATA->unkB90[slotB].unk8 = tmp;
    } else {
        ms = &GLB_DATA->unk1DA8[msNo];
        stock = &GLB_DATA->unkBD8[otherNo];
        optionNum = 0;
        partNum = 0;
        parts[partNum] = ms->unk52[0];
        partNum++;
        if (ms->unk52[1] != 0xFFFF) {
            parts[partNum] = ms->unk52[1];
            partNum++;
        }
        if (ms->unk52[2] != 0xFFFF) {
            parts[partNum] = ms->unk52[2];
            partNum++;
        }
        if (ms->unk52[3] != 0xFFFF) {
            parts[partNum] = ms->unk52[3];
            partNum++;
        }
        if (ms->unk52[4] != 0xFFFF) {
            parts[partNum] = ms->unk52[4];
            partNum++;
        }
        if (ms->unk52[5] != 0xFFFF) {
            parts[partNum] = ms->unk52[5];
            partNum++;
        }
        if (ms->unk52[6] != 0xFFFF) {
            options[optionNum] = ms->unk52[6];
            optionNum++;
        }
        if (ms->unk52[7] != 0xFFFF) {
            options[optionNum] = ms->unk52[7];
            optionNum++;
        }
        if (ms->unk52[8] != 0xFFFF) {
            options[optionNum] = ms->unk52[8];
            optionNum++;
        }
        if (ms->unk52[9] != 0xFFFF) {
            options[optionNum] = ms->unk52[9];
            optionNum++;
        }
        sum0 = 0;
        sum1 = 0;
        sum2 = 0;
        sum3 = 0;
        sum4 = 0;
        for (i = 0; i < partNum; i++) {
            sum0 += (s16)GLB_DATA->unkF6A8[GLB_DATA->unk22FC[parts[i]].unk20].unk2;
            sum1 += (s16)GLB_DATA->unkF6A8[GLB_DATA->unk22FC[parts[i]].unk20].unk6;
            sum2 += (s16)GLB_DATA->unkF6A8[GLB_DATA->unk22FC[parts[i]].unk20].unk8;
            sum3 += (s16)GLB_DATA->unkF6A8[GLB_DATA->unk22FC[parts[i]].unk20].unkA;
            sum4 += (s16)GLB_DATA->unkF6A8[GLB_DATA->unk22FC[parts[i]].unk20].unkC;
        }
        for (i = 0; i < optionNum; i++) {
            sum0 += (s16)GLB_DATA->unkF6A8[GLB_DATA->unk22FC[options[i]].unk20].unk2;
            sum1 += (s16)GLB_DATA->unkF6A8[GLB_DATA->unk22FC[options[i]].unk20].unk6;
            sum2 += (s16)GLB_DATA->unkF6A8[GLB_DATA->unk22FC[options[i]].unk20].unk8;
            sum3 += (s16)GLB_DATA->unkF6A8[GLB_DATA->unk22FC[options[i]].unk20].unkA;
            sum4 += (s16)GLB_DATA->unkF6A8[GLB_DATA->unk22FC[options[i]].unk20].unkC;
        }
        base0 = (s16)GLB_DATA->unkF6A8[GLB_DATA->unk22FC[ms->unk52[0]].unk20].unk2;
        base1 = (s16)GLB_DATA->unkF6A8[GLB_DATA->unk22FC[ms->unk52[0]].unk20].unk6;
        base2 = (s16)GLB_DATA->unkF6A8[GLB_DATA->unk22FC[ms->unk52[0]].unk20].unk8;
        base4 = (s16)GLB_DATA->unkF6A8[GLB_DATA->unk22FC[ms->unk52[0]].unk20].unkC;
        for (i = 0; i < ms->unk12; i++) {
            sum0 += func_699198(base0, i, 0);
        }
        for (i = 0; i < ms->unk13; i++) {
            sum1 += func_699198(base1, i, 1);
            sum2 += func_699198(base2, i, 1);
        }
        for (i = 0; i < ms->unk14; i++) {
            sum4 += func_699198(base4, i, 2);
        }
        strcpy((char *)&oldMs.unk0, (char *)&ms->unk0);
        oldMs.unk12 = ms->unk12;
        oldMs.unk13 = ms->unk13;
        oldMs.unk14 = ms->unk14;
        oldMs.unk15 = ms->unk15;
        oldMs.unk16[0] = sum0;
        oldMs.unk16[1] = sum1;
        oldMs.unk16[2] = sum2;
        oldMs.unk16[3] = sum3;
        oldMs.unk16[4] = sum4;
        oldMs.unk20[0] = ms->unk52[0];
        oldMs.unk20[1] = ms->unk52[1];
        oldMs.unk20[2] = ms->unk52[2];
        oldMs.unk20[3] = ms->unk52[3];
        oldMs.unk20[4] = ms->unk52[4];
        oldMs.unk20[5] = ms->unk52[5];
        oldMs.unk20[6] = ms->unk52[6];
        oldMs.unk20[7] = ms->unk52[7];
        oldMs.unk20[8] = ms->unk52[8];
        oldMs.unk20[9] = ms->unk52[9];
        oldMs.unk34[0] = ms->unk66[0];
        oldMs.unk34[1] = ms->unk66[1];
        oldMs.unk34[2] = ms->unk66[2];
        oldMs.unk34[3] = ms->unk66[3];
        oldMs.unk34[4] = ms->unk66[4];
        oldMs.unk34[5] = ms->unk66[5];
        oldMs.unk40 = ms->unk74;
        oldMs.unk44 = ms->unk78;
        oldMs.unk34[6] = ms->unk66[6];
        oldMs.unk34[7] = ms->unk66[7];
        oldMs.unk34[8] = 0;
        oldMs.unk34[9] = 0;
        oldMs.unk34[10] = 0;
        strcpy((char *)&ms->unk0, (char *)&stock->unk0);
        ms->unk12 = stock->unk12;
        ms->unk13 = stock->unk13;
        ms->unk14 = stock->unk14;
        ms->unk15 = stock->unk15;
        ms->unk16[0] = stock->unk16[0];
        ms->unk16[1] = stock->unk16[1];
        ms->unk16[2] = stock->unk16[2];
        ms->unk16[3] = stock->unk16[3];
        ms->unk16[4] = stock->unk16[4];
        ms->unk52[0] = stock->unk20[0];
        ms->unk52[1] = stock->unk20[1];
        ms->unk52[2] = stock->unk20[2];
        ms->unk52[3] = stock->unk20[3];
        ms->unk52[4] = stock->unk20[4];
        ms->unk52[5] = stock->unk20[5];
        ms->unk52[6] = stock->unk20[6];
        ms->unk52[7] = stock->unk20[7];
        ms->unk52[8] = stock->unk20[8];
        ms->unk52[9] = stock->unk20[9];
        ms->unk66[0] = stock->unk34[0];
        ms->unk66[1] = stock->unk34[1];
        ms->unk66[2] = stock->unk34[2];
        ms->unk66[3] = stock->unk34[3];
        ms->unk66[4] = stock->unk34[4];
        ms->unk66[5] = stock->unk34[5];
        ms->unk66[6] = stock->unk34[6];
        ms->unk66[7] = stock->unk34[7];
        ms->unk66[8] = 0;
        ms->unk66[9] = 0;
        ms->unk66[10] = 0;
        ms->unk74 = stock->unk40;
        ms->unk78 = stock->unk44;
        ms->unk22[0].type = 0xFFFF;
        ms->unk22[0].part = 0xFFFF;
        ms->unk22[1].type = 0xFFFF;
        ms->unk22[1].part = 0xFFFF;
        ms->unk22[2].type = 0xFFFF;
        ms->unk22[2].part = 0xFFFF;
        ms->unk22[3].type = 0xFFFF;
        ms->unk22[3].part = 0xFFFF;
        ms->unk22[4].type = 0xFFFF;
        ms->unk22[4].part = 0xFFFF;
        ms->unk22[5].type = 0xFFFF;
        ms->unk22[5].part = 0xFFFF;
        wsetNo = GLB_DATA->unk22FC[ms->unk52[0]].unk20;
        wset0 = glb_wset[wsetNo][0];
        wset1 = glb_wset[wsetNo][1];
        ms->unk21 = wset1;
        ms->unk20 = wset0;
        *stock = oldMs;
        func_697B40(msNo, -1);
        func_698348(func_698DB8(msNo), &ms->unk74);
        for (i = 0; i < 6; i++) {
            if (GLB_DATA->unkB90[i].unk0 != 0xFF && GLB_DATA->unkB90[i].unk0 == msNo) {
                GLB_DATA->unkB90[i].unk4 = ms->unk16[0];
                GLB_DATA->unkB90[i].unk1 = ms->unk15;
            }
        }
    }
}
