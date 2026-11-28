#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct B3dCamera { B3dRwObject *camera; B3dClump *clump; B3dHAnimHierarchy *hierarchy; struct B3dCamera *next; u8 unk10; s8 unk11; s16 unk12; B3dMatrix *matrix; s32 unk18; s32 unk1C; s16 unk20; s16 unk22; u8 pad24[0x10]; f32 unk34; f32 unk38; f32 unk3C; f32 unk40; f32 unk44; f32 unk48; u8 unk4C; u8 unk4D; u8 unk4E; u8 unk4F; u8 pad50[4]; f32 unk54; f32 unk58; u8 fogR; u8 fogG; u8 fogB; u8 fogA; s32 grabTexture; u8 pad64[0x1C]; } B3dCamera;
typedef struct B3dBlendMode { s32 src; s32 dest; } B3dBlendMode;
typedef struct B3dPTankRenderData {
    u8 pad0[0x40];
    u32 updateFlags;
    u8 pad44[0xAC - 0x44];
    s32 srcBlend;
    s32 dstBlend;
    s32 vertexAlpha;
} B3dPTankRenderData;
typedef struct B3dRenderAtomic {
    u8 pad0[0x48];
    void *(*renderCallBack)(struct B3dRenderAtomic *atomic);
} B3dRenderAtomic;
extern const B3dBlendMode D_003B3ED8[];
extern s32 _rpPTankAtomicDataOffset;
extern void *RpAtomicGetWorldBoundingSphere(void *atomic);
extern s32 RwCameraFrustumTestSphere(void *camera, void *sphere);
#define B3D_PTANK_DATA(atomic) (*(B3dPTankRenderData **)((u8 *)(atomic) + _rpPTankAtomicDataOffset))
/* RenderWare rpptank setter macros (MACRO_START/MACRO_STOP are do/while(0)). */
#define RpPTankAtomicSetVertexAlpha(atomic, vas) \
    do { \
        B3D_PTANK_DATA(atomic)->vertexAlpha = (vas); \
    } while (0)
#define RpPTankAtomicSetBlendModes(atomic, src, dst) \
    do { \
        B3D_PTANK_DATA(atomic)->srcBlend = (src); \
        B3D_PTANK_DATA(atomic)->dstBlend = (dst); \
        B3D_PTANK_DATA(atomic)->updateFlags |= 0x10000000; \
    } while (0)
/* code */
/* Renders one atomic for a camera pass if its flags select this pass and it is inside the frustum. */
void *func_0011F920(void *entry, s8 camera, s32 mode)
{
    B3dRenderAtomic *atomic = (B3dRenderAtomic *)entry;
    B3dCamera *slot = &((B3dCamera *)D_004430DC)[camera];
    u32 flags = func_0011FEF0(atomic);
    void *ptank;
    s32 blend;

    if (flags & 1) {
        return atomic;
    }
    if (((flags >> 2) & 1) != mode) {
        return atomic;
    }
    if (RwCameraFrustumTestSphere(slot->camera, RpAtomicGetWorldBoundingSphere(atomic))) {
        if (flags & 2) {
            ptank = NULL;
            if (RpAtomicIsPTank((B3dPrtAtomic *)atomic)) {
                ptank = atomic;
            } else if (RpAtomicIsParticleEmitter((B3dPrtAtomic *)atomic)) {
                B3dPrtEmitter *emitter = RpPrtStdAtomicGetEmitter(atomic);

                ptank = *(void **)((u8 *)emitter + RpPrtStdPropTabGetPropOffset(emitter->emtClass->propTab, 6) + 0x18);
            }
            if (ptank != NULL) {
                blend = func_0011FF38(atomic);
                RpPTankAtomicSetVertexAlpha(ptank, (flags >> 2) & 1);
                RpPTankAtomicSetBlendModes(ptank, D_003B3ED8[blend].src, D_003B3ED8[blend].dest);
            } else {
                func_00121FE8("AtomicRendr::particle error\n");
            }
        } else {
            blend = func_0011FF38(atomic);
            func_0011C738(D_003B3ED8[blend].src);
            func_0011C790(D_003B3ED8[blend].dest);
        }
        if (flags & 8) {
            func_0011C898(0);
        } else {
            func_0011C898(1);
        }
        if (flags & 0x10) {
            func_0011C840(0);
        } else {
            func_0011C840(1);
        }
        func_0011C688(2);
        func_0011C948(camera);
        atomic->renderCallBack(atomic);
    }
    return atomic;
}
