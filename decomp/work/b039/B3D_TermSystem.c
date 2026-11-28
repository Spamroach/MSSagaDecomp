#include "common.h"
#include "game_decls.h"
/* decls */
extern s32 B3D_DelScene(s32 id);
extern s32 B3D_DelCamera(s32 id);
extern s32 B3D_DelLight(s32 id);
extern s32 B3D_DelParticle(s32 id);
extern s32 B3D_RemoveChildModel(s32 id);
extern s32 B3D_DelModel(s32 id);
extern s32 B3D_DelAnimation(s32 id);
extern s32 B3D_DelDMorphAnim(s32 id);
extern s32 B3D_DelTexture(s32 id);
extern s32 B3D_DelTextureDictionary(s32 id);
extern s32 RwEngineStop(void);
extern s32 RwEngineClose(void);
extern s32 RwEngineTerm(void);
extern s32 RemoveIntcHandler(s32 cause, s32 handlerId);
extern s32 D_00285E68;
/* code */
/* Deletes every live 3D object (scenes, cameras, lights, particles, models, animations, textures), then shuts down RenderWare. */
s32 B3D_TermSystem(void)
{
    s32 i;

    for (i = 0; i < D_004430F0; i++) {
        if (D_004430C0[i].unk0 != NULL) {
            B3D_DelScene(i);
        }
    }
    for (i = 0; i < D_0044310C; i++) {
        if (D_004430DC[i].unk0 != 0) {
            B3D_DelCamera(i);
        }
    }
    for (i = 0; i < D_00443108; i++) {
        if (D_004430D8[i].unk0 != 0) {
            B3D_DelLight(i);
        }
    }
    for (i = 0; i < D_00443114; i++) {
        if (D_004430E4[i].unk0 != 0) {
            B3D_DelParticle(i);
        }
    }
    for (i = 0; i < D_004430F4; i++) {
        if (D_004430C4[i].unk4 != 0 && D_004430C4[i].unkA != -1) {
            B3D_RemoveChildModel(i);
        }
    }
    for (i = 0; i < D_004430F4; i++) {
        if (D_004430C4[i].unk4 != 0) {
            B3D_DelModel(i);
        }
    }
    for (i = 0; i < D_004430F8; i++) {
        if (D_004430C8[i].unk0 != NULL) {
            B3D_DelAnimation(i);
        }
    }
    for (i = 0; i < D_004430FC; i++) {
        if (D_004430CC[i].unk0 != NULL) {
            B3D_DelDMorphAnim(i);
        }
    }
    for (i = 0; i < D_00443100; i++) {
        if (B3D_GetTexture(i)->raster != NULL) {
            B3D_DelTexture(i);
        }
    }
    for (i = 0; i < D_00443104; i++) {
        if (D_004430D4[i].unk0 != NULL) {
            B3D_DelTextureDictionary(i);
        }
    }
    if (D_00285E6C != NULL) {
        RwRasterDestroy((SwefRaster *)D_00285E6C);
        D_00285E6C = NULL;
    }
    if (D_00285E70 != NULL) {
        RwRasterDestroy(D_00285E70);
        D_00285E70 = NULL;
    }
    RwEngineStop();
    RwEngineClose();
    RwEngineTerm();
    RemoveIntcHandler(2, D_00443154);
    D_00285E68 = 1;
    return 1;
}
