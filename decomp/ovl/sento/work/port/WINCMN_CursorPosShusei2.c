#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */

/* code */
/* Clamps a list's scroll top and cursor after the item count changed (two items per line). */
void WINCMN_CursorPosShusei2(s32 *top, s32 *cursor, s32 lines, s32 count)
{
    s32 pos = *top + *cursor;

    if (count == lines) {
        *top = 0;
        if (count * 2 - 1 < pos) {
            *cursor = count * 2 - 1;
        }
    } else if (count * 2 < *top + lines * 2) {
        *top = (count - lines) * 2;
        if (pos - *top < lines * 2) {
            *cursor = pos - *top;
        } else {
            *cursor = lines * 2 - 1;
        }
    }
}
