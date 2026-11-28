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
typedef struct SubWinSobiHenko { u8 memberNo; u8 slot; u8 oldType; u8 oldPart; u16 part; u16 type; } SubWinSobiHenko;
extern void SubWinNaibu_SetMsSobi(SubWinSobiHenko *henko);
typedef struct SbmEquipResult { u8 unk0; u8 slot; u8 pad2[6]; s32 val[4]; u8 pad18[8]; } SbmEquipResult;
extern void SubWinNaibu_SetMsSobi(SubWinSobiHenko *henko);
extern void SubWinNaibu_GetSobiHenkaryo(SubWinSobiHenko *henko, s32 *out);
extern s32 func_00682248(GlbRec1DA8 *ms, s32 flags, s32 itemNo, u16 *outParts, s32 hand);
extern s32 func_00682040(s32 flags, s32 kind, u16 part, u16 type, s32 hand);
#define GLB_PART_INFO ((GlbRecBFA8 *)0x01FE8FA8)
/* code */
/* Equips the weapon itemNo on the member's MS: works out its slot type (hand 0/1 for hand weapons), returns a conflict code with the clashing parts/slots (outParts, slots) or -1, picks a free or replaceable slot, and either only computes the parameter change (result given) or really equips it. */
s32 SBMF_GlbAddEquipment(s32 charaNo, s32 itemNo, s32 oldType, s32 oldPart, s32 hand, u16 *outParts, SbmEquipResult *result, s32 *slots, s32 playSound)
{
    SubWinSobiHenko localHenko;
    s16 handCnt[2];
    SubWinSobiHenko *henko;
    GlbRec1DA8 *ms;
    s32 type;
    s32 ret;
    s32 r;
    s32 i;
    s32 slot;
    s32 spare;

    type = -1;
    ms = &GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[charaNo]].unk0];
    if (result != NULL) {
        henko = (SubWinSobiHenko *)result;
    } else {
        henko = &localHenko;
    }
    /* count the hand weapons already held in each hand */
    handCnt[1] = 0;
    handCnt[0] = 0;
    for (i = 0; i < 6; i++) {
        if (ms->unk22[i].part != 0xFFFF) {
            if (ms->unk22[i].type == 3 && GLB_PART_INFO[GLB_DATA->unk22FC[ms->unk22[i].part].unk20].unkE != 5) {
                handCnt[0]++;
            }
            if (ms->unk22[i].type == 4 && GLB_PART_INFO[GLB_DATA->unk22FC[ms->unk22[i].part].unk20].unkE != 5) {
                handCnt[1]++;
            }
        }
    }
    if (outParts != NULL) {
        for (i = 2; i >= 0; i--) {
            outParts[i] = 0xFFFF;
        }
    }
    if (slots != NULL) {
        slots[1] = -1;
        slots[0] = -1;
    }
    ret = -1;
    switch (GLB_PART_INFO[GLB_DATA->unk22FC[itemNo].unk20].unkE) {
    case 0:
        type = 0;
        break;
    case 1:
        type = 1;
        break;
    case 2:
        type = 2;
        break;
    case 3:
        if (hand == 0) {
            type = 3;
            if (handCnt[0] != 0) {
                ret = 5;
            }
        } else if (hand == 1) {
            type = 4;
            if (handCnt[1] != 0) {
                ret = 5;
            }
        }
        break;
    case 4:
        type = 4;
        hand = 1;
        break;
    case 5:
        return -1;
    }
    /* hand weapons: check the new part against every equipped part */
    if (type == 3 || type == 4) {
        r = func_00682248(ms, GLB_PART_INFO[GLB_DATA->unk22FC[itemNo].unk20].unk10, itemNo, outParts, hand);
        if (r != -1) {
            ret = r;
        }
        for (i = 0; i < 6; i++) {
            if (ms->unk22[i].part != 0xFFFF) {
                r = func_00682040(GLB_PART_INFO[GLB_DATA->unk22FC[itemNo].unk20].unk10, GLB_PART_INFO[GLB_DATA->unk22FC[itemNo].unk20].unkE, ms->unk22[i].part, ms->unk22[i].type, hand);
                if (r != -1) {
                    ret = r;
                    break;
                }
            }
        }
    }
    if (ret != -1) {
        if (outParts != NULL) {
            outParts[0] = itemNo;
        }
        /* report up to two occupied slots of the same kind */
        if (slots != NULL) {
            if (type >= 0) {
                s32 found = 0;
                s32 n = 0;

                for (i = 0; i < 6; i++) {
                    if (ms->unk22[i].type != 0xFFFF) {
                        if (ms->unk22[i].type == type) {
                            found = 1;
                        } else if (type == 3 && ms->unk22[i].type == 4) {
                            found = 1;
                        }
                        if (found) {
                            if (GLB_PART_INFO[GLB_DATA->unk22FC[ms->unk22[i].part].unk20].unkE != 5) {
                                slots[n] = i;
                                n++;
                            }
                            found = 0;
                        }
                        if (n >= 2) {
                            break;
                        }
                    }
                }
            }
        }
        if (result == NULL) {
            return ret;
        }
    }
    henko->memberNo = charaNo;
    henko->oldType = oldType;
    henko->part = itemNo;
    henko->oldPart = oldPart;
    henko->type = type;
    if (result != NULL) {
        /* trial equip: choose the slot to replace, then compute the change */
        spare = -1;
        slot = -1;
        for (i = 0; i < 6; i++) {
            if (ms->unk22[i].part == 0xFFFF) {
                if (slot <= -1) {
                    slot = i;
                }
                continue;
            }
            if (ms->unk22[i].type == 3 && type == 3) {
                s32 found = 0;
                s32 j;

                if (GLB_PART_INFO[GLB_DATA->unk22FC[ms->unk22[i].part].unk20].unkE != 5) {
                    for (j = 0; j < 6; j++) {
                        if (ms->unk22[j].type == 4) {
                            if (GLB_PART_INFO[GLB_DATA->unk22FC[ms->unk22[j].part].unk20].unkE == 5) {
                                slot = j;
                                found = 1;
                            } else {
                                slot = i;
                                found = 1;
                            }
                            break;
                        }
                    }
                    if (found) {
                        break;
                    }
                    continue;
                }
                slot = i;
                break;
            }
            if (ms->unk22[i].type == 4 && type == 4) {
                if (itemNo < 0x19C || itemNo >= 0x1B3) {
                    if (GLB_PART_INFO[GLB_DATA->unk22FC[ms->unk22[i].part].unk20].unkE != 5) {
                        s32 found = 0;
                        s32 j;

                        for (j = 0; j < 6; j++) {
                            if (ms->unk22[j].type == 3) {
                                slot = j;
                                found = 1;
                                break;
                            }
                        }
                        if (found) {
                            break;
                        }
                    }
                    continue;
                }
                slot = i;
                break;
            }
            if (ms->unk22[i].type == 0 && type == 0) {
                slot = i;
                break;
            }
            if (GLB_PART_INFO[GLB_DATA->unk22FC[itemNo].unk20].unkF == 0x1C && ms->unk22[i].type == 0 && type == 3) {
                slot = i;
                break;
            }
            if (ms->unk22[i].type == 5) {
                spare = i;
                continue;
            }
            if (GLB_PART_INFO[GLB_DATA->unk22FC[ms->unk22[i].part].unk20].unkF == 0 && type == 0) {
                slot = i;
                break;
            }
        }
        if (slot < 0 && spare >= 0) {
            slot = spare;
        }
        if (henko->slot == 0xFF) {
            henko->slot = slot;
        }
        SubWinNaibu_GetSobiHenkaryo(henko, result->val);
        if (ret != -1) {
            return ret;
        }
    } else {
        /* real equip: empty or built-in slots only */
        spare = -1;
        slot = -1;
        for (i = 0; i < 6; i++) {
            if (ms->unk22[i].part == 0xFFFF) {
                if (slot <= -1) {
                    slot = i;
                }
                continue;
            }
            if (GLB_PART_INFO[GLB_DATA->unk22FC[ms->unk22[i].part].unk20].unkE == 5) {
                if (ms->unk22[i].type == 3 && type == 3) {
                    slot = i;
                    break;
                }
                if (ms->unk22[i].type == 4 && type == 4) {
                    slot = i;
                    break;
                }
                if (ms->unk22[i].type == 0 && type == 0) {
                    slot = i;
                    break;
                }
                if (GLB_PART_INFO[GLB_DATA->unk22FC[itemNo].unk20].unkF == 0x1C && ms->unk22[i].type == 0 && type == 3) {
                    slot = i;
                    break;
                }
                if (ms->unk22[i].type == 5) {
                    spare = i;
                }
            } else if (GLB_PART_INFO[GLB_DATA->unk22FC[ms->unk22[i].part].unk20].unkF == 0 && type == 0) {
                slot = i;
                break;
            }
        }
        if (slot < 0 && spare >= 0) {
            slot = spare;
        }
        henko->slot = slot;
        SubWinNaibu_SetMsSobi(henko);
        if (playSound != 0) {
            SNDDRV_StartSound(0x100);
        }
    }
    return -1;
}
