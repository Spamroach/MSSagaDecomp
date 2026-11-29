#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */

/* code */
/* Tests attribute bits of a form (taken from its first element). */
s32 MSM_AttrForm(MsfForm *form, u32 attr)
{
    return (form->elems->flags & attr) != 0;
}
