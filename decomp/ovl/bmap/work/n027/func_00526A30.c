#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern f32 D_0058DD08[2];
/* code */
/* Clears the target sway amplitude of swaying map object `id` (0x2E4 or 0x2E5). */
void func_00526A30(s16 id)
{
    D_0058DD08[(s16)(id - 0x2E4)] = 0.0f;
}
