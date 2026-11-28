#include "common.h"
#include "game_decls.h"
/* decls */
extern s32 D_00437D44;
/* code */
/* Stores the disc/sound master volume. */
void DISC_SetMasterVolume(s32 volume)
{
    D_00437D44 = volume;
}
