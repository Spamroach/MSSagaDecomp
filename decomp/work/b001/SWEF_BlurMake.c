#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct SwefRaster { u8 pad0[0xC]; s32 width; s32 height; } SwefRaster;
typedef struct SwefBlurWork {
    u8 pad0[4];
    s32 camera;
    SwefRaster *raster;
    u16 rasterWidth;
    u16 rasterHeight;
    u16 width;
    u16 height;
    u8 pad14[0x20];
    s32 unk34;
    s32 unk38;
    f32 unk3C;
    f32 unk40;
    f32 unk44;
    f32 unk48;
    u8 pad4C[8];
    s16 centerX;
    s16 centerY;
    u8 pad58[0xC];
    u8 r;
    u8 g;
    u8 b;
    u8 a;
    s32 unk68;
    u8 pad6C[4];
} SwefBlurWork;
extern Task *D_0028589C;
extern Task *SYS_RgstTask(void (*func)(Task *task), s32 size, s32 priority);
extern void *memset(void *dst, s32 value, u32 size);
extern void *B3D_GetCamera(s32 camera);
extern SwefRaster *RpSkyGetDisplayBufferRaster(void);
extern void func_00105038(Task *task);
/* code */
/* Creates the screen blur task (once) for the given camera and initialises its work area. */
s32 SWEF_BlurMake(s32 camera)
{
    Task *task;
    SwefBlurWork *work;
    SwefRaster *raster;

    if (D_0028589C != NULL) {
        return 1;
    }
    task = SYS_RgstTask(func_00105038, sizeof(SwefBlurWork), 0x63);
    memset(task->state, 0, sizeof(SwefBlurWork));
    work = (SwefBlurWork *)task->state;
    D_0028589C = task;
    B3D_GetCamera(camera);
    work->camera = camera;
    work->width = 0x200;
    work->height = 0x1C0;
    work->raster = raster = RpSkyGetDisplayBufferRaster();
    work->rasterWidth = raster->width;
    work->rasterHeight = raster->height;
    work->unk34 = 5;
    work->unk38 = 6;
    work->unk68 = 1;
    work->r = work->g = work->b = work->a = 0xFF;
    work->unk44 = work->unk48 = work->unk3C = work->unk40 = 1.0f;
    work->centerX = (s16)work->width / 2;
    work->centerY = (s16)work->height / 2;
    return 1;
}
