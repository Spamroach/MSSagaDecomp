#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern f32 D_0058DD08[2];
/* code */
/* Sets the target sway amplitude of the swaying map object 0x2E4 or 0x2E5. */
void func_005269E8(s16 id)
{
    switch (id) {
    case 0x2E4:
        D_0058DD08[0] = 0.5f;
        break;
    case 0x2E5:
        D_0058DD08[1] = 1.0f;
        break;
    }
}
