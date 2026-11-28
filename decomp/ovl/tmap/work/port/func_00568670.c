#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */
extern char D_005917D8[];
extern char D_00591948[];
extern s16 D_00590D48[];
extern void INPUTNAME_Reset(void);
extern void func_6A0820(s32 primId, B3dRGBA *colors, s32 frame, s32 alpha);
extern u8 D_00590D60[];
extern u8 D_00590F30[];
extern s32 win_texHTop;
extern void func_69C0A0(s32 flag);
typedef struct WinQuadPrim { u8 pad0[8]; u16 unk8; u8 padA[2]; u8 unkC; u8 unkD; u8 unkE; u8 unkF; u8 pad10[8]; B3dRGBA color[4]; u8 pad28[0x30]; s16 u[4]; s16 v[4]; f32 x[4]; f32 y[4]; u8 pad88[0x10]; s16 unk98; } WinQuadPrim;
extern char D_005918C0[][3];
extern char D_00591890[];
typedef struct WinDrawParam { s32 unk0; s32 unk4; s32 unk8; s32 unkC; s32 unk10; s32 unk14; s32 unk18; s32 unk1C; s32 unk20; u8 *unk24; s32 unk28; s32 unk2C; s32 unk30; s32 unk34; u8 *unk38; } WinDrawParam;
#define FSF_MOVE_FOCUS(x, y, mode) ((void (*)(f32, f32, s32))FSF_MoveFocus)(x, y, mode)
typedef struct WinDrawInitParam { s32 unk0; s32 unk4; s32 unk8; s32 unkC; s32 unk10; u8 *unk14; s32 unk18; u8 *unk1C; s32 unk20; s32 unk24; s32 unk28; } WinDrawInitParam;
extern void func_69F178(WinDrawInitParam *param);
extern s32 func_69C168(void);
extern s16 D_00590D50[];
extern s16 D_00590D40[];
extern u8 D_005916B0[][16];
extern void func_69F370(WinDrawParam *param);
extern u8 D_005916D0[];
extern char D_00591750[][3];
extern void func_69C1B8(void);
extern s16 D_00591692[];
extern void func_69C0B8(s32 frames);
typedef struct InputNameWork { u8 state; u8 suspend; u8 tab; u8 mode; u8 name[0x12]; s16 unk16; s16 cursorAnim; s16 cursor; s16 col; s16 row; s32 titleMsg; s32 readId; s32 texture[2]; s32 result; s32 primBase; s32 unk38; s32 unk3C; } InputNameWork;
extern char *strncpy(char *dst, const char *src, u32 n);
extern void *func_69C5B0(void *file, s32 index);
extern u8 D_005916F0[];
extern u8 D_00590D80[];
extern char D_00591808[][3];
/* code */
/* Task of the name input screen: loads its textures, handles the character table input and draws the screen. */
void func_00568670(Task *task)
{
    char buf[16];
    WinDrawInitParam init;
    WinDrawParam param;
    InputNameWork *work;
    WinQuadPrim *quad;
    B3d2DDrawPrim *prim;
    s32 handle;
    s32 old;
    s32 i;
    s32 found;
    s32 x;
    s32 prevCamera;
    s32 alpha;
    s32 row;
    s32 y;
    s32 idx;

    work = (InputNameWork *)task->state;
    switch (work->state) {
    case 0:
        work->suspend = 0;
        work->cursorAnim = 0;
        work->tab = 0;
        work->cursor = 0;
        work->col = 0;
        work->row = 0;
        work->unk16 = 4;
        work->state = 1;
        func_69C0B8(6);
        func_69C0A0(0);
    case 1:
        work->readId = _DISC_RegistReadFile(0x1C2, 4, 0xFFFFFFFF);
        if (work->readId != -1) {
            work->state = 2;
        }
        break;
    case 2:
        if (DISC_ReadEndChk(work->readId) == 1) {
            handle = FIFO_GetHandle(DISC_GetFifoId(0x1C2));
            FIFO_LockMemory(handle);
            work->texture[0] = B3D_SetImageTexture(FIFO_GetAddress(handle), 1, 0, -1, win_texHTop + 0x4F);
            FIFO_UnLockMemory(handle);
            FIFO_OpenMemory(handle);
            work->readId = -1;
            work->state = 3;
        }
        break;
    case 3:
        work->readId = _DISC_RegistReadFile(work->titleMsg, 4, 0xFFFFFFFF);
        if (work->readId != -1) {
            work->state = 4;
        }
        break;
    case 4:
        if (DISC_ReadEndChk(work->readId) == 1) {
            handle = FIFO_GetHandle(DISC_GetFifoId(work->titleMsg));
            FIFO_LockMemory(handle);
            if (work->mode == 0) {
                work->texture[1] = B3D_SetImageTexture(func_69C5B0(FIFO_GetAddress(handle), 0), 1, 0, -1, win_texHTop + 0x50);
            } else {
                work->texture[1] = B3D_SetImageTexture(FIFO_GetAddress(handle), 1, 0, -1, win_texHTop + 0x50);
            }
            FIFO_UnLockMemory(handle);
            FIFO_OpenMemory(handle);
            work->readId = -1;
            init.unk0 = work->unk3C;
            init.unk4 = work->primBase;
            init.unk8 = 0x200;
            init.unkC = 0x1C0;
            init.unk10 = 0x5A;
            init.unk14 = D_005916F0;
            init.unk18 = (s32)D_00590D60;
            init.unk1C = D_00590D80;
            init.unk20 = (s32)D_00590F30;
            init.unk24 = (s32)D_005916B0[work->mode];
            init.unk28 = (s32)D_005916D0;
            func_69F178(&init);
            B3D_Get2DDrawPrim(work->primBase + 0x59)->unk28 = work->texture[1];
            ((WinQuadPrim *)B3D_Get2DDrawPrim(work->primBase))->unk98 = work->texture[0];
            work->state = 5;
            func_69C0A0(1);
        }
        break;
    case 5:
        if (func_69C168() == 1) {
            func_69C1B8();
            work->state = 6;
        }
        break;
    case 6:
        if (sys_padRepeat[0] & 0x1000) {
            old = work->row;
            if (work->col == D_00590D40[work->tab]) {
                work->row = (old + 4) % 5;
            } else {
                work->row = (old - 1 + D_00590D48[work->tab]) % D_00590D48[work->tab];
            }
            if (!(sys_padTrig[0] & 0x1000)) {
                if (old < work->row) {
                    work->row = old;
                }
            }
            if (old != work->row) {
                SNDDRV_StartSound(0xFC);
            }
        } else if (sys_padRepeat[0] & 0x4000) {
            old = work->row;
            if (work->col == D_00590D40[work->tab]) {
                work->row = (old + 1) % 5;
            } else {
                work->row = (old + 1) % D_00590D48[work->tab];
            }
            if (!(sys_padTrig[0] & 0x4000)) {
                if (work->row < old) {
                    work->row = old;
                }
            }
            if (old != work->row) {
                SNDDRV_StartSound(0xFC);
            }
        } else if (sys_padRepeat[0] & 0x8000) {
            old = work->col;
            work->col = (old + D_00590D40[work->tab]) % (D_00590D40[work->tab] + 1);
            if (!(sys_padTrig[0] & 0x8000)) {
                if (old < work->col) {
                    work->col = old;
                }
            }
            if (old != work->col) {
                SNDDRV_StartSound(0xFC);
            }
            if (work->col != D_00590D40[work->tab]) {
                if (work->row >= D_00590D48[work->tab]) {
                    work->row = D_00590D48[work->tab] - 1;
                }
            } else if (work->row >= 5) {
                work->row = 4;
            }
        } else if (sys_padRepeat[0] & 0x2000) {
            old = work->col;
            work->col = (old + 1) % (D_00590D40[work->tab] + 1);
            if (!(sys_padTrig[0] & 0x2000)) {
                if (work->col < old) {
                    work->col = old;
                }
            }
            if (old != work->col) {
                SNDDRV_StartSound(0xFC);
            }
            if (work->col != D_00590D40[work->tab]) {
                if (work->row >= D_00590D48[work->tab]) {
                    work->row = D_00590D48[work->tab] - 1;
                }
            } else if (work->row >= 5) {
                work->row = 4;
            }
        } else if (sys_padTrig[0] & 4) {
            if (work->cursor > 0) {
                work->cursor--;
                SNDDRV_StartSound(0xFC);
            }
        } else if (sys_padTrig[0] & 8) {
            if (work->cursor < D_00590D50[work->mode] - 1) {
                work->cursor++;
                SNDDRV_StartSound(0xFC);
            }
        } else if (sys_padTrig[0] & 2) {
            work->tab = (work->tab + 1) % 3;
            SNDDRV_StartSound(0xFC);
            if (work->col != D_00590D40[work->tab]) {
                if (work->row >= D_00590D48[work->tab]) {
                    work->row = D_00590D48[work->tab] - 1;
                }
            }
        } else if (sys_padTrig[0] & 1) {
            work->tab = (work->tab + 2) % 3;
            SNDDRV_StartSound(0xFC);
            if (work->col != D_00590D40[work->tab]) {
                if (work->row >= D_00590D48[work->tab]) {
                    work->row = D_00590D48[work->tab] - 1;
                }
            }
        } else if (sys_padTrig[0] & 0x800) {
            if (strncmp((char *)work->name, "                  ", D_00590D50[work->mode]) != 0) {
                work->result = 10;
                work->state = 7;
                SNDDRV_StartSound(0xFD);
            } else {
                SNDDRV_StartSound(0xFF);
            }
        } else if (sys_padTrig[0] & 0x80) {
            found = 0;
            for (i = work->cursor; i < D_00590D50[work->mode]; i++) {
                if (strncmp((char *)&work->name[i], " ", 1) != 0) {
                    found = 1;
                    break;
                }
            }
            if (found) {
                for (i = work->cursor; i < D_00590D50[work->mode] - 1; i++) {
                    strncpy((char *)&work->name[i], (char *)&work->name[i + 1], 1);
                }
                strncpy((char *)&work->name[D_00590D50[work->mode] - 1], " ", 1);
            } else {
                if (work->cursor > 0) {
                    work->cursor--;
                }
                strncpy((char *)&work->name[work->cursor], " ", 1);
            }
            SNDDRV_StartSound(0xFE);
        } else if (sys_padTrig[0] & 0x20) {
            work->result = 2;
            work->state = 7;
            SNDDRV_StartSound(0xFE);
        } else if (sys_padTrig[0] & 0x40) {
            if (work->col == D_00590D40[work->tab]) {
                if (work->row == 3) {
                    found = 0;
                    for (i = work->cursor; i < D_00590D50[work->mode]; i++) {
                        if (strncmp((char *)&work->name[i * 2], " ", 1) != 0) {
                            found = 1;
                            break;
                        }
                    }
                    if (found) {
                        for (i = work->cursor; i < D_00590D50[work->mode] - 1; i++) {
                            strncpy((char *)&work->name[i], (char *)&work->name[i + 1], 1);
                        }
                        strncpy((char *)&work->name[D_00590D50[work->mode] - 1], " ", 1);
                    } else {
                        if (work->cursor > 0) {
                            work->cursor--;
                        }
                        strncpy((char *)&work->name[work->cursor], " ", 1);
                    }
                    SNDDRV_StartSound(0xFD);
                } else if (work->row == 4) {
                    if (strncmp((char *)work->name, "                  ", D_00590D50[work->mode]) != 0) {
                        work->result = 10;
                        work->state = 7;
                        SNDDRV_StartSound(0xFD);
                    } else {
                        SNDDRV_StartSound(0xFF);
                    }
                } else {
                    work->tab = work->row;
                    SNDDRV_StartSound(0xFD);
                    if (work->col != D_00590D40[work->tab]) {
                        if (work->row >= D_00590D48[work->tab]) {
                            work->row = D_00590D48[work->tab] - 1;
                        }
                    }
                }
            } else {
                SNDDRV_StartSound(0xFD);
                idx = work->row * D_00590D40[work->tab] + work->col;
                if (work->tab == 0) {
                    strncpy((char *)&work->name[work->cursor], &D_005917D8[idx], 1);
                } else if (work->tab == 1) {
                    strncpy((char *)&work->name[work->cursor], &D_00591890[idx], 1);
                } else {
                    strncpy((char *)&work->name[work->cursor], &D_00591948[idx], 1);
                }
                if (work->cursor < D_00590D50[work->mode] - 1) {
                    work->cursor++;
                }
            }
        }
        break;
    case 7:
        break;
    case 8:
        work->state = 9;
        break;
    case 9:
        break;
    }
    if (work->state < 5) {
        return;
    }
    if (work->state == 9) {
        INPUTNAME_Reset();
        return;
    }
    alpha = work->unk16 * 127 / 4 + 0x80;
    if (work->suspend) {
        if (work->unk16 > 0) {
            work->unk16--;
        }
        work->cursorAnim = 0x20;
    } else {
        if (work->unk16 < 4) {
            work->unk16++;
        }
        work->cursorAnim = (work->cursorAnim + 1) % 64;
    }
    param.unk0 = work->primBase;
    param.unk4 = 0x5A;
    param.unk8 = 0;
    param.unkC = 0;
    param.unk10 = 0x200;
    param.unk14 = 0x1C0;
    param.unk18 = alpha;
    param.unk1C = 0xFF;
    param.unk20 = work->unk38;
    param.unk24 = D_00590D80;
    param.unk28 = (s32)D_00590F30;
    param.unk2C = (s32)D_005916B0[work->mode];
    param.unk30 = (s32)D_005916D0;
    param.unk34 = (s32)D_00590D60;
    param.unk38 = D_005916F0;
    func_69F370(&param);
    if (work->mode == 0) {
        prim = B3D_Get2DDrawPrim(work->primBase + 0x53);
        prim->unk8 &= ~1;
        prim = B3D_Get2DDrawPrim(work->primBase + 0x54);
        prim->unk8 &= ~1;
        prim = B3D_Get2DDrawPrim(work->primBase + 0x55);
        prim->unk8 &= ~1;
        prim = B3D_Get2DDrawPrim(work->primBase + 0x56);
        prim->unk8 &= ~1;
    }
    quad = (WinQuadPrim *)B3D_Get2DDrawPrim(work->primBase + 0x3E);
    if (work->col != D_00590D40[work->tab]) {
        y = work->row * 0x1C + 0x1C;
        x = work->col * 0x18 + work->col / 5 * 8;
        quad->x[0] += x;
        quad->y[0] += y;
        quad->y[1] = quad->y[0];
        quad->y[2] = quad->y[0] + 22.0f;
        quad->y[3] = quad->y[2];
        quad->x[1] = quad->x[0] + 22.0f;
        quad->x[2] = quad->x[1];
        quad->x[3] = quad->x[0];
    } else {
        y = work->row * 0x20 + 0x20;
        quad->x[0] += 391.0f;
        quad->y[0] += y;
        quad->x[1] = quad->x[0] + 72.0f;
        quad->x[2] = quad->x[1];
        quad->x[3] = quad->x[0];
        quad->y[1] = quad->y[0];
        quad->y[2] = quad->y[0] + 24.0f;
        quad->y[3] = quad->y[2];
    }
    func_6A0820(work->primBase + 0x57, D_00591692, work->cursorAnim, alpha);
    quad = (WinQuadPrim *)B3D_Get2DDrawPrim(work->primBase + 0x57);
    x = work->cursor * 12;
    quad->x[0] += x;
    quad->x[1] += x;
    quad->x[2] = quad->x[1];
    quad->x[3] = quad->x[0];
    B3D_Get2DDrawPrim(work->primBase + 0x58)->unk32 = -(x + -0x47);
    quad = (WinQuadPrim *)B3D_Get2DDrawPrim(work->primBase + 0x3D);
    y = work->tab * 0x20 + 0x20;
    quad->y[0] += y;
    quad->y[2] += y;
    quad->y[1] = quad->y[0];
    quad->y[3] = quad->y[2];
    FSF_SetDispArea(0, 0, 0x200, 0x1C0, 0);
    FSF_SetFont(0);
    FSF_SetCanning(-1);
    FSF_SetPriority((u16)work->unk38 + 6);
    FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
    prevCamera = FSF_ChangeCamera(work->unk3C);
    FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
    FSF_MOVE_FOCUS(418.0f, 175.0f, 1);
    FSF_Print("Upr Case");
    FSF_MOVE_FOCUS(418.0f, 207.0f, 1);
    FSF_Print("Lwr Case");
    FSF_MOVE_FOCUS(418.0f, 239.0f, 1);
    FSF_Print("#/Symbol");
    FSF_MOVE_FOCUS(418.0f, 271.0f, 1);
    FSF_Print("Delete");
    if (strncmp((char *)work->name, "            ", D_00590D50[work->mode]) == 0) {
        quad = (WinQuadPrim *)B3D_Get2DDrawPrim(work->primBase + 0x3C);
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
        FSF_SetFontColor(alpha / 2, alpha / 2, alpha / 2, 0xFF);
    }
    FSF_MOVE_FOCUS(418.0f, 303.0f, 1);
    FSF_Print("Enter");
    FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
    buf[1] = 0;
    for (i = 0; i < D_00590D50[work->mode]; i++) {
        strncpy(buf, (char *)&work->name[i], 1);
        FSF_MOVE_FOCUS(i * 12 + 0xB9, 87.0f, 1);
        FSF_Print("%s", buf);
    }
    if (work->tab == 0) {
        for (row = 0; row < 3; row++) {
            for (i = 0; i < 5; i++) {
                FSF_MOVE_FOCUS(i * 0x18 + 0x1B, (row + 1) * 0x1C + 0x8F, 1);
                FSF_Print("%s", D_00591750[i + row * 15]);
                FSF_MOVE_FOCUS(i * 0x18 + 0x9B, (row + 1) * 0x1C + 0x8F, 1);
                FSF_Print("%s", D_00591750[i + 5 + row * 15]);
                FSF_MOVE_FOCUS(i * 0x18 + 0x11B, (row + 1) * 0x1C + 0x8F, 1);
                FSF_Print("%s", D_00591750[i + 10 + row * 15]);
            }
        }
    } else if (work->tab == 1) {
        for (row = 0; row < 3; row++) {
            for (i = 0; i < 5; i++) {
                FSF_MOVE_FOCUS(i * 0x18 + 0x1B, (row + 1) * 0x1C + 0x8F, 1);
                FSF_Print("%s", D_00591808[i + row * 15]);
                FSF_MOVE_FOCUS(i * 0x18 + 0x9B, (row + 1) * 0x1C + 0x8F, 1);
                FSF_Print("%s", D_00591808[i + 5 + row * 15]);
                FSF_MOVE_FOCUS(i * 0x18 + 0x11B, (row + 1) * 0x1C + 0x8F, 1);
                FSF_Print("%s", D_00591808[i + 10 + row * 15]);
            }
        }
    } else {
        for (row = 0; row < 3; row++) {
            for (i = 0; i < 5; i++) {
                FSF_MOVE_FOCUS(i * 0x18 + 0x1B, (row + 1) * 0x1C + 0x8F, 1);
                FSF_Print("%s", D_005918C0[i + row * 15]);
                FSF_MOVE_FOCUS(i * 0x18 + 0x9B, (row + 1) * 0x1C + 0x8F, 1);
                FSF_Print("%s", D_005918C0[i + 5 + row * 15]);
                FSF_MOVE_FOCUS(i * 0x18 + 0x11B, (row + 1) * 0x1C + 0x8F, 1);
                FSF_Print("%s", D_005918C0[i + 10 + row * 15]);
            }
        }
    }
    FSF_SetFont(1);
    FSF_SetCanning(-1);
    FSF_MOVE_FOCUS(32.0f, 386.0f, 1);
    FSF_SetFontColor(alpha * 0x40 / 0xFF, alpha * 0x40 / 0xFF, alpha * 0xE0 / 0xFF, 0xFF);
    FSF_Print("\x81\x7E");
    FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
    FSF_Print(" button:Input");
    FSF_MOVE_FOCUS(32.0f, 410.0f, 1);
    FSF_SetFontColor(alpha * 0xC2 / 0xFF, alpha * 0x83 / 0xFF, alpha * 0xCB / 0xFF, 0xFF);
    FSF_Print("\x81\xA0");
    FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
    FSF_Print(" button:Delete");
    FSF_MOVE_FOCUS(159.0f, 386.0f, 1);
    FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
    FSF_Print("L1/R1 button:Move Cursor");
    FSF_MOVE_FOCUS(159.0f, 410.0f, 1);
    FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
    FSF_Print("L2/R2 button:Change types");
    FSF_MOVE_FOCUS(370.0f, 410.0f, 1);
    FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
    FSF_Print("START button:Done");
    FSF_ChangeCamera(prevCamera);
}
