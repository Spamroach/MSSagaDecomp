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
typedef struct SobiSetUpWinWork { u8 state; u8 memberNo; u8 unk2; s8 unk3; s8 unk4; s8 loadIdx; u8 unk6; u8 unk7; s16 unk8; s16 pieceX; s16 pieceY; s16 cursorX; s16 cursorY; s16 minX; s16 minY; s16 maxX; s16 maxY; u8 pad1A[2]; s32 unk1C; s32 unk20; f32 unk24; u8 pad28[2]; u8 cols; u8 rows; u8 selPiece; u8 holdPiece; u8 pad2E[2]; s32 result; s32 readId; SobiSetUpPiece pieces[7]; SobiSetUpCell grid[8][8]; u16 saveSelPiece; u16 savePieceX; u16 savePieceY; u16 saveCursorX; u16 saveCursorY; u8 pad216[2]; SobiSetUpPiece savePieces[7]; SobiSetUpCell saveGrid[8][8]; s32 unk3EC; s32 unk3F0; s32 unk3F4; s32 canChange; s32 unk3FC; } SobiSetUpWinWork;
typedef struct SobiPieceSize { u8 pad0[2]; s16 u; s16 v; s16 width; s16 height; } SobiPieceSize;
typedef struct WinNormalParam { s32 unk0; s32 unk4; s32 unk8; s32 unkC; s32 unk10; s32 unk14; s32 unk18; s32 unk1C; s32 unk20; s32 unk24; s32 unk28; s32 unk2C; s32 unk30; s32 unk34; u8 *unk38; u8 *unk3C; } WinNormalParam;
typedef struct WinDrawParam { s32 unk0; s32 unk4; s32 unk8; s32 unkC; s32 unk10; s32 unk14; s32 unk18; s32 unk1C; s32 unk20; u8 *unk24; s32 unk28; s32 unk2C; s32 unk30; s32 unk34; u8 *unk38; } WinDrawParam;
typedef struct WinQuadPrim { u8 pad0[8]; u16 unk8; u8 padA[2]; u8 unkC; u8 unkD; u8 unkE; u8 unkF; u8 pad10[8]; B3dRGBA color[4]; u8 pad28[0x30]; s16 u[4]; s16 v[4]; f32 x[4]; f32 y[4]; u8 pad88[0x10]; s16 unk98; } WinQuadPrim;
extern void WIN_Draw(WinDrawParam *param);
extern void WIN_NormalDraw(WinNormalParam *param);
extern void WIN_CursorAnim(s32 primId, B3dRGBA *colors, s32 frame, s32 alpha);
extern WinNormalParam D_006C53A0;
extern SobiPieceSize D_006A89F0[];
extern u8 D_006A89C8[];
extern u8 D_006A8FA0[];
extern u8 D_006A94C8[];
extern u8 D_006A9650[];
extern u8 D_006A9AD0[];
extern u8 D_006A9B08[];
extern s32 win_texHTop;
extern void SUBGAMEN_SobiSetUpWinHukugen(void);
extern void SUBGAMEN_SobiSetUpWinReset(void);
extern void SUBGAMEN_SobiSetUpWinSuspendON(void);
extern void SUBGAMEN_SobiSetUpWinBrightON(void);
extern void SUBGAMEN_MSInfoWinSuspendON(void);
extern void SUBGAMEN_MSInfoWinSuspendOFF(void);
extern void SUBGAMEN_SobiInfoWinSuspendON(void);
extern void SUBGAMEN_SobiInfoWinSuspendOFF(void);
extern void SUBGAMEN_TokushuInfoWinSuspendON(void);
extern void SUBGAMEN_TokushuInfoWinSuspendOFF(void);
extern void SUBGAMEN_TokushuInfoWinChangeItem2(u16 part);
extern void SUBGAMEN_WarningWinOpen(s32 msgNo, u16 *msg);
extern void SUBGAMEN_WarningWinClose(void);
extern void SUBGAMEN_WarningWinGetInfo(s32 *result);
extern s32 SUBGAMEN_SelectBusoWinIsEnd(void);
extern s32 WINCMN_GetZeneiNum(void);
extern s32 WINCMN_GetKoeiNum(void);
extern void func_0069C090(s16 x, s16 y, u8 *col, u8 *row);
extern void func_0069C138(s32 item, s32 x, s32 y);
extern void func_0069C2A0(s32 col, s32 row);
extern void func_0069C440(void);
extern s32 func_0069C4D8(s32 item, s32 x, s32 y);
extern s32 func_0069C680(void);
extern s32 func_0069C770(void);
extern void func_0069CB20(void);
extern void func_0069CBE0(void);
#define SOBI_UNIT(work) (GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[(work)->memberNo]].unk0])
#define SOBI_PIECE_KIND(item) (GLB_DATA->unkBFA8[GLB_DATA->unk22FC[item].unk20].unk1C)
#define SOBI_HALF_RGB(c) (c).r >>= 1; (c).g >>= 1; (c).b >>= 1
/* code */
/* Task of the equipment set-up window: loads the piece pictures, moves the cursor and the held piece over the board, handles the buttons and draws the board, the pieces, the cursor and the button guide. */
void func_006998E8(Task *task)
{
    WinDrawParam param;
    u16 warnParts[2];
    u8 col;
    u8 row;
    s32 warnInfo;
    s32 autoOn;
    s32 stockOn;
    SobiSetUpWinWork *work;
    SobiSetUpPiece *piece;
    SobiPieceSize *size;
    B3d2DDrawPrim *prim;
    WinQuadPrim *quad;
    B3dRGBA *colors;
    s32 canAuto;
    s32 alpha;
    s32 bright;
    s32 prevCamera;
    s32 handle;
    s32 ret;
    s32 id;
    s32 i;
    s32 j;
    s16 oldX;
    s16 oldY;
    u16 item;
    u8 c;

    work = (SobiSetUpWinWork *)task->state;
    if (work->memberNo != work->unk2) {
        work->memberNo = work->unk2;
        SUBGAMEN_SobiSetUpWinHukugen();
        return;
    }
    canAuto = func_0069C680();
    switch (work->state) {
    case 0:
        work->selPiece = 0xFF;
        work->cursorX = 0x7A;
        work->cursorY = 0xB8;
        work->cols = SOBI_UNIT(work).unk20;
        work->rows = SOBI_UNIT(work).unk21;
        for (i = 0; i < 7; i++) {
            work->pieces[i].item = 0xFFFF;
            work->pieces[i].x = 0xFF;
            work->pieces[i].y = 0xFF;
            work->pieces[i].prim = 0xFFFF;
            work->pieces[i].tex = -1;
        }
        for (i = 0; i < 8; i++) {
            for (j = 0; j < 8; j++) {
                work->grid[i][j].item = 0xFFFF;
                work->grid[i][j].x = 0xFF;
                work->grid[i][j].y = 0xFF;
            }
        }
        for (i = 0; i < 6; i++) {
            item = SOBI_UNIT(work).unk22[i].part;
            if (item != 0xFFFF && SOBI_PIECE_KIND(item) != 0xFF) {
                work->pieces[i].item = item;
                work->pieces[i].prim = i + 0x4E3;
                work->pieces[i].x = SOBI_UNIT(work).unk3A[i].type;
                work->pieces[i].y = SOBI_UNIT(work).unk3A[i].part;
                func_0069C138(work->pieces[i].item, work->pieces[i].x, work->pieces[i].y);
            }
        }
        work->readId = -1;
        work->state = 1;
        work->loadIdx = 0;
        break;
    case 1:
        for (;;) {
            if (work->loadIdx == 7) {
                if (work->unk20 != 0) {
                    for (i = 0; i < 7; i++) {
                        if (work->pieces[i].item != 0xFFFF) {
                            SNDDRV_StartSound(0x100);
                            break;
                        }
                    }
                    work->unk20 = 0;
                }
                work->loadIdx = 0;
                if (work->canChange != 0) {
                    work->state = 3;
                } else {
                    work->state = 9;
                }
                break;
            }
            if (work->pieces[work->loadIdx].item != 0xFFFF) {
                work->readId = _DISC_RegistReadFile(SOBI_PIECE_KIND(work->pieces[work->loadIdx].item) + 0x210, 4, 0xFFFFFFFF);
                if (work->readId != -1) {
                    work->state = 2;
                }
                break;
            }
            work->loadIdx++;
        }
        break;
    case 2:
        ret = DISC_ReadEndChk(work->readId);
        if (ret == 1) {
            handle = FIFO_GetHandle(DISC_GetFifoId(SOBI_PIECE_KIND(work->pieces[work->loadIdx].item) + 0x210));
            FIFO_LockMemory(handle);
            work->pieces[work->loadIdx].tex = B3D_SetImageTexture(FIFO_GetAddress(handle), 1, 0, -1, (s32)((u8 *)win_texHTop + (work->loadIdx + 0x4F)));
            FIFO_UnLockMemory(handle);
            FIFO_OpenMemory(handle);
            work->readId = -1;
            work->state = 1;
            work->loadIdx++;
        }
        break;
    case 3:
        work->minX = -5;
        work->minY = -0x38;
        work->maxX = 0x1DB;
        work->maxY = 0x168;
        oldX = work->cursorX;
        oldY = work->cursorY;
        if (sys_padL3X[0] != 0) {
            work->cursorX += sys_padL3X[0] / 16;
            if (work->cursorX < work->minX) {
                work->cursorX = work->minX;
            }
            if (work->cursorX > work->maxX) {
                work->cursorX = work->maxX;
            }
        }
        if (sys_padL3Y[0] != 0) {
            work->cursorY += sys_padL3Y[0] / 16;
            if (work->cursorY < work->minY) {
                work->cursorY = work->minY;
            }
            if (work->cursorY > work->maxY) {
                work->cursorY = work->maxY;
            }
        }
        if (sys_pad[0] & 0x1000) {
            work->cursorY -= 6;
            if (work->cursorY < work->minY) {
                work->cursorY = work->minY;
            }
        }
        if (sys_pad[0] & 0x4000) {
            work->cursorY += 6;
            if (work->cursorY > work->maxY) {
                work->cursorY = work->maxY;
            }
        }
        if (sys_pad[0] & 0x8000) {
            work->cursorX -= 6;
            if (work->cursorX < work->minX) {
                work->cursorX = work->minX;
            }
        }
        if (sys_pad[0] & 0x2000) {
            work->cursorX += 6;
            if (work->cursorX > work->maxX) {
                work->cursorX = work->maxX;
            }
        }
        if (sys_padTrig[0] & 0x10) {
            if (work->selPiece == 0xFF) {
                if (canAuto != 0) {
                    SNDDRV_StartSound(0xFD);
                    work->state = 6;
                    work->result = 3;
                    work->unk7 = 1;
                } else {
                    SNDDRV_StartSound(0xFF);
                }
            }
        } else if (sys_padTrig[0] & 0x80) {
            if (work->selPiece == 0xFF) {
                func_0069C090(work->cursorX, work->cursorY, &col, &row);
                if (col != 0xFF && row != 0xFF) {
                    func_0069C2A0(col, row);
                    if (work->selPiece != 0xFF) {
                        for (i = 0; i < 6; i++) {
                            if (work->pieces[work->selPiece].item == SOBI_UNIT(work).unk22[i].part && work->pieces[work->selPiece].x == SOBI_UNIT(work).unk3A[i].type && work->pieces[work->selPiece].y == SOBI_UNIT(work).unk3A[i].part) {
                                work->unk3F4 = i;
                                break;
                            }
                        }
                        func_0069C440();
                        work->state = 6;
                        work->result = 4;
                        SNDDRV_StartSound(0xFE);
                    }
                }
            } else {
                if (work->pieces[work->selPiece].x != 0xFF && work->pieces[work->selPiece].y != 0xFF) {
                    func_0069C440();
                    work->state = 6;
                    work->result = 4;
                    SNDDRV_StartSound(0xFE);
                } else {
                    func_0069C440();
                    SUBGAMEN_TokushuInfoWinChangeItem2(0xFFFF);
                    work->state = 6;
                    work->result = 4;
                    SNDDRV_StartSound(0xFE);
                }
                work->unk3F4 = work->unk3EC;
            }
        } else if (sys_padTrig[0] & 0x20) {
            if (work->selPiece != 0xFF) {
                if (work->pieces[work->selPiece].x != 0xFF && work->pieces[work->selPiece].y != 0xFF) {
                    work->cursorX = oldX;
                    work->cursorY = oldY;
                    work->unk24 = 3.1415927f;
                    func_0069CBE0();
                    oldX = work->cursorX;
                    oldY = work->cursorY;
                    if (work->selPiece != 0xFF) {
                        for (i = 0; i < 6; i++) {
                            if (work->pieces[work->selPiece].item == SOBI_UNIT(work).unk22[i].part && work->pieces[work->selPiece].x == SOBI_UNIT(work).unk3A[i].type && work->pieces[work->selPiece].y == SOBI_UNIT(work).unk3A[i].part) {
                                if (work->unk3EC != i) {
                                    work->unk3EC = i;
                                    break;
                                }
                            }
                        }
                    }
                } else {
                    func_0069C440();
                    work->state = 6;
                    work->result = 2;
                    work->unk7 = 1;
                }
            } else {
                work->state = 6;
                work->result = 2;
            }
            SNDDRV_StartSound(0xFE);
        } else if (sys_padTrig[0] & 0x40) {
            if (work->selPiece != 0xFF) {
                func_0069C090(work->pieceX + 0xE, work->pieceY + 0xE, &col, &row);
                if (col != 0xFF && row != 0xFF) {
                    if (func_0069C4D8(work->pieces[work->selPiece].item, col, row) == 1) {
                        if (work->pieces[work->selPiece].x == 0xFF && work->pieces[work->selPiece].y == 0xFF) {
                            if (canAuto > 0) {
                                canAuto--;
                            }
                        }
                        func_0069C138(work->pieces[work->selPiece].item, col, row);
                        work->result = 1;
                        work->unk3F0 = work->unk3EC;
                        work->state = 6;
                    } else if (func_0069C770() == 1) {
                        work->unk3F0 = work->unk3EC;
                        for (i = 0; i < 6; i++) {
                            if (work->pieces[work->selPiece].item == SOBI_UNIT(work).unk22[i].part && work->pieces[work->selPiece].x == SOBI_UNIT(work).unk3A[i].type && work->pieces[work->selPiece].y == SOBI_UNIT(work).unk3A[i].part) {
                                if (work->unk3EC != i) {
                                    work->unk3EC = i;
                                    break;
                                }
                            }
                        }
                        work->result = 1;
                        work->unk24 = 3.1415927f;
                        work->state = 6;
                        oldX = work->cursorX;
                        oldY = work->cursorY;
                    }
                }
            } else {
                if (work->cursorX >= 6 && work->cursorX <= 0x8A && work->cursorY >= 0x11 && work->cursorY <= 0x4E) {
                    if (canAuto != 0) {
                        work->state = 6;
                        work->result = 3;
                        SNDDRV_StartSound(0xFD);
                        work->unk7 = 1;
                    } else {
                        SNDDRV_StartSound(0xFF);
                    }
                } else if (work->cursorX >= 0x90 && work->cursorX <= 0xEE && work->cursorY >= 0x11 && work->cursorY <= 0x4E) {
                    if (canAuto != 0) {
                        work->state = 6;
                        work->result = 10;
                        SNDDRV_StartSound(0xFD);
                    } else {
                        SNDDRV_StartSound(0xFF);
                    }
                } else {
                    func_0069C090(work->cursorX, work->cursorY, &col, &row);
                    if (col != 0xFF && row != 0xFF) {
                        func_0069CB20();
                        func_0069C2A0(col, row);
                        if (work->selPiece != 0xFF) {
                            SNDDRV_StartSound(0xFD);
                            for (i = 0; i < 6; i++) {
                                if (work->pieces[work->selPiece].item == SOBI_UNIT(work).unk22[i].part && work->pieces[work->selPiece].x == SOBI_UNIT(work).unk3A[i].type && work->pieces[work->selPiece].y == SOBI_UNIT(work).unk3A[i].part) {
                                    if (work->unk3EC != i) {
                                        work->unk3EC = i;
                                        break;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        } else if (sys_padTrig[0] & 0x800) {
            if (work->selPiece == 0xFF) {
                if (canAuto != 0) {
                    work->result = 10;
                    work->state = 6;
                    SNDDRV_StartSound(0xFD);
                } else {
                    SNDDRV_StartSound(0xFF);
                }
            }
        } else if (sys_padTrig[0] & 8) {
            if (WINCMN_GetZeneiNum() + WINCMN_GetKoeiNum() >= 2 && work->selPiece == 0xFF) {
                SNDDRV_StartSound(0xFC);
                work->result = 6;
                work->state = 6;
            }
        } else if (sys_padTrig[0] & 4) {
            if (WINCMN_GetZeneiNum() + WINCMN_GetKoeiNum() >= 2 && work->selPiece == 0xFF) {
                SNDDRV_StartSound(0xFC);
                work->result = 5;
                work->state = 6;
            }
        }
        work->pieceX += work->cursorX - oldX;
        work->pieceY += work->cursorY - oldY;
        break;
    case 4:
        work->readId = _DISC_RegistReadFile(SOBI_PIECE_KIND(work->pieces[work->selPiece].item) + 0x210, 4, 0xFFFFFFFF);
        if (work->readId != -1) {
            work->state = 5;
        }
        break;
    case 5:
        if (DISC_ReadEndChk(work->readId) == 1) {
            handle = FIFO_GetHandle(DISC_GetFifoId(SOBI_PIECE_KIND(work->pieces[work->selPiece].item) + 0x210));
            FIFO_LockMemory(handle);
            work->pieces[work->selPiece].tex = B3D_SetImageTexture(FIFO_GetAddress(handle), 1, 0, -1, (s32)((u8 *)win_texHTop + (work->selPiece + 0x4F)));
            FIFO_UnLockMemory(handle);
            FIFO_OpenMemory(handle);
            work->readId = -1;
            work->state = 6;
        }
        break;
    case 9:
        warnParts[0] = GLB_DATA->unkB90[GLB_DATA->unkB89[work->memberNo]].unk0;
        warnParts[1] = 0xFFFF;
        SUBGAMEN_WarningWinOpen(0x17, warnParts);
        SUBGAMEN_SobiSetUpWinSuspendON();
        SUBGAMEN_MSInfoWinSuspendON();
        SUBGAMEN_SobiInfoWinSuspendON();
        SUBGAMEN_TokushuInfoWinSuspendON();
        work->state = 10;
        break;
    case 10:
        SUBGAMEN_WarningWinGetInfo(&warnInfo);
        if (warnInfo == 1 || warnInfo == 2) {
            SUBGAMEN_WarningWinClose();
            SUBGAMEN_SobiSetUpWinBrightON();
            SUBGAMEN_MSInfoWinSuspendOFF();
            SUBGAMEN_SobiInfoWinSuspendOFF();
            SUBGAMEN_TokushuInfoWinSuspendOFF();
            work->state = 6;
            work->result = 2;
        } else if (sys_padTrig[0] & 8) {
            if (WINCMN_GetZeneiNum() + WINCMN_GetKoeiNum() >= 2) {
                SUBGAMEN_WarningWinClose();
                SUBGAMEN_SobiSetUpWinBrightON();
                SUBGAMEN_MSInfoWinSuspendOFF();
                SUBGAMEN_SobiInfoWinSuspendOFF();
                SUBGAMEN_TokushuInfoWinSuspendOFF();
                SNDDRV_StartSound(0xFC);
                work->result = 6;
                work->state = 6;
            }
        } else if (sys_padTrig[0] & 4) {
            if (WINCMN_GetZeneiNum() + WINCMN_GetKoeiNum() >= 2) {
                SUBGAMEN_WarningWinClose();
                SUBGAMEN_SobiSetUpWinBrightON();
                SUBGAMEN_MSInfoWinSuspendOFF();
                SUBGAMEN_SobiInfoWinSuspendOFF();
                SUBGAMEN_TokushuInfoWinSuspendOFF();
                SNDDRV_StartSound(0xFC);
                work->result = 5;
                work->state = 6;
            }
        }
        break;
    }
    if (work->state == 8) {
        SUBGAMEN_SobiSetUpWinReset();
        return;
    }
    if (work->unk1C == 1) {
        if (work->unk4 > 0) {
            work->unk4--;
        }
        work->unk24 = 0.0f;
        work->unk3 = 0x20;
    } else {
        if (work->unk4 < 4) {
            work->unk4++;
        }
        work->unk3 = (work->unk3 + 1) % 64;
        work->unk24 += 0.06981317f;
        if (work->unk24 > 6.2831855f) {
            work->unk24 -= 6.2831855f;
        }
    }
    alpha = work->unk4 * 127 / 4 + 0x80;
    FSF_SetDispArea(5, 0x38, 0xF4, 0x170, 0);
    FSF_SetFont(1);
    FSF_SetCanning(-1);
    FSF_SetPriority(0x98);
    prevCamera = FSF_ChangeCamera(work->unk3FC);
    FSF_SetFontColor(alpha * 0x40 / 255, alpha * 0x40 / 255, alpha * 0xE0 / 255, 0xFF);
    FSF_MoveFocus(1, 9.0f, 343.0f);
    FSF_Print("\201\176"); /* cross mark */
    FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
    FSF_Print(" button:");
    if (work->unk7 == 0) {
        if (work->selPiece != 0xFF) {
            work->unk6 = 1;
        } else {
            work->unk6 = 0;
        }
    } else if (work->unk7 == 1) {
        if (SUBGAMEN_SelectBusoWinIsEnd() == 0) {
            work->unk7 = 2;
        }
    } else if (work->state == 3) {
        work->unk7 = 0;
        if (work->selPiece == 0xFF) {
            work->unk6 = 0;
        } else {
            work->unk6 = 1;
        }
    }
    if (work->unk6 == 0) {
        FSF_Print("Grab");
    } else {
        FSF_Print("Equip");
    }
    FSF_SetFontColor(alpha * 0xC2 / 255, alpha * 0x83 / 255, alpha * 0xCB / 255, 0xFF);
    FSF_MoveFocus(1, 124.0f, 343.0f);
    FSF_Print("\201\240"); /* square mark */
    FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
    FSF_Print(" button:Remove");
    FSF_SetFont(0);
    FSF_SetCanning(-1);
    if (work->selPiece != 0xFF || canAuto == 0) {
        autoOn = 0;
        bright = alpha / 2;
    } else {
        bright = alpha;
        autoOn = 1;
    }
    FSF_SetFontColor(bright, bright, bright, 0xFF);
    FSF_MoveFocus(1, 150.0f, 30.0f);
    FSF_Print("Auto Equip");
    FSF_SetFont(1);
    FSF_SetCanning(-1);
    FSF_MoveFocus(1, 148.0f, 59.0f);
    FSF_Print("START button");
    if (work->selPiece != 0xFF || canAuto == 0) {
        stockOn = 0;
        bright = alpha / 2;
    } else {
        bright = alpha;
        stockOn = 1;
    }
    FSF_SetFont(0);
    c = bright;
    FSF_SetCanning(-1);
    FSF_SetFontColor(c, c, c, 0xFF);
    FSF_MoveFocus(1, 36.0f, 31.0f);
    FSF_Print("Inventory");
    FSF_SetFont(1);
    FSF_SetCanning(-1);
    FSF_SetFontColor(bright * 0x5E / 255, bright * 0xD9 / 255, bright * 0x92 / 255, 0xFF);
    FSF_MoveFocus(1, 41.0f, 59.0f);
    FSF_Print("\201\242"); /* triangle mark */
    FSF_SetFontColor(c, c, c, 0xFF);
    FSF_MoveFocus(1, 57.0f, 59.0f);
    FSF_Print(" button");
    FSF_ChangeCamera(prevCamera);
    alpha = work->unk4 * 127 / 4 + 0x80;
    if (work->state < 3) {
        D_006C53A0.unk18 = alpha;
        WIN_NormalDraw(&D_006C53A0);
        param.unk0 = 0x48A;
        param.unk4 = 0xA0;
        param.unk8 = 5;
        param.unkC = 0x38;
        param.unk10 = 0xF4;
        param.unk14 = 0x170;
        param.unk18 = alpha;
        param.unk1C = 0xFF;
        param.unk20 = 0x94;
        param.unk24 = D_006A8FA0;
        param.unk28 = (s32)D_006A94C8;
        param.unk2C = (s32)D_006A9650;
        param.unk30 = (s32)D_006A9AD0;
        param.unk34 = (s32)D_006A89C8;
        param.unk38 = D_006A9B08;
        WIN_Draw(&param);
        prim = B3D_Get2DDrawPrim(0x4E2);
        prim->unk8 &= ~1;
        for (i = 0; i < 7; i++) {
            prim = B3D_Get2DDrawPrim(i + 0x4E3);
            prim->unk8 &= ~1;
        }
        id = 0x4EA;
        for (row = 0; row < 8; row++) {
            for (col = 0; col < 8; col++) {
                prim = B3D_Get2DDrawPrim(id++);
                prim->unk8 &= ~1;
            }
        }
        quad = (WinQuadPrim *)B3D_Get2DDrawPrim(0x4E1);
        quad->unk8 &= ~1;
        prim = B3D_Get2DDrawPrim(0x4DB);
        prim->unk32 = -(work->cols * 0x1D + -0x74);
        prim->unk34 = 0x5E;
        prim->unk2E = (8 - work->cols) * 0x1D;
        prim->unk30 = work->rows * 0x1D;
        prim = B3D_Get2DDrawPrim(0x4DC);
        prim->unk32 = 0x74;
        prim->unk34 = -(work->rows * 0x1D + -0x5E);
        prim->unk2E = 0xE8;
        prim->unk30 = (8 - work->rows) * 0x1D;
        quad = (WinQuadPrim *)B3D_Get2DDrawPrim(0x492);
        quad->x[2] = quad->x[1] = quad->x[0] + (f32)(work->cols * 0x1D);
        quad->y[3] = quad->y[2] = quad->y[0] + (f32)(work->rows * 0x1D);
        quad->color[0].r = 0;
        quad->color[1].r = 0;
        quad->color[2].r = 0;
        quad->color[3].r = 0;
        quad->color[0].g = 0;
        quad->color[1].g = 0;
        quad->color[2].g = 0;
        quad->color[3].g = 0;
        quad->color[0].b = 0;
        quad->color[1].b = 0;
        quad->color[2].b = 0;
        quad->color[3].b = 0;
        if (stockOn == 0) {
            prim = B3D_Get2DDrawPrim(0x493);
            SOBI_HALF_RGB(prim->color);
            prim = B3D_Get2DDrawPrim(0x495);
            SOBI_HALF_RGB(prim->color);
            prim = B3D_Get2DDrawPrim(0x497);
            SOBI_HALF_RGB(prim->color);
            quad = (WinQuadPrim *)B3D_Get2DDrawPrim(0x496);
            quad->color[0].r >>= 1;
            quad->color[1].r >>= 1;
            quad->color[2].r >>= 1;
            quad->color[3].r >>= 1;
            quad->color[0].g >>= 1;
            quad->color[1].g >>= 1;
            quad->color[2].g >>= 1;
            quad->color[3].g >>= 1;
            quad->color[0].b >>= 1;
            quad->color[1].b >>= 1;
            quad->color[2].b >>= 1;
            quad->color[3].b >>= 1;
        }
        if (autoOn == 0) {
            prim = B3D_Get2DDrawPrim(0x494);
            SOBI_HALF_RGB(prim->color);
            prim = B3D_Get2DDrawPrim(0x498);
            SOBI_HALF_RGB(prim->color);
            prim = B3D_Get2DDrawPrim(0x49A);
            SOBI_HALF_RGB(prim->color);
            quad = (WinQuadPrim *)B3D_Get2DDrawPrim(0x499);
            quad->color[0].r >>= 1;
            quad->color[1].r >>= 1;
            quad->color[2].r >>= 1;
            quad->color[3].r >>= 1;
            quad->color[0].g >>= 1;
            quad->color[1].g >>= 1;
            quad->color[2].g >>= 1;
            quad->color[3].g >>= 1;
            quad->color[0].b >>= 1;
            quad->color[1].b >>= 1;
            quad->color[2].b >>= 1;
            quad->color[3].b >>= 1;
        }
        return;
    }
    D_006C53A0.unk18 = alpha;
    WIN_NormalDraw(&D_006C53A0);
    param.unk0 = 0x48A;
    param.unk4 = 0xA0;
    param.unk8 = 5;
    param.unkC = 0x38;
    param.unk10 = 0xF4;
    param.unk14 = 0x170;
    param.unk1C = 0xFF;
    param.unk20 = 0x94;
    param.unk24 = D_006A8FA0;
    param.unk28 = (s32)D_006A94C8;
    param.unk2C = (s32)D_006A9650;
    param.unk30 = (s32)D_006A9AD0;
    param.unk34 = (s32)D_006A89C8;
    param.unk38 = D_006A9B08;
    if (SUBGAMEN_SelectBusoWinIsEnd() == 0) {
        param.unk18 = alpha / 2;
    } else {
        param.unk18 = alpha;
    }
    WIN_Draw(&param);
    prim = B3D_Get2DDrawPrim(0x4E2);
    prim->unk32 = -(work->cursorX + -0x7A);
    prim->unk34 = -(work->cursorY + -0xB8);
    if (work->state != 3) {
        prim->unk8 &= ~1;
    }
    for (i = 0; i < 7; i++) {
        prim = B3D_Get2DDrawPrim(i + 0x4E3);
        prim->unk8 &= ~1;
    }
    id = 0x4EA;
    for (row = 0; row < 8; row++) {
        for (col = 0; col < 8; col++) {
            prim = B3D_Get2DDrawPrim(id++);
            prim->unk8 &= ~1;
        }
    }
    if (work->selPiece == 0xFF || SUBGAMEN_SelectBusoWinIsEnd() == 0) {
        work->unk24 = 0.0f;
    }
    for (i = 0; i < 7; i++) {
        piece = &work->pieces[i];
        if (piece->item == 0xFFFF) {
            continue;
        }
        prim = B3D_Get2DDrawPrim(piece->prim);
        size = &D_006A89F0[SOBI_PIECE_KIND(piece->item)];
        prim->unk28 = piece->tex;
        prim->unk2A = size->u;
        prim->unk2C = size->v;
        prim->unk2E = size->width;
        prim->unk30 = size->height;
        prim->unk32 = -(piece->x * 0x1D + -0x74);
        prim->unk34 = -(piece->y * 0x1D + -0x5E);
        prim->unk48 = 65535.0f;
        prim->unkE = 0x9C;
        prim->unk8 |= 1;
        if (work->selPiece == i) {
            prim->color.r = alpha;
            prim->color.g = alpha;
            prim->color.b = alpha;
            prim->color.a = (cosf(work->unk24) + 1.0f) * 0.5f * 127.0f + 128.0f;
        }
    }
    if (work->selPiece != 0xFF) {
        prim = B3D_Get2DDrawPrim(work->pieces[work->selPiece].prim);
        if (work->pieces[work->selPiece].tex == -1) {
            prim->unk8 &= ~1;
        } else {
            prim->unk32 = -(work->pieceX + -0x7A);
            prim->unk34 = -(work->pieceY + -0xB8);
            prim->unk48 = 65535.0f;
            prim->unkE = 0x9E;
        }
        quad = (WinQuadPrim *)B3D_Get2DDrawPrim(0x4E1);
        quad->unk8 &= ~1;
    } else {
        quad = (WinQuadPrim *)B3D_Get2DDrawPrim(0x4E1);
        if (work->cursorX >= 6 && work->cursorX <= 0x8A && work->cursorY >= 0x11 && work->cursorY <= 0x4E) {
            quad->x[0] = 11.0f;
            quad->y[0] = 73.0f;
            quad->x[1] = 143.0f;
            quad->y[1] = 73.0f;
            quad->x[2] = 143.0f;
            quad->y[2] = 134.0f;
            quad->x[3] = 11.0f;
            quad->y[3] = 134.0f;
            if (stockOn == 0) {
                quad->unk8 &= ~1;
            }
        } else if (work->cursorX >= 0x90 && work->cursorX <= 0xEE && work->cursorY >= 0x11 && work->cursorY <= 0x4E) {
            quad->x[0] = 149.0f;
            quad->y[0] = 73.0f;
            quad->x[1] = 243.0f;
            quad->y[1] = 73.0f;
            quad->x[2] = 243.0f;
            quad->y[2] = 134.0f;
            quad->x[3] = 149.0f;
            quad->y[3] = 134.0f;
            if (autoOn == 0) {
                quad->unk8 &= ~1;
            }
        } else {
            quad->unk8 &= ~1;
        }
    }
    WIN_CursorAnim(0x4E1, (B3dRGBA *)(D_006A94C8 + 0x168), work->unk3, alpha);
    if (stockOn == 0) {
        prim = B3D_Get2DDrawPrim(0x493);
        SOBI_HALF_RGB(prim->color);
        prim = B3D_Get2DDrawPrim(0x495);
        SOBI_HALF_RGB(prim->color);
        prim = B3D_Get2DDrawPrim(0x497);
        SOBI_HALF_RGB(prim->color);
        quad = (WinQuadPrim *)B3D_Get2DDrawPrim(0x496);
        quad->color[0].r >>= 1;
        quad->color[1].r >>= 1;
        quad->color[2].r >>= 1;
        quad->color[3].r >>= 1;
        quad->color[0].g >>= 1;
        quad->color[1].g >>= 1;
        quad->color[2].g >>= 1;
        quad->color[3].g >>= 1;
        quad->color[0].b >>= 1;
        quad->color[1].b >>= 1;
        quad->color[2].b >>= 1;
        quad->color[3].b >>= 1;
    }
    if (autoOn == 0) {
        prim = B3D_Get2DDrawPrim(0x494);
        SOBI_HALF_RGB(prim->color);
        prim = B3D_Get2DDrawPrim(0x498);
        SOBI_HALF_RGB(prim->color);
        prim = B3D_Get2DDrawPrim(0x49A);
        SOBI_HALF_RGB(prim->color);
        quad = (WinQuadPrim *)B3D_Get2DDrawPrim(0x499);
        quad->color[0].r >>= 1;
        quad->color[1].r >>= 1;
        quad->color[2].r >>= 1;
        quad->color[3].r >>= 1;
        quad->color[0].g >>= 1;
        quad->color[1].g >>= 1;
        quad->color[2].g >>= 1;
        quad->color[3].g >>= 1;
        quad->color[0].b >>= 1;
        quad->color[1].b >>= 1;
        quad->color[2].b >>= 1;
        quad->color[3].b >>= 1;
    }
    prim = B3D_Get2DDrawPrim(0x4DB);
    colors = (B3dRGBA *)(D_006A94C8 + 0xD2);
    prim->unk32 = -(work->cols * 0x1D + -0x74);
    prim->unk34 = 0x5E;
    prim->unk2E = (8 - work->cols) * 0x1D;
    prim->unk30 = work->rows * 0x1D;
    prim = B3D_Get2DDrawPrim(0x4DC);
    prim->unk32 = 0x74;
    prim->unk34 = -(work->rows * 0x1D + -0x5E);
    prim->unk2E = 0xE8;
    prim->unk30 = (8 - work->rows) * 0x1D;
    quad = (WinQuadPrim *)B3D_Get2DDrawPrim(0x492);
    quad->x[2] = quad->x[1] = quad->x[0] + (f32)(work->cols * 0x1D);
    quad->y[3] = quad->y[2] = quad->y[0] + (f32)(work->rows * 0x1D);
    if (work->unk1C != 0 || SUBGAMEN_SelectBusoWinIsEnd() == 0) {
        work->unk8 = 0;
    } else {
        work->unk8 = (work->unk8 + 1) % 180;
    }
    if (work->unk8 < 90) {
        quad->color[0].r = colors[0].r * work->unk8 / 90 * alpha / 255;
        quad->color[1].r = colors[3].r * work->unk8 / 90 * alpha / 255;
        quad->color[2].r = colors[2].r * work->unk8 / 90 * alpha / 255;
        quad->color[3].r = colors[1].r * work->unk8 / 90 * alpha / 255;
        quad->color[0].g = colors[0].g * work->unk8 / 90 * alpha / 255;
        quad->color[1].g = colors[3].g * work->unk8 / 90 * alpha / 255;
        quad->color[2].g = colors[2].g * work->unk8 / 90 * alpha / 255;
        quad->color[3].g = colors[1].g * work->unk8 / 90 * alpha / 255;
        quad->color[0].b = colors[0].b * work->unk8 / 90 * alpha / 255;
        quad->color[1].b = colors[3].b * work->unk8 / 90 * alpha / 255;
        quad->color[2].b = colors[2].b * work->unk8 / 90 * alpha / 255;
        quad->color[3].b = colors[1].b * work->unk8 / 90 * alpha / 255;
    } else {
        quad->color[0].r = colors[0].r * (180 - work->unk8) / 90 * alpha / 255;
        quad->color[1].r = colors[3].r * (180 - work->unk8) / 90 * alpha / 255;
        quad->color[2].r = colors[2].r * (180 - work->unk8) / 90 * alpha / 255;
        quad->color[3].r = colors[1].r * (180 - work->unk8) / 90 * alpha / 255;
        quad->color[0].g = colors[0].g * (180 - work->unk8) / 90 * alpha / 255;
        quad->color[1].g = colors[3].g * (180 - work->unk8) / 90 * alpha / 255;
        quad->color[2].g = colors[2].g * (180 - work->unk8) / 90 * alpha / 255;
        quad->color[3].g = colors[1].g * (180 - work->unk8) / 90 * alpha / 255;
        quad->color[0].b = colors[0].b * (180 - work->unk8) / 90 * alpha / 255;
        quad->color[1].b = colors[3].b * (180 - work->unk8) / 90 * alpha / 255;
        quad->color[2].b = colors[2].b * (180 - work->unk8) / 90 * alpha / 255;
        quad->color[3].b = colors[1].b * (180 - work->unk8) / 90 * alpha / 255;
    }
}
