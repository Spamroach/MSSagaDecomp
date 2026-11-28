#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */
extern Task *FMAP_glb_task_info;
/* code */
/* Clears the info window task pointer. */
void FMAP_TaskInit(void)
{
    FMAP_glb_task_info = NULL;
}
