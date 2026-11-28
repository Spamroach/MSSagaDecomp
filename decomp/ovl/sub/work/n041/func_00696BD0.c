#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
#define ITEM_INFO(item) (GLB_DATA->unkBFA8[GLB_DATA->unk22FC[item].unk20])
/* code */
/* Task of the equipment info window: draws the frame, the cursor and the part list (name, attack, EN cost) of a stock unit (charaNo < 0) or a party MS. */
void func_00696BD0(Task *task)
{
    WinDrawParam param;
    WinCursorParam cursor;
    u16 exParts[3];
    u16 exTex[3] = { 0x1C, 0x1D, 0x1A };
    SobiInfoWinWork *work;
    B3d2DDrawPrim *prim;
    s32 alpha;
    s32 type;
    s32 prevCamera;
    s32 no;
    s32 line;
    s32 fist;
    s32 item;
    s32 atk;
    u16 part;
    u8 kind;
    s32 i;
    s32 j;
    f32 y;

    work = (SobiInfoWinWork *)task->state;
    switch (work->state) {
    case 0:
        func_00696AA8();
        work->state = 2;
        break;
    case 2:
        break;
    case 4:
        break;
    }
    if (work->state == 4) {
        SUBGAMEN_SobiInfoWinReset();
        return;
    }
    if (work->closing == 1) {
        if (work->fade > 0) {
            work->fade--;
        }
    } else {
        if (work->fade < 4) {
            work->fade++;
        }
    }
    alpha = work->fade * 127 / 4 + 0x80;
    D_006C52F0.unk18 = alpha;
    WIN_NormalDraw(&D_006C52F0);
    param.unk0 = 0x2DE;
    param.unk4 = 9;
    param.unk8 = 0x101;
    param.unkC = 0xB2;
    param.unk10 = 0xF7;
    param.unk14 = 0xAD;
    param.unk18 = alpha;
    param.unk1C = 0xFF;
    param.unk20 = 0x94;
    param.unk24 = D_006A88F0;
    param.unk28 = (s32)D_006A8908;
    param.unk2C = (s32)D_006A8948;
    param.unk30 = 0;
    param.unk34 = (s32)D_006A89B8;
    param.unk38 = D_006A89A8;
    WIN_Draw(&param);
    if (work->unk1 != 0xFF) {
        cursor.x = 0x101;
        cursor.prim = 0x2E6;
        cursor.y = 0xB2;
        cursor.w = 0xF7;
        cursor.h = 0xAD;
        cursor.alpha = alpha;
        cursor.cursor = work->unk1;
        cursor.lineHeight = 0x18;
        cursor.anim = 0x20;
        cursor.unk24 = D_006A8908 + 0x1E;
        WIN_DrawCursor1(&cursor);
    } else {
        B3D_Get2DDrawPrim(0x2E6)->unk8 &= ~1;
    }
    FSF_SetDispArea(0x101, 0xB2, 0xF7, 0xAD, 0);
    FSF_SetFont(1);
    FSF_SetCanning(-1);
    FSF_SetPriority(0x97);
    prevCamera = FSF_ChangeCamera(work->camera);
    FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
    FSF_MoveFocus(1, 6.0f, 5.0f);
    FSF_Print("Equip");
    FSF_MoveFocus(1, 174.0f, 5.0f);
    FSF_Print("Attack");
    FSF_MoveFocus(1, 225.0f, 5.0f);
    FSF_Print("EN");
    if (work->charaNo >= 0) {
        no = work->charaNo;
    } else {
        no = -work->charaNo - 1;
    }
    if (work->charaNo < 0) {
        line = 0;
        fist = 1;
        if (GLB_DATA->unkBD8[no].unk20[3] == 0xFFFF) {
            fist = 0;
        } else if (GLB_DATA->unkF6A8[GLB_DATA->unk22FC[GLB_DATA->unkBD8[no].unk20[3]].unk20].unk10 & 0x40000000) {
            fist = -1;
        } else {
            part = GLB_DATA->unkF6A8[GLB_DATA->unk22FC[GLB_DATA->unkBD8[no].unk20[3]].unk20].unkE;
            if (part != 0xFFFF) {
                kind = ITEM_INFO(part).unkF;
                if (kind >= 1 && kind <= 4) {
                    fist = 0;
                }
            }
        }
        if (fist != 0) {
            FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
            if (fist == 1) {
                FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
            } else {
                FSF_SetFontColor(alpha * 0xE9 / 255, alpha * 0x1C / 255, alpha * 0x24 / 255, 0xFF);
            }
            prim = B3D_Get2DDrawPrim(0x2E0);
            prim->unk28 = win_texHList[win_texHIdxList[GLB_DATA->unk22FC[0x261].unk1E + 0xC]];
            FSF_MoveFocus(1, 26.0f, line * 0x18 + 0x1F);
            if (GLB_DATA->unkBD8[no].unk20[3] == 0x75) {
                item = 0x262;
            } else if (GLB_DATA->unkBD8[no].unk20[3] == 0x7B) {
                item = 0x265;
            } else if (GLB_DATA->unkBD8[no].unk20[3] == 0x7E) {
                item = 0x266;
            } else if (GLB_DATA->unkBD8[no].unk20[3] == 0x6C) {
                item = 0x267;
            } else if (GLB_DATA->unkBD8[no].unk20[3] == 0x6D) {
                item = 0x268;
            } else if (GLB_DATA->unkBD8[no].unk20[3] == 0x73) {
                item = 0x269;
            } else if (GLB_DATA->unkBD8[no].unk20[3] == 0x78) {
                item = 0x264;
            } else if (GLB_DATA->unkBD8[no].unk20[3] == 0x7A) {
                item = 0x263;
            } else {
                item = 0x261;
            }
            if (fist != -1) {
                FSF_Print("%s", &GLB_DATA->unk22FC[item]);
            } else {
                FSF_Print("Punch (unusable)");
            }
            if ((s16)GLB_DATA->unkBD8[no].unk16[1] >= 0) {
                atk = (s16)ITEM_INFO(item).unk2 + (s16)GLB_DATA->unkBD8[no].unk16[1];
            } else {
                atk = (s16)ITEM_INFO(item).unk2;
            }
            if (atk >= 10000) {
                atk = 9999;
            }
            if (fist != -1) {
                if (atk > 0) {
                    FSF_SetRegion(0xC2, 0x1C, 1);
                    FSF_MoveFocus(1, 194.0f, line * 0x18 + 0x1F);
                    FSF_PrintNum(atk, 0x4000);
                    FSF_SetRegion(0, 0, 0);
                } else if (atk < 0) {
                    FSF_SetRegion(0xC2, 0x1C, 1);
                    FSF_MoveFocus(1, 194.0f, line * 0x18 + 0x1F);
                    FSF_PrintNum(0, 0x4000);
                    FSF_SetRegion(0, 0, 0);
                } else {
                    FSF_MoveFocus(1, 206.0f, line * 0x18 + 0x1F);
                    FSF_Print("\201\174"); /* minus sign */
                }
                FSF_SetRegion(0xE2, 0xE, 1);
                FSF_MoveFocus(1, 226.0f, line * 0x18 + 0x1F);
                FSF_PrintNum(ITEM_INFO(item).unk0, 0x4000);
                FSF_SetRegion(0, 0, 0);
            } else {
                y = line * 0x18 + 0x1F;
                FSF_MoveFocus(1, 206.0f, y);
                FSF_Print("\201\174");
                FSF_MoveFocus(1, 226.0f, y);
                FSF_Print("\201\174");
            }
            line = 1;
        }
        for (i = 0; i < 3; i++) {
            switch (i) {
            case 0:
                if (GLB_DATA->unkBD8[no].unk20[3] == 0xFFFF) {
                    continue;
                }
                part = GLB_DATA->unkF6A8[GLB_DATA->unk22FC[GLB_DATA->unkBD8[no].unk20[3]].unk20].unkE;
                if (part == 0xFFFF) {
                    continue;
                }
                type = 3;
                kind = ITEM_INFO(part).unkF;
                if (kind >= 1 && kind <= 4) {
                    type = 0;
                }
                break;
            case 1:
                if (GLB_DATA->unkBD8[no].unk20[4] == 0xFFFF) {
                    continue;
                }
                part = GLB_DATA->unkF6A8[GLB_DATA->unk22FC[GLB_DATA->unkBD8[no].unk20[4]].unk20].unkE;
                if (part == 0xFFFF) {
                    continue;
                }
                type = 4;
                kind = ITEM_INFO(part).unkF;
                if (kind >= 1 && kind <= 4) {
                    type = 0;
                }
                break;
            case 2:
                part = GLB_DATA->unkF6A8[GLB_DATA->unk22FC[GLB_DATA->unkBD8[no].unk20[0]].unk20].unkE;
                if (part == 0xFFFF) {
                    continue;
                }
                type = 5;
                break;
            }
            FSF_SetFontColor(alpha * 0x6B / 255, alpha * 0xCA / 255, alpha * 0xF2 / 255, 0xFF);
            prim = B3D_Get2DDrawPrim(line + 0x2E0);
            if (type == 5) {
                prim->unk28 = win_texHList[win_texHIdxList[exTex[i]]];
            } else {
                prim->unk28 = win_texHList[win_texHIdxList[GLB_DATA->unk22FC[part].unk1E + 0xC]];
            }
            FSF_MoveFocus(1, 26.0f, line * 0x18 + 0x1F);
            FSF_Print("%s", &GLB_DATA->unk22FC[part]);
            if ((ITEM_INFO(part).unkF >= 5 && ITEM_INFO(part).unkF <= 0x1A) || (ITEM_INFO(part).unkF >= 0x1F && ITEM_INFO(part).unkF <= 0x22) || ITEM_INFO(part).unkF == 0x24) {
                if ((s16)GLB_DATA->unkBD8[no].unk16[2] >= 0) {
                    atk = (s16)ITEM_INFO(part).unk2 + (s16)GLB_DATA->unkBD8[no].unk16[2];
                } else {
                    atk = (s16)ITEM_INFO(part).unk2;
                }
            } else if ((ITEM_INFO(part).unkF >= 1 && ITEM_INFO(part).unkF <= 4) || ITEM_INFO(part).unkF == 0x23 || ITEM_INFO(part).unkF == 0) {
                atk = (s16)ITEM_INFO(part).unk2 + (s16)GLB_DATA->unkBD8[no].unk16[1];
            } else {
                atk = (s16)ITEM_INFO(part).unk2;
            }
            if (atk >= 10000) {
                atk = 9999;
            }
            if (atk > 0) {
                FSF_SetRegion(0xC2, 0x1C, 1);
                FSF_MoveFocus(1, 194.0f, line * 0x18 + 0x1F);
                FSF_PrintNum(atk, 0x4000);
                FSF_SetRegion(0, 0, 0);
            } else if (atk < 0) {
                FSF_SetRegion(0xC2, 0x1C, 1);
                FSF_MoveFocus(1, 194.0f, line * 0x18 + 0x1F);
                FSF_PrintNum(0, 0x4000);
                FSF_SetRegion(0, 0, 0);
            } else {
                FSF_MoveFocus(1, 206.0f, line * 0x18 + 0x1F);
                FSF_Print("\201\174");
            }
            if (ITEM_INFO(part).unk0 != 0) {
                FSF_SetRegion(0xE2, 0xE, 1);
                FSF_MoveFocus(1, 226.0f, line * 0x18 + 0x1F);
                FSF_PrintNum(ITEM_INFO(part).unk0, 0x4000);
                FSF_SetRegion(0, 0, 0);
            } else {
                FSF_MoveFocus(1, 226.0f, line * 0x18 + 0x1F);
                FSF_Print("\201\174");
            }
            line++;
        }
        for (i = line; i < 6; i++) {
            prim = B3D_Get2DDrawPrim(i + 0x2E0);
            prim->unk8 &= ~1;
        }
    } else {
        /* leftover 6-step loop with an empty body (a for loop here gives i a different register) */
        i = 5;
    empty:
        i--;
        if (i >= 0) {
            goto empty;
        }
        exParts[0] = GLB_DATA->unkF6A8[GLB_DATA->unk22FC[GLB_DATA->unk1DA8[no].unk52[3]].unk20].unkE;
        exParts[1] = GLB_DATA->unkF6A8[GLB_DATA->unk22FC[GLB_DATA->unk1DA8[no].unk52[4]].unk20].unkE;
        exParts[2] = GLB_DATA->unkF6A8[GLB_DATA->unk22FC[GLB_DATA->unk1DA8[no].unk52[0]].unk20].unkE;
        line = 0;
        for (i = 0; i < 6; i++) {
            part = GLB_DATA->unk1DA8[no].unk22[i].part;
            if (part == 0xFFFF) {
                continue;
            }
            fist = 0;
            if (ITEM_INFO(part).unkE == 5 || part == 0x260) {
                FSF_SetFontColor(alpha * 0x6B / 255, alpha * 0xCA / 255, alpha * 0xF2 / 255, 0xFF);
            } else if (part >= 0x261 && part <= 0x26A) {
                if (ComonNaibu_NackleSobiChk(&GLB_DATA->unk1DA8[no]) != -1) {
                    fist = 1;
                    FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
                } else {
                    fist = -1;
                    FSF_SetFontColor(alpha * 0xE9 / 255, alpha * 0x1C / 255, alpha * 0x24 / 255, 0xFF);
                }
            } else {
                FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
            }
            type = GLB_DATA->unk1DA8[no].unk22[i].type;
            if (type == 0xFFFF) {
                continue;
            }
            prim = B3D_Get2DDrawPrim(line + 0x2E0);
            if (type != 5) {
                prim->unk28 = win_texHList[win_texHIdxList[GLB_DATA->unk22FC[part].unk1E + 0xC]];
            } else {
                for (j = 0; j < 3; j++) {
                    if (exParts[j] != 0xFFFF && exParts[j] == part) {
                        prim->unk28 = win_texHList[win_texHIdxList[exTex[j]]];
                        exParts[j] = 0xFFFF;
                        break;
                    }
                }
            }
            FSF_MoveFocus(1, 26.0f, line * 0x18 + 0x1F);
            if (fist != -1) {
                FSF_Print("%s", &GLB_DATA->unk22FC[part]);
            } else {
                FSF_Print("Punch (unusable)");
            }
            if ((ITEM_INFO(part).unkF >= 5 && ITEM_INFO(part).unkF <= 0x1A) || (ITEM_INFO(part).unkF >= 0x1F && ITEM_INFO(part).unkF <= 0x22) || ITEM_INFO(part).unkF == 0x24) {
                if ((s16)GLB_DATA->unk1DA8[no].unk16[2] >= 0) {
                    atk = (s16)ITEM_INFO(part).unk2 + (s16)GLB_DATA->unk1DA8[no].unk16[2];
                } else {
                    atk = (s16)ITEM_INFO(part).unk2;
                }
            } else if ((ITEM_INFO(part).unkF >= 1 && ITEM_INFO(part).unkF <= 4) || ITEM_INFO(part).unkF == 0x23 || ITEM_INFO(part).unkF == 0) {
                if ((s16)GLB_DATA->unk1DA8[no].unk16[1] >= 0) {
                    atk = (s16)ITEM_INFO(part).unk2 + (s16)GLB_DATA->unk1DA8[no].unk16[1];
                } else {
                    atk = (s16)ITEM_INFO(part).unk2;
                }
            } else {
                atk = (s16)ITEM_INFO(part).unk2;
            }
            if (atk >= 10000) {
                atk = 9999;
            }
            if (fist != -1) {
                if (atk > 0) {
                    FSF_SetRegion(0xC2, 0x1C, 1);
                    FSF_MoveFocus(1, 194.0f, line * 0x18 + 0x1F);
                    FSF_PrintNum(atk, 0x4000);
                    FSF_SetRegion(0, 0, 0);
                } else if (atk < 0) {
                    FSF_SetRegion(0xC2, 0x1C, 1);
                    FSF_MoveFocus(1, 194.0f, line * 0x18 + 0x1F);
                    FSF_PrintNum(0, 0x4000);
                    FSF_SetRegion(0, 0, 0);
                } else {
                    FSF_MoveFocus(1, 206.0f, line * 0x18 + 0x1F);
                    FSF_Print("\201\174");
                }
                if (ITEM_INFO(part).unk0 != 0) {
                    FSF_SetRegion(0xE2, 0xE, 1);
                    FSF_MoveFocus(1, 226.0f, line * 0x18 + 0x1F);
                    FSF_PrintNum(ITEM_INFO(part).unk0, 0x4000);
                    FSF_SetRegion(0, 0, 0);
                } else {
                    FSF_MoveFocus(1, 226.0f, line * 0x18 + 0x1F);
                    FSF_Print("\201\174");
                }
            } else {
                y = line * 0x18 + 0x1F;
                FSF_MoveFocus(1, 206.0f, y);
                FSF_Print("\201\174");
                FSF_MoveFocus(1, 226.0f, y);
                FSF_Print("\201\174");
            }
            line++;
        }
        for (i = line; i < 6; i++) {
            prim = B3D_Get2DDrawPrim(i + 0x2E0);
            prim->unk8 &= ~1;
        }
        FSF_ChangeCamera(prevCamera);
    }
}
