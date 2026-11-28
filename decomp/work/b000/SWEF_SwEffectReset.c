#include "common.h"
#include "game_decls.h"
/* decls */
extern Task *D_0028588C;
/* code */
/* Forgets all screen-effect task handles. */
void SWEF_SwEffectReset(void)
{
    D_0028588C = NULL;
    D_00285890 = NULL;
    D_00285894 = NULL;
    D_00285898 = NULL;
    D_0028589C = NULL;
}
