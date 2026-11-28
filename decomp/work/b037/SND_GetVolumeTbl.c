#include "common.h"
#include "game_decls.h"
/* decls */
extern s8 D_00285E20[];
/* code */
/* Returns the volume table entry for the given index. */
s8 SND_GetVolumeTbl(s16 index)
{
    return D_00285E20[index];
}
