#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SesUnitEffect { u16 unk0; u8 unk2; u8 effect[3]; u8 flags; u8 unk7; u8 unk8; u8 unk9; u8 unkA; u8 padB; u16 unkC; u8 padE[2]; f32 unk10; f32 unk14; f32 unk18; f32 unk1C; f32 unk20; u16 unk24; u8 pad26[2]; f32 unk28; f32 unk2C; f32 unk30; f32 unk34; f32 unk38; f32 unk3C; u8 pad40[0xC]; f32 unk4C; f32 unk50; u8 pad54[4]; f32 unk58; f32 unk5C; u8 pad60[4]; } SesUnitEffect;
typedef struct SesModelEntry { s32 modelID; s32 unk4; s32 txdFile[16]; s32 modelFile[16]; s32 txdHandle[16]; s32 modelHandle[16]; u8 unk108; u8 pad109[0x1F]; } SesModelEntry;
typedef struct SesModelState { u8 active; u8 unk1; u8 partCount; } SesModelState;
typedef void (*SesModelCallback)(void);
typedef struct SesEnshutsuEntry { u8 unk0; u8 unit; u8 target; u8 unk3; u16 kind; s16 unk6; s16 unk8; u8 padA[2]; s32 unkC; s16 unk10; s8 unk12; u8 pad13; s32 unk14; s16 unk18; s8 charge; u8 pad1B; s32 unk1C; s32 unk20; u32 unk24; } SesEnshutsuEntry;
typedef void (*SesActionFunc)(u8 no);
typedef struct SesActionNode { u8 unk0; u8 unk1; u8 unit; u8 target; u16 kind; s16 unk6; s16 unk8; u16 entryNo; s16 actionNo; u8 padE[2]; f32 startFrame; u8 next; u8 pad15[3]; SesActionFunc func; } SesActionNode;
typedef struct SesModelAnim { u8 pad0[0xE]; u16 flags; u8 pad10[0x18]; s16 anim; s16 nextAnim; s32 unk2C; f32 duration; f32 time; f32 speed; } SesModelAnim;
typedef struct SesStandPos { f32 x; f32 z; } SesStandPos;
extern SesUnitEffect D_005DE7D8[];
extern SesModelEntry D_005DF058[11];
extern SesModelState D_005DF028[11];
extern s32 D_005DEFB8[11];
extern SesModelCallback D_005DE418[][20];
extern B3dV3d D_005950C0[11];
extern B3dV3d D_0059C860[11];
extern SesStandPos D_00595148[][5];
extern B3dV3d D_00595098;
extern B3dV3d D_005950A8;
extern u8 D_00595338[];
extern u8 D_00593AD0[][3];
extern SesEnshutsuEntry D_005DFD28[];
extern u8 D_005E0CC8;
extern u8 D_005E0CCA;
extern u8 D_005E1118;
extern u8 D_005E1119;
extern u8 D_005E111A;
extern u8 D_005E1120[100];
extern SesActionNode D_005E1188[100];
extern u8 D_005E1C83;
extern u8 D_005E1C85;
extern f32 sesPlaySpeed;
extern f32 acosf(f32 x);
extern void func_00536820(u16 id, u16 value);
extern void func_00536A88(s32 modelID);
extern void func_0053B400(u8 slot);
extern void func_0053C930(u8 unit, u16 motion, u8 arg2, u8 arg3);
extern s32 func_0053D788(u8 unit, u8 hold, u8 arg2, u8 arg3);
extern s32 func_0053D8D8(u8 id);
extern void func_0053EB28(u8 slot, u8 mode);
extern s32 SEC_StartEnshutsuCamera(u16 kind, u16 unit, u16 target, s16 tech, s32 flags);
extern void SEF_DamageNumDisp(u8 unit, s32 kind, s16 value, s32 arg3, s32 arg4);
extern void SEF_FuncDelete(u8 no);
extern s32 SEF_FuncRgst(u16 kind, u8 unit, u8 target, u16 arg3, u16 arg4, u16 arg5, s16 arg6);
extern s32 SEF_FuncRgst2(u16 kind, u8 unit, u8 target, u16 arg3, f32 *scale, u8 *color, u16 pattern, u16 delay, s16 arg8);
extern void SEF_SetWeaponLocasDispCB(u8 unit);
extern void SEF_WeaponDispCustomMS(u8 unit, u16 weapon, u8 disp, u8 type, u8 mode);
extern void SEF_WeaponEraseCustomMS(u8 unit, s32 arg1);
extern void SEF_WeaponLocasDispStart(u8 unit);
extern void SEF_WeaponLocasDispEnd(u8 unit);
extern s32 SES_GetModelID(u8 slot);
extern s32 SES_KakutoFileLoadCheck(u16 itemNo);
extern void SNTKOEIW_ChangeCharge(s32 id, s16 charge);
extern void SNTZENEIW_ChangeCharge(s32 id, s16 charge);
/* code */
/* Action node: moves the acting unit to its attack position for the performance kind (melee, shot, special,
 * swap, ...), waits for the motion to finish, snaps it back to its stand position and unlinks the node. */
void func_00545D80(u8 no)
{
    B3dV3d move;
    B3dV3d pos;
    B3dV3d dir;
    B3dV3d dir2;
    B3dV3d tmp;
    B3dV3d scale;
    u8 color[4];
    s32 msgArg;
    s32 skip;
    u16 camera;
    SesActionNode *node;
    SesActionNode *prev;
    SesUnitEffect *effect;
    SesEnshutsuEntry *entry;
    SesModelEntry *mentry;
    SesModelEntry *src;
    SesModelState *state;
    GlbRec1DA8 *ms;
    B3dModel *model;
    B3dModel *targetModel;
    B3dModel *shadow;
    B3dV3d *mpos;
    B3dV3d *spos;
    f32 frames;
    f32 angle;
    s32 isAlly; /* attacker is on the player side */
    f32 baseZ;
    f32 size;
    s32 done;
    s8 flags;
    s32 i;
    s32 txd;
    s32 partNo;
    s32 a;
    s32 b;
    s32 c;
    s8 kakuto;
    u16 motion;
    u16 tech;
    u16 kind;
    u16 range;
    u8 slot;
    u8 unit; /* read in both arms of the slot choice (the original loads it twice) */
    u8 effFlags;

    node = &D_005E1188[no];
    effect = &D_005DE7D8[node->unit];
    model = B3D_GetModel(D_005DF058[node->unit].modelID);
    targetModel = B3D_GetModel(D_005DF058[node->target].modelID);
    shadow = B3D_GetModel(D_005DEFB8[node->unit]);
    entry = &D_005DFD28[node->entryNo];
    switch (node->unk1) {
    case 0:
        if (node->startFrame > 0.0f) {
            node->startFrame -= sesPlaySpeed;
            break;
        }
        skip = 0;
        switch (node->kind) {
        case 2:
            if (node->unit < 6 || func_0053D8D8(node->unit) != 2) {
                func_0053C930(node->unit, 1, 1, 0xFF);
            } else {
                func_0053C930(node->unit, 1, 1, 0xFF);
            }
            pos.x = D_00595148[node->unit][node->target].x;
            pos.y = 0.3f;
            pos.z = D_00595148[node->unit][node->target].z;
            frames = 10.0f;
            move.x = pos.x - effect->unk28;
            move.y = pos.y - effect->unk2C;
            move.z = pos.z - effect->unk30;
            B3D_SetMatrixLookAt((B3dMatrix *)model->matrix, &pos, &D_00595098);
            B3D_SetMatrixLookAt((B3dMatrix *)targetModel->matrix, &pos, &D_00595098);
            move.x /= frames;
            move.y /= frames;
            move.z /= frames;
            break;
        case 3:
            if (node->unit < 6 || func_0053D8D8(node->unit) != 2) {
                func_0053C930(node->unit, 2, 1, 0xFF);
            } else {
                func_0053C930(node->unit, 1, 1, 0xFF);
            }
            frames = 10.0f;
            move.x = D_005950C0[node->unit].x - effect->unk28;
            move.y = D_005950C0[node->unit].y - effect->unk2C;
            move.z = D_005950C0[node->unit].z - effect->unk30;
            move.x /= frames;
            move.y /= frames;
            move.z /= frames;
            SEC_StartEnshutsuCamera(6, node->unit, node->unit, node->unk6, 0);
            func_00536820(0x125, 0xB);
            func_00536820(0x126, 0x15);
            break;
        case 0xD:
        case 0x47:
        case 0x48:
            if (node->kind != 0x47) {
                SEC_StartEnshutsuCamera(10, node->unit, node->unit, node->unk6, 0);
                INFOW_Open(0x60, NULL);
            }
            if (D_005DFD28[node->entryNo].unk14 > 0) {
                if (node->unit < 6 || func_0053D8D8(node->unit) != 2) {
                    func_0053C930(node->unit, 2, 1, 0xFF);
                } else {
                    func_0053C930(node->unit, 1, 1, 0xFF);
                }
                move.x = D_0059C860[node->unit].x - effect->unk28;
                move.y = D_0059C860[node->unit].y - effect->unk2C;
                move.z = D_0059C860[node->unit].z - effect->unk30;
                if (node->unit < 6) {
                    SNTZENEIW_ChangeCharge(node->unit, D_005DFD28[node->entryNo].charge);
                }
                frames = 10.0f;
                move.x /= frames;
                move.y /= frames;
                move.z /= frames;
                func_00536820(0x125, 0xB);
                func_00536820(0x126, 0x15);
            } else {
                skip = 1;
                effect->unk0 |= 8;
                effect->unk8 = 0x18;
                effect->unk7 = 0x18;
                B3D_ModelSetNodeAlpha(SES_GetModelID(node->unit), -1, 1);
                B3D_ModelSetMaterialAlpha(0xFF, SES_GetModelID(node->unit), -1);
                SEF_WeaponEraseCustomMS(node->unit, 0);
                model = B3D_GetModel(D_005DEFB8[node->unit]);
                model->unkE &= ~1;
                func_0053EB28(node->unit, 2);
            }
            if (node->kind != 0x48) {
                node->next = 0xFE;
                D_005E1C85 += 5;
            }
            break;
        case 0xE:
            if (node->unit < 6 || func_0053D8D8(node->unit) != 2) {
                func_0053C930(node->unit, 2, 1, 0xFF);
            } else {
                func_0053C930(node->unit, 1, 1, 0xFF);
            }
            move.x = D_005950C0[node->unit].x - effect->unk28;
            move.y = D_005950C0[node->unit].y - effect->unk2C;
            move.z = D_005950C0[node->unit].z - effect->unk30;
            INFOW_Open(0x60, NULL);
            if (node->unit < 6) {
                SNTZENEIW_ChangeCharge(node->unit, D_005DFD28[node->entryNo].charge);
            }
            frames = 10.0f;
            SEC_StartEnshutsuCamera(10, node->unit, node->unit, node->unk6, 0);
            move.x /= frames;
            move.y /= frames;
            move.z /= frames;
            func_00536820(0x125, 0xB);
            func_00536820(0x126, 0x15);
            SEF_DamageNumDisp(node->unit, 4, 0, 5, 0);
            break;
        case 4:
        case 0x59:
            func_00536820(0x125, 0xC);
            motion = 0;
            func_00536820(0x126, 0x14);
            tech = node->unk6;
            kakuto = D_00595338[GLB_DATA->unk22FC[tech & 0x7FFF].unk20] - 1;
            if (kakuto == 8) {
                func_00536820(0x116, 0x15);
            } else if (kakuto == 9 || kakuto == 10) {
                motion = (tech & 0x8000) ? 0x26 : 0;
            } else if (kakuto == 11) {
                func_00536820(0x115, 0x15);
                model = B3D_GetModel(node->unit + 0x22);
                ((SesModelAnim *)model)->unk2C = 0;
                ((SesModelAnim *)model)->anim = 0x21;
                ((SesModelAnim *)model)->flags |= 2;
                ((SesModelAnim *)model)->duration = B3D_GetAnimationDuration(0x21);
                ((SesModelAnim *)model)->speed = 1.0f;
                ((SesModelAnim *)model)->time = 0;
                effect->unk0 |= 0x40;
            } else if (kakuto >= 0) {
                func_00536820(0x115, 0x15);
            }
            if (motion == 0) {
                motion = 0x23;
            }
            if (node->unit < 6) {
                slot = node->target - 6;
            } else {
                slot = node->target;
                if (func_0053D8D8(node->unit) == 2) {
                    motion = 0xC;
                }
            }
            func_0053C930(node->unit, motion, 1, 0xFF);
            camera = 1;
            if (node->kind != 0x59) {
                range = node->unk6 - 0x34F;
                if (range >= 4) {
                    pos.y = 0.3f;
                    pos.x = D_00595148[node->unit][slot].x;
                    pos.z = D_00595148[node->unit][slot].z;
                    move.x = pos.x - effect->unk28;
                    move.y = pos.y - effect->unk2C;
                    move.z = pos.z - effect->unk30;
                } else {
                    if (range < 2) {
                        camera = 0x25;
                    }
                    move.x = move.y = move.z = 0.0f;
                    FIFO_UnLockMemory(FIFO_GetHandle(DISC_GetFifoId(0x4167)));
                    FIFO_OpenMemory(FIFO_GetHandle(DISC_GetFifoId(0x4167)));
                }
                /* both arms are identical in the original too (it keeps the dead target-side test) */
                if (node->target < 6) {
                    dir.z = 0.0f;
                    baseZ = dir.z;
                    dir.x = D_005950C0[node->unit].x;
                    dir.y = D_005950C0[node->unit].y;
                    tmp.x = dir.x - effect->unk28;
                    tmp.y = dir.y - effect->unk2C;
                    tmp.z = baseZ - effect->unk30;
                    RwV3dNormalize(&dir, &tmp);
                    dir2.y = 0.3f;
                    dir2.x = D_005950C0[node->target].x;
                    dir2.z = D_005950C0[node->target].z;
                    tmp.x = dir2.x - effect->unk28;
                    tmp.y = dir2.y - effect->unk2C;
                    tmp.z = dir2.z - effect->unk30;
                    RwV3dNormalize(&dir2, &tmp);
                    tmp.x = dir.x * dir2.x;
                    tmp.z = dir.z * dir2.z;
                    angle = acosf(tmp.x + tmp.z) / 6.2831855f;
                    isAlly = node->unit < 6;
                } else {
                    dir.z = 0.0f;
                    baseZ = dir.z;
                    dir.x = D_005950C0[node->unit].x;
                    dir.y = D_005950C0[node->unit].y;
                    tmp.x = dir.x - effect->unk28;
                    tmp.y = dir.y - effect->unk2C;
                    tmp.z = baseZ - effect->unk30;
                    RwV3dNormalize(&dir, &tmp);
                    dir2.y = 0.3f;
                    dir2.x = D_005950C0[node->target].x;
                    dir2.z = D_005950C0[node->target].z;
                    tmp.x = dir2.x - effect->unk28;
                    tmp.y = dir2.y - effect->unk2C;
                    tmp.z = dir2.z - effect->unk30;
                    RwV3dNormalize(&dir2, &tmp);
                    tmp.x = dir.x * dir2.x;
                    tmp.z = dir.z * dir2.z;
                    angle = acosf(tmp.x + tmp.z) / 6.2831855f;
                    isAlly = node->unit < 6;
                }
                if (isAlly ? baseZ < dir2.x : dir2.x < baseZ) {
                    angle = 0.0f - angle;
                }
                effect->unk50 = 10.0f;
                effect->unk0 |= 4;
                effect->unk4C = angle / 10.0f;
            } else {
                if (node->unit < 6) {
                    a = 1;
                    b = 1;
                    c = 8;
                    slot = 2;
                } else {
                    a = 8;
                    b = 2;
                    c = 1;
                    slot = 1;
                }
                if (!((u16)node->unk6 >= 0x34F && (u16)node->unk6 <= 0x352)) {
                    pos.y = 0.3f;
                    pos.x = D_00595148[a][slot].x;
                    pos.z = D_00595148[a][slot].z;
                    move.x = pos.x - effect->unk28;
                    move.y = pos.y - effect->unk2C;
                    move.z = pos.z - effect->unk30;
                } else {
                    move.x = move.y = move.z = 0.0f;
                    FIFO_UnLockMemory(FIFO_GetHandle(DISC_GetFifoId(0x4167)));
                    FIFO_OpenMemory(FIFO_GetHandle(DISC_GetFifoId(0x4167)));
                }
                B3D_SetMatrixLookAt((B3dMatrix *)model->matrix, &pos, &D_00595098);
                pos.y = 0.3f;
                pos.x = D_00595148[c][b].x;
                pos.z = D_00595148[c][b].z;
                B3D_SetMatrixLookAt((B3dMatrix *)targetModel->matrix, &pos, &D_00595098);
            }
            frames = 8.0f;
            move.x *= 0.125f;
            move.y *= 0.125f;
            move.z *= 0.125f;
            if (node->unit < 6 && entry->unk12 != 0) {
                SNTZENEIW_ChangeCharge(node->unit, entry->charge);
            }
            D_005E1C83 = 0;
            if (node->kind != 0x59) {
                flags = entry->unk0 & 1;
                if (entry->unk0 & 2) {
                    flags |= 2;
                }
                D_005E1C83 = SEC_StartEnshutsuCamera(camera, node->unit, node->target, node->unk6 & 0x7FFF, flags);
                msgArg = node->unk6 & 0x7FFF;
                INFOW_Open(0x59, &msgArg);
            } else if ((u16)node->unk8 == 0x2B) {
                if (node->unit < 6) {
                    SEC_StartEnshutsuCamera(0x24, 1, 2, node->unk6 & 0x7FFF, 0);
                } else {
                    SEC_StartEnshutsuCamera(0x24, 8, 1, node->unk6 & 0x7FFF, 0);
                }
            }
            if (node->unit < 6 || func_0053D8D8(node->unit) != 2) {
                SEF_WeaponDispCustomMS(node->unit, GLB_DATA->unk22FC[node->unk6 & 0x7FFF].unk20, 1, 0, 1);
            }
            if (kakuto < 9 && SES_KakutoFileLoadCheck(node->unk6 & 0x7FFF) == 1) {
                SEF_WeaponLocasDispStart(node->unit);
            }
            effect->unk5C = 0.0f;
            break;
        case 0xF:
            if (node->unit < 6 || func_0053D8D8(node->unit) != 2) {
                func_0053C930(node->unit, 2, 1, 0xFF);
            } else {
                func_0053C930(node->unit, 1, 1, 0xFF);
            }
            move.x = D_0059C860[node->unit].x - effect->unk28;
            move.y = D_0059C860[node->unit].y - effect->unk2C;
            move.z = D_0059C860[node->unit].z - effect->unk30;
            if (node->unit < 6) {
                SNTKOEIW_ChangeCharge(D_005E0CC8, D_005DFD28[node->entryNo].charge);
            }
            frames = 10.0f;
            move.x /= frames;
            move.y /= frames;
            move.z /= frames;
            func_00536820(0x125, 0xB);
            func_00536820(0x126, 0x15);
            break;
        case 0x10:
            if (node->unit < 6 || func_0053D8D8(node->unit) != 2) {
                func_0053C930(node->unit, 1, 1, 0xFF);
            } else {
                func_0053C930(node->unit, 1, 1, 0xFF);
            }
            frames = 10.0f;
            move.x = D_005950C0[node->unit].x - effect->unk28;
            move.y = D_005950C0[node->unit].y - effect->unk2C;
            move.z = D_005950C0[node->unit].z - effect->unk30;
            move.x /= frames;
            move.y /= frames;
            move.z /= frames;
            func_00536820(0x125, 0xB);
            func_00536820(0x126, 0x15);
            break;
        case 0x2B:
            if (node->unit < 6 || func_0053D8D8(node->unit) != 2) {
                func_0053C930(node->unit, 2, 1, 0xFF);
            } else {
                func_0053C930(node->unit, 1, 1, 0xFF);
            }
            frames = 10.0f;
            move.x = D_005950C0[node->unit].x - effect->unk28;
            move.y = D_005950C0[node->unit].y - effect->unk2C;
            move.z = D_005950C0[node->unit].z - effect->unk30;
            move.x /= frames;
            move.y /= frames;
            move.z /= frames;
            func_00536820(0x125, 0xB);
            func_00536820(0x126, 0x15);
            effect->unk5C = 25.0f;
            break;
        }
        effect->unk58 = frames;
        effect->unk34 = move.x;
        effect->unk38 = move.y;
        effect->unk3C = move.z;
        node->unk1 = 1;
        if (skip) {
            break;
        }
    case 1:
        if (node->kind == 0x2B) {
            effect->unk5C -= 1.0f;
        }
        if ((node->kind != 0x2B && func_0053D788(node->unit, 0, 1, 0xFF) != 2) ||
            (node->kind == 0x2B && effect->unk5C > 0.0f)) {
            done = 0;
            if (node->kind == 4 || node->kind == 0x59) {
                if (effect->unk14 >= 12.0f && effect->unk14 < 20.0f) {
                    done = 1;
                    if (effect->unk14 == 12.0f && !((u16)node->unk6 >= 0x34F && (u16)node->unk6 <= 0x352)) {
                        if (node->unit >= 6) {
                            size = GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[node->unit - 6].unk0].unk2].unk20 / 10.0f;
                            scale.z = size;
                            scale.y = size;
                            scale.x = size;
                        } else {
                            size = 1.0f;
                            scale.z = size;
                            scale.y = size;
                            scale.x = size;
                        }
                        color[3] = 0xFF;
                        color[2] = 0xFF;
                        color[1] = 0xFF;
                        color[0] = 0xFF;
                        SEF_FuncRgst2(0, node->unit, node->target, 0, &scale.x, color, 0, 0xB, 1);
                    }
                } else if (node->kind != 0x59 && effect->unk14 == 1.0f && D_005E1C83 == 0) {
                    pos.y = 0.3f;
                    pos.x = D_005950C0[node->unit].x;
                    pos.z = D_005950C0[node->unit].z;
                    B3D_SetMatrixLookAt((B3dMatrix *)targetModel->matrix, &pos, &D_00595098);
                }
            } else {
                if (effect->unk14 >= 11.0f && effect->unk14 < 21.0f) {
                    done = 1;
                    if (node->kind != 0xF && node->kind != 0xD && node->kind != 0x47 && node->kind != 0x48 && effect->unk14 == 11.0f) {
                        if (node->unit >= 6) {
                            size = GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[node->unit - 6].unk0].unk2].unk20 / 10.0f;
                            scale.z = size;
                            scale.y = size;
                            scale.x = size;
                        } else {
                            size = 1.0f;
                            scale.z = size;
                            scale.y = size;
                            scale.x = size;
                        }
                        color[3] = 0xFF;
                        color[2] = 0xFF;
                        color[1] = 0xFF;
                        color[0] = 0xFF;
                        SEF_FuncRgst2(0, node->unit, node->target, 0, &scale.x, color, 0, 0xB, 1);
                    }
                }
            }
            if (done == 1) {
                move.x = effect->unk34 * sesPlaySpeed;
                move.y = effect->unk38 * sesPlaySpeed;
                move.z = effect->unk3C * sesPlaySpeed;
                B3D_TranslateObject(model->matrix, &move, 1);
                B3D_TranslateObject(shadow->matrix, &move, 1);
                effect->unk58 -= sesPlaySpeed;
                if (effect->unk58 <= 0.0f) {
                    mpos = &model->matrix->pos;
                    spos = &shadow->matrix->pos;
                    kind = node->kind;
                    if (kind == 2 || kind == 4) {
                        if (!((u16)node->unk6 >= 0x34F && (u16)node->unk6 <= 0x352)) {
                            if (node->unit < 6) {
                                slot = node->target - 6;
                                unit = node->unit;
                            } else {
                                slot = node->target;
                                unit = node->unit;
                            }
                            mpos->x = spos->x = effect->unk28 = D_00595148[unit][slot].x;
                            mpos->y = spos->y = effect->unk2C = 0.3f;
                            mpos->z = spos->z = effect->unk30 = D_00595148[node->unit][slot].z;
                        }
                    } else if (kind == 3 || kind == 0xE || kind == 0x10 || kind == 0x2B) {
                        mpos->x = spos->x = effect->unk28 = D_005950C0[node->unit].x;
                        mpos->y = spos->y = effect->unk2C = D_005950C0[node->unit].y;
                        mpos->z = spos->z = effect->unk30 = D_005950C0[node->unit].z;
                    } else if (kind == 0xD || kind == 0x47 || kind == 0x48 || kind == 0xF) {
                        mpos->x = spos->x = effect->unk28 = D_0059C860[node->unit].x;
                        mpos->y = spos->y = effect->unk2C = D_0059C860[node->unit].y;
                        mpos->z = spos->z = effect->unk30 = D_0059C860[node->unit].z;
                    } else if (kind == 0x59) {
                        if (!((u16)node->unk6 >= 0x34F && (u16)node->unk6 <= 0x352)) {
                            if (node->unit < 6) {
                                a = 1;
                                c = 2;
                            } else {
                                a = 8;
                                c = 1;
                            }
                            mpos->x = spos->x = effect->unk28 = D_00595148[a][c].x;
                            mpos->y = spos->y = effect->unk2C = 0.3f;
                            mpos->z = spos->z = effect->unk30 = D_00595148[a][c].z;
                        }
                    }
                    B3D_MatrixUpdate((B3dMatrix *)model->matrix);
                    B3D_MatrixUpdate((B3dMatrix *)shadow->matrix);
                }
            } else if (effect->unk10 * 21.0f < ((SesModelAnim *)model)->time) {
                mpos = &model->matrix->pos;
                spos = &shadow->matrix->pos;
                kind = node->kind;
                if (kind == 2 || kind == 4) {
                    if (!((u16)node->unk6 >= 0x34F && (u16)node->unk6 <= 0x352)) {
                        if (node->unit < 6) {
                            slot = node->target - 6;
                        } else {
                            slot = node->target;
                        }
                        mpos->x = spos->x = effect->unk28 = D_00595148[node->unit][slot].x;
                        mpos->y = spos->y = effect->unk2C = 0.3f;
                        mpos->z = spos->z = effect->unk30 = D_00595148[node->unit][slot].z;
                    }
                } else if (kind == 3 || kind == 0xE || kind == 0x10 || kind == 0x2B) {
                    mpos->x = spos->x = effect->unk28 = D_005950C0[node->unit].x;
                    mpos->y = spos->y = effect->unk2C = D_005950C0[node->unit].y;
                    mpos->z = spos->z = effect->unk30 = D_005950C0[node->unit].z;
                } else if (kind == 0xD || kind == 0x47 || kind == 0x48 || kind == 0xF) {
                    mpos->x = spos->x = effect->unk28 = D_0059C860[node->unit].x;
                    mpos->y = spos->y = effect->unk2C = D_0059C860[node->unit].y;
                    mpos->z = spos->z = effect->unk30 = D_0059C860[node->unit].z;
                } else if (kind == 0x59) {
                    if (!((u16)node->unk6 >= 0x34F && (u16)node->unk6 <= 0x352)) {
                        if (node->unit < 6) {
                            a = 1;
                            c = 2;
                        } else {
                            a = 8;
                            c = 1;
                        }
                        mpos->x = spos->x = effect->unk28 = D_00595148[a][c].x;
                        mpos->y = spos->y = effect->unk2C = 0.3f;
                        mpos->z = spos->z = effect->unk30 = D_00595148[a][c].z;
                    }
                }
                B3D_MatrixUpdate((B3dMatrix *)model->matrix);
                B3D_MatrixUpdate((B3dMatrix *)shadow->matrix);
            }
            break;
        }
        if (node->kind == 0xF) {
            mentry = &D_005DF058[node->unit];
            state = &D_005DF028[node->unit];
            effect = &D_005DE7D8[node->unit];
            if (node->unit < 6) {
                ms = &GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[D_005E0CC8]].unk0];
                for (i = 0; i < 6; i++) {
                    if (ms->unk22[i].type == 0) {
                        if (SES_KakutoFileLoadCheck(ms->unk22[i].part) == 1) {
                            SEF_WeaponEraseCustomMS(node->unit, (u8)ms->unk22[i].type);
                            B3D_DelModel(mentry->modelHandle[i + 6]);
                        }
                        break;
                    }
                }
                txd = node->unit * 0x16 + 0x10;
                if (node->unit < 3) {
                    partNo = node->unit * 6 + 4;
                } else {
                    partNo = (node->unit - 3) * 6 + 0x2D;
                }
                for (i = 0; i < 3; i++) {
                    if (D_00593AD0[ms->unk52[0]][i] != 0) {
                        if (state->active == 1) {
                            B3D_RemoveChildModel(partNo);
                        } else if (state->active == 0) {
                            B3D_RemoveChildModel(partNo + state->partCount);
                        }
                        B3D_DelModel(partNo);
                        B3D_DelModel(partNo + state->partCount);
                        partNo++;
                        B3D_DelTextureDictionary(txd);
                        B3D_DelTextureDictionary(txd + state->partCount);
                        txd++;
                    }
                }
                state->active = 3;
            }
            if (mentry->modelFile[0] != -1) {
                if (mentry->modelFile[2] != -1 && mentry->modelFile[3] != -1 && mentry->modelFile[1] != -1) {
                    B3D_RemoveGeometry(mentry->modelID, -1);
                    B3D_DelModel(mentry->modelID);
                } else {
                    B3D_DelModel(mentry->modelID);
                }
                for (i = 0; i < 16; i++) {
                    if (mentry->txdFile[i] != -1) {
                        B3D_DelTextureDictionary(mentry->txdHandle[i]);
                    }
                }
            }
            model = B3D_GetModel(D_005DEFB8[D_005E0CC8]);
            model->unkE &= ~1;
            if (effect->flags & 1) {
                if (effect->effect[0] != 0xFF) {
                    SEF_FuncDelete(effect->effect[0]);
                    effect->effect[0] = 0xFF;
                }
            }
            if (effect->flags & 2) {
                if (effect->effect[1] != 0xFF) {
                    SEF_FuncDelete(effect->effect[1]);
                    effect->effect[1] = 0xFF;
                }
            }
            if (effect->flags & 4) {
                if (effect->effect[2] != 0xFF) {
                    SEF_FuncDelete(effect->effect[2]);
                    effect->effect[2] = 0xFF;
                }
            }
            state = &D_005DF028[D_005E0CC8];
            src = &D_005DF058[D_005E0CC8];
            src->modelID = -1;
            for (i = 0; i < 16; i++) {
                mentry->txdFile[i] = src->txdFile[i];
                mentry->modelFile[i] = src->modelFile[i];
                mentry->txdHandle[i] = src->txdHandle[i];
                mentry->modelHandle[i] = src->modelHandle[i];
            }
            mentry->unk108 = 0;
            effFlags = effect->flags;
            effect->flags = D_005DE7D8[D_005E0CC8].flags;
            D_005DE7D8[D_005E0CC8].flags = effFlags;
            func_0053B400(node->unit);
            model = B3D_GetModel(mentry->modelID);
            model->unkE = 3;
            model->unk54 = (s32)func_00536A88;
            model->unk8 = 0;
            for (i = 0; i < 20; i++) {
                D_005DE418[node->unit][i] = NULL;
            }
            SEF_SetWeaponLocasDispCB(node->unit);
            B3D_RotateObject(model->matrix, &D_005950A8, &D_00595098, 0.5f, 0);
            mpos = &model->matrix->pos;
            mpos->x = effect->unk28 = D_0059C860[node->unit].x;
            mpos->y = effect->unk2C = D_0059C860[node->unit].y;
            mpos->z = effect->unk30 = D_0059C860[node->unit].z;
            B3D_MatrixUpdate((B3dMatrix *)model->matrix);
            model = B3D_GetModel(D_005DEFB8[node->unit]);
            mpos = &model->matrix->pos;
            mpos->x = D_0059C860[node->unit].x;
            mpos->y = D_0059C860[node->unit].y;
            mpos->z = D_0059C860[node->unit].z;
            B3D_MatrixUpdate((B3dMatrix *)model->matrix);
            if (node->unit >= 6) {
                size = GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[node->unit - 6].unk0].unk2].unk20 / 10.0f;
                scale.z = size;
                scale.y = size;
                scale.x = size;
                B3D_ScaleObject((B3dMatrix *)model->matrix, &scale, 0);
            }
            model->unk8 = 0;
            model->unkE |= 1;
            ms = &GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[node->unit]].unk0];
            for (i = 0; i < 6; i++) {
                if (ms->unk22[i].type == 0) {
                    SEF_WeaponDispCustomMS(node->unit, ms->unk22[i].part - 0x19C, 1, ms->unk22[i].type, 1);
                    break;
                }
            }
            state->partCount = 0;
            if (node->unit < 3) {
                partNo = node->unit * 6 + 4;
            } else {
                partNo = (node->unit - 3) * 6 + 0x2D;
            }
            for (i = 0; i < 3; i++) {
                if (D_00593AD0[ms->unk52[0]][i] != 0) {
                    model = B3D_GetModel(partNo);
                    partNo++;
                    model->unk8 = 0;
                    model->unkE |= 1;
                    state->partCount++;
                }
            }
            state->unk1 = 0;
            state->active = 1;
            if (effect->flags & 1) {
                effect->effect[0] = SEF_FuncRgst(0x1E, node->unit, node->unit, 0, 0, 0, -1);
            }
            if (effect->flags & 2) {
                effect->effect[1] = SEF_FuncRgst(0x1F, node->unit, node->unit, 0, 0, 0, -1);
            }
            if ((effect->flags & 4) && !(effect->flags & 2)) {
                effect->effect[2] = SEF_FuncRgst(0x20, node->unit, node->unit, 0, 0, 0, -1);
            }
        }
        if (node->kind == 4 || node->kind == 0x59) {
            if (SES_KakutoFileLoadCheck(node->unk6 & 0x7FFF) == 1) {
                SEF_WeaponLocasDispEnd(node->unit);
            }
            if ((node->unk6 & 0x7FFF) == 0x260) {
                effect->unk0 &= ~0x40;
                model = B3D_GetModel(node->unit + 0x22);
                model->unkE &= ~2;
            }
        }
        if (node->kind != 0xD && node->kind != 0x47 && node->kind != 0x48) {
            func_0053C930(node->unit, 0, 1, 0xFF);
        } else if (D_005DFD28[node->entryNo].unk14 > 0) {
            func_0053C930(node->unit, 0, 1, 0xFF);
        }
        if (node->kind == 0x48 || node->kind == 0xE) {
            INFOW_Close();
        }
        if (node->kind == 0x10) {
            D_005E0CCA = 0;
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
