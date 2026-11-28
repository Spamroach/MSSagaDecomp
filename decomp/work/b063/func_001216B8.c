#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct RwVideoModeInfo { s32 width; s32 height; s32 depth; s32 flags; s32 refRate; s32 format; } RwVideoModeInfo;
typedef struct RwEngineOpenParams { void *displayID; } RwEngineOpenParams;
extern s32 RwEngineInit(void *memFuncs, u32 initFlags, u32 resArenaSize);
extern s32 RwEngineOpen(RwEngineOpenParams *params);
extern s32 RwEngineGetCurrentSubSystem(void);
extern s32 RwEngineClose(void);
extern s32 RwEngineSetSubSystem(s32 subSystem);
extern s32 RwEngineSetVideoMode(s32 videoMode);
extern s32 RwEngineStart(void);
extern s32 RwEngineStop(void);
extern s32 RwEngineTerm(void);
extern s32 RwEngineGetCurrentVideoMode(void);
extern RwVideoModeInfo *RwEngineGetVideoModeInfo(RwVideoModeInfo *info, s32 videoMode);
extern SwefRaster *RwRasterCreate(s32 width, s32 height, s32 depth, s32 flags);
extern s32 RwRasterDestroy(SwefRaster *raster);
extern s32 _rwDMAPreAlloc(u32 size, u32 count, void *buffer);
extern s32 RpSkySelectTrueTSClipper(s32 enable);
extern s32 func_001210C0(void);
extern u32 D_00443124;
extern SwefRaster *D_00285E6C;
extern SwefRaster *D_00285E70;
/* code */
/* Starts RenderWare in the given video mode and creates the camera frame and Z rasters; 1 on success. */
s32 func_001216B8(s32 videoMode)
{
    RwVideoModeInfo info;
    RwEngineOpenParams openParams;
    s32 subSystem;

    if (!RwEngineInit(NULL, 0, D_00443124)) {
        return 0;
    }
    openParams.displayID = NULL;
    if (RwEngineOpen(&openParams)) {
        subSystem = RwEngineGetCurrentSubSystem();
        RwEngineClose();
        func_001210C0();
        _rwDMAPreAlloc(0x200000, 0x7D0, NULL);
        if (RwEngineOpen(&openParams)) {
            RwEngineSetSubSystem(subSystem);
            if (RwEngineSetVideoMode(videoMode)) {
                if (RwEngineStart()) {
                    RwEngineGetVideoModeInfo(&info, RwEngineGetCurrentVideoMode());
                    D_00285E6C = RwRasterCreate(info.width, info.height, 0, 2);
                    if (D_00285E6C) {
                        D_00285E70 = RwRasterCreate(info.width, info.height, 0, 1);
                        if (D_00285E70) {
                            RpSkySelectTrueTSClipper(1);
                            return 1;
                        }
                        RwRasterDestroy(D_00285E6C);
                        D_00285E6C = NULL;
                    }
                    RwEngineStop();
                }
                RwEngineClose();
            }
        }
    }
    RwEngineTerm();
    return 0;
}
