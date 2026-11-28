#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
/* code */
/* Returns 1 when the character in party slot may have parts colour and name changed (flag 4 clear). */
s32 TownNaibu_PartsColorNameChangeChk(u8 slot)
{
    if (GLB_DATA->unk1880[GLB_DATA->unkB90[GLB_DATA->unkB89[slot]].unk0].unk76 & 4) {
        return 0;
    }
    return 1;
}
