#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s32 Naibu_SetMsJyotaiKaijyo(u8 id, s8 jyotai);
extern s32 func_0051BDA0(u8 id, s32 add);
extern s32 Naibu_SetMsJyotaiIjyo(u8 no, s8 jyotai);
extern void SubWinNaibu_ItemUse(s16 itemNo, u8 id);
extern s32 Naibu_SetCharJyotaiKaijyo(u8 id, s8 jyotai);
extern s32 TekiMikataHantei(u8 id);
extern s32 Naibu_TpZogen(u8 id, s32 amount);
typedef struct GlbRec12024 { u8 unk0; u8 pad1[0x17]; u8 unk18; u8 unk19; u8 unk1A; u8 unk1B; u8 unk1C[3]; u8 unk1F; u8 unk20; u8 unk21; u8 unk22; } GlbRec12024;
typedef struct GlbRec22FC { u8 unk0; u8 pad1[0x1D]; u8 unk1E; u8 unk1F; u16 unk20; u8 pad22[2]; s32 unk24; } GlbRec22FC;
typedef struct GlbRecBC94 { u8 unk0; u8 unk1; u8 unk2; u8 unk3[2]; u8 unk5; } GlbRecBC94;
typedef struct GlbPartEntry { u16 type; u16 part; } GlbPartEntry;
typedef struct GlbRec1BAE8 { u8 unk0; u8 pad1[0x12]; u8 unk13; s32 unk14; u16 unk18[4]; u16 unk20; GlbPartEntry unk22[6]; u16 unk3A[10]; u8 unk4E[11]; u8 pad59[3]; s32 unk5C; s32 unk60; } GlbRec1BAE8;
typedef struct GlbRec12F60 { u16 unk0; u16 unk2; s32 unk4; u8 unk8; u8 pad9; u16 unkA; s32 unkC; } GlbRec12F60;
typedef struct GlbRec144C8 { u8 unk0; u8 pad1[0xD]; u8 unkE; u8 padF; u16 unk10[6]; u16 unk1C[28]; u16 unk54[14]; } GlbRec144C8;
typedef struct GlbRec22B34 { s32 unk0; s32 unk4; s32 unk8; } GlbRec22B34;
typedef struct GlbRec116D8 { u8 unk0; u8 pad1[0x17]; u8 unk18; u8 unk19; u8 unk1A; u8 unk1B; u8 unk1C[3]; u8 unk1F; u8 unk20; u8 unk21; } GlbRec116D8;
typedef struct GlbRecF6A8 { u8 unk0; u8 unk1; u16 unk2; u8 unk4; u8 pad5; u16 unk6; u16 unk8; u16 unkA; u16 unkC; u16 unkE; s32 unk10; } GlbRecF6A8;
typedef struct GlbRec12FB0 { u16 unk0; u16 unk2; u16 unk4; u16 unk6; u16 unk8; u8 unkA; u8 unkB; u16 unkC; u16 unkE; u8 unk10; u8 unk11; u8 unk12; u8 unk13; } GlbRec12FB0;
typedef struct GlbRec1DA8 { u8 unk0; u8 pad1[0x11]; u8 unk12; u8 unk13; u8 unk14; u8 unk15; u16 unk16[5]; u8 unk20; u8 unk21; GlbPartEntry unk22[6]; GlbPartEntry unk3A[6]; u16 unk52[10]; u8 unk66[11]; u8 pad71[3]; s32 unk74; s32 unk78; } GlbRec1DA8;
typedef struct GlbRecB90 { u8 unk0; u8 unk1; u16 unk2; u16 unk4; u16 unk6; s32 unk8; } GlbRecB90;
typedef struct GlbRec1880 { u8 unk0; u8 pad1[0xD]; u8 unkE; u8 unkF; s32 unk10; u16 unk14[6]; u16 unk20[28]; u16 unk58[14]; u8 unk74; u8 unk75; u16 unk76; } GlbRec1880;
typedef struct GlbRecBFA8 { u8 unk0; u8 pad1; u16 unk2; u8 unk4; u8 unk5; u8 unk6; u8 unk7; u16 unk8; u16 unkA; u16 unkC; u8 unkE; u8 unkF; s32 unk10; u8 unk14; u8 pad15; u16 unk16; u16 unk18; u8 unk1A; u8 unk1B; u8 unk1C; u8 pad1D[3]; } GlbRecBFA8;
typedef struct GlbRecBD8 { u8 unk0; u8 pad1[0x11]; u8 unk12; u8 unk13; u8 unk14; u8 unk15; u16 unk16[5]; u16 unk20[10]; u8 unk34[11]; u8 pad3F; s32 unk40; s32 unk44; } GlbRecBD8;
typedef struct GlbData { s32 unk0; u16 unk4[983]; u8 unk7B2[983]; u8 unkB89[6]; u8 unkB8F; GlbRecB90 unkB90[6]; GlbRecBD8 unkBD8[45]; GlbRec1880 unk1880[11]; GlbRec1DA8 unk1DA8[11]; GlbRec22FC unk22FC[983]; GlbRecBC94 unkBC94[131]; u8 padBFA6[2]; GlbRecBFA8 unkBFA8[440]; GlbRecF6A8 unkF6A8[412]; GlbRec116D8 unk116D8[70]; GlbRec12024 unk12024[111]; u8 pad12F51; u8 unk12F52; u8 unk12F53; u16 unk12F54[4]; u16 unk12F5C; u8 unk12F5E; u8 pad12F5F; GlbRec12F60 unk12F60[5]; GlbRec12FB0 unk12FB0[270]; GlbRec144C8 unk144C8[270]; GlbRec1BAE8 unk1BAE8[270]; u8 playHour; u8 playMinute; u8 playSecond; u8 unk22463[270]; u8 unk22571; u8 unk22572; u8 unk22573; u8 unk22574; u8 unk22575; u8 unk22576; u8 unk22577; u8 unk22578; u8 pad22579; u16 unk2257A; s32 unk2257C[3]; s32 unk22588[3]; s32 unk22594[3]; s32 unk225A0[3]; u8 unk225AC; u8 unk225AD; u8 unk225AE; u8 unk225AF; u8 unk225B0; u8 pad225B1[3]; s32 unk225B4[175]; u16 unk22870; u16 unk22872; u16 unk22874; u8 pad22876[2]; s32 unk22878; s32 unk2287C; u8 unk22880[683]; u8 pad22B2B; s32 unk22B2C; s32 unk22B30; GlbRec22B34 unk22B34[27]; u8 unk22C78; u8 unk22C79[6]; u8 unk22C7F[6][2]; u8 pad22C8B; u16 unk22C8C[6][2]; u16 unk22CA4[6][2]; u16 unk22CBC[6][2]; u16 unk22CD4[6][2]; u16 unk22CEC[2]; u16 unk22CF0[6][2]; u16 unk22D08[2]; u16 unk22D0C[2]; u16 unk22D10[2]; u16 unk22D14[2]; u8 unk22D18; u8 pad22D19; u16 unk22D1A; u16 unk22D1C; u16 unk22D1E; u8 unk22D20; u8 unk22D21; u8 unk22D22; u8 unk22D23; u16 unk22D24; u8 pad22D26[2]; s32 unk22D28; s8 unk22D2C; u8 unk22D2D[6]; u8 pad22D33; s32 unk22D34[3]; } GlbData;
#define GLB_DATA ((GlbData *)0x01FDD000)
extern s32 Naibu_HpZogen(u8 id, s32 amount);
/* code */
/* Applies the effect of a consumable item to a unit (0xFE = all enemies, 0xFF = all party members): HP/TP recovery, revival, status cures and inflictions. */
void Naibu_ItemUse(u16 itemNo, u8 unitNo)
{
    s32 i;
    s32 side;
    s32 start;
    u8 kind;
    s32 end;
    s32 *flags;

    if (GLB_DATA->unk22FC[itemNo].unk1F != 0) {
        return;
    }
    kind = GLB_DATA->unkBC94[GLB_DATA->unk22FC[itemNo].unk20].unk0;
    if (kind == 1) {
        SubWinNaibu_ItemUse(itemNo, unitNo);
        return;
    }
    if (kind == 2) {
        return;
    }
    if (kind == 3) {
        return;
    }
    if (kind == 0) {
        switch (itemNo) {
        case 0x354:
            if (TekiMikataHantei(unitNo) != -1) {
                Naibu_HpZogen(unitNo, 150);
            }
            break;
        case 0x355:
            if (TekiMikataHantei(unitNo) != -1) {
                Naibu_HpZogen(unitNo, 500);
            }
            break;
        case 0x356:
            if (TekiMikataHantei(unitNo) != -1) {
                Naibu_HpZogen(unitNo, 9999);
            }
            break;
        case 0x357:
            if (unitNo == 0xFE) {
                start = 6;
                end = 5;
            } else if (unitNo == 0xFF) {
                start = 0;
                end = 6;
            } else {
                for (;;) {
                }
            }
            for (i = start; i < end; i++) {
                unitNo = i;
                if (TekiMikataHantei(unitNo) != -1) {
                    Naibu_HpZogen(unitNo, 500);
                }
            }
            break;
        case 0x358:
            if (unitNo == 0xFE) {
                start = 6;
                end = 5;
            } else if (unitNo == 0xFF) {
                start = 0;
                end = 6;
            } else {
                for (;;) {
                }
            }
            for (i = start; i < end; i++) {
                unitNo = i;
                if (TekiMikataHantei(unitNo) != -1) {
                    Naibu_HpZogen(unitNo, 1000);
                }
            }
            break;
        case 0x359:
            if (unitNo == 0xFE) {
                start = 6;
                end = 5;
            } else if (unitNo == 0xFF) {
                start = 0;
                end = 6;
            } else {
                for (;;) {
                }
            }
            for (i = start; i < end; i++) {
                unitNo = i;
                if (TekiMikataHantei(unitNo) != -1) {
                    Naibu_HpZogen(unitNo, 9999);
                }
            }
            break;
        case 0x35A:
            side = TekiMikataHantei(unitNo);
            if (side == 1) {
                flags = &GLB_DATA->unkB90[GLB_DATA->unkB89[unitNo]].unk8;
            } else if (side == 2) {
                flags = &GLB_DATA->unk12F60[unitNo - 6].unkC;
            } else {
                for (;;) {
                }
            }
            *flags &= 0xFFFFFFBF;
            Naibu_HpZogen(unitNo, 50);
            break;
        case 0x35B:
            side = TekiMikataHantei(unitNo);
            if (side == 1) {
                flags = &GLB_DATA->unkB90[GLB_DATA->unkB89[unitNo]].unk8;
            } else if (side == 2) {
                flags = &GLB_DATA->unk12F60[unitNo - 6].unkC;
            } else {
                for (;;) {
                }
            }
            *flags &= 0xFFFFFFBF;
            Naibu_HpZogen(unitNo, 500);
            break;
        case 0x35C:
            side = TekiMikataHantei(unitNo);
            if (side == 1) {
                flags = &GLB_DATA->unkB90[GLB_DATA->unkB89[unitNo]].unk8;
            } else if (side == 2) {
                flags = &GLB_DATA->unk12F60[unitNo - 6].unkC;
            } else {
                for (;;) {
                }
            }
            *flags &= 0xFFFFFFBF;
            Naibu_HpZogen(unitNo, 9999);
            break;
        case 0x35D:
            side = TekiMikataHantei(unitNo);
            if (side == 1) {
                flags = &GLB_DATA->unkB90[GLB_DATA->unkB89[unitNo]].unk8;
            } else if (side == 2) {
                flags = &GLB_DATA->unk12F60[unitNo - 6].unkC;
            } else {
                for (;;) {
                }
            }
            *flags &= 0xFFFFFFFE;
            break;
        case 0x360:
        case 0x361:
            if (unitNo == 0xFE) {
                start = 6;
                end = 11;
            } else if (unitNo == 0xFF) {
                start = 0;
                end = 6;
            } else {
                Naibu_SetMsJyotaiKaijyo(unitNo, 0);
                Naibu_SetMsJyotaiKaijyo(unitNo, 2);
                Naibu_SetMsJyotaiKaijyo(unitNo, 4);
                break;
            }
            for (i = start; i < end; i++) {
                unitNo = i;
                if (TekiMikataHantei(unitNo) != -1) {
                    Naibu_SetMsJyotaiKaijyo(unitNo, 0);
                    Naibu_SetMsJyotaiKaijyo(unitNo, 2);
                    Naibu_SetMsJyotaiKaijyo(unitNo, 4);
                }
            }
            break;
        case 0x36D:
            Naibu_SetCharJyotaiKaijyo(unitNo, 4);
            Naibu_SetCharJyotaiKaijyo(unitNo, 5);
            break;
        case 0x36E:
            Naibu_SetCharJyotaiKaijyo(unitNo, 10);
            break;
        case 0x36F:
            if (unitNo == 0xFE) {
                start = 6;
                end = 11;
            } else if (unitNo == 0xFF) {
                start = 0;
                end = 6;
            } else {
                for (;;) {
                }
            }
            for (i = start; i < end; i++) {
                unitNo = i;
                if (TekiMikataHantei(unitNo) != -1) {
                    Naibu_SetCharJyotaiKaijyo(unitNo, 0);
                    Naibu_SetCharJyotaiKaijyo(unitNo, 1);
                    Naibu_SetCharJyotaiKaijyo(unitNo, 2);
                    Naibu_SetCharJyotaiKaijyo(unitNo, 5);
                    Naibu_SetCharJyotaiKaijyo(unitNo, 4);
                }
            }
            break;
        case 0x370:
            if (TekiMikataHantei(unitNo) != -1) {
                Naibu_TpZogen(unitNo, 30);
            }
            break;
        case 0x371:
            if (TekiMikataHantei(unitNo) != -1) {
                Naibu_TpZogen(unitNo, 100);
            }
            break;
        case 0x372:
            if (TekiMikataHantei(unitNo) != -1) {
                Naibu_TpZogen(unitNo, 9999);
            }
            break;
        case 0x35E:
            Naibu_SetMsJyotaiKaijyo(unitNo, 0);
            break;
        case 0x35F:
            Naibu_SetMsJyotaiKaijyo(unitNo, 2);
            break;
        case 0x362:
            Naibu_SetMsJyotaiIjyo(unitNo, 9);
            break;
        case 0x363:
            Naibu_SetMsJyotaiIjyo(unitNo, 13);
            break;
        case 0x364:
            Naibu_SetMsJyotaiIjyo(unitNo, 17);
            break;
        case 0x365:
            Naibu_SetMsJyotaiIjyo(unitNo, 7);
            break;
        case 0x366:
            Naibu_SetMsJyotaiIjyo(unitNo, 11);
            break;
        case 0x367:
            Naibu_SetMsJyotaiIjyo(unitNo, 15);
            break;
        case 0x368:
            func_0051BDA0(unitNo, 3);
            break;
        case 0x369:
            func_0051BDA0(unitNo, 10);
            break;
        case 0x36A:
            if (unitNo == 0xFE) {
                start = 6;
                end = 11;
            } else if (unitNo == 0xFF) {
                start = 0;
                end = 6;
            } else {
                for (;;) {
                }
            }
            for (i = start; i < end; i++) {
                if (TekiMikataHantei(i) != -1) {
                    func_0051BDA0(unitNo, 10);
                }
            }
            break;
        case 0x36B:
            Naibu_SetCharJyotaiKaijyo(unitNo, 2);
            break;
        case 0x36C:
            Naibu_SetCharJyotaiKaijyo(unitNo, 0);
            Naibu_SetCharJyotaiKaijyo(unitNo, 1);
            break;
        case 0x373:
            GLB_DATA->unk22463[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[unitNo].unk0].unk2] = 1;
            break;
        case 0x374:
            break;
        }
    }
}
