#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern void EVMF_SetInsVal(void);
/* code */
/* Removes the fade task and its resources. */
void EVMF_SetInsWord(void)
{
    EVMF_SetInsVal();
}
