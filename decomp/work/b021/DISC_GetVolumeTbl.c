#include "common.h"
#include "game_decls.h"
/* decls */
extern s16 D_00285C18[];
/* code */
/* Returns the volume table entry for a sound number. */
s16 DISC_GetVolumeTbl(s16 soundNo)
{
    return D_00285C18[soundNo];
}
