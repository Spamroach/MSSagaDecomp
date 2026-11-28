#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SesCursor { u8 unk0; u8 unk1; s8 unk2; s8 unk3; u16 unk4; u16 prim; u8 partMask; u8 pad9[3]; B3dV3d pos[4]; f32 unk3C[3][12]; f32 color[4]; f32 colorStep[4]; } SesCursor;
extern SesCursor D_005DD9F0[11];
extern u8 sntwin_numberR[];
extern u8 sntwin_numberG[];
extern u8 sntwin_numberB[];
extern char D_0059B040[][4];
/* code */
/* Animates the battle cursors (colour pulse, sliding parts) and prints the label/number next to the enemy cursors. */
void func_005363D8(void)
{
    SesCursor *cursor = D_005DD9F0;
    B3d2DDrawPrim *prim;
    s32 fontSet = 0;
    u8 color;
    u8 i;

    for (i = 0; i < 11; i++, cursor++) {
        if (cursor->unk1 == 0xFF) {
            continue;
        }
        if (cursor->unk4 == 0x10) {
            cursor->colorStep[0] = -cursor->colorStep[0];
            cursor->colorStep[1] = -cursor->colorStep[1];
            cursor->colorStep[2] = -cursor->colorStep[2];
            cursor->colorStep[3] = -cursor->colorStep[3];
        } else if (cursor->unk4 >= 0x20) {
            cursor->unk3C[1][3] = cursor->unk3C[0][3];
            cursor->unk3C[1][6] = cursor->unk3C[0][6];
            cursor->colorStep[0] = -cursor->colorStep[0];
            cursor->colorStep[1] = -cursor->colorStep[1];
            cursor->colorStep[2] = -cursor->colorStep[2];
            cursor->colorStep[3] = -cursor->colorStep[3];
            cursor->unk4 = 0;
        }
        cursor->color[0] += cursor->colorStep[0];
        cursor->color[1] += cursor->colorStep[1];
        cursor->color[2] += cursor->colorStep[2];
        cursor->color[3] += cursor->colorStep[3];
        if (cursor->unk4 != 0x10) {
            cursor->unk3C[1][3] += cursor->unk3C[2][3];
            cursor->unk3C[1][6] += cursor->unk3C[2][6];
        }
        prim = B3D_Get2DDrawPrim(cursor->prim);
        prim->color.r = cursor->color[0];
        prim->color.g = cursor->color[1];
        prim->color.b = cursor->color[2];
        prim->color.a = cursor->color[3];
        prim = B3D_Get2DDrawPrim(cursor->prim + 1);
        prim->x += cursor->unk3C[1][3];
        prim = B3D_Get2DDrawPrim(cursor->prim + 2);
        prim->x += cursor->unk3C[1][6];
        if (cursor->unk1 >= 6) {
            prim = B3D_Get2DDrawPrim(cursor->prim + 3);
            if (!fontSet) {
                FSF_SetDispArea(0, 0, 0x200, 0x1C0, 0);
                FSF_SetFont(1);
                FSF_SetPriority(0xFF);
                fontSet = 1;
            }
            if (cursor->unk2 < 0) {
                /* "×" */
                FSF_PrintPos(cursor->pos[3].x + 8.0f - (prim->unk2E >> 1),
                             cursor->pos[3].y + 2.0f - (prim->unk30 >> 1) + 1.0f, "\x81\x7E");
            } else {
                color = cursor->unk3;
                if (cursor->unk3 >= 11) {
                    color = 10;
                }
                FSF_SetFontColor(sntwin_numberR[color], sntwin_numberG[color], sntwin_numberB[color], 0xFF);
                FSF_PrintPos(cursor->pos[3].x + 8.0f - (prim->unk2E >> 1),
                             cursor->pos[3].y + 2.0f - (prim->unk30 >> 1) + 1.0f, D_0059B040[cursor->unk2]);
                FSF_PrintPos(cursor->pos[3].x + 40.0f - (prim->unk2E >> 1),
                             cursor->pos[3].y + 2.0f - (prim->unk30 >> 1) + 1.0f, "%2d", cursor->unk3);
            }
        }
        cursor->unk4++;
    }
}
