#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SesMainWork { u8 unk0; u8 unk1; u8 step; u8 unk3; u8 unk4; u8 unk5; u8 unk6; u8 pad7; u16 unk8; u8 unkA; u8 unkB; u16 unkC; } SesMainWork;
typedef struct SesUnitEffect { u16 unk0; u8 unk2; u8 effect[3]; u8 flags; u8 unk7; u8 unk8; u8 unk9; u8 unkA; u8 padB; u16 unkC; u8 padE[2]; f32 unk10; f32 unk14; f32 unk18; f32 unk1C; f32 unk20; u16 unk24; u8 pad26[2]; f32 unk28; f32 unk2C; f32 unk30; u8 pad34[0x18]; f32 unk4C; f32 unk50; u8 pad54[0x10]; } SesUnitEffect;
typedef void (*SesModelCallback)(void);
typedef struct SesBattleInfo { u8 unk0; u8 unit; u8 target; u8 unk3; u16 unk4; u16 unk6; s16 unk8; u8 padA[2]; s32 unkC; s16 unk10; u8 unk12; u8 pad13; s32 unk14; s16 unk18; u8 charge; u8 pad1B; s32 unk1C; s32 unk20; u32 unk24; } SesBattleInfo;
typedef struct SesAnimSlot { u8 unk0; u8 pad1; u16 fileNo; } SesAnimSlot;
typedef void (*SesActionFunc)(u8 no);
typedef struct SesActionNode { u8 unk0; u8 unk1; u8 unit; u8 target; u16 kind; s16 unk6; s16 unk8; u16 entryNo; s16 actionNo; u8 padE[2]; f32 startFrame; u8 next; u8 pad15[3]; SesActionFunc func; } SesActionNode;
typedef struct SesActionRange { u8 start; u8 unk1; u8 chain; u8 pad3; u16 frame; } SesActionRange;
extern SesUnitEffect D_005DE7D8[];
extern SesModelEntry D_005DF058[11];
extern s32 D_005DEFB8[11];
extern u8 D_005E1C78[];
extern u8 D_005E0CCA;
extern B3dV3d D_005950C0[11];
extern B3dV3d D_00595098;
extern u16 D_005DFD10[];
extern SesBattleInfo D_005DFD28[];
extern SesAnimSlot D_005E0F64[];
extern u8 D_005E1118;
extern u8 D_005E1119;
extern u8 D_005E111A;
extern u8 D_005E1120[100];
extern SesActionNode D_005E1188[100];
extern SesActionRange D_0059B660[];
extern u16 D_0059B960[];
extern SesActionFunc D_00599BF0[];
extern u8 D_005E1C83;
extern u8 D_005E1C85;
extern u8 D_005E1C86;
extern u8 D_005E1C87;
extern u8 D_005E1C88;
extern s32 func_0053D8D8(u8 id);
extern void func_0053EB28(u8 slot, u8 mode);
extern void func_0053EE98(s32 modelID);
extern void SEF_FuncDelete(u8 no);
extern s32 SEF_FuncRgst(u16 kind, u8 unit, u8 target, u16 arg3, u16 arg4, u16 arg5, s16 arg6);
extern void SEF_WeaponDispChange(u8 unit, u16 weapon, s32 arg2, s32 arg3, s32 arg4);
extern void SEF_WeaponEraseCustomMS(u8 unit, s32 arg1);
extern void SES_ClearModelCallback(u8 slot, u8 index);
extern u8 SES_SetModelCallback(u8 slot, SesModelCallback callback);
extern void SES_GetModelPosition(u8 slot, B3dV3d *out);
extern s32 SES_KakutoFileLoadCheck(u16 itemNo);
extern s32 SentoNaibu_GetSobiBuki(u8 id, u16 *items, u16 *kinds);
/* code */
/* Battle performance step: sets up all unit models (positions, weapons, effects), queues the action
 * nodes of the current performance entries and runs them until the scene's entries are used up. */
void func_0053EF68(SesMainWork *work)
{
    s16 items[8];
    s16 kinds[8];
    B3dV3d pos;
    B3dV3d target;
    s32 i;
    s32 k;
    s32 num;
    s32 animNo;
    u16 limit;
    s32 active;
    s32 mikata;
    u8 slot;
    u8 n;
    u8 end;
    u8 next;
    u8 free;
    u8 act;
    u8 *p;
    SesUnitEffect *effect;
    SesModelEntry *entry;
    SesActionNode *node;
    SesAnimSlot *anim;
    B3dModel *model;
    B3dV3d *mpos;
    u16 prevKind;
    u16 kind;

    switch (work->unk5) {
    case 0:
        D_005E1119 = 0xFF;
        D_005E111A = 0;
        D_005E1118 = 0;
        D_005E1C85 = 0;
        D_005E1C86 = 0;
        D_005E1C87 = 0;
        D_005E1C88 = 0;
        D_005E1C83 = 0;
        work->unkA = 0;
        work->unk8 = D_005DFD10[work->unk6];
        p = D_005E1120;
        for (free = 1; free < 100; free++) {
            *p++ = free;
        }
        entry = D_005DF058;
        effect = D_005DE7D8;
        for (i = 0; i < 11; effect++, entry++, i++) {
            if (entry->modelID == 0xFFFFFFFF) {
                continue;
            }
            mikata = i < 6;
            active = 0;
            if (mikata || !(D_005E1C78[i] & 1) || (D_005E1C78[i] & 2)) {
                active = 1;
            }
            if (active) {
                slot = i;
                model = B3D_GetModel(entry->modelID);
                if (!(model->unkE & 1)) {
                    model->unkE |= 1;
                    B3D_GetModel(D_005DEFB8[i])->unkE |= 1;
                    if ((mikata || func_0053D8D8(slot) == 0) && (D_005E1C78[i] & 1)) {
                        func_0053EB28(slot, 0);
                    } else {
                        func_0053EB28(slot, 1);
                    }
                }
                if (D_005E0CCA == 0 && (mikata || func_0053D8D8(slot) != 2)) {
                    k = 0;
                    num = SentoNaibu_GetSobiBuki(slot, (u16 *)items, (u16 *)kinds);
                    for (; k < num; k++) {
                        if (kinds[k] == 0 && SES_KakutoFileLoadCheck(items[k]) == 1) {
                            SEF_WeaponDispChange(slot, GLB_DATA->unk22FC[items[k]].unk20, 1, 0, 1);
                            break;
                        }
                    }
                    if (k == num) {
                        SEF_WeaponEraseCustomMS(slot, 1);
                    }
                }
                mpos = &model->matrix->pos;
                mpos->x = D_005950C0[i].x;
                mpos->y = D_005950C0[i].y;
                mpos->z = D_005950C0[i].z;
                B3D_MatrixUpdate((B3dMatrix *)model->matrix);
                effect->unk28 = D_005950C0[i].x;
                effect->unk2C = D_005950C0[i].y;
                effect->unk30 = D_005950C0[i].z;
                if (effect->flags & 1) {
                    if (effect->effect[0] != 0xFF) {
                        SEF_FuncDelete(effect->effect[0]);
                        effect->effect[0] = 0xFF;
                    }
                    effect->flags |= 0x80;
                }
                if (effect->flags & 2) {
                    if (effect->effect[1] != 0xFF) {
                        SEF_FuncDelete(effect->effect[1]);
                        effect->effect[1] = 0xFF;
                    }
                    effect->flags |= 0x80;
                }
                if (effect->flags & 4) {
                    if (effect->effect[2] != 0xFF) {
                        SEF_FuncDelete(effect->effect[2]);
                        effect->effect[2] = 0xFF;
                    }
                    effect->flags |= 0x80;
                }
                if (effect->unkA != 0xFF) {
                    SES_ClearModelCallback(slot, effect->unkA);
                }
                effect->unk9 = i;
                effect->unkA = SES_SetModelCallback(slot, (SesModelCallback)func_0053EE98);
                model = B3D_GetModel(D_005DEFB8[i]);
                mpos = &model->matrix->pos;
                SES_GetModelPosition(slot, &pos);
                mpos->x = pos.x;
                mpos->y = pos.y;
                mpos->z = pos.z;
                B3D_MatrixUpdate((B3dMatrix *)model->matrix);
            } else if (D_005E1C78[i] & 1) {
                model = B3D_GetModel(entry->modelID);
                mpos = &model->matrix->pos;
                mpos->x = D_005950C0[i].x;
                mpos->y = D_005950C0[i].y;
                mpos->z = D_005950C0[i].z;
                B3D_MatrixUpdate((B3dMatrix *)model->matrix);
                effect->unk28 = D_005950C0[i].x;
                effect->unk2C = D_005950C0[i].y;
                effect->unk30 = D_005950C0[i].z;
                target.z = 0.0f;
                target.x = D_005950C0[i].x;
                target.y = D_005950C0[i].y;
                B3D_SetMatrixLookAt((B3dMatrix *)model->matrix, &target, &D_00595098);
            }
        }
        work->unk5 = 1;
    case 1:
        entry = D_005DF058;
        effect = D_005DE7D8;
        for (i = 0; i < 11; i++, effect++, entry++) {
            model = B3D_GetModel(entry->modelID);
            if (entry->modelID != 0xFFFFFFFF && (model->unkE & 1) && (effect->flags & 0x80)) {
                if ((effect->flags & 1) && effect->effect[0] == 0xFF) {
                    effect->effect[0] = SEF_FuncRgst(0x1E, i, i, 0, 0, 0, -1);
                }
                if ((effect->flags & 2) && effect->effect[1] == 0xFF) {
                    effect->effect[1] = SEF_FuncRgst(0x1F, i, i, 0, 0, 0, -1);
                }
                if ((effect->flags & 4) && !(effect->flags & 2) && effect->effect[2] == 0xFF) {
                    effect->effect[2] = SEF_FuncRgst(0x20, i, i, 0, 0, 0, -1);
                }
                effect->flags &= 0x7F;
            }
        }
        do {
            work->unkB = D_005DFD28[work->unk8].unit;
            work->unkC = D_0059B960[D_005DFD28[work->unk8].unk4];
            work->unkA = 1;
            kind = D_005DFD28[work->unk8].unk4;
            end = D_0059B660[kind + 1].start;
            for (act = D_0059B660[kind].start; act < end; act++) {
                if (D_005E1119 == 0xFF) {
                    D_005E1119 = D_005E111A;
                    node = &D_005E1188[D_005E1119];
                    node->next = 0xFF;
                    D_005E111A = D_005E1120[D_005E111A];
                } else {
                    node = &D_005E1188[D_005E1119];
                    while (1) {
                        if (node->next == 0xFF) {
                            node->next = D_005E111A;
                            D_005E111A = D_005E1120[D_005E111A];
                            node = &D_005E1188[node->next];
                            node->next = 0xFF;
                            break;
                        }
                        node = &D_005E1188[node->next];
                    }
                }
                node->func = D_00599BF0[act];
                node->unk1 = 0;
                node->unit = D_005DFD28[work->unk8].unit;
                node->target = D_005DFD28[work->unk8].target;
                node->kind = D_005DFD28[work->unk8].unk4;
                node->unk6 = D_005DFD28[work->unk8].unk6;
                node->unk8 = D_005DFD28[work->unk8].unk8;
                node->entryNo = work->unk8;
                node->startFrame = D_0059B660[D_005DFD28[work->unk8].unk4].frame + D_005E1C85;
                node->actionNo = act;
                if (node->kind == 0x1D) {
                    prevKind = D_005DFD28[work->unk8 - 1].unk4;
                    if (prevKind == 4) {
                        node->startFrame = D_0059B660[18].frame + D_005E1C85;
                    } else if (prevKind == 5) {
                        node->startFrame = D_0059B660[19].frame + D_005E1C85;
                    }
                }
                if (node->kind == 0x17 && D_005DFD28[work->unk8 - 1].unk4 == 5) {
                    node->startFrame = D_0059B660[19].frame + D_005E1C85;
                }
                D_005E1118++;
            }
            if (!D_0059B660[D_005DFD28[work->unk8].unk4].chain) {
                break;
            }
            work->unk8++;
        } while (work->unk8 < D_005DFD10[work->unk6 + 1]);
        work->unk5 = 2;
    case 2:
        if (D_005E1118 != 0) {
            node = &D_005E1188[D_005E1119];
            n = D_005E1119;
            do {
                next = node->next;
                node->func(n);
                n = next;
                if (n == 0xFF) {
                    break;
                }
                node = &D_005E1188[node->next];
            } while (1);
            work->unkA = 2;
            if (node->next != 0xFE) {
                break;
            }
            node->next = 0xFF;
        }
        limit = D_005DFD10[work->unk6 + 1];
        if (++work->unk8 < limit) {
            work->unk5 = 1;
            work->unkA = 3;
        } else {
            work->unkA = 4;
            anim = D_005E0F64;
            for (animNo = 0x24; animNo < 0x49; animNo++, anim++) {
                if (anim->fileNo != 0xFFFF) {
                    B3D_DelAnimation(animNo);
                    anim->fileNo = 0xFFFF;
                }
            }
        }
        break;
    }
}
