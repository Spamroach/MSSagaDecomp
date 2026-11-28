#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SesLink { u16 unk0; u16 unk2; } SesLink;
typedef struct SesEnshutsuData { u8 flags; u8 attacker; u8 target; u8 pad3; u16 kind; u16 tech; u16 unk8; u8 padA[0x1E]; } SesEnshutsuData;
typedef struct SesSeSlot { s32 id; s32 owner; } SesSeSlot;
typedef struct SesSeFile { u16 unk0; u16 unk2; } SesSeFile;
extern SesLink D_005E0FF8;
extern u16 D_005DEC90[200];
extern u16 D_005DFD10[];
extern SesEnshutsuData D_005DFD28[];
extern s8 D_005E0ED8;
extern SesSeSlot D_005E0EB8[4];
extern SesSeFile D_00593D40[];
extern s32 D_00599E30[];
extern s16 D_0059A030[];
extern s16 D_0059A130[][5];
extern s16 D_0059A3F0[][12];
extern s16 D_0059AE58[][3];
extern s16 D_00595E00[];
extern s16 D_00596050[];
extern u8 D_00595DC0[];
extern s16 D_00595E90[];
extern s16 D_00595F70[];
extern s16 D_0059AF20[];
extern u16 D_0059AF50[];
extern u8 D_005960F0[];
extern u8 D_00596148[];
extern s32 func_0053BA10(SesEnshutsuData *data, s32 count, u8 no);
extern s32 func_0053C2E8(SesEnshutsuData *data, s32 count, u8 no);
extern s32 func_0053D8D8(u8 id);
extern s32 func_0053D988(u16 tech);
extern void SEC_RgstCameraData(u16 camNo, u16 attacker, u16 target, s16 tech, s8 flags);
/* code */
/* Builds the effect/sound/camera request list (D_005DEC90) for the battle performance entries of scene `no`. */
s32 SES_EnshutsuDataAnalysis(u8 no)
{
    s32 count;
    s32 flag;
    s32 kEnd;
    s32 prevCount;
    s32 i;
    s32 k;
    u16 idx;
    u8 end;
    u16 *p;
    u8 mask;
    u16 cam;
    s8 camFlags;
    s16 code;
    s16 wazaSe;
    s16 itemSe;
    s16 sceneSe;
    u16 sceneNo;
    s16 camIdx;
    u8 save;
    GlbRec1BAE8 *ms;
    u16 rowNo;
    GlbRec116D8 *waza;
    SesEnshutsuData *e;
    SesEnshutsuData *data;

    idx = D_005DFD10[no];
    end = D_005DFD10[no + 1];
    D_005E0ED8 = 0;
    flag = 0;
    p = D_005DEC90;
    data = D_005DFD28;
    count = 0;
    for (i = 199; i >= 0; i--) {
        p[i] = 0xFFFF;
    }
    for (; idx < end; idx++) {
        e = &data[idx];
        prevCount = count;
        k = D_00599E30[e->kind];
        kEnd = D_00599E30[e->kind + 1];
        if (e->kind != 0x5F) {
            if (e->attacker < 6 || func_0053D8D8(e->attacker) != 2) {
                count = func_0053BA10(e, count, no);
            } else {
                count = func_0053C2E8(e, count, no);
            }
        } else if (e->attacker < 6) {
            count = func_0053BA10(e, count, no);
        } else {
            mask = 0;
            for (i = 0; i < 2; i++) {
                if (((u16 *)&D_005E0FF8)[i] != 0xFFFF) {
                    ms = &GLB_DATA->unk1BAE8[((u16 *)&D_005E0FF8)[i]];
                    if ((ms->unk3A[4] == 0xFFFF || ms->unk3A[3] == 0xFFFF || ms->unk3A[5] == 0xFFFF)
                        && D_005960F0[ms->unk3A[0] - 0x10C] != 0xFF) {
                        mask |= 1 << (i + 1);
                        continue;
                    }
                }
                mask |= 1;
            }
            if (mask & 1) {
                for (i = 6; i < 11; i++) {
                    if (GLB_DATA->unk12F60[i - 6].unk0 != 0xFFFF && func_0053D8D8(i) != 2) {
                        save = data[idx].attacker;
                        data[idx].attacker = i;
                        count = func_0053BA10(&data[idx], count, no);
                        data[idx].attacker = save;
                        break;
                    }
                }
            }
            if (mask & 2) {
                for (i = 6; i < 11; i++) {
                    if (GLB_DATA->unk12F60[i - 6].unk0 != 0xFFFF
                        && GLB_DATA->unk12FB0[GLB_DATA->unk12F60[i - 6].unk0].unk2 == D_005E0FF8.unk0) {
                        save = data[idx].attacker;
                        data[idx].attacker = i;
                        count = func_0053C2E8(&data[idx], count, no);
                        data[idx].attacker = save;
                        break;
                    }
                }
            }
            if (mask & 4) {
                for (i = 6; i < 11; i++) {
                    if (GLB_DATA->unk12F60[i - 6].unk0 != 0xFFFF
                        && GLB_DATA->unk12FB0[GLB_DATA->unk12F60[i - 6].unk0].unk2 == D_005E0FF8.unk2) {
                        save = data[idx].attacker;
                        data[idx].attacker = i;
                        count = func_0053C2E8(&data[idx], count, no);
                        data[idx].attacker = save;
                        break;
                    }
                }
            }
        }
        if (prevCount < count) {
            flag = 1;
        }
        p = &D_005DEC90[count];
        if (data[idx].kind == 6 || data[idx].kind == 7 || data[idx].kind == 8 || data[idx].kind == 0x53 || data[idx].kind == 0x54 || data[idx].kind == 0x55
            || data[idx].kind == 0x56 || data[idx].kind == 0x57 || data[idx].kind == 0x58 || data[idx].kind == 0x6B || data[idx].kind == 0x6C
            || data[idx].kind == 0x6D || data[idx].kind == 0x71 || data[idx].kind == 0x72 || data[idx].kind == 0x73) {
            if (func_0053D988(data[idx].tech) == 1) {
                flag = 1;
                count += 2;
                *p++ = D_00593D40[GLB_DATA->unk22FC[data[idx].tech & 0x7FFF].unk20].unk0;
                *p++ = D_00593D40[GLB_DATA->unk22FC[data[idx].tech & 0x7FFF].unk20].unk2;
            }
        }
        if (data[idx].kind != 0x5F) {
            for (; k < kEnd; k++) {
                code = D_0059A030[k];
                if (code == -2) {
                    for (i = 0; D_0059A130[data[idx].tech][i] != -1; i++) {
                        *p++ = D_0059A130[data[idx].tech][i];
                        count++;
                        flag = 1;
                    }
                    waza = &GLB_DATA->unk116D8[data[idx].tech];
                    if (waza->unk1A == 1 && data[idx].kind == 0x21) {
                        continue;
                    }
                    wazaSe = D_00595E00[data[idx].tech];
                    if (wazaSe >= 1000) {
                        if (D_005E0EB8[0].id != wazaSe - 1000 && D_005E0EB8[1].id != wazaSe - 1000) {
                            if (D_005E0EB8[0].id == -1) {
                                D_005E0EB8[0].id = wazaSe - 1000;
                                count++;
                                D_005E0EB8[0].owner = data[idx].attacker;
                                *p++ = SNDDRV_GetFileId(D_005E0EB8[0].id);
                            } else if (D_005E0EB8[1].id == -1) {
                                D_005E0EB8[1].id = wazaSe - 1000;
                                count++;
                                D_005E0EB8[1].owner = data[idx].attacker;
                                *p++ = SNDDRV_GetFileId(D_005E0EB8[1].id);
                            } else {
                                PS2_SysError3("ADX SE REGIST ERROR", 0, 0, 0, 0);
                            }
                            flag = 1;
                        } else if (D_005E0EB8[0].id == D_00595E00[data[idx].tech] - 1000) {
                            D_005E0EB8[1].id = D_005E0EB8[0].id;
                            D_005E0EB8[1].owner = data[idx].attacker;
                        } else {
                            D_005E0EB8[0].id = D_005E0EB8[1].id;
                            D_005E0EB8[0].owner = data[idx].attacker;
                        }
                    }
                } else if (code == -4) {
                    for (i = 0; D_0059A3F0[data[idx].tech][i] != -1; i++) {
                        *p++ = D_0059A3F0[data[idx].tech][i];
                        count++;
                        flag = 1;
                    }
                } else if (code == -3) {
                    rowNo = data[idx].tech - 0x354;
                    for (i = 0; D_0059AE58[rowNo][i] != -1; i++) {
                        flag = 1;
                        *p++ = D_0059AE58[rowNo][i];
                        count++;
                    }
                    itemSe = D_00596050[data[idx].tech - 0x354];
                    if (itemSe >= 1000) {
                        if (D_005E0EB8[0].id != itemSe - 1000 && D_005E0EB8[1].id != itemSe - 1000) {
                            if (D_005E0EB8[0].id == -1) {
                                D_005E0EB8[0].id = itemSe - 1000;
                                count++;
                                D_005E0EB8[0].owner = data[idx].attacker;
                                *p++ = SNDDRV_GetFileId(D_005E0EB8[0].id);
                            } else if (D_005E0EB8[1].id == -1) {
                                D_005E0EB8[1].id = itemSe - 1000;
                                count++;
                                D_005E0EB8[1].owner = data[idx].attacker;
                                *p++ = SNDDRV_GetFileId(D_005E0EB8[1].id);
                            } else {
                                PS2_SysError3("ADX SE REGIST ERROR", 0, 0, 0, 0);
                            }
                            flag = 1;
                        } else if (D_005E0EB8[0].id == D_00596050[data[idx].tech - 0x354] - 1000) {
                            D_005E0EB8[1].id = D_005E0EB8[0].id;
                            D_005E0EB8[1].owner = data[idx].attacker;
                        } else {
                            D_005E0EB8[0].id = D_005E0EB8[1].id;
                            D_005E0EB8[0].owner = data[idx].attacker;
                        }
                    }
                } else if (code == -5) {
                    *p++ = 0x412E;
                    count++;
                    if (D_005E0EB8[0].id == -1) {
                        D_005E0EB8[0].id = 0xEB;
                        count++;
                        D_005E0EB8[0].owner = data[idx].attacker;
                        *p++ = SNDDRV_GetFileId(D_005E0EB8[0].id);
                    } else if (D_005E0EB8[1].id == -1) {
                        D_005E0EB8[1].id = 0xEB;
                        count++;
                        D_005E0EB8[1].owner = data[idx].attacker;
                        *p++ = SNDDRV_GetFileId(D_005E0EB8[1].id);
                    } else {
                        PS2_SysError3("ADX SE REGIST ERROR", 0, 0, 0, 0);
                    }
                    flag = 1;
                } else if (code != -1) {
                    *p = code;
                    flag = 1;
                    count++;
                    p++;
                }
            }
        }
        camFlags = 0;
        switch (data[idx].kind) {
        case 0x04:
            if ((data[idx].tech & 0x7FFF) == 0x34F || (data[idx].tech & 0x7FFF) == 0x350) {
                cam = 0x25;
            } else {
                cam = 1;
            }
            break;
        case 0x59:
            if (data[idx].unk8 == 0x2B) {
                cam = 0x16;
            } else {
                cam = 0xFFFF;
            }
            break;
        case 0x06:
        case 0x07:
        case 0x08:
        case 0x71:
        case 0x72:
        case 0x73:
            if ((data[idx].attacker < 6 && data[idx].target < 6)
                || (data[idx].attacker >= 6 && data[idx].target >= 6)) {
                cam = 0x2A;
            } else {
                cam = 0;
            }
            break;
        case 0x6F:
            cam = 0x2A;
            break;
        case 0x53:
        case 0x54:
        case 0x55:
            cam = 0x15;
            break;
        case 0x09:
            cam = 4;
            break;
        case 0x5B:
            cam = 4;
            break;
        case 0x0A:
            cam = 5;
            break;
        case 0x00:
        case 0x0B:
        case 0x1E:
        case 0x1F:
        case 0x46:
            cam = 2;
            break;
        case 0x0C:
            cam = 3;
            break;
        case 0x0D:
        case 0x0E:
        case 0x48:
        case 0x62:
        case 0x64:
            cam = 0xA;
            break;
        case 0x18:
        case 0x19:
        case 0x1A:
        case 0x1B:
        case 0x21:
        case 0x2D:
        case 0x34:
        case 0x44:
        case 0x79:
        case 0x7A:
        case 0x7B:
            cam = 0x13;
            break;
        case 0x1C:
            cam = 8;
            break;
        case 0x12:
        case 0x13:
        case 0x14:
        case 0x15:
        case 0x16:
        case 0x1D:
        case 0x20:
        case 0x30:
        case 0x32:
        case 0x3A:
        case 0x3C:
        case 0x4D:
        case 0x4E:
        case 0x4F:
        case 0x50:
        case 0x51:
        case 0x52:
        case 0x6E:
        case 0x74:
        case 0x75:
        case 0x76:
        case 0x77:
            cam = 7;
            break;
        case 0x6B:
        case 0x6C:
        case 0x6D:
            cam = 0x1C;
            break;
        case 0x2A:
            if (data[idx].attacker >= 6 && data[idx].tech >= 0x31) {
                sceneNo = D_00595DC0[data[idx].tech - 0x31];
                if (sceneNo < 0x1C) {
                    sceneNo = data[idx].tech;
                }
            } else {
                sceneNo = data[idx].tech;
            }
            if (sceneNo >= 0x1C && sceneNo <= 0x30) {
                camIdx = sceneNo - 0x1C;
                for (i = D_0059AF20[camIdx]; i < D_0059AF20[camIdx + 1]; i++) {
                    SEC_RgstCameraData(D_0059AF50[i], data[idx].attacker, data[idx].target, sceneNo, 0);
                }
                cam = 0xFFFF;
            } else {
                cam = 0xD;
            }
            break;
        case 0x01:
        case 0x02:
        case 0x03:
        case 0x0F:
        case 0x10:
        case 0x11:
        case 0x27:
        case 0x28:
        case 0x29:
        case 0x2B:
        case 0x2C:
        case 0x42:
        case 0x49:
        case 0x5C:
        case 0x60:
        case 0x65:
        case 0x67:
        case 0x69:
        case 0x70:
            cam = 6;
            break;
        case 0x2E:
            cam = 0xE;
            break;
        case 0x2F:
        case 0x5D:
            cam = 0xB;
            break;
        case 0x22:
        case 0x23:
        case 0x24:
        case 0x25:
        case 0x26:
        case 0x36:
        case 0x38:
        case 0x3E:
        case 0x40:
        case 0x4A:
        case 0x4B:
        case 0x56:
        case 0x57:
        case 0x58:
            cam = 0xC;
            break;
        case 0x05:
        case 0x17:
        case 0x31:
        case 0x33:
        case 0x35:
        case 0x37:
        case 0x39:
        case 0x3B:
        case 0x3D:
        case 0x3F:
        case 0x41:
        case 0x43:
        case 0x45:
        case 0x47:
        case 0x4C:
        case 0x5A:
        case 0x61:
        case 0x63:
        case 0x66:
        case 0x68:
        case 0x6A:
        case 0x78:
        case 0x7C:
        case 0x7D:
        case 0x7E:
            cam = 0xFFFF;
            break;
        case 0x5E:
            cam = 0x1D;
            break;
        case 0x5F:
            cam = 0x18;
            break;
        }
        if (cam != 0xFFFF) {
            if (data[idx].flags & 1) {
                camFlags |= 1;
            }
            if (data[idx].flags & 2) {
                camFlags += 2;
            }
            if (data[idx].kind != 0x59) {
                SEC_RgstCameraData(cam, data[idx].attacker, data[idx].target, data[idx].tech & 0x7FFF, camFlags);
            } else if (data[idx].attacker < 6) {
                SEC_RgstCameraData(0x24, 1, 8, data[idx].tech, camFlags);
            } else {
                SEC_RgstCameraData(0x24, 8, 1, data[idx].tech, camFlags);
            }
        }
        if (data[idx].kind == 0x2A) {
            if (data[idx].attacker >= 6 && data[idx].tech >= 0x31) {
                sceneNo = D_00595DC0[data[idx].tech - 0x31];
            } else {
                sceneNo = data[idx].tech;
            }
            if (data[idx].attacker < 6) {
                sceneSe = D_00595E90[sceneNo];
            } else {
                sceneSe = D_00595F70[sceneNo];
            }
            if (sceneSe != -1) {
                if (D_005E0EB8[0].id == -1) {
                    D_005E0EB8[0].id = sceneSe;
                    D_005E0EB8[0].owner = data[idx].attacker;
                    D_005DEC90[count++] = SNDDRV_GetFileId(D_005E0EB8[0].id);
                } else if (D_005E0EB8[1].id == -1) {
                    D_005E0EB8[1].id = sceneSe;
                    D_005E0EB8[1].owner = data[idx].attacker;
                    D_005DEC90[count++] = SNDDRV_GetFileId(D_005E0EB8[1].id);
                } else {
                    PS2_SysError3("ADX SE REGIST ERROR", 0, 0, 0, 0);
                }
            }
            if (sceneNo >= 0x15 && sceneNo <= 0x22) {
                if (func_0053D988(data[idx].unk8) == 1) {
                    u16 itemNo = data[idx].unk8 & 0x7FFF;
                    D_005DEC90[count++] = D_00593D40[GLB_DATA->unk22FC[itemNo].unk20].unk0;
                    D_005DEC90[count++] = D_00593D40[GLB_DATA->unk22FC[itemNo].unk20].unk2;
                    if (sceneNo == 0x1C || sceneNo == 0x1E || sceneNo == 0x20 || sceneNo == 0x22) {
                        u16 itemNo = data[idx].unk8 & 0x7FFF;
                        D_005DEC90[count++] = D_00593D40[GLB_DATA->unk22FC[itemNo].unk20].unk0;
                        D_005DEC90[count++] = D_00593D40[GLB_DATA->unk22FC[itemNo].unk20].unk2;
                    }
                    flag = 1;
                }
            }
        }
        if ((data[idx].kind >= 0x17 && data[idx].kind <= 0x1B) || data[idx].kind == 0x21 || data[idx].kind == 0x2D || data[idx].kind == 0x34 || data[idx].kind == 0x44
            || data[idx].kind == 0x45 || data[idx].kind == 0x78 || data[idx].kind == 0x79 || data[idx].kind == 0x7A || data[idx].kind == 0x7B) {
            if (data[idx].attacker >= 6 && func_0053D8D8(data[idx].attacker) == 2) {
                ms = &GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[data[idx].attacker - 6].unk0].unk2];
                if (D_00596148[D_005960F0[ms->unk3A[0] - 0x10C]] != 0xFF) {
                    if (D_005E0EB8[2].id == -1) {
                        D_005E0EB8[2].id = 0xF6;
                        D_005E0EB8[2].owner = data[idx].attacker;
                        D_005DEC90[count++] = SNDDRV_GetFileId(D_005E0EB8[2].id);
                    } else if (D_005E0EB8[3].id == -1) {
                        D_005E0EB8[3].id = 0xF6;
                        D_005E0EB8[3].owner = data[idx].attacker;
                        D_005DEC90[count++] = SNDDRV_GetFileId(D_005E0EB8[3].id);
                    } else {
                        PS2_SysError3("ADX SE REGIST ERROR", 0, 0, 0, 0);
                    }
                }
            }
        }
    }
    if (flag == 1) {
        D_005DEC90[count] = 0xFFFF;
        return 1;
    }
    return 0;
}
