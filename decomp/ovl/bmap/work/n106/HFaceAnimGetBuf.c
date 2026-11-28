#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct HFacePakAnim { u8 pad0[8]; f32 fps; u16 numFrames; u16 numKeys; u16 keys[1]; } HFacePakAnim;
typedef struct HFaceAnimBuf { u8 *anim; f32 duration; f32 time; HFacePakAnim *pak; f32 pakDuration; f32 pakTime; s32 handle; u32 flags; } HFaceAnimBuf;
extern HFaceAnimBuf D_006549D8[32];
/* code */
/* Returns face (expression) animation buffer number no. */
HFaceAnimBuf *HFaceAnimGetBuf(s32 no)
{
    return &D_006549D8[no];
}
