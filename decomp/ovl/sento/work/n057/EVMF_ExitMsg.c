#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern u8 D_005EC3E0[];
extern void MSF_RemoveForm(void *form);
extern void MSF_Exit(void);
/* code */
/* Removes the message form and shuts the message system down. */
s32 EVMF_ExitMsg(void)
{
    MSF_RemoveForm(D_005EC3E0);
    MSF_Exit();
    return 1;
}
