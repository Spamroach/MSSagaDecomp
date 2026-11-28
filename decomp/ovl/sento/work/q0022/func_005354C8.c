#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SesSeSlot { s32 id; s32 owner; } SesSeSlot;
extern u8 D_00593B48[][3];
extern SesSeSlot D_005E0EB8[4];
extern s32 D_005DF04C;
extern void SEF_SetWeaponLocasDispCB(u8 unit);
extern void SEF_WeaponDispCustomMS(u8 unit, u16 weapon, u8 disp, u8 type, u8 mode);
typedef struct WinQuadPrim { u8 pad0[8]; u16 unk8; u8 padA[2]; u8 unkC; u8 unkD; u8 unkE; u8 unkF; u8 pad10[8]; B3dRGBA color[4]; u8 pad28[0x30]; s16 u[4]; s16 v[4]; f32 x[4]; f32 y[4]; f32 z[4]; s16 unk98; } WinQuadPrim;
/* code */
/* Sets up the battle models of all 11 slots (stand position, shadow, weapons, attached parts), clears the
 * sound slots and creates the full-screen light-filter quad when a battle light filter is set.
 * The two empty do { } while (0) statements stand for macros that compile to nothing in this build (they
 * follow the two matrix blocks); their loop notes end the first CSE pass's path there, which the original
 * code shows: the stand-position y/z addresses and the constant 12 are loop-hoisted and rematerialised,
 * and the spill slots of the loop counters are numbered as in the original only with both of them. */
void func_005354C8(void)
{
    s32 i;
    s32 j;
    s32 partModel;
    SesModelState *state;
    SesModelEntry *entry;
    SesUnitEffect *eff;
    B3dModel *model;
    GlbRec1DA8 *ms;
    GlbRec1BAE8 *enemy;
    u8 flag;
    u8 node;
    B3dV3d pos;
    B3dV3d scale;
    f32 size;
    s32 blendMode;
    SwefLFilter *filter;
    u8 *color;
    f32 left, top, right, bottom;
    WinQuadPrim *prim;

    entry = D_005DF058;
    state = D_005DF028;
    for (i = 0; i < 11; i++) {
        eff = &D_005DE7D8[i];
        if (entry->modelID != 0xFFFFFFFF) {
            eff->unkC = 0xFFFF;
            eff->unk0 = 0;
            eff->unk2 = i;
            eff->flags = 0;
            eff->effect[0] = 0xFF;
            eff->effect[1] = 0xFF;
            eff->effect[2] = 0xFF;
            eff->unkA = 0xFF;
            /* the unit's model: put it on its stand position, players face the other way */
            model = B3D_GetModel(entry->modelID);
            model->unk8 = 0;
            model->unkE = 3;
            B3D_TranslateObject(model->matrix, &D_005950C0[i], 1);
            if (i < 6) {
                B3D_RotateObject(model->matrix, &D_005950A8, &D_00595098, 0.5f, 0);
            }
            do { } while (0);
            func_0053C930(i, 0, 1, 0xFF);
            eff->unk28 = D_005950C0[i].x;
            eff->unk2C = D_005950C0[i].y;
            eff->unk30 = D_005950C0[i].z;
            model->unk54 = (s32)func_00536A88;
            for (j = 0; j < 20; j++) {
                D_005DE418[i][j] = NULL;
            }
            SEF_SetWeaponLocasDispCB(i);
            /* the shadow model: under the unit, enemies scale it by their size */
            model = B3D_GetModel(D_005DEFB8[i]);
            SES_GetModelPosition(i, &pos);
            B3D_TranslateObject(model->matrix, &pos, 1);
            if (i >= 6) {
                size = GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[i - 6].unk0].unk2].unk20 / 10.0f;
                scale.x = scale.y = scale.z = size;
                B3D_ScaleObject((B3dMatrix *)model->matrix, &scale, 0);
            }
            do { } while (0);
            model->unk8 = 0;
            model->unkE |= 1;
            SES_SetModelCallback(i, (SesModelCallback)func_00535C78);
            if (i < 6) {
                /* player MS: show its first weapon and joint the custom part models */
                ms = &GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[i]].unk0];
                for (j = 0; j < 6; j++) {
                    if (ms->unk22[j].type == 0) {
                        SEF_WeaponDispCustomMS(i, ms->unk22[j].part - 0x19C, 1, ms->unk22[j].type, 1);
                        break;
                    }
                }
                if (i < 3) {
                    partModel = i * 6 + 4;
                } else {
                    partModel = (i - 3) * 6 + 0x2D;
                }
                state->partCount = 0;
                for (j = 0; j < 3; j++) {
                    if (D_00593AD0[ms->unk52[0]][j] != 0) {
                        node = D_00593AC8[j];
                        B3D_JointModel(entry->modelID, partModel, node, node);
                        model = B3D_GetModel(partModel++);
                        model->unk8 = 0;
                        model->unkE |= 1;
                        state->partCount++;
                    }
                }
            } else {
                /* enemy: the same from the enemy record, its part models are already jointed */
                enemy = &GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[i - 6].unk0].unk2];
                if (func_0053D8D8(i) != 2) {
                    for (j = 0; j < 6; j++) {
                        if (enemy->unk22[j].type == 0) {
                            SEF_WeaponDispCustomMS(i, enemy->unk22[j].part - 0x19C, 1, enemy->unk22[j].type, 1);
                            break;
                        }
                    }
                }
                state->partCount = 0;
                partModel = (i - 6) * 6 + 0x3F;
                for (j = 0; j < 3; j++) {
                    if (enemy->unk3A[0] < 0x10C) {
                        flag = D_00593AD0[enemy->unk3A[0]][j];
                    } else {
                        flag = D_00593B48[enemy->unk3A[0]][j];
                    }
                    if (flag != 0) {
                        model = B3D_GetModel(partModel++);
                        model->unk8 = 0;
                        model->unkE |= 1;
                        state->partCount++;
                    }
                }
            }
            state->unk1 = 0;
            state->active = 1;
        } else {
            /* empty slot: no effect owner, hide its shadow */
            eff->unk2 = 0xFF;
            B3D_GetModel(D_005DEFB8[i])->unkE = 0;
        }
        entry++;
        state++;
        D_005E0CE0[i] = 0;
        D_005E0CD0[i] = 0;
    }
    D_005E0EB8[0].id = -1;
    D_005E0EB8[3].id = -1;
    D_005E0EB8[2].id = -1;
    D_005E0EB8[1].id = -1;
    D_005E0EB8[3].owner = -1;
    D_005E0EB8[2].owner = -1;
    D_005E0EB8[1].owner = -1;
    D_005E0EB8[0].owner = -1;
    D_005DF04C = -1;
    filter = SWEF_GetLFilterForBattle(&blendMode);
    if (filter != NULL) {
        /* full-screen quad in the filter's four corner colours */
        prim = (WinQuadPrim *)B3D_Get2DDrawPrim(0x5E4);
        prim->unk98 = -1;
        prim->unk8 = 0x4D05;
        prim->unkC = 3;
        prim->unkD = blendMode;
        prim->unkE = 0x40;
        prim->unkF = 3;
        color = (u8 *)filter;
        for (j = 0; j < 4; j++) {
            prim->u[j] = 0;
            prim->v[j] = 0;
            prim->color[j].r = color[j * 4 + 0];
            prim->color[j].g = color[j * 4 + 1];
            prim->color[j].b = color[j * 4 + 2];
            prim->color[j].a = color[j * 4 + 3];
            prim->z[j] = 0.0f;
        }
        left = top = 0.0f;
        right = 512.0f;
        bottom = 448.0f;
        prim->x[3] = left;
        prim->x[0] = left;
        prim->x[2] = right;
        prim->y[1] = top;
        prim->x[1] = right;
        prim->y[3] = bottom;
        prim->y[0] = top;
        prim->y[2] = bottom;
        B3D_Link2DDrawPrim(0x5E4);
        D_005DF04C = 0x5E4;
    }
}
