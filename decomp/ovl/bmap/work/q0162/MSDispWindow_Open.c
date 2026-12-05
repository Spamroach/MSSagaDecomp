/* NONMATCHING: everything up to the panel loop matches (camera save, scene, the three lights).
 * Still differs: in the 75-panel loop the original computes the entry address twice (base+off and
 * off+base) plus two register copies of it, reads y/h/w through one and x/colours through the other,
 * converts all four corners before storing them, and folds only &entry->priority (base+8); this build
 * is 8 bytes shorter (no copies), so the loop's registers and store order differ. The trailing global
 * stores (D_006573A0..B8) come out in a different order (register choice after the loop).
 * The call MakeMS_TaskStart(D_0059ABAC - 1) needs an s32 parameter (original does lw, no lhu). */
#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct MsDispCamera { B3dRwObject *camera; u8 pad4[0xD]; s8 world; u8 pad12[2]; B3dMatrix *matrix; u8 pad18[8]; u16 flags; u8 pad22[0x12]; f32 nearPlane; f32 farPlane; f32 viewX; f32 viewY; f32 offsetX; f32 offsetY; u8 pad4C[4]; s32 unk50; f32 fogPlane; f32 unk58; } MsDispCamera;
typedef struct MsDispCameraSave { s8 world; u8 pad1[3]; f32 nearPlane; f32 farPlane; f32 viewX; f32 viewY; f32 offsetX; f32 offsetY; u16 flags; u8 pad1E[2]; s32 unk50; f32 fogPlane; f32 unk58; } MsDispCameraSave;
typedef struct MsDispLight { u8 pad0[8]; s8 unk8; u8 pad9; s16 unkA; s32 unkC; s32 unk10; B3dMatrix *matrix; B3dRGBA color; } MsDispLight;
typedef struct MsDispPanel { s16 x; s16 y; s16 w; s16 h; u8 priority; u8 pad9; B3dRGBA color[4]; } MsDispPanel;
#define RwV3dCrossProduct(o, a, b) MACRO_START { (o)->x = (a)->y * (b)->z - (a)->z * (b)->y; (o)->y = (a)->z * (b)->x - (a)->x * (b)->z; (o)->z = (a)->x * (b)->y - (a)->y * (b)->x; } MACRO_STOP
extern B3dV3d *RwV3dTransformVector(B3dV3d *out, const B3dV3d *in, const B3dMatrix *matrix);
extern s32 MakeMS_TaskStart(s32 priority);
extern void func_00573258(Task *task);
extern Task *D_0059ABA0;
extern s32 D_0059ABA4;
extern u16 D_0059ABA8;
extern s32 D_0059ABAC;
extern const B3dRGBA D_005A5150;
extern const B3dRGBA D_005A5158;
extern const B3dRGBA D_005A5160;
extern const B3dQuat D_005A5168;
extern const B3dQuat D_005A5178;
extern const MsDispPanel D_005A5218[75];
extern s32 D_006573A0;
extern s32 D_006573A8;
extern s32 D_006573AC;
extern s32 D_006573B0;
extern s32 D_006573B4;
extern s32 D_006573B8;
extern MsDispCameraSave D_006573C0;
extern s32 D_006573EC;
/* code */
/* Opens the MS viewer window: own scene and lights in the given camera, background panels, MS model task. */
s32 MSDispWindow_Open(s32 camera)
{
    B3dV3d sup;
    B3dV3d inf;
    MsDispCamera *cam;
    B3dAlignedMatrix *ltm;
    MsDispLight *light;
    B3d2DQuadPrim *prim;
    const MsDispPanel *panel;
    f32 left;
    f32 top;
    f32 right;
    f32 bottom;
    u32 i;

    D_0059ABA0 = SYS_RgstTask(func_00573258, 0, (u16)D_0059ABAC);
    D_006573EC = camera;
    if (D_0059ABA0 != NULL) {
    sup.x = sup.y = sup.z = 150.0f;
    inf.x = inf.y = inf.z = -150.0f;
    B3D_MakeSceneSpace(&sup, &inf, 7);

    cam = B3D_GetCamera(D_006573EC);
    D_006573C0.flags = cam->flags;
    D_006573C0.world = cam->world;
    D_006573C0.nearPlane = cam->nearPlane;
    D_006573C0.farPlane = cam->farPlane;
    D_006573C0.viewX = cam->viewX;
    D_006573C0.viewY = cam->viewY;
    D_006573C0.offsetX = cam->offsetX;
    D_006573C0.offsetY = cam->offsetY;
    D_006573C0.unk50 = cam->unk50;
    D_006573C0.fogPlane = cam->fogPlane;
    D_006573C0.unk58 = cam->unk58;
    B3D_AngleToViewWindow(&cam->viewX, &cam->viewY, 39.598f, 1.3333334f);
    cam->nearPlane = 1.0f;
    cam->farPlane = 100.0f;
    cam->flags &= ~0x40;
    cam->world = 7;
    cam->unk50 = 0;
    cam->fogPlane = 0;
    cam->unk58 = 0;
    ltm = RwFrameGetLTM((B3dRwFrame *)cam->camera->parent);

    B3D_MakeLight(0, 6);
    light = (MsDispLight *)B3D_GetLight(6);
    light->unk8 = 7;
    light->unkA = 7;
    light->color = D_005A5150;
    light->unk10 = 0;
    light->unkC = 0;

    B3D_MakeLight(1, 7);
    light = (MsDispLight *)B3D_GetLight(7);
    light->unk8 = 7;
    light->unkA = 7;
    light->color = D_005A5158;
    light->unk10 = 0;
    light->unkC = 0;
    B3D_QuatConvertToMatrix(light->matrix, D_005A5168.imag.x, D_005A5168.imag.y, D_005A5168.imag.z, D_005A5168.real);
    RwV3dTransformVector(&light->matrix->up, &light->matrix->up, (B3dMatrix *)ltm);
    RwV3dTransformVector(&light->matrix->at, &light->matrix->at, (B3dMatrix *)ltm);
    RwV3dCrossProduct(&light->matrix->right, &light->matrix->up, &light->matrix->at);
    RwMatrixUpdate(light->matrix);
    RwMatrixOrthoNormalize(light->matrix, light->matrix);

    B3D_MakeLight(1, 8);
    light = (MsDispLight *)B3D_GetLight(8);
    light->unk8 = 7;
    light->unkA = 7;
    light->color = D_005A5160;
    light->unk10 = 0;
    light->unkC = 0;
    B3D_QuatConvertToMatrix(light->matrix, D_005A5178.imag.x, D_005A5178.imag.y, D_005A5178.imag.z, D_005A5178.real);
    RwV3dTransformVector(&light->matrix->up, &light->matrix->up, (B3dMatrix *)ltm);
    RwV3dTransformVector(&light->matrix->at, &light->matrix->at, (B3dMatrix *)ltm);
    RwV3dCrossProduct(&light->matrix->right, &light->matrix->up, &light->matrix->at);
    RwMatrixUpdate(light->matrix);
    RwMatrixOrthoNormalize(light->matrix, light->matrix);

    for (i = 0; i < 75; i++) {
        prim = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(D_0059ABA4 + i);
        panel = &D_005A5218[i];
        prim->unk8 = 0x4905;
        prim->q[0] = prim->q[1] = prim->q[2] = prim->q[3] = 0.0f;
        top = D_005A5218[i].y;
        bottom = D_005A5218[i].y + D_005A5218[i].h;
        left = panel->x;
        right = panel->x + panel->w;
        prim->x[0] = left;
        prim->x[1] = right;
        prim->x[2] = right;
        prim->x[3] = left;
        prim->y[0] = top;
        prim->y[1] = top;
        prim->y[2] = bottom;
        prim->y[3] = bottom;
        prim->unkE = D_0059ABA8 + panel->priority;
        prim->colors[0] = D_005A5218[i].color[0];
        prim->colors[1] = D_005A5218[i].color[3];
        prim->colors[2] = D_005A5218[i].color[2];
        prim->colors[3] = D_005A5218[i].color[1];
        prim->unkD = 1;
        prim->unkF = 0;
        prim->unkC = D_006573EC;
        prim->unk98 = -1;
        B3D_Link2DDrawPrim(D_0059ABA4 + i);
    }
    MakeMS_TaskStart(D_0059ABAC - 1);
    D_006573A0 = -1;
    D_006573BC = 1;
    D_006573A8 = 1;
    D_006573AC = 0;
    D_006573B0 = 1;
    D_006573B4 = 0;
    D_006573B8 = 0;
    return 0;
    }
    return -1;
}
