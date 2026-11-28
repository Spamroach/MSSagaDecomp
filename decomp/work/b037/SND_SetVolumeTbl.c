#include "common.h"
#include "game_decls.h"
/* decls */
extern s8 D_00285E20[];
/* code */
/* Sets the volume table entry for the given index. */
void SND_SetVolumeTbl(s16 index, s8 volume)
{
    D_00285E20[index] = volume;
}
