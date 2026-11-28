#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct HFacePakAnim { u8 pad0[8]; f32 fps; u16 numFrames; u16 numKeys; u16 keys[1]; } HFacePakAnim;
typedef struct HFaceAnimBuf { u8 *anim; f32 duration; f32 time; HFacePakAnim *pak; f32 pakDuration; f32 pakTime; s32 handle; u32 flags; } HFaceAnimBuf;
extern HFaceAnimBuf D_006549D8[32];
/* code */
/* Clears all 32 face (expression) animation buffers. */
s32 HFaceAnimInit(void)
{
    u32 i;

    for (i = 0; i < 32; i++) {
        D_006549D8[i].anim = NULL;
        D_006549D8[i].handle = -1;
        D_006549D8[i].flags = 0;
    }
    return 1;
}
