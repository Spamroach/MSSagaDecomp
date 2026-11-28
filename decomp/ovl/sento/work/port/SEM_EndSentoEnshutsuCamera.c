#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern void SEC_EndCamera(void);
/* code */
/* Removes the fade task and its resources. */
void SEM_EndSentoEnshutsuCamera(void)
{
    SEC_EndCamera();
}
