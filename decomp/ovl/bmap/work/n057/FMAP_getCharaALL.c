#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern void func_00537A60(s16 *chara, s16 *all);
/* code */
/* Collects the ids of all characters on the current map into `list` (ended by -1). */
void FMAP_getCharaALL(s16 *list)
{
    func_00537A60(list, NULL);
}
