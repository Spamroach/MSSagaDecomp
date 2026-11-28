#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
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
typedef struct GlbRec1BAE8 { u8 unk0; u8 pad1[0x12]; u8 unk13; s32 unk14; u16 unk18[4]; u16 unk20; GlbPartEntry unk22[6]; u16 unk3A[10]; u8 unk4E[11]; u8 pad59[3]; s32 unk5C; s32 unk60; } GlbRec1BAE8;
typedef struct GlbRec22B34 { s32 unk0; s32 unk4; s32 unk8; } GlbRec22B34;
typedef struct GlbData { s32 unk0; u16 unk4[983]; u8 unk7B2[983]; u8 unkB89[6]; u8 unkB8F; GlbRecB90 unkB90[6]; GlbRecBD8 unkBD8[45]; GlbRec1880 unk1880[11]; GlbRec1DA8 unk1DA8[11]; GlbRec22FC unk22FC[983]; GlbRecBC94 unkBC94[131]; u8 padBFA6[2]; GlbRecBFA8 unkBFA8[440]; GlbRecF6A8 unkF6A8[412]; GlbRec116D8 unk116D8[70]; GlbRec12024 unk12024[111]; u8 pad12F51; u8 unk12F52; u8 unk12F53; u16 unk12F54[4]; u16 unk12F5C; u8 unk12F5E; u8 pad12F5F; GlbRec12F60 unk12F60[5]; GlbRec12FB0 unk12FB0[270]; GlbRec144C8 unk144C8[270]; GlbRec1BAE8 unk1BAE8[270]; u8 playHour; u8 playMinute; u8 playSecond; u8 unk22463[270]; u8 unk22571; u8 unk22572; u8 unk22573; u8 unk22574; u8 unk22575; u8 unk22576; u8 unk22577; u8 unk22578; u8 pad22579; u16 unk2257A; s32 unk2257C[3]; s32 unk22588[3]; s32 unk22594[3]; s32 unk225A0[3]; u8 unk225AC; u8 unk225AD; u8 unk225AE; u8 unk225AF; u8 unk225B0; u8 pad225B1[3]; s32 unk225B4[175]; u16 unk22870; u16 unk22872; u16 unk22874; u8 pad22876[2]; s32 unk22878; s32 unk2287C; u8 unk22880[683]; u8 pad22B2B; s32 unk22B2C; s32 unk22B30; GlbRec22B34 unk22B34[27]; u8 unk22C78; u8 unk22C79[6]; u8 unk22C7F[6][2]; u8 pad22C8B; u16 unk22C8C[6][2]; u16 unk22CA4[6][2]; u16 unk22CBC[6][2]; u16 unk22CD4[6][2]; u16 unk22CEC[2]; u16 unk22CF0[6][2]; u16 unk22D08[2]; u16 unk22D0C[2]; u16 unk22D10[2]; u16 unk22D14[2]; u8 unk22D18; u8 pad22D19; u16 unk22D1A; u16 unk22D1C; u16 unk22D1E; u8 unk22D20; u8 unk22D21; u8 unk22D22; u8 unk22D23; u16 unk22D24; u8 pad22D26[2]; s32 unk22D28; s8 unk22D2C; u8 unk22D2D[6]; u8 pad22D33; s32 unk22D34[3]; } GlbData;
#define GLB_DATA ((GlbData *)0x01FDD000)
typedef struct SubMainWork { s16 unk0; s16 unk2; s16 unk4; s16 unk6; u16 unk8; s16 unkA; u16 unkC; s16 unkE; u8 pad10[2]; s16 unk12; u16 unk14; u16 unk16; u16 unk18; u16 unk1A; u16 unk1C; u8 pad1E[2]; s16 unk20; s16 unk22; s8 unk24; s8 unk25; u8 unk26; u8 pad27; s32 unk28; s32 unk2C; s32 unk30[3]; u8 pad3C[0xC]; s32 unk48[3]; s32 unk54; s16 unk58; u8 pad5A[2]; } SubMainWork;
typedef struct SbmEquipResult { u8 unk0; u8 slot; u8 pad2[6]; s32 val[4]; u8 pad18[8]; } SbmEquipResult;
typedef struct SbmMSParam { s16 unk0; u8 pad2[2]; s32 val[4]; s16 unk14; u8 pad16[2]; s16 unk18; u8 pad1A[2]; } SbmMSParam;
extern void SBMF_GlbGetMSParam(s32 charaNo, s32 mode, SbmMSParam *param, s32 arg3);
extern s32 SBMF_GlbQueryEquipment(s32 charaNo, s32 itemNo, s32 arg2, s32 *slots);
extern s32 SBMF_GlbAddEquipment(s32 charaNo, s32 itemNo, s32 arg2, s32 arg3, s32 flag, s32 arg5, SbmEquipResult *result, s32 *slots, s32 arg8);
extern s32 func_00682858(s32 itemNo);
extern void SUBGAMEN_MSInfoWinSetDispVal(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
/* code */
/* Shows in the MS info window how the selected character's MS values would change if the part itemNo were equipped (trial equip; with two candidate slots the weaker part is the one replaced). */
void func_00680678(SubMainWork *work, s32 itemNo)
{
    SbmEquipResult result;
    SbmMSParam param;
    s32 slots[4];
    s32 part[2];
    GlbRec1DA8 *ms;
    GlbRecBFA8 *info;
    GlbRecBFA8 *other;
    s32 changed;
    s32 flag;
    s32 ret;
    s32 kind;
    s16 atk0;
    s16 atk1;

    changed = 0;
    ms = &GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[work->unkA]].unk0];
    SBMF_GlbGetMSParam(work->unkA, 1, &param, 0);
    if (itemNo >= 0) {
        flag = -1;
        result.slot = 0xFF;
        ret = SBMF_GlbQueryEquipment(work->unkA, itemNo, 0, slots);
        if (ret != -1) {
            if (slots[0] < 0) {
                goto end;
            }
            result.slot = slots[0];
            flag = 0;
            if (slots[1] >= 0) {
                part[0] = ms->unk22[slots[0]].part;
                part[1] = ms->unk22[slots[1]].part;
                info = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[part[0]].unk20];
                switch (info->unkE) {
                case 1: {
                    GlbRecBFA8 *info1 = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[part[1]].unk20];

                    if ((s16)info->unk2 > (s16)info1->unk2) {
                        result.slot = slots[1];
                    }
                    break;
                }
                case 3:
                    if (info->unk2 == 0 && (other = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[part[1]].unk20])->unk2 == 0) {
                        if ((s16)info->unk8 + (s16)info->unkA > (s16)other->unk8 + (s16)other->unkA) {
                            result.slot = slots[1];
                        }
                    } else {
                        GlbRecBFA8 *info0 = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[part[0]].unk20];
                        GlbRecBFA8 *info1;

                        atk0 = info0->unk2;
                        if (atk0 != 0 && (info1 = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[part[1]].unk20], atk1 = info1->unk2) != 0) {
                            if (atk0 > atk1) {
                                result.slot = slots[1];
                            }
                        } else {
                            GlbRecBFA8 *newInfo = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[itemNo].unk20];

                            if (newInfo->unk2 == 0) {
                                GlbRecBFA8 *info1b = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[part[1]].unk20];

                                if (info1b->unk2 == 0) {
                                    result.slot = slots[1];
                                }
                            } else {
                                GlbRecBFA8 *info1c = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[part[1]].unk20];

                                if (info1c->unk2 != 0) {
                                    result.slot = slots[1];
                                }
                            }
                        }
                    }
                    break;
                }
                flag = ms->unk22[result.slot].type == 4;
            }
            changed = 1;
        } else {
            kind = func_00682858(itemNo);
            if (kind == 1) {
                if (SBMF_GlbAddEquipment(work->unkA, itemNo, 0, 0, 0, 0, &result, slots, 0) == ret) {
                    flag = 0;
                } else if (SBMF_GlbAddEquipment(work->unkA, itemNo, 0, 0, 1, 0, &result, slots, 0) == ret) {
                    flag = 1;
                } else {
                    if (slots[0] < 0) {
                        goto end;
                    }
                    result.slot = slots[0];
#ifdef __mips__
                    /* SN keeps the equipment kind live across both trial calls. */
                    __asm__("" : "+r"(kind));
#endif
                    flag = kind;
                    changed = 1;
                    if (ms->unk22[result.slot].type != 4) {
                        flag = 0;
                    }
                }
            }
        }
        ret = SBMF_GlbAddEquipment(work->unkA, itemNo, 0, 0, flag, 0, &result, 0, 0);
        if (ret == -1 || changed) {
            param.val[0] = result.val[0];
            param.val[1] = result.val[1];
            param.val[2] = result.val[2];
            param.val[3] = result.val[3];
        }
    }
end:
    SUBGAMEN_MSInfoWinSetDispVal(param.unk18, param.unk0, param.unk14, (s16)param.val[0], (s16)param.val[2], (s16)param.val[1], (s16)param.val[3]);
}
