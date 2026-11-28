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
typedef struct SobiSetUpPiece { s32 tex; u16 prim; u16 item; u16 x; u16 y; } SobiSetUpPiece;
typedef struct SobiSetUpCell { u16 item; u16 x; u16 y; } SobiSetUpCell;
typedef struct SobiSetUpWinWork { u8 state; u8 memberNo; u8 unk2; u8 unk3; u8 unk4; u8 pad5; u8 unk6; u8 unk7; s16 unk8; s16 pieceX; s16 pieceY; s16 cursorX; s16 cursorY; u8 pad12[0xA]; s32 unk1C; s32 unk20; s32 unk24; u8 pad28[2]; u8 cols; u8 rows; u8 selPiece; u8 holdPiece; u8 pad2E[2]; s32 result; s32 readId; SobiSetUpPiece pieces[7]; SobiSetUpCell grid[8][8]; u16 saveSelPiece; u16 savePieceX; u16 savePieceY; u16 saveCursorX; u16 saveCursorY; u8 pad216[2]; SobiSetUpPiece savePieces[7]; SobiSetUpCell saveGrid[8][8]; s32 unk3EC; s32 unk3F0; s32 unk3F4; s32 canChange; s32 unk3FC; } SobiSetUpWinWork;
extern Task *D_006C53E0;
typedef struct SobiPieceSize { u8 pad0[2]; s16 u; s16 v; s16 width; s16 height; } SobiPieceSize;
typedef struct SbmEquipResult { u8 unk0; u8 slot; u8 pad2[6]; s32 val[4]; u8 pad18[8]; } SbmEquipResult;
extern SobiPieceSize D_006A89F0[];
extern s32 SBMF_GlbAddEquipment(s32 charaNo, s32 itemNo, s32 oldType, s32 oldPart, s32 hand, u16 *outParts, SbmEquipResult *result, s32 *slots, s32 playSound);
extern s32 SBMF_GlbQueryEquipment(s32 charaNo, s32 itemNo, u16 *out, s32 *slots);
extern s32 SUBGAMEN_SelectBusoGetBusoUseNum(u16 item);
extern void SUBGAMEN_SobiSetUpWinChangeSelectPiece(u16 item);
extern void SUBGAMEN_SobiSetUpWinOpen(u8 memberNo);
extern void SUBGAMEN_SobiSetUpWinReset(void);
extern void func_006995D0(u16 *list, s32 lo, s32 hi);
extern s32 func_0069C4D8(s32 item, s32 x, s32 y);
extern void func_0069C138(s32 item, s32 x, s32 y);
extern void func_0069C440(void);
/* code */
/* Auto-equip: collects the free equipment items by category, sorts each list by value and places the best fitting piece for each of the eight slots on the set-up board (results go to out[8]). */
void SUBGAMEN_SobiSetUpWinAutoSetSobi(u8 mode, u8 memberNo, SobiSetUpCell *out)
{
    s32 order[8] = { -1, -1, 2, 3, 4, 5, 5, 0 };
    u16 list[6][983];
    u16 count[6];
    u8 remain[983];
    SbmEquipResult result;
    SobiSetUpWinWork *work = (SobiSetUpWinWork *)D_006C53E0->state;
    s32 i;
    s32 j;
    s32 x;
    s32 y;
    s32 found;
    s32 left;
    u16 item;
    u8 type;
    SobiPieceSize *size;

    if (mode == 0) {
        order[1] = 0;
        order[0] = 1;
    } else {
        order[0] = 0;
        order[1] = 1;
    }
    for (i = 0; i < 8; i++) {
        out[i].item = 0xFFFF;
        out[i].x = 0xFFFF;
        out[i].y = 0xFFFF;
    }
    for (i = 5; i >= 0; i--) {
        count[i] = 0;
    }
    for (item = 0; item < 983; item++) {
        if ((s8)GLB_DATA->unk7B2[item] != 0 && GLB_DATA->unk22FC[item].unk1F == 1 && GLB_DATA->unkBFA8[GLB_DATA->unk22FC[item].unk20].unk1C != 0xFF) {
            left = (s8)GLB_DATA->unk7B2[item] - SUBGAMEN_SelectBusoGetBusoUseNum(item);
            if (left == 0) {
                continue;
            }
            size = &D_006A89F0[GLB_DATA->unkBFA8[GLB_DATA->unk22FC[item].unk20].unk1C];
            if (work->cols >= size->width / 29 && work->rows >= size->height / 29 && SBMF_GlbQueryEquipment(memberNo, item, NULL, NULL) == -1) {
                type = GLB_DATA->unkBFA8[GLB_DATA->unk22FC[item].unk20].unkF;
                /* 5..16; written as one unsigned compare: the >=/<= form compiles to the same code but shifts the order of the spilled temporaries */
                if ((u32)(type - 5) < 12) {
                    list[0][count[0]] = item;
                    count[0]++;
                }
                if (type >= 1 && type <= 4) {
                    list[1][count[1]] = item;
                    count[1]++;
                }
                if (type >= 25 && type <= 30) {
                    list[2][count[2]] = item;
                    count[2]++;
                }
                if (type >= 21 && type <= 22) {
                    list[3][count[3]] = item;
                    count[3]++;
                }
                if (type == 28 || type == 30) {
                    list[4][count[4]] = item;
                    count[4]++;
                }
                if (type >= 17 && type <= 20) {
                    list[5][count[5]] = item;
                    count[5]++;
                }
                remain[item] = left;
            }
        }
    }
    for (i = 0; i < 6; i++) {
        if (count[i] >= 2) {
            func_006995D0(list[i], 0, count[i] - 1);
        }
    }
    for (i = 0; i < 8; i++) {
        if (count[order[i]] != 0) {
            for (j = 0; j < count[order[i]]; j++) {
                item = list[order[i]][j];
                if (remain[item] != 0) {
                    if (i == 2 || i == 5) {
                        result.slot = 0xFF;
                        if (SBMF_GlbAddEquipment(memberNo, item, 0, 0, 1, NULL, &result, NULL, 1) != -1) {
                            continue;
                        }
                    }
                    if (i == 4 || i == 6) {
                        result.slot = 0xFF;
                        if (SBMF_GlbAddEquipment(memberNo, item, 0, 0, 0, NULL, &result, NULL, 1) != -1) {
                            continue;
                        }
                    }
                    if (i == 5 && out[2].item != 0xFFFF) {
                        continue;
                    }
                    if (i == 6 && out[4].item != 0xFFFF) {
                        continue;
                    }
                    SUBGAMEN_SobiSetUpWinChangeSelectPiece(item);
                    found = 0;
                    for (y = 0; y < work->rows; y++) {
                        for (x = 0; x < work->cols; x++) {
                            if (func_0069C4D8(item, x, y) != 0) {
                                found = 1;
                                func_0069C138(work->pieces[work->selPiece].item, x, y);
                                remain[item]--;
                                out[i].item = item;
                                out[i].x = x;
                                out[i].y = y;
                                break;
                            }
                        }
                        if (found) {
                            break;
                        }
                    }
                    if (found) {
                        break;
                    }
                    func_0069C440();
                }
            }
        }
    }
    SUBGAMEN_SobiSetUpWinReset();
    SUBGAMEN_SobiSetUpWinOpen(memberNo);
    work = (SobiSetUpWinWork *)D_006C53E0->state;
    work->unk20 = 1;
}
