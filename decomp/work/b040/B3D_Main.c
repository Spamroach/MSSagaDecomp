#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct B3dRwV2d { f32 x; f32 y; } B3dRwV2d;
typedef struct B3dRwRGBAReal { f32 red; f32 green; f32 blue; f32 alpha; } B3dRwRGBAReal;
typedef struct B3dRwCamera {
    B3dRwObject object;
    u8 pad8[0x58];
    void *frameBuffer;
    void *zBuffer;
    B3dRwV2d viewWindow;
    u8 pad70[8];
    B3dRwV2d viewOffset;
    f32 nearPlane;
    f32 farPlane;
    f32 fogPlane;
} B3dRwCamera;
typedef struct B3dRwDevice {
    f32 gammaCorrection;
    void *fpSystem;
    f32 zBufferNear;
    f32 zBufferFar;
    s32 (*fpRenderStateSet)(s32 state, void *value);
} B3dRwDevice;
typedef struct B3dRwGlobals { u8 pad0[0x10]; B3dRwDevice dOpenDevice; } B3dRwGlobals;
/* RtAnimInterpolator: only the current animation is used here. */
typedef struct B3dRtAnimInterp { void *currentAnim; } B3dRtAnimInterp;
typedef struct B3dRtAnimAnimation { u8 pad0[0xC]; f32 duration; } B3dRtAnimAnimation;
typedef struct B3dRpHAnim { u8 pad0[0x20]; B3dRtAnimInterp *interp; } B3dRpHAnim;
/* Live model ("mp"): clump, up to three hierarchies for blending, skeletal and morph animation state. */
typedef struct B3dModelParam {
    struct B3dModelParam *next;
    B3dRwObject *clump;
    s8 world;
    u8 pad9[5];
    u16 flags;
    u8 pad10[0xC];
    B3dRpHAnim *hanim[3];
    s16 animHn[2];
    f32 animParam[4];
    f32 morphParam[4];
    f32 morphDuration;
    u8 pad50[2];
    s16 id;
    void (*preRender)(s16 id);
    void (*postRender)(s16 id);
} B3dModelParam;
/* Animated sub-model ("pp"). */
typedef struct B3dPartsParam {
    B3dRwObject *clump;
    struct B3dPartsParam *next;
    s16 id;
    u16 flags;
    s8 world;
    u8 padD[3];
    B3dRpHAnim *hanim[3];
    s16 animHn[2];
    f32 animParam[4];
} B3dPartsParam;
/* Camera ("cp"). */
typedef struct B3dCameraParam {
    B3dRwCamera *camera;
    B3dRwObject *object;
    B3dRpHAnim *hanim;
    struct B3dCameraParam *next;
    s8 id;
    s8 world;
    s16 texture;
    B3dMatrix *matrix;
    void (*preRender)(s8 id);
    void (*postRender)(s8 id);
    u16 flags;
    s16 animHn;
    f32 animParam[4];
    f32 nearPlane;
    f32 farPlane;
    B3dRwV2d viewWindow;
    B3dRwV2d viewOffset;
    u8 clearColor[4];
    u8 pad50[4];
    f32 fogPlane;
} B3dCameraParam;
/* Light. */
typedef struct B3dLightParam {
    B3dRwObject *light;
    struct B3dLightParam *next;
    s8 world;
    s8 id;
    u16 flags;
    f32 radius;
    f32 coneAngle;
    u8 pad14[4];
    u8 color[4];
    void (*update)(s8 id);
} B3dLightParam;
/* 2D/3D draw primitive; the vertex layout depends on the type in flags >> 13. */
typedef struct B3dDrawPrim {
    struct B3dDrawPrim *next;
    struct B3dDrawPrim *link;
    u16 flags;
    u8 padA[2];
    s8 camera;
    u8 padD;
    u8 layer;
    u8 sortMode;
    f32 depth;
    u8 pad14[8];
    union {
        struct { B3dV3d screen; u8 pad28[0x18]; B3dV3d pos; } point;
        struct { u8 pad1C[4]; B3dV3d screen[2]; f32 x[2]; f32 y[2]; f32 z[2]; } line;
        struct { u8 pad1C[0xC]; B3dV3d screen[4]; u8 pad58[0x10]; f32 x[4]; f32 y[4]; f32 z[4]; } quad;
    } v;
} B3dDrawPrim;
/* DMA packet hook. */
typedef struct B3dDmaNode {
    s16 id;
    u16 flags;
    s16 camera;
    u8 pad6[2];
    struct B3dDmaNode *next;
    void (*preDraw)(s16 id);
    void (*postDraw)(s16 id);
    s32 size;
    void *packet;
} B3dDmaNode;
extern void *RpHAnimHierarchyUpdateMatrices(B3dRpHAnim *hierarchy);
extern s32 RtAnimInterpolatorSetCurrentAnim(B3dRtAnimInterp *interp, void *anim);
extern s32 RtAnimInterpolatorSetCurrentTime(B3dRtAnimInterp *interp, f32 time);
extern s32 RtAnimInterpolatorBlend(B3dRtAnimInterp *out, B3dRtAnimInterp *in1, B3dRtAnimInterp *in2, f32 alpha);
extern void *RwCameraSetFarClipPlane(B3dRwCamera *camera, f32 farClip);
extern void *RwCameraSetNearClipPlane(B3dRwCamera *camera, f32 nearClip);
extern void *RwCameraSetViewWindow(B3dRwCamera *camera, B3dRwV2d *viewWindow);
extern void *RwCameraSetViewOffset(B3dRwCamera *camera, B3dRwV2d *offset);
extern void *RwCameraSetProjection(B3dRwCamera *camera, s32 projection);
extern void *RwCameraClear(B3dRwCamera *camera, void *color, s32 clearMode);
extern void *RwCameraBeginUpdate(B3dRwCamera *camera);
extern void *RwCameraEndUpdate(B3dRwCamera *camera);
extern void *RpLightSetColor(B3dRwObject *light, B3dRwRGBAReal *color);
extern void *RpLightSetRadius(B3dRwObject *light, f32 radius);
extern void *RpLightSetConeAngle(B3dRwObject *light, f32 angle);
extern void *RpWorldAddCamera(void *world, B3dRwCamera *camera);
extern void *RpWorldRemoveCamera(void *world, B3dRwCamera *camera);
extern void *RpWorldAddLight(void *world, B3dRwObject *light);
extern void *RpWorldAddClump(void *world, B3dRwObject *clump);
extern void *RpWorldRender(void *world);
extern void *RpWorldForAllClumps(void *world, void *(*callback)(void *clump, void *data), void *data);
extern void *RpWorldForAllLights(void *world, void *(*callback)(void *light, void *data), void *data);
extern s32 RpPVSQuery(void *world);
extern void *RpPVSHook(void *world);
extern void *RpPVSUnhook(void *world);
extern void *RpPVSSetViewPosition(void *world, B3dV3d *pos);
extern void _rwDMAWaitQueue(void);
extern void _rwDMAAddPkt(void *packet, s32 size);
extern void *func_00120D98(void *atomic, void *data);
extern void func_0011C288(B3dV3d *screen, B3dV3d *view, B3dV3d *in, s32 count, s8 camera);
extern void func_0011C948(s8 camera);
extern void func_0011CA00(B3dDrawPrim *prim);
extern void func_0011D3E0(B3dDrawPrim *prim);
extern void func_0011DE80(B3dDrawPrim *prim);
extern void func_0011E570(B3dDrawPrim *prim);
extern void func_0011EDC8(B3dDrawPrim *prim);
extern void func_0011F1F0(B3dDrawPrim *prim);
extern f32 D_0044313C;
extern f32 D_00443140;
extern f32 D_00443144;
extern f32 D_00443148;
extern f32 D_0044314C;
extern f32 D_00443150;
/* code */
/* Draws one primitive with the renderer of its type (flags >> 13). */
#define B3D_DRAW_PRIM(prim, type) \
    if ((type) == 0) { \
        func_0011CA00(prim); \
    } else if ((type) == 1) { \
        func_0011D3E0(prim); \
    } else if ((type) == 2) { \
        func_0011DE80(prim); \
    } else if ((type) == 3) { \
        func_0011E570(prim); \
    } else if ((type) == 4) { \
        func_0011EDC8(prim); \
    } else if ((type) == 5) { \
        func_0011F1F0(prim); \
    }

/* Per-frame 3D update and render: advances model/part/camera animation, updates lights, then renders every
 * active camera (world, sorted 2D/3D primitives and DMA hooks) and unlocks the texture-cache rasters it used. */
s32 B3D_Main(void)
{
    B3dV3d in[4];
    B3dV3d view[4];
    B3dRwRGBAReal color;
    B3dRwV2d window;
    B3dRwV2d *rwWindow;
    f32 frameTime;
    u32 now;
    s32 orthoNormalize;
    u32 morphType;
    B3dRtAnimAnimation **anim0;
    B3dRtAnimAnimation **anim1;
    B3dModelParam *model;
    B3dPartsParam *parts;
    B3dCameraParam *cam;
    B3dLightParam *light;
    B3dDrawPrim *prim;
    B3dDmaNode *dma;
    B3dTexture *tex;
    void *entry;
    s32 i;
    B3dFrame *frame;
    u32 type;

    if (D_00285E68 != 0) {
        return 1;
    }

    now = D_00443130;
    if (D_00443128 == 1) {
        D_00443128 = 0;
        D_0044312C = 0;
    } else if (now >= (u32)D_00443134) {
        D_0044312C = now - D_00443134;
    } else {
        D_0044312C = now + (0xFFFFFFFF - (u32)D_00443134);
    }
    frameTime = (f32)D_0044312C / 60.0f;
    orthoNormalize = ((u32)++D_00443138 % 128) == 127;

    /* models: skeletal animation and morph animation */
    for (model = (B3dModelParam *)D_00285E74; model != NULL; model = model->next) {
        if (!(model->flags & 1)) {
            continue;
        }
        RwFrameUpdateObjects((B3dRwFrame *)model->clump->parent);
        if ((model->flags & 2) && model->hanim[0] != NULL) {
            RpClumpForAllAtomics(model->clump, func_0011BFA0, model->hanim[0]);
            if (model->animHn[0] != -1) {
                if (model->animHn[1] == -1) {
                    anim0 = (B3dRtAnimAnimation **)&D_004430C8[model->animHn[0]];
                    if (*anim0 != NULL) {
                        if (model->animParam[0] >= model->animParam[1]) {
                            func_00121FE8("B3D_Main::animParam[0] >= animParam[1]  error %d", model->id);
                        }
                        if (model->animParam[1] > (*anim0)->duration) {
                            func_00121FE8("B3D_Main::animParam[1] duration error %d", model->id);
                            model->animParam[1] = (*anim0)->duration;
                        }
                        if (model->flags & 4) {
                            model->animParam[2] = func_00120F58(model->animParam[0], model->animParam[1],
                                                                model->animParam[2], model->animParam[3]);
                        } else {
                            if (model->animParam[3] > 0.0f && model->animParam[2] > model->animParam[1]) {
                                model->animParam[2] = model->animParam[1];
                            }
                            if (model->animParam[3] < 0.0f && model->animParam[2] < model->animParam[0]) {
                                model->animParam[2] = model->animParam[0];
                            }
                        }
                        RtAnimInterpolatorSetCurrentAnim(model->hanim[0]->interp, *anim0);
                        RtAnimInterpolatorSetCurrentTime(model->hanim[0]->interp, model->animParam[2]);
                        if (model->flags & 8) {
                            model->animParam[2] += (f32)D_0044312C / 60.0f * model->animParam[3];
                        }
                    } else {
                        func_00121FE8("B3D_Main::mp->animHn[0] is Invalid %d \n", model->animHn[0]);
                    }
                } else {
                    anim0 = (B3dRtAnimAnimation **)&D_004430C8[model->animHn[0]];
                    anim1 = (B3dRtAnimAnimation **)&D_004430C8[model->animHn[1]];
                    if (*anim0 != NULL && *anim1 != NULL) {
                        RtAnimInterpolatorSetCurrentAnim(model->hanim[1]->interp, *anim0);
                        RtAnimInterpolatorSetCurrentAnim(model->hanim[2]->interp, *anim1);
                        RtAnimInterpolatorSetCurrentTime(model->hanim[1]->interp, model->animParam[0]);
                        RtAnimInterpolatorSetCurrentTime(model->hanim[2]->interp, model->animParam[1]);
                        RtAnimInterpolatorBlend(model->hanim[0]->interp, model->hanim[1]->interp,
                                                model->hanim[2]->interp, model->animParam[2]);
                    } else {
                        func_00121FE8("B3D_Main::animHn error modelHn %d animHn[0] %d animHn[1] %d \n", model->id,
                                      model->animHn[0], model->animHn[1]);
                    }
                }
            } else if (model->animHn[1] != -1) {
                anim1 = (B3dRtAnimAnimation **)&D_004430C8[model->animHn[1]];
                if (*anim1 != NULL) {
                    RtAnimInterpolatorSetCurrentAnim(model->hanim[2]->interp, *anim1);
                    RtAnimInterpolatorSetCurrentTime(model->hanim[2]->interp, model->animParam[1]);
                    RtAnimInterpolatorBlend(model->hanim[0]->interp, model->hanim[0]->interp,
                                            model->hanim[2]->interp, model->animParam[2]);
                } else {
                    func_00121FE8("B3D_Main::mp->animHn[1] is Invalid %d \n", model->animHn[1]);
                }
            }
            RpHAnimHierarchyUpdateMatrices(model->hanim[0]);
        }
        morphType = (model->flags & 0x30) >> 4;
        if (morphType == 1) {
            if (model->morphParam[1] > model->morphDuration) {
                func_00121FE8("B3D_Main::morphParam[1] big error %d \n", model->id);
                model->morphParam[1] = model->morphDuration;
            }
            if (model->flags & 0x80) {
                model->morphParam[2] = func_00120F58(model->morphParam[0], model->morphParam[1],
                                                     model->morphParam[2], model->morphParam[3]);
            } else {
                if (model->morphParam[3] > 0.0f && model->morphParam[2] > model->morphParam[1]) {
                    model->morphParam[2] = model->morphParam[1];
                }
                if (model->morphParam[3] < 0.0f && model->morphParam[2] < model->morphParam[0]) {
                    model->morphParam[2] = model->morphParam[0];
                }
            }
            RpClumpForAllAtomics(model->clump, (void *(*)(void *, void *))func_00120C30, &model->morphParam[2]);
            if (model->flags & 0x40) {
                model->morphParam[2] += (f32)D_0044312C * model->morphParam[3] / 60.0f;
            }
        } else if (morphType == 2) {
            if (model->flags & 0x80) {
                model->morphParam[2] = func_00120F58(model->morphParam[0], model->morphParam[1],
                                                     model->morphParam[2], model->morphParam[3]);
            } else {
                if (model->morphParam[3] > 0.0f && model->morphParam[2] > model->morphParam[1]) {
                    model->morphParam[2] = model->morphParam[1];
                }
                if (model->morphParam[3] < 0.0f && model->morphParam[2] < model->morphParam[0]) {
                    model->morphParam[2] = model->morphParam[0];
                }
            }
            RpClumpForAllAtomics(model->clump, func_00120D98, &model->id);
            if (model->flags & 0x40) {
                model->morphParam[2] += (f32)D_0044312C / 60.0f * model->morphParam[3];
            }
        }
    }

    /* parts: skeletal animation */
    for (parts = (B3dPartsParam *)D_00285E84; parts != NULL; parts = parts->next) {
        if (!(parts->flags & 1)) {
            continue;
        }
        if (parts->flags & 2) {
            if (parts->animHn[0] != -1) {
                if (parts->animHn[1] == -1) {
                    anim0 = (B3dRtAnimAnimation **)&D_004430C8[parts->animHn[0]];
                    if (*anim0 != NULL) {
                        if (parts->animParam[0] >= parts->animParam[1]) {
                            func_00121FE8("B3D_Main::animParam[0] >= animParam[1]  error %d", parts->id);
                        }
                        if (parts->animParam[1] > (*anim0)->duration) {
                            func_00121FE8("B3D_Main::animParam[1] duration error %d", parts->id);
                            parts->animParam[1] = (*anim0)->duration;
                        }
                        if (parts->flags & 4) {
                            parts->animParam[2] = func_00120F58(parts->animParam[0], parts->animParam[1],
                                                                parts->animParam[2], parts->animParam[3]);
                        } else {
                            if (parts->animParam[3] > 0.0f && parts->animParam[2] > parts->animParam[1]) {
                                parts->animParam[2] = parts->animParam[1];
                            }
                            if (parts->animParam[3] < 0.0f && parts->animParam[2] < parts->animParam[0]) {
                                parts->animParam[2] = parts->animParam[0];
                            }
                        }
                        RtAnimInterpolatorSetCurrentAnim(parts->hanim[0]->interp, *anim0);
                        RtAnimInterpolatorSetCurrentTime(parts->hanim[0]->interp, parts->animParam[2]);
                        if (parts->flags & 8) {
                            parts->animParam[2] += (f32)D_0044312C / 60.0f * parts->animParam[3];
                        }
                    } else {
                        func_00121FE8("B3D_Main::pp->animHn[0] is Invalid %d \n", parts->animHn[0]);
                    }
                } else {
                    anim0 = (B3dRtAnimAnimation **)&D_004430C8[parts->animHn[0]];
                    anim1 = (B3dRtAnimAnimation **)&D_004430C8[parts->animHn[1]];
                    if (*anim0 != NULL && *anim1 != NULL) {
                        RtAnimInterpolatorSetCurrentAnim(parts->hanim[1]->interp, *anim0);
                        RtAnimInterpolatorSetCurrentAnim(parts->hanim[2]->interp, *anim1);
                        RtAnimInterpolatorSetCurrentTime(parts->hanim[1]->interp, parts->animParam[0]);
                        RtAnimInterpolatorSetCurrentTime(parts->hanim[2]->interp, parts->animParam[1]);
                        RtAnimInterpolatorBlend(parts->hanim[0]->interp, parts->hanim[1]->interp,
                                                parts->hanim[2]->interp, parts->animParam[2]);
                    } else {
                        func_00121FE8("B3D_Main::animHn error modelHn %d animHn[0] %d animHn[1] %d \n", parts->id,
                                      parts->animHn[0], parts->animHn[1]);
                    }
                }
            } else if (parts->animHn[1] != -1) {
                anim1 = (B3dRtAnimAnimation **)&D_004430C8[parts->animHn[1]];
                if (*anim1 != NULL) {
                    RtAnimInterpolatorSetCurrentAnim(parts->hanim[2]->interp, *anim1);
                    RtAnimInterpolatorSetCurrentTime(parts->hanim[2]->interp, parts->animParam[1]);
                    RtAnimInterpolatorBlend(parts->hanim[0]->interp, parts->hanim[0]->interp,
                                            parts->hanim[2]->interp, parts->animParam[2]);
                } else {
                    func_00121FE8("B3D_Main::pp->animHn[1] is Invalid %d \n", parts->animHn[1]);
                }
            }
            RpHAnimHierarchyUpdateMatrices(parts->hanim[0]);
        }
        RwFrameUpdateObjects((B3dRwFrame *)parts->clump->parent);
    }

    /* cameras: frame, animation and clip/view settings */
    for (cam = (B3dCameraParam *)D_00285E78; cam != NULL; cam = cam->next) {
        if (!(cam->flags & 1)) {
            continue;
        }
        if (orthoNormalize) {
            RwMatrixOrthoNormalize(cam->matrix, cam->matrix);
        }
        RwFrameUpdateObjects((B3dRwFrame *)cam->object->parent);
        if ((cam->flags & 8) && cam->hanim != NULL && cam->animHn != -1) {
            anim0 = (B3dRtAnimAnimation **)&D_004430C8[cam->animHn];
            if (*anim0 != NULL) {
                if (cam->hanim->interp->currentAnim != *anim0) {
                    RtAnimInterpolatorSetCurrentAnim(cam->hanim->interp, *anim0);
                }
                if (cam->flags & 0x10) {
                    cam->animParam[2] = func_00120F58(cam->animParam[0], cam->animParam[1], cam->animParam[2],
                                                      cam->animParam[3]);
                } else {
                    if (cam->animParam[3] > 0.0f && cam->animParam[2] > cam->animParam[1]) {
                        cam->animParam[2] = cam->animParam[1];
                    }
                    if (cam->animParam[3] < 0.0f && cam->animParam[2] < cam->animParam[0]) {
                        cam->animParam[2] = cam->animParam[0];
                    }
                }
                RtAnimInterpolatorSetCurrentTime(cam->hanim->interp, cam->animParam[2]);
                RpHAnimHierarchyUpdateMatrices(cam->hanim);
                if (cam->flags & 0x20) {
                    cam->animParam[2] += (f32)D_0044312C / 60.0f * cam->animParam[3];
                }
            } else {
                func_00121FE8("B3D_Main::cp->animHn is Invalid %d \n", cam->animHn);
            }
        }
        if (cam->camera->farPlane != cam->farPlane) {
            RwCameraSetFarClipPlane(cam->camera, cam->farPlane);
        }
        if (cam->camera->nearPlane != cam->nearPlane) {
            RwCameraSetNearClipPlane(cam->camera, cam->nearPlane);
        }
        rwWindow = &cam->camera->viewWindow;
        if (rwWindow->x != cam->viewWindow.x || rwWindow->y != cam->viewWindow.y) {
            window.x = cam->viewWindow.x;
            window.y = cam->viewWindow.y;
            RwCameraSetViewWindow(cam->camera, &window);
        }
        rwWindow = &cam->camera->viewOffset;
        if (rwWindow->x != cam->viewOffset.x || rwWindow->y != cam->viewOffset.y) {
            window.x = cam->viewOffset.x;
            window.y = cam->viewOffset.y;
            RwCameraSetViewOffset(cam->camera, &window);
        }
        if (cam->flags & 0x80) {
            RwCameraSetProjection(cam->camera, 2);
        } else {
            RwCameraSetProjection(cam->camera, 1);
        }
    }

    /* lights */
    for (light = (B3dLightParam *)D_00285E7C; light != NULL; light = light->next) {
        u32 mode;
        u32 lightFlags;

        if (!(light->flags & 1)) {
            continue;
        }
        if (light->update != NULL) {
            light->update(light->id);
        }
        if (light->light->parent != NULL) {
            RwFrameUpdateObjects((B3dRwFrame *)light->light->parent);
        }
        mode = (light->flags & 6) >> 1;
        lightFlags = mode & 1;
        if (mode & 2) {
            lightFlags |= 2;
        }
        light->light->flags = lightFlags;
        color.red = (f32)light->color[0] / 255.0f;
        color.green = (f32)light->color[1] / 255.0f;
        color.blue = (f32)light->color[2] / 255.0f;
        color.alpha = (f32)light->color[3] / 255.0f;
        RpLightSetColor(light->light, &color);
        switch ((u32)light->light->subType) {
        case 0x81:
        case 0x82:
            RpLightSetRadius(light->light, light->radius);
            RpLightSetConeAngle(light->light, light->coneAngle);
            break;
        case 0x80:
            RpLightSetRadius(light->light, light->radius);
            break;
        }
    }

    _rwDMAWaitQueue();

    for (parts = (B3dPartsParam *)D_00285E84; parts != NULL; parts = parts->next) {
        if ((parts->flags & 1) && (parts->flags & 0x10)) {
            RpClumpForAllAtomics(parts->clump, (void *(*)(void *, void *))func_00120E20, &frameTime);
        }
    }

    /* render every active camera */
    for (cam = (B3dCameraParam *)D_00285E78; cam != NULL; cam = cam->next) {
        s32 clearMode;

        if (!(cam->flags & 1)) {
            continue;
        }
        if (cam->preRender != NULL) {
            cam->preRender(cam->id);
        }
        D_00443140 = ((B3dRwGlobals *)&ourGlobals)->dOpenDevice.zBufferNear;
        D_00443144 = ((B3dRwGlobals *)&ourGlobals)->dOpenDevice.zBufferFar;
        D_00443148 = cam->camera->nearPlane;
        D_0044314C = cam->camera->farPlane;
        D_00443150 = (D_00443144 - D_00443140) / (D_0044314C - D_00443148);
        D_0044313C = 1.0f / ((D_0044314C - D_00443148) * (D_0044314C - D_00443148));
        if (cam->texture == -1) {
            cam->camera->frameBuffer = D_00285E6C;
            cam->camera->zBuffer = D_00285E70;
        } else {
            tex = &((B3dTexture *)D_004430D0)[cam->texture];
            cam->camera->frameBuffer = tex->raster;
            cam->camera->zBuffer = tex->subRaster;
            if (tex->type == 1 && tex->locked == 0) {
                RpSkyTexCacheRasterLock(tex->raster, 1);
                tex->locked = 1;
            }
        }
        if (cam->texture == -1) {
            D_00443120 = 1;
        } else {
            tex = &((B3dTexture *)D_004430D0)[cam->texture];
            if (tex->type == 2) {
                D_00443120 = 1;
            }
        }
        clearMode = 0;
        if (cam->flags & 4) {
            clearMode = 1;
        }
        if (cam->flags & 2) {
            clearMode |= 2;
        }
        if (clearMode != 0) {
            RwCameraClear(cam->camera, cam->clearColor, clearMode);
        }
        if (cam->world != -1) {
            RpWorldAddCamera(D_004430C0[cam->world].unk0, cam->camera);
            for (light = (B3dLightParam *)D_00285E7C; light != NULL; light = light->next) {
                if (light->world == cam->world && (light->flags & 1)) {
                    RpWorldAddLight(D_004430C0[light->world].unk0, light->light);
                }
            }
        }
        for (model = (B3dModelParam *)D_00285E74; model != NULL; model = model->next) {
            if ((model->flags & 1) && model->world == cam->world && model->preRender != NULL) {
                model->preRender(model->id);
            }
        }

        /* project the primitives of this camera and compute their depth */
        for (prim = (B3dDrawPrim *)D_00285E80; prim != NULL; prim = prim->next) {
            if (prim->camera != cam->id || !(prim->flags & 1)) {
                continue;
            }
            type = prim->flags >> 13;
            if (type == 0) {
                if (prim->flags & 2) {
                    in[0].x = prim->v.point.pos.x;
                    in[0].y = prim->v.point.pos.y;
                    in[0].z = prim->v.point.pos.z;
                    func_0011C288(&prim->v.point.screen, view, in, 1, prim->camera);
                    prim->depth = view[0].z;
                } else {
                    prim->v.point.screen.x = prim->v.point.pos.x;
                    prim->v.point.screen.y = prim->v.point.pos.y;
                    if (prim->sortMode == 2) {
                        prim->depth = prim->v.point.pos.z;
                        prim->v.point.screen.z = D_00443140 + D_00443150 * (prim->v.point.pos.z - D_00443148)
                                                 * D_0044314C / prim->v.point.pos.z;
                    } else {
                        prim->v.point.screen.z = prim->v.point.pos.z;
                        prim->depth = D_0044314C - (D_0044314C - D_00443148) / (D_00443140 - D_00443144)
                                      * prim->v.point.pos.z;
                    }
                }
            } else if (type == 2) {
                if (prim->flags & 2) {
                    for (i = 0; i < 4; i++) {
                        in[i].x = prim->v.quad.x[i];
                        in[i].y = prim->v.quad.y[i];
                        in[i].z = prim->v.quad.z[i];
                    }
                    func_0011C288(prim->v.quad.screen, view, in, 4, prim->camera);
                } else {
                    for (i = 0; i < 4; i++) {
                        prim->v.quad.screen[i].x = prim->v.quad.x[i];
                        prim->v.quad.screen[i].y = prim->v.quad.y[i];
                        if (prim->sortMode == 2) {
                            prim->v.quad.screen[i].z = D_00443140 + D_00443150 * (prim->v.quad.z[i] - D_00443148)
                                                       * D_0044314C / prim->v.quad.z[i];
                            view[i].z = prim->v.quad.z[i];
                        } else {
                            prim->v.quad.screen[i].z = prim->v.quad.z[i];
                            view[i].z = D_0044314C - (D_0044314C - D_00443148) / (D_00443140 - D_00443144)
                                        * prim->v.quad.screen[i].z;
                        }
                    }
                }
                prim->depth = (view[0].z + view[1].z + view[2].z + view[3].z) * 0.25f;
            } else if (type == 4) {
                if (prim->flags & 2) {
                    for (i = 0; i < 2; i++) {
                        in[i].x = prim->v.line.x[i];
                        in[i].y = prim->v.line.y[i];
                        in[i].z = prim->v.line.z[i];
                    }
                    func_0011C288(prim->v.line.screen, view, in, 2, prim->camera);
                } else {
                    for (i = 0; i < 2; i++) {
                        prim->v.line.screen[i].x = prim->v.line.x[i];
                        prim->v.line.screen[i].y = prim->v.line.y[i];
                        if (prim->sortMode == 2) {
                            prim->v.line.screen[i].z = D_00443140 + D_00443150 * (prim->v.line.z[i] - D_00443148)
                                                       * D_0044314C / prim->v.line.z[i];
                            view[i].z = prim->v.line.z[i];
                        } else {
                            prim->v.line.screen[i].z = prim->v.line.z[i];
                            view[i].z = D_0044314C - (D_0044314C - D_00443148) / (D_00443140 - D_00443144)
                                        * prim->v.line.screen[i].z;
                        }
                    }
                }
                prim->depth = (view[0].z + view[1].z) * 0.5f;
            }
        }

        cam->camera->fogPlane = cam->fogPlane;
        RwCameraBeginUpdate(cam->camera);
        func_00121F30();

        /* DMA hooks drawn before the world */
        for (dma = (B3dDmaNode *)D_00285E88; dma != NULL; dma = dma->next) {
            if ((dma->flags & 1) && !(dma->flags & 4) && dma->camera == cam->id) {
                if (dma->preDraw != NULL) {
                    dma->preDraw(dma->id);
                }
                if (dma->flags & 2) {
                    _rwDMAAddPkt(dma->packet, dma->size);
                }
                if (dma->postDraw != NULL) {
                    dma->postDraw(dma->id);
                }
            }
        }

        /* primitives drawn by layer before the world */
        for (i = D_0044311C - 1; i >= 0; i--) {
            ((void **)D_004430EC)[i] = NULL;
        }
        for (prim = (B3dDrawPrim *)D_00285E80; prim != NULL; prim = prim->next) {
            if (prim->camera == cam->id && (prim->flags & 1) && prim->sortMode == 0) {
                prim->link = ((void **)D_004430EC)[prim->layer];
                ((void **)D_004430EC)[prim->layer] = prim;
            }
        }
        for (i = 0; i < D_0044311C; i++) {
            for (prim = ((void **)D_004430EC)[i]; prim != NULL; prim = prim->link) {
                type = prim->flags >> 13;
                B3D_DRAW_PRIM(prim, type)
            }
        }

        /* the world */
        if (cam->world != -1) {
            ourGlobals.fpRenderStateSet(1, (void *)0);
            ourGlobals.fpRenderStateSet(0x14, (void *)2);
            func_0011C630(1);
            func_0011C840(6);
            func_0011C688(2);
            func_0011C898(1);
            func_0011C8F0(2);
            func_0011C738(5);
            func_0011C790(6);
            func_0011C948(cam->id);
            if (RpPVSQuery(D_004430C0[cam->world].unk0) == 1) {
                RpPVSHook(D_004430C0[cam->world].unk0);
                frame = cam->camera->object.parent;
                RpPVSSetViewPosition(D_004430C0[cam->world].unk0, &frame->modelling.pos);
                RpWorldRender(D_004430C0[cam->world].unk0);
                RpPVSUnhook(D_004430C0[cam->world].unk0);
            } else {
                RpWorldRender(D_004430C0[cam->world].unk0);
            }
            RwCameraEndUpdate(cam->camera);
            for (model = (B3dModelParam *)D_00285E74; model != NULL; model = model->next) {
                if (model->world == cam->world && (model->flags & 1)) {
                    RpWorldAddClump(D_004430C0[model->world].unk0, model->clump);
                }
            }
            for (parts = (B3dPartsParam *)D_00285E84; parts != NULL; parts = parts->next) {
                if ((parts->flags & 1) && parts->world == cam->world && parts->clump != NULL) {
                    RpWorldAddClump(D_004430C0[parts->world].unk0, parts->clump);
                }
            }
            RwCameraBeginUpdate(cam->camera);
            func_00121F30();
            RpWorldForAllClumps(D_004430C0[cam->world].unk0, (void *(*)(void *, void *))func_0011F760, &cam->id);
        }

        /* primitives drawn immediately */
        for (prim = (B3dDrawPrim *)D_00285E80; prim != NULL; prim = prim->next) {
            if (prim->camera == cam->id && (prim->flags & 1) && prim->sortMode == 1) {
                type = prim->flags >> 13;
                B3D_DRAW_PRIM(prim, type)
            }
        }

        /* depth-sorted primitives and clumps, drawn back to front */
        for (i = D_0044311C - 1; i >= 0; i--) {
            ((void **)D_004430EC)[i] = NULL;
        }
        if (cam->world != -1) {
            RpWorldForAllClumps(D_004430C0[cam->world].unk0, func_0011F7C8, &cam->id);
        }
        for (prim = (B3dDrawPrim *)D_00285E80; prim != NULL; prim = prim->next) {
            if (prim->camera == cam->id && (prim->flags & 1) && prim->sortMode == 2) {
                s32 bucket = D_0044313C * (prim->depth - D_0044314C) * (prim->depth - D_0044314C)
                             * (f32)D_0044311C;

                if (bucket >= D_0044311C) {
                    bucket = D_0044311C - 1;
                }
                if (bucket < 0) {
                    bucket = 0;
                }
                prim->link = ((void **)D_004430EC)[bucket];
                ((void **)D_004430EC)[bucket] = (void *)((u32)prim | 1);
            }
        }
        for (i = D_0044311C - 1; i >= 0; i--) {
            entry = ((void **)D_004430EC)[i];
            while (entry != NULL) {
                if ((u32)entry & 1) {
                    prim = (B3dDrawPrim *)((u32)entry & 0xFFFFFFFE);
                    type = prim->flags >> 13;
                    if (type == 0) {
                        func_0011CA00(prim);
                    } else if (type == 2) {
                        func_0011DE80(prim);
                    } else if (type == 4) {
                        func_0011EDC8(prim);
                    }
                    entry = prim->link;
                } else {
                    func_0011F920(entry, cam->id, 1);
                    entry = (void *)func_0011FF80(entry);
                }
            }
        }

        /* primitives drawn by layer after the world */
        for (i = D_0044311C - 1; i >= 0; i--) {
            ((void **)D_004430EC)[i] = NULL;
        }
        for (prim = (B3dDrawPrim *)D_00285E80; prim != NULL; prim = prim->next) {
            if (prim->camera == cam->id && (prim->flags & 1) && prim->sortMode == 3) {
                prim->link = ((void **)D_004430EC)[prim->layer];
                ((void **)D_004430EC)[prim->layer] = prim;
            }
        }
        for (i = 0; i < D_0044311C; i++) {
            for (prim = ((void **)D_004430EC)[i]; prim != NULL; prim = prim->link) {
                type = prim->flags >> 13;
                B3D_DRAW_PRIM(prim, type)
            }
        }

        /* DMA hooks drawn after the world */
        for (dma = (B3dDmaNode *)D_00285E88; dma != NULL; dma = dma->next) {
            if ((dma->flags & 1) && (dma->flags & 4) && dma->camera == cam->id) {
                if (dma->preDraw != NULL) {
                    dma->preDraw(dma->id);
                }
                if (dma->flags & 2) {
                    _rwDMAAddPkt(dma->packet, dma->size);
                }
                if (dma->postDraw != NULL) {
                    dma->postDraw(dma->id);
                }
            }
        }

        RwCameraEndUpdate(cam->camera);
        if (cam->postRender != NULL) {
            cam->postRender(cam->id);
        }
        for (model = (B3dModelParam *)D_00285E74; model != NULL; model = model->next) {
            if ((model->flags & 1) && model->world == cam->world && model->postRender != NULL) {
                model->postRender(model->id);
            }
        }
        if (cam->world != -1) {
            RpWorldRemoveCamera(D_004430C0[cam->world].unk0, cam->camera);
            RpWorldForAllClumps(D_004430C0[cam->world].unk0, func_0011FB30, D_004430C0[cam->world].unk0);
            RpWorldForAllLights(D_004430C0[cam->world].unk0, func_0011FB60, D_004430C0[cam->world].unk0);
        }

        /* unlock the texture-cache rasters this camera used */
        for (i = D_00443100 - 1; i >= 0; i--) {
            tex = &((B3dTexture *)D_004430D0)[i];
            if (tex->raster != NULL && tex->locked != 0 && tex->unk1 == cam->id) {
                if (tex->type == 1 || tex->type == 3) {
                    RpSkyTexCacheRasterLock(tex->raster, 0);
                    tex->locked = 0;
                } else {
                    func_00121FE8("B3D_Main::unlock texture type error %d \n", i);
                }
            }
        }
    }

    D_00443134 = now;
    return 1;
}
