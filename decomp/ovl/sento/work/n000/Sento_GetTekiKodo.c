#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s8 teki[5];
/* code */
/* Returns the action chosen for enemy slot no (hangs on a bad slot). */
s8 Sento_GetTekiKodo(u8 no)
{
    if (no >= 5) {
        for (;;) {
        }
    }
    return teki[no];
}
