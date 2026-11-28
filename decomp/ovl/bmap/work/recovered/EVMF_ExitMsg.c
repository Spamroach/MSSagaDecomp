#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern u8 D_00649578[];
extern void MSF_RemoveForm(void *form);
extern void MSF_Exit(void);
/* code */
s32 EVMF_ExitMsg(void)
{
    MSF_RemoveForm(D_00649578);
    MSF_Exit();
    return 1;
}
