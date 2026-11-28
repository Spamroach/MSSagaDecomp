#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern void SEC_SetCameraNoScene(void);
/* code */
/* Removes the fade task and its resources. */
void SEC_KyoseiEndCamera(void)
{
    SEC_SetCameraNoScene();
}
