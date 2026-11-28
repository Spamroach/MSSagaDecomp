#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
extern Task *D_006C6C34;
/* code */
/* Returns the state byte of the task in D_006C6C34 (0 when that task does not exist). */
u8 func_006A3598(void)
{
    if (D_006C6C34 == NULL) {
        return 0;
    }
    return D_006C6C34->state[0];
}
