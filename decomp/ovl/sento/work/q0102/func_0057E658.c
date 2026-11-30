#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SellistWork { u8 state; u8 id; u8 unit; u8 pad3[5]; s32 unk8; u8 padC; s8 unkD; s8 unkE; u8 padF; s32 count; u8 pad14[8]; s32 top; u8 pad20[4]; s32 cursor; u8 pad28[4]; s16 x; s16 y; u16 w; u16 h; s32 result; u8 pad38[4]; s32 camera; s32 startVsync; } SellistWork;
typedef struct SellistLayout { s16 unk0[4]; u8 pad8[5]; u8 prio; } SellistLayout;
extern SellistLayout D_005C76D8[];
extern WincmnFT4Data D_005C7B30[][18];
extern s32 D_005C7FE8[];
extern s32 D_00601B78[][0x83];
extern u16 D_006023A8[][0x83];
extern s16 D_006027C0[];
extern void func_00581168(SellistWork *work);
/* code */
/* Draws the weapon selection list: header, then per entry its icon, name, attack and EN cost. */
void func_0057E658(SellistWork *work)
{
    u8 colTbl[2];
    WincmnFT4Param param;
    u16 exParts[3];
    u16 exTex[3] = { 0x1A, 0x1C, 0x1D };
    u8 bright;
    u8 alpha;
    s32 last;
    s32 line;
    s32 dataIdx;
    s32 oldCamera;
    B3d2DDrawPrim *prim;
    s32 i;
    s32 j;
    s32 top;
    s32 primId;
    u16 item;
    s32 atk;
    f32 y;
    SellistLayout *layout;

    func_00581168(work);
    primId = D_005C7FE8[work->id] + 0xE;
    top = work->top;
    last = top + work->count - 1;
    for (i = top; i <= last; i++) {
        prim = B3D_Get2DDrawPrim(primId);
        primId++;
        prim->unk8 &= ~1;
    }
    if (work->unk8 != 0) {
        alpha = work->unkD * 255 / 8;
        param.x = work->x + (s16)work->w / 2;
        bright = work->unkE * 127 / 4 - 0x80;
        param.unk1C = 1.0f;
        dataIdx = 2;
        colTbl[1] = bright;
        layout = D_005C76D8;
        colTbl[0] = colTbl[1] / 2;
        param.y = work->y + (s16)work->h / 2;
        line = 0;
        param.alpha = alpha;
        param.prio = layout[work->id].prio;
        /* the original called it with the width and height unconverted */
        ((s32 (*)(s32, s32, s32, s32, s32))FSF_SetDispArea)(work->x, work->y, work->w, work->h, 0);
        FSF_SetFont(1);
        FSF_SetCanning(-1);
        FSF_SetPriority(layout[work->id].prio + 3);
        FSF_SetScale((s16)work->w / 2, (s16)work->h / 2, 1.0f);
        primId = D_005C7FE8[work->id] + 0xE;
        oldCamera = FSF_ChangeCamera(work->camera);
        FSF_SetFontColor(bright, bright, bright, alpha);
        FSF_MoveFocus(1, 31.0f, 9.0f);
        FSF_Print("Equip");
        FSF_MoveFocus(1, 229.0f, 9.0f);
        FSF_Print("Attack");
        FSF_MoveFocus(1, 286.0f, 9.0f);
        FSF_Print("EN");
        exParts[0] = GLB_DATA->unkF6A8[GLB_DATA->unk22FC[SES_MIKATA_MS(work->unit).unk52[0]].unk20].unkE;
        exParts[1] = GLB_DATA->unkF6A8[GLB_DATA->unk22FC[SES_MIKATA_MS(work->unit).unk52[3]].unk20].unkE;
        exParts[2] = GLB_DATA->unkF6A8[GLB_DATA->unk22FC[SES_MIKATA_MS(work->unit).unk52[4]].unk20].unkE;
        for (i = top; i <= last; i++) {
            item = D_006023A8[work->id][i];
            FSF_SetFontColor(colTbl[D_00601B78[work->id][i]], colTbl[D_00601B78[work->id][i]], colTbl[D_00601B78[work->id][i]], alpha);
            if (D_00601B78[work->id][i] != 0) {
                param.bright = bright;
            } else {
                param.bright = bright >> 1;
            }
            param.data = &D_005C7B30[work->id][dataIdx++];
            param.primId = primId;
            prim = B3D_Get2DDrawPrim(primId);
            prim->unk8 |= 1;
            if (D_006027C0[i] != 5) {
                prim->unk28 = win_texHList[GLB_DATA->unk22FC[item].unk1E + 0xC];
            } else {
                for (j = 0; j < 3; j++) {
                    if (exParts[j] != 0xFFFF && exParts[j] == item) {
                        prim->unk28 = win_texHList[win_texHIdxList[exTex[j]]];
                        exParts[j] = 0xFFFF;
                        break;
                    }
                }
            }
            WINCMN_DrawFT4(&param);
            primId++;
            y = line * 0x18 + 0x2A;
            FSF_MoveFocus(1, 37.0f, y);
            FSF_Print("%s", &GLB_DATA->unk22FC[D_006023A8[work->id][i]]);
            FSF_SetRegion(0xE0, 0x30, 1);
            FSF_MoveFocus(1, 224.0f, y);
            /* attack: melee kinds use the unit's second bonus, shooting kinds the third */
            if (GLB_DATA->unkBFA8[GLB_DATA->unk22FC[item].unk20].unkF != 0x1C) {
                if ((GLB_DATA->unkBFA8[GLB_DATA->unk22FC[item].unk20].unkF >= 5 && GLB_DATA->unkBFA8[GLB_DATA->unk22FC[item].unk20].unkF <= 0x1A) || (GLB_DATA->unkBFA8[GLB_DATA->unk22FC[item].unk20].unkF >= 0x1F && GLB_DATA->unkBFA8[GLB_DATA->unk22FC[item].unk20].unkF <= 0x22) || GLB_DATA->unkBFA8[GLB_DATA->unk22FC[item].unk20].unkF == 0x24) {
                    u8 ms;
                    atk = (s16)GLB_DATA->unkBFA8[GLB_DATA->unk22FC[item].unk20].unk2;
                    ms = GLB_DATA->unkB90[GLB_DATA->unkB89[work->unit]].unk0;
                    if ((s16)GLB_DATA->unk1DA8[ms].unk16[2] >= 0) {
                        atk += (s16)GLB_DATA->unk1DA8[ms].unk16[2];
                    }
                    atk += (s16)GLB_DATA->unk1880[ms].unk14[2];
                } else {
                    u8 ms;
                    atk = (s16)GLB_DATA->unkBFA8[GLB_DATA->unk22FC[item].unk20].unk2;
                    ms = GLB_DATA->unkB90[GLB_DATA->unkB89[work->unit]].unk0;
                    if ((s16)GLB_DATA->unk1DA8[ms].unk16[1] >= 0) {
                        atk += (s16)GLB_DATA->unk1DA8[ms].unk16[1];
                    }
                    atk += (s16)GLB_DATA->unk1880[ms].unk14[1];
                }
            } else {
                u8 ms;
                atk = (s16)GLB_DATA->unkBFA8[GLB_DATA->unk22FC[item].unk20].unk2;
                ms = GLB_DATA->unkB90[GLB_DATA->unkB89[work->unit]].unk0;
                if ((s16)GLB_DATA->unk1DA8[ms].unk16[1] >= 0) {
                    atk += (s16)GLB_DATA->unk1DA8[ms].unk16[1];
                }
                atk += (s16)GLB_DATA->unk1880[ms].unk14[1];
            }
            if (atk >= 10000) {
                atk = 9999;
            } else if (atk < 0) {
                atk = 0;
            }
            FSF_PrintNum(atk, 0x4000);
            FSF_SetRegion(0, 0, 0);
            FSF_SetRegion(0x114, 0x20, 1);
            FSF_MoveFocus(1, 276.0f, line++ * 0x18 + 0x2A);
            FSF_PrintNum(GLB_DATA->unkBFA8[GLB_DATA->unk22FC[item].unk20].unk0, 0x4000);
            FSF_SetRegion(0, 0, 0);
        }
        FSF_ChangeCamera(oldCamera);
    }
}
