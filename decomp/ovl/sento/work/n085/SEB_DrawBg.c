#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SebBgLightDef { B3dRGBA lightColor; f32 pos[3]; f32 quat[4]; B3dRGBA fillColor; } SebBgLightDef;
extern s16 D_005ED020;
extern B3dRGBA D_0059E218[];
extern SebBgLightDef D_0059E2F8[];
/* code */
/* Sets up the battle background's three lights (ambient, directional, fill) for the current background. */
void SEB_DrawBg(void)
{
    B3dLightSlot *light;
    B3dV3d *pos;

    B3D_MakeLight(0, 0);
    light = B3D_GetLight(0);
    light->unk8 = 0;
    light->unkA |= 5;
    light->unk18 = D_0059E218[D_005ED020].r;
    light->unk19 = D_0059E218[D_005ED020].g;
    light->unk1A = D_0059E218[D_005ED020].b;
    light->unk1B = D_0059E218[D_005ED020].a;
    light->unkC = 0.0f;
    *(f32 *)light->pad10 = 0.0f;

    B3D_MakeLight(1, 1);
    light = B3D_GetLight(1);
    light->unk8 = 0;
    light->unkA |= 3;
    B3D_QuatConvertToMatrix((B3dMatrix *)light->unk14, D_0059E2F8[D_005ED020].quat[0], D_0059E2F8[D_005ED020].quat[1],
                            D_0059E2F8[D_005ED020].quat[2], D_0059E2F8[D_005ED020].quat[3]);
    pos = &((B3dMatrix *)light->unk14)->pos;
    pos->x = D_0059E2F8[D_005ED020].pos[0];
    pos->y = D_0059E2F8[D_005ED020].pos[1];
    pos->z = D_0059E2F8[D_005ED020].pos[2];
    light->unk18 = D_0059E2F8[D_005ED020].lightColor.r;
    light->unk19 = D_0059E2F8[D_005ED020].lightColor.g;
    light->unk1A = D_0059E2F8[D_005ED020].lightColor.b;
    light->unk1B = D_0059E2F8[D_005ED020].lightColor.a;
    light->unkC = 0.0f;
    *(f32 *)light->pad10 = 0.0f;

    B3D_MakeLight(0, 2);
    light = B3D_GetLight(2);
    light->unk8 = 0;
    light->unkA |= 3;
    light->unk18 = D_0059E2F8[D_005ED020].fillColor.r;
    light->unk19 = D_0059E2F8[D_005ED020].fillColor.g;
    light->unk1A = D_0059E2F8[D_005ED020].fillColor.b;
    light->unk1B = D_0059E2F8[D_005ED020].fillColor.a;
    light->unkC = 0.0f;
    *(f32 *)light->pad10 = 0.0f;
}
