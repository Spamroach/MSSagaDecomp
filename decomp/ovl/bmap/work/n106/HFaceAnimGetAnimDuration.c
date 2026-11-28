#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
/* code */
/* Returns the length of a face animation in seconds: its frame count (s16 at +0xE) / 512. */
f32 HFaceAnimGetAnimDuration(u8 *anim)
{
    return *(s16 *)(anim + 0xE) * (1.0f / 512.0f);
}
