/* NONMATCHING. Reproduce from decomp with
 * py -3 tools/check.py --module sento --stage ovl/sento/nonmatching/func_00582E60.c --diff
 *
 * Of 516 words, only the following pair differs. Retail emits
 *   00583128  AFA3009C  sw    v1, 0x9C(sp)   (f4.y)
 *   0058312C  240600FF  addiu a2, zero, 255  (alpha divisor)
 * and this draft emits them in reverse order. The preceding addu has no delay
 * slot. No direct branch or jump in sento targets either word. With a valid
 * stack and sequential execution the two orders leave the same register and
 * memory state. This observation does not count as a byte match.
 *
 * In ee-gcc 2.95.3-136 the scheduler lets the divisor overwrite a2 one tick
 * after lh v1, 0(a2). The store must wait two ticks for v1. CmdBright keeps
 * the brightness calculation inside the draw loop without a dead store.
 * Sharing val between state and cursor X changes register allocation.
 * A long Y temporary extends the state live range from 18 to 19 instructions
 * in the local allocation dump, but adds dsll32/dsra32 and grows the function
 * from 2064 to 2072 bytes. Check both the schedule and size on future attempts.
 */
#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct WincmnF4Data { B3dRGBA color; s16 x; s16 y; s16 w; s16 h; u8 prio; u8 padD[5]; } WincmnF4Data;
typedef struct SntCmdWork { u8 state; u8 id; u8 unk2; u8 unk3; u8 unk4; s8 unk5; s8 unk6; s8 unk7; s8 unk8; s8 unk9; u8 padA[2]; s32 suspend; s32 disp; s32 cmdOk[8]; s16 unk34; u8 pad36[2]; s32 result; s32 unk3C; u32 unk40; } SntCmdWork;
extern u8 D_005C8340[];
extern WincmnF4Data D_005C8108[];
extern WincmnG4Data D_005C81B0[];
extern WincmnFT4Data D_005C82E0[];
extern char *D_005C8360[8];
extern void func_00583670(s32 step, s16 *x, s16 *y);
extern void func_005836D0(s32 side, s32 page, s16 *x, s16 *y, s16 *pri, f32 *scale, s32 *alpha);
/* Brightness of a command entry: halved when the command cannot be used. */
static inline u8 CmdBright(u8 bright, s32 disabled)
{
    u8 col;

    if (disabled == 0) {
        col = bright;
    } else {
        col = bright >> 1;
    }
    return col;
}
/* code */
/* Draws the battle command menu: the two command wheels, the cursor frame and the command names. */
void func_00582E60(SntCmdWork *work)
{
    s32 textX[8] = { 10, 10, 10, 10, 10, 10, 10, 10 };
    s32 slotAlpha[2];
    s16 slotX[2];
    s16 slotY[2];
    s16 slotPri[2];
    s16 posX[2];
    s16 posY[2];
    f32 slotScale[2];
    WincmnF4Param f4;
    WincmnG4Param g4;
    WincmnFT4Param ft4;
    s16 baseX;
    s16 baseY;
    u8 bright;
    u8 alpha;
    s32 f4Count;
    s32 g4Count;
    s32 ft4Count;
    s32 prim;
    s32 n;
    s32 i;
    s32 k;
    s32 pri;
    s32 camera;
    s32 offY;
    u8 col;
    s32 val;
    WincmnF4Data *cursor;
    B3d2DDrawPrim *cursorPrim;

    if (work->disp == 0) {
        prim = work->unk34;
        for (n = 0; n < 25; n++) {
            switch (D_005C8340[n]) {
            case 0:
                cursorPrim = B3D_Get2DDrawPrim(prim);
                cursorPrim->unk8 &= ~1;
                break;
            case 2:
                cursorPrim = B3D_Get2DDrawPrim(prim);
                cursorPrim->unk8 &= ~1;
                break;
            case 1:
                B3D_Get2DDrawPrim(prim)->unk8 &= ~1;
                break;
            }
            prim++;
        }
        return;
    }

    alpha = work->unk6 * 255 / 8;
    bright = work->unk7 * 127 / 4 - 128;
    n = 0;
    prim = work->unk34;
    func_00583670(work->unk6, &baseX, &baseY);
    func_005836D0(0, work->unk5, &slotX[0], &slotY[0], &slotPri[0], &slotScale[0], &slotAlpha[0]);
    ft4Count = 0;
    func_005836D0(1, work->unk5, &slotX[1], &slotY[1], &slotPri[1], &slotScale[1], &slotAlpha[1]);
    posX[0] = baseX + slotX[0] + 0x2B;
    posY[0] = baseY + slotY[0] + 0x3C;
    posX[1] = baseX + slotX[1] + 0x2B;
    posY[1] = baseY + slotY[1] + 0x3C;
    g4Count = 0;
    f4Count = 0;
    g4.offX = -0x2B;
    g4.offY = -0x3C;

    for (i = 0; i < 2; i++) {
        f4.x = g4.x = ft4.x = posX[i];
        f4.y = g4.y = ft4.y = posY[i];
        val = work->state;
        pri = (val == 3) ? slotPri[i] - 0x14 : slotPri[i];
        f4.prio = g4.prio = ft4.prio = pri;
        f4.unk1C = g4.scale = ft4.unk1C = slotScale[i];
        f4.alpha = g4.alpha = ft4.alpha = alpha * slotAlpha[i] / 255;
        col = CmdBright(bright, 0);
        f4.bright = g4.bright = ft4.bright = col;
        for (k = 0; k < 12; k++) {
            switch (D_005C8340[n++]) {
            case 0:
                f4.data = &D_005C8108[f4Count++];
                f4.primId = prim;
                WINCMN_DrawF4(&f4);
                break;
            case 1:
                g4.data = &D_005C81B0[g4Count++];
                g4.primId = prim;
                WINCMN_DrawG4(&g4);
                break;
            case 2:
                ft4.data = &D_005C82E0[ft4Count++];
                ft4.primId = prim;
                WINCMN_DrawFT4(&ft4);
                break;
            }
            prim++;
        }
    }

    cursor = &D_005C8108[f4Count];
    cursorPrim = B3D_Get2DDrawPrim(prim);
    val = posX[work->unk2];
    f4.x = val;
    f4.y = posY[work->unk2];
    f4.prio = slotPri[work->unk2];
    f4.unk1C = slotScale[work->unk2];
    f4.alpha = alpha;
    f4.bright = bright;
    f4.primId = prim;
    f4.data = cursor;
    WINCMN_DrawF4(&f4);
    if (work->unk8 <= 32) {
        cursorPrim->color.r = cursor->color.r * work->unk8 / 32 * alpha / 255;
        cursorPrim->color.g = cursor->color.g * work->unk8 / 32 * alpha / 255;
        cursorPrim->color.b = cursor->color.b * work->unk8 / 32 * alpha / 255;
    } else {
        cursorPrim->color.r = cursor->color.r * (64 - work->unk8) / 32 * alpha / 255;
        cursorPrim->color.g = cursor->color.g * (64 - work->unk8) / 32 * alpha / 255;
        cursorPrim->color.b = cursor->color.b * (64 - work->unk8) / 32 * alpha / 255;
    }
    cursorPrim->color.a = alpha;
    offY = work->unk3 * 0x17 - 0x3C;
    cursorPrim->unk34 = -(cursor->y + offY);

    for (i = 0; i < 2; i++) {
        FSF_SetDispArea(posX[i] - 0x2B, posY[i] - 0x3C, 0x57, 0x79, 0);
        FSF_SetFont(1);
        FSF_SetCanning(-1);
        FSF_SetPriority((work->state != 3) ? slotPri[i] + 4 : slotPri[i] - 0x10);
        camera = FSF_ChangeCamera(work->unk3C);
        for (k = 0; k < 4; k++) {
            col = CmdBright(bright, work->cmdOk[i * 4 + k]);
            FSF_SetFontColor(col, col, col, alpha * slotAlpha[i] / 255);
            FSF_MoveFocus(1, textX[i * 4 + k], 0x1E + k * 0x17);
            FSF_Print("%s", D_005C8360[i * 4 + k]);
        }
        FSF_ChangeCamera(camera);
    }
}
