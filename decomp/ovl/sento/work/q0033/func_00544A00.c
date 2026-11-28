#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SesBattleInfo { u8 unk0; u8 unit; u8 target; u8 unk3; u16 unk4; u16 unk6; s16 unk8; u8 padA[2]; s32 unkC; s16 unk10; u8 unk12; u8 pad13; s32 unk14; s16 unk18; u8 charge; u8 pad1B; s32 unk1C; s32 unk20; u32 unk24; } SesBattleInfo;
typedef void (*SesActionFunc)(u8 no);
typedef struct SesActionNode { u8 unk0; u8 unk1; u8 unit; u8 target; u16 kind; s16 unk6; s16 unk8; u16 entryNo; s16 actionNo; u8 padE[2]; f32 startFrame; u8 next; u8 pad15[3]; SesActionFunc func; } SesActionNode;
extern u8 D_00595338[];
extern u8 D_005E1118;
extern u8 D_005E1119;
extern u8 D_005E111A;
extern u8 D_005E1120[100];
extern SesActionNode D_005E1188[100];
extern u8 D_005E1C83;
extern u8 D_005E1C85;
extern f32 acosf(f32 x);
extern void func_00536820(u16 id, u16 value);
extern void func_0053C930(u8 unit, u16 motion, u8 arg2, u8 arg3);
extern void func_0053D448(u8 unit, u8 step, u8 flags, u8 arg3, u8 arg4);
extern s32 func_0053D788(u8 unit, u8 hold, u8 arg2, u8 arg3);
extern void func_0053D890(u8 unit, u8 on);
extern s32 func_0053D8D8(u8 id);
extern s32 func_0053D988(u16 tech);
extern u16 func_0053D9F8(u8 unit, u16 tech, u16 sub);
extern void func_0053DC70(u8 flags, u8 unit, u16 tech, u8 repeat, u8 delay, u8 time);
extern void func_0053EB28(u8 slot, u8 mode);
extern s32 SEC_StartEnshutsuCamera(u16 kind, u16 unit, u16 target, s16 tech, s32 flags);
extern s32 SEF_FuncRgst(u16 kind, u8 unit, u8 target, u16 arg3, u16 arg4, u16 arg5, s16 arg6);
extern void SEF_WeaponDispChange(u8 unit, u16 weapon, s32 arg2, s32 arg3, s32 arg4);
extern void SEF_WeaponEraseCustomMS(u8 unit, s32 arg1);
extern void SEF_WeaponLocasDispStart(u8 unit);
extern void SEF_WeaponLocasDispEnd(u8 unit);
extern s32 SES_KakutoFileLoadCheck(u16 itemNo);
extern void SNTZENEIW_ChangeCharge(s32 id, s16 charge);
/* code */
/* Action node: weapon/technique use. Step 0 waits for the start frame, then starts the camera, message, motion and effects; step 1 waits for the motion, ends it and frees the node. */
void func_00544A00(u8 no)
{
    B3dV3d from;
    B3dV3d to;
    B3dV3d dir;
    s32 msgArg;
    s32 keepWeapon;
    SesActionNode *node;
    SesModelAnim *model;
    SesBattleInfo *entry;
    SesUnitEffect *effect;
    SesModelAnim *anim;
    GlbRecBFA8 *item;
    GlbRec1BAE8 *teki;
    SesActionNode *prev;
    f32 angle;
    u16 motion;
    s32 result;
    s32 i;
    s8 kakuto;
    s8 camFlags;
    u8 dispFlags;
    s32 flag;
    s32 noType;

    node = &D_005E1188[no];
    model = (SesModelAnim *)B3D_GetModel(D_005DF058[node->unit].modelID);
    entry = &D_005DFD28[node->entryNo];
    effect = &D_005DE7D8[node->unit];

    switch (node->unk1) {
    case 0:
        if (node->startFrame > 0.0f) {
            node->startFrame -= sesPlaySpeed;
            return;
        }
        D_005E1C83 = 0;
        switch (node->kind) {
        case 0x05:
        case 0x5A:
        case 0x6F:
        case 0x70:
            node->unk0 |= 1;
            kakuto = D_00595338[GLB_DATA->unk22FC[node->unk6 & 0x7FFF].unk20] - 1;
            if (kakuto == 8) {
                func_00536820(0x116, 5);
            } else if (kakuto == 9 || kakuto == 10) {
            } else if (kakuto == 11) {
                func_00536820(0x115, 5);
                model = (SesModelAnim *)B3D_GetModel(node->unit + 0x22);
                model->unk2C = 0;
                model->anim = 0x22;
                model->flags |= 2;
                model->duration = B3D_GetAnimationDuration(0x22);
                model->speed = 1.0f;
                model->time = 0.0f;
                effect->unk0 |= 0x40;
            } else if (kakuto >= 0) {
                func_00536820(0x115, 5);
            } else {
                func_00536820(0x125, 5);
            }
            motion = 0x1E;
            if (node->unit >= 6 && func_0053D8D8(node->unit) == 2) {
                motion = 0xB;
            } else if (node->kind == 0x5A) {
                motion = 0x21;
            }
            func_0053C930(node->unit, motion, 1, 0xFF);
            if (kakuto < 9 && SES_KakutoFileLoadCheck(node->unk6 & 0x7FFF) == 1) {
                SEF_WeaponLocasDispStart(node->unit);
            }
            flag = 0;
            if (node->unit < 6 && node->target < 6 && node->unit != node->target) {
                flag = 1;
            } else if (node->unit >= 6 && node->target >= 6) {
                flag = node->unit != node->target;
            }
            if (flag == 1) {
                from.x = D_005950C0[node->unit].x;
                from.y = D_005950C0[node->unit].y;
                from.z = 0.0f;
                dir.x = from.x - effect->unk28;
                dir.y = from.y - effect->unk2C;
                dir.z = from.z - effect->unk30;
                RwV3dNormalize(&from, &dir);
                to.x = D_005950C0[node->target].x;
                to.y = 0.3f;
                to.z = D_005950C0[node->target].z;
                dir.x = to.x - effect->unk28;
                dir.y = to.y - effect->unk2C;
                dir.z = to.z - effect->unk30;
                RwV3dNormalize(&to, &dir);
                dir.x = from.x * to.x;
                dir.z = from.z * to.z;
                angle = acosf(dir.x + dir.z) / 6.2831855f;
                if ((node->unit < 6 && to.x > 0.0f) || (node->unit >= 6 && to.x < 0.0f)) {
                    angle = 0.0f - angle;
                }
                effect->unk50 = 20.0f;
                effect->unk0 |= 4;
                effect->unk4C = angle / effect->unk50;
            }
            if (node->kind != 0x5A) {
                if (entry->unk3 & 2) {
                    D_005E1C83 = SEC_StartEnshutsuCamera(0x2A, node->unit, node->target, node->unk6 & 0x7FFF, 0);
                    INFOW_Open(0x67, NULL);
                } else if (entry->unk3 & 0x10) {
                    INFOW_Open(0x70, NULL);
                } else {
                    INFOW_Open(0x61, NULL);
                }
            }
            break;
        case 0x06:
        case 0x07:
        case 0x08:
        case 0x53:
        case 0x54:
        case 0x55:
        case 0x56:
        case 0x57:
        case 0x58:
        case 0x6B:
        case 0x6C:
        case 0x6D:
        case 0x71:
        case 0x72:
        case 0x73:
            keepWeapon = 0;
            node->unk0 = 0;
            node->startFrame = 0.0f;
            if (node->kind == 0x6B || node->kind == 0x6C || node->kind == 0x6D) {
                msgArg = (u16)node->unk8;
                node->unk8 = 0;
            }
            if (!(node->kind == 0x56 || node->kind == 0x57 || node->kind == 0x58 ||
                  node->kind == 0x6B || node->kind == 0x6C || node->kind == 0x6D)) {
                if (node->kind == 0x53 || node->kind == 0x54 || node->kind == 0x55) {
                    SEC_StartEnshutsuCamera(0x15, node->unit, node->unit, node->unk6 & 0x7FFF, 0);
                } else {
                    camFlags = entry->unk0 & 1;
                    if (entry->unk0 & 2) {
                        camFlags |= 2;
                    }
                    if ((node->unit < 6 && node->target < 6) || (node->unit >= 6 && node->target >= 6)) {
                        D_005E1C83 = SEC_StartEnshutsuCamera(0x2A, node->unit, node->unit, node->unk6 & 0x7FFF, camFlags);
                    } else {
                        D_005E1C83 = SEC_StartEnshutsuCamera(0, node->unit, node->unit, node->unk6 & 0x7FFF, camFlags);
                    }
                    flag = 0;
                    if (node->unit == node->target) {
                        flag = 1;
                    }
                    if (D_005E1C83 == 1 && flag == 0) {
                        from.x = D_005950C0[node->unit].x;
                        from.y = D_005950C0[node->unit].y;
                        from.z = 0.0f;
                        dir.x = from.x - effect->unk28;
                        dir.y = from.y - effect->unk2C;
                        dir.z = from.z - effect->unk30;
                        RwV3dNormalize(&from, &dir);
                        to.x = D_005950C0[node->target].x;
                        to.y = 0.3f;
                        to.z = D_005950C0[node->target].z;
                        dir.x = to.x - effect->unk28;
                        dir.y = to.y - effect->unk2C;
                        dir.z = to.z - effect->unk30;
                        RwV3dNormalize(&to, &dir);
                        dir.x = from.x * to.x;
                        dir.z = from.z * to.z;
                        angle = acosf(dir.x + dir.z) / 6.2831855f;
                        if ((node->unit < 6 && to.x > 0.0f) || (node->unit >= 6 && to.x < 0.0f)) {
                            angle = 0.0f - angle;
                        }
                        effect->unk50 = 16.0f;
                        effect->unk0 |= 4;
                        effect->unk4C = angle / effect->unk50;
                    }
                }
                if (node->kind == 6 || node->kind == 7 || node->kind == 8 ||
                    node->kind == 0x71 || node->kind == 0x72 || node->kind == 0x73) {
                    if (entry->unk3 & 2) {
                        INFOW_Open(0x67, NULL);
                    } else {
                        msgArg = node->unk6 & 0x7FFF;
                        INFOW_Open(0x59, &msgArg);
                    }
                }
            } else {
                node->unk0 |= 1;
                if (node->kind == 0x6B || node->kind == 0x6C || node->kind == 0x6D) {
                    if (msgArg == 29) {
                        INFOW_Open(0x6F, NULL);
                    } else if (msgArg == 31) {
                        INFOW_Open(0x6E, NULL);
                    } else if (msgArg == 33) {
                        INFOW_Open(0x6D, NULL);
                    }
                    SEC_StartEnshutsuCamera(0x29, node->unit, node->unit, node->unk6 & 0x7FFF, 0);
                    func_0053DC70(0xE, node->unit, node->unk6, 0, 0, 0);
                } else {
                    SEC_StartEnshutsuCamera(0x27, node->unit, node->unit, node->unk6 & 0x7FFF, 0);
                    func_0053DC70(6, node->unit, node->unk6, 0, 0, 0);
                    if ((u16)node->unk8 != 0) {
                        func_0053DC70(6, node->unit, node->unk8 | 0x8000, 0, 0, 0);
                    }
                }
            }
            if (node->unit < 6 || func_0053D8D8(node->unit) != 2) {
                if (node->kind == 0x6B || node->kind == 0x6C || node->kind == 0x6D) {
                    motion = 0x45;
                } else {
                    motion = func_0053D9F8(node->unit, node->unk6, node->unk8);
                }
                func_0053C930(node->unit, motion, 1, 0xFF);
                if (node->kind == 0x6B || node->kind == 0x6C || node->kind == 0x6D) {
                    D_005E1C83 = 0;
                    func_0053D448(node->unit, 1, 0, 1, 0xA);
                } else if (node->kind == 0x56 || node->kind == 0x57 || node->kind == 0x58) {
                    item = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[node->unk6 & 0x7FFF].unk20];
                    if ((item->unk14 & 0x1F) == 15 || (item->unk14 & 0x1F) == 17) {
                        func_0053D448(node->unit, 1, 0, item->unk1A, 0x2E);
                    } else {
                        func_0053D448(node->unit, 1, 0, item->unk1A, 0xA);
                    }
                    D_005E1C83 = 0;
                }
                if (node->kind == 6 || node->kind == 7 || node->kind == 8) {
                    keepWeapon = D_005E1C83 == 1;
                }
                if (func_0053D988(node->unk6) == 1) {
                    if (node->kind == 0x56 || node->kind == 0x57 || node->kind == 0x58) {
                        if (D_005DFD28[node->entryNo - 1].unit == node->unit &&
                            (u16)D_005DFD28[node->entryNo - 1].unk6 == (u16)node->unk6) {
                            SEF_WeaponEraseCustomMS(node->unit, 1);
                        }
                    }
                    if (keepWeapon == 0) {
                        SEF_WeaponDispChange(node->unit, GLB_DATA->unk22FC[node->unk6 & 0x7FFF].unk20, 1, 1, 1);
                    } else {
                        SEF_WeaponDispChange(node->unit, GLB_DATA->unk22FC[node->unk6 & 0x7FFF].unk20, 1, 1, 0);
                    }
                } else if (keepWeapon == 0) {
                    if (node->kind == 0x56 || node->kind == 0x57 || node->kind == 0x58) {
                        SEF_WeaponEraseCustomMS(node->unit, 1);
                    } else {
                        SEF_WeaponEraseCustomMS(node->unit, 0);
                    }
                } else {
                    SEF_WeaponDispChange(node->unit, 0xFFFF, 1, 1, 0);
                }
            } else {
                teki = &GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[node->unit - 6].unk0].unk2];
                noType = teki->unk22[0].type == 0;
                for (i = 0; i < 6; i++) {
                    if (teki->unk22[i].part == (node->unk6 & 0x7FFF)) {
                        break;
                    }
                }
                func_0053C930(node->unit, i + 0xE - noType, 1, 0xFF);
            }
            if (!(model->flags & 1)) {
                model->flags |= 1;
                anim = (SesModelAnim *)B3D_GetModel(D_005DEFB8[node->unit]);
                anim->flags |= 1;
                func_0053EB28(node->unit, 1);
                if ((effect->flags & 1) && effect->effect[0] == 0xFF) {
                    effect->effect[0] = SEF_FuncRgst(0x1E, node->unit, node->unit, 0, 0, 0, -1);
                }
                if (effect->effect[1] == 0xFF && (effect->flags & 2)) {
                    effect->effect[1] = SEF_FuncRgst(0x1F, node->unit, node->unit, 0, 0, 0, -1);
                }
                if (effect->effect[2] == 0xFF && !(effect->flags & 2) && (effect->flags & 4)) {
                    effect->effect[2] = SEF_FuncRgst(0x20, node->unit, node->unit, 0, 0, 0, -1);
                }
            }
            break;
        }
        if (node->unit < 6 && (s8)D_005DFD28[node->entryNo].unk12 != 0) {
            SNTZENEIW_ChangeCharge(node->unit, (s8)D_005DFD28[node->entryNo].charge);
        }
        node->unk1 = 1;
    case 1:
        result = func_0053D788(node->unit, 0, 1, 0xFF);
        if (!(node->unk0 & 1)) {
            if (result != 1) {
                return;
            }
            if (node->kind == 6 || node->kind == 7 || node->kind == 8 ||
                node->kind == 0x53 || node->kind == 0x54 || node->kind == 0x55 ||
                node->kind == 0x71 || node->kind == 0x72 || node->kind == 0x73) {
                dispFlags = 2;
                if (node->kind == 0x53 || node->kind == 0x54 || node->kind == 0x55) {
                    dispFlags = 6;
                }
                func_0053DC70(dispFlags, node->unit, node->unk6, 0, 0, 0);
                if ((u16)node->unk8 != 0) {
                    func_0053DC70(dispFlags, node->unit, node->unk8 | 0x8000, 0, 0, 0);
                }
                item = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[node->unk6 & 0x7FFF].unk20];
                if ((item->unk14 & 0x1F) == 15 || (item->unk14 & 0x1F) == 17) {
                    func_0053D448(node->unit, 1, 0, item->unk1A, 0x2E);
                } else {
                    func_0053D448(node->unit, 1, 0, item->unk1A, 0xFF);
                }
                if (D_005E1C83 == 1 && node->kind != 0x71 && node->kind != 0x72 && node->kind != 0x73) {
                    node->next = 0xFE;
                    if ((item->unk14 & 0x1F) == 15 || (item->unk14 & 0x1F) == 17) {
                        D_005E1C85 = 0x2E;
                    }
                }
            }
            node->unk0 |= 1;
            return;
        }
        if (result != 0) {
            if (result == 1) {
                if (node->kind == 6 || node->kind == 7 || node->kind == 8 ||
                    node->kind == 0x56 || node->kind == 0x57 || node->kind == 0x58) {
                    keepWeapon = 0;
                    if (node->kind == 6 || node->kind == 7 || node->kind == 8) {
                        keepWeapon = D_005E1C83 == 1;
                    }
                    if (keepWeapon == 0) {
                        result = 2;
                        func_0053D890(node->unit, 1);
                    }
                } else if (node->kind == 0x53 || node->kind == 0x54 || node->kind == 0x55) {
                    result = 2;
                    func_0053D890(node->unit, 1);
                }
            }
        }
        if (result != 2) {
            return;
        }
        if (node->kind == 6 || node->kind == 7 || node->kind == 8 ||
            node->kind == 0x71 || node->kind == 0x72 || node->kind == 0x73) {
            if ((D_005E1C83 ^ 1) == 0) {
                if (node->unit < 6) {
                    for (i = 0; i < 6; i++) {
                        if (GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[node->unit]].unk0].unk22[i].type == 0) {
                            SEF_WeaponDispChange(node->unit, GLB_DATA->unk22FC[GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[node->unit]].unk0].unk22[i].part].unk20, 1, 0, 0);
                            break;
                        }
                    }
                    if (i == 6) {
                        SEF_WeaponDispChange(node->unit, 0xFFFF, 1, 0, 0);
                    }
                } else if (func_0053D8D8(node->unit) != 2) {
                    for (i = 0; i < 6; i++) {
                        if (GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[node->unit - 6].unk0].unk2].unk22[i].type == 0) {
                            SEF_WeaponDispChange(node->unit, GLB_DATA->unk22FC[GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[node->unit - 6].unk0].unk2].unk22[i].part].unk20, 1, 0, 0);
                            break;
                        }
                    }
                    if (i == 6) {
                        SEF_WeaponDispChange(node->unit, 0xFFFF, 1, 0, 0);
                    }
                }
            }
        } else if (node->kind == 5 || node->kind == 0x5A || node->kind == 0x6F || node->kind == 0x70) {
            if (SES_KakutoFileLoadCheck(node->unk6 & 0x7FFF) == 1) {
                SEF_WeaponLocasDispEnd(node->unit);
            }
            if ((node->unk6 & 0x7FFF) == 0x260) {
                effect->unk0 &= ~0x40;
                model = (SesModelAnim *)B3D_GetModel(node->unit + 0x22);
                model->flags &= ~2;
            }
        }
        if (node->kind >= 0x53 && node->kind <= 0x58) {
        } else if (node->kind == 0x5A) {
        } else if (node->kind == 5 && D_005E0CE0[node->unit] == 1) {
            func_0053C930(node->unit, 9, 1, 0xFF);
        } else if (!(node->kind == 6 || node->kind == 7 || node->kind == 8)) {
            func_0053C930(node->unit, 0, 1, 0xFF);
        }
        if (node->kind == 0x5A) {
            func_0053C930(node->unit, 0, 1, 0xFF);
        }
        D_005E1120[no] = D_005E111A;
        D_005E111A = no;
        if (D_005E1119 == no) {
            if (node->next != 0xFF) {
                D_005E1119 = node->next;
            } else {
                D_005E1119 = 0xFF;
            }
        } else {
            prev = &D_005E1188[D_005E1119];
            for (;;) {
                if (prev->next == no) {
                    prev->next = node->next;
                    break;
                }
                prev = &D_005E1188[prev->next];
            }
        }
        D_005E1118--;
        break;
    }
}
