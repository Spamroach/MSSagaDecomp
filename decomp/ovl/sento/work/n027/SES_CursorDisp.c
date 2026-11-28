#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern Task *D_005950B4;
typedef struct SesMainWork { u8 unk0; u8 unk1; u8 step; u8 unk3; u8 unk4; u8 unk5; u8 unk6; u8 pad7[3]; u8 unkA; } SesMainWork;
typedef struct SesCursor { u8 unk0; u8 unk1; s8 unk2; s8 unk3; u16 unk4; u16 prim; u8 partMask; u8 pad9[3]; B3dV3d pos[4]; f32 unk3C[3][12]; f32 color[4]; f32 colorStep[4]; } SesCursor;
typedef struct SesCursorPart { s16 unk0; s16 primOfs; s16 unk4; s16 unk6; } SesCursorPart;
typedef struct SesCursorFrame { u8 unk0; u8 unk1; u16 unk2; u16 unk4; u16 unk6; u16 unk8; s8 unkA; s8 unkB; } SesCursorFrame;
typedef struct WincmnTekiEntry { u16 id; u8 pad2[8]; u16 status; u8 padC[4]; } WincmnTekiEntry;
extern SesCursor D_005DD9F0[11];
extern SesCursorPart D_00595310[5];
extern SesCursorFrame D_00599DF0[4];
extern B3dRGBA D_00599E20[2];
extern B3dRGBA D_00599E28[2];
extern s32 win_texHIdxList[];
extern s32 SES_GetModelID(u8 slot);
extern s8 Sento_GetTekiKodo(u8 no);
extern s32 SentoNaibu_GetNowCharge(u8 id);
/* code */
/* Shows a battle cursor over every unit in the 0xFF-terminated list and erases the cursors left over. */
void SES_CursorDisp(u8 *list)
{
    u8 count = 0;
    u8 i = 0;
    SesMainWork *work = (SesMainWork *)D_005950B4->state;
    SesCursor *cursor = D_005DD9F0;
    SesCursorFrame *frame;
    SesCursorPart *part;
    B3dRGBA *from;
    B3dRGBA *to;
    B3d2DDrawPrim *prim;
    WincmnTekiEntry *unit;
    B3dAlignedMatrix ltm;
    B3dV3d screen;
    B3dV3d view;
    s32 j;
    u8 freeMark;

    for (i = 0; i < 11 && *list != 0xFF; list++, cursor++, count++, i++) {
        if (*list == cursor->unk1) {
            continue;
        }
        B3D_ModelGetLTM(SES_GetModelID(*list), 3, &ltm);
        B3D_WorldToScreenPos(&screen, &view, &ltm.m.pos, 1, 3);
        frame = D_00599DF0;
        if (*list < 6) {
            from = &D_00599E20[0];
            to = &D_00599E28[0];
        } else {
            from = &D_00599E20[1];
            to = &D_00599E28[1];
        }
        for (j = 0; j < 4; j++, frame++) {
            if (j == 3 && *list < 6) {
                break;
            }
            prim = B3D_Get2DDrawPrim(cursor->prim + j);
            prim->unk8 = (frame->unk1 << 4) | 0x501;
            prim->unkC = 3;
            prim->unk28 = frame->unk0 + 0xA7;
            prim->unkD = 1;
            prim->unkE = 0xFE;
            prim->unkF = 3;
            prim->unk2A = frame->unk2;
            prim->unk2C = frame->unk4;
            prim->unk2E = frame->unk6;
            prim->unk30 = frame->unk8;
            prim->unk32 = frame->unk6 >> 1;
            prim->unk34 = frame->unk8 >> 1;
            prim->x = cursor->pos[j].x = screen.x + frame->unkA;
            prim->y = cursor->pos[j].y = screen.y + frame->unkB;
            prim->unk48 = cursor->pos[j].z = screen.z;
            prim->unk38 = 1.0f;
            prim->unk3C = 0;
            if (j < 3) {
                prim->color.r = from->r;
                prim->color.g = from->g;
                prim->color.b = from->b;
                prim->color.a = from->a;
            } else {
                prim->color.r = 0xFF;
                prim->color.g = 0xFF;
                prim->color.b = 0xFF;
                prim->color.a = 0xFF;
            }
            if (cursor->unk1 == 0xFF) {
                B3D_Link2DDrawPrim(cursor->prim + j);
            }
        }
        cursor->unk1 = *list;
        cursor->unk4 = 0;
        cursor->color[0] = from->r;
        cursor->color[1] = from->g;
        cursor->color[2] = from->b;
        cursor->color[3] = from->a;
        cursor->unk3C[1][3] = -1.5680001f;
        cursor->unk3C[1][6] = 1.5680001f;
        cursor->unk3C[0][3] = -1.5680001f;
        cursor->unk3C[0][6] = 1.5680001f;
        cursor->unk3C[2][3] = 0.098000005f;
        cursor->unk3C[2][6] = -0.098000005f;
        cursor->colorStep[0] = (f32)(to->r - from->r) * 0.0625f;
        cursor->colorStep[1] = (f32)(to->g - from->g) * 0.0625f;
        cursor->colorStep[2] = (f32)(to->b - from->b) * 0.0625f;
        cursor->colorStep[3] = (f32)(to->a - from->a) * 0.0625f;
        if (cursor->partMask != 0) {
            part = D_00595310;
            for (j = 0; j < 5; j++, part++) {
                if ((cursor->partMask >> j) & 1) {
                    B3D_UnLink2DDrawPrim(cursor->prim + 4 + part->primOfs);
                }
            }
        }
        cursor->partMask = 0;
        if (*list >= 6) {
            cursor->unk2 = Sento_GetTekiKodo(*list - 6);
            cursor->unk3 = SentoNaibu_GetNowCharge(*list);
            unit = &((WincmnTekiEntry *)0x01FEFF00)[*list];
            if (unit->status & 4) {
                cursor->partMask |= 1;
            } else {
                if (unit->status & 2) {
                    cursor->partMask |= 2;
                }
                if (unit->status & 1) {
                    cursor->partMask |= 4;
                }
            }
            if (unit->status & 0x10) {
                cursor->partMask |= 8;
            } else if (unit->status & 0x20) {
                cursor->partMask |= 0x10;
            }
            part = D_00595310;
            for (j = 0; j < 5; j++, part++) {
                if ((cursor->partMask >> j) & 1) {
                    prim = B3D_Get2DDrawPrim(cursor->prim + 4 + part->primOfs);
                    prim->unkC = 3;
                    prim->unk8 = 0x501;
                    prim->unk28 = win_texHList[win_texHIdxList[part->unk0]];
                    prim->unkD = 1;
                    prim->unkE = 0xFE;
                    prim->unkF = 3;
                    prim->unk2A = 0;
                    prim->unk2C = 0;
                    prim->unk2E = 0x18;
                    prim->unk30 = 0x18;
                    prim->unk32 = 0xC;
                    prim->unk34 = 0xC;
                    prim->x = screen.x + part->unk4;
                    prim->y = screen.y + part->unk6;
                    prim->unk48 = screen.z;
                    prim->unk38 = 1.0f;
                    prim->unk3C = 0;
                    prim->color.r = 0xFF;
                    prim->color.g = 0xFF;
                    prim->color.b = 0xFF;
                    prim->color.a = 0xFF;
                    B3D_Link2DDrawPrim(cursor->prim + 4 + part->primOfs);
                }
            }
        } else {
            cursor->unk3 = cursor->unk2 = -1;
        }
    }
    if (count != 0) {
        freeMark = 0xFF;
        for (; count < 11; count++, cursor++) {
            if (cursor->unk1 != freeMark) {
                for (j = 0; j < 4; j++) {
                    if (j == 3 && cursor->unk1 < 6) {
                        break;
                    }
                    B3D_UnLink2DDrawPrim(cursor->prim + j);
                }
                if (cursor->unk1 >= 6) {
                    part = D_00595310;
                    for (j = 0; j < 5; j++, part++) {
                        if ((cursor->partMask >> j) & 1) {
                            B3D_UnLink2DDrawPrim(cursor->prim + 4 + part->primOfs);
                        }
                    }
                }
                cursor->partMask = 0;
                cursor->unk1 = 0xFF;
            }
        }
        work->unk4 = 1;
    }
}
