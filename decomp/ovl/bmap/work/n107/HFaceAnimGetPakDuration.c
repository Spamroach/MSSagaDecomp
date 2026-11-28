#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct HFacePakAnim { u8 pad0[8]; f32 fps; u16 numFrames; u16 numKeys; u16 keys[1]; } HFacePakAnim;
/* code */
/* Returns the length in seconds of a packed (mouth shape) face animation: last frame number over the frame rate. */
f32 HFaceAnimGetPakDuration(HFacePakAnim *anim)
{
    return (f32)(anim->numFrames - 1) / anim->fps;
}
