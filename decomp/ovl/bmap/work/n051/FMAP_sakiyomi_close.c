#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern s32 FMAP_DISC_ReadCancelIsEnd(void);
/* code */
/* Stops the preload task: deletes it now if no cancelled read is pending, else asks it to finish. */
void FMAP_sakiyomi_close(void)
{
    u8 *state;

    state = ((Task *)FMAP_glb_task_saki_info)->state;
    func_00534BE0();
    if (FMAP_DISC_ReadCancelIsEnd()) {
        *state = 0xFF;
        SYS_DelTask((Task *)FMAP_glb_task_saki_info);
        FMAP_glb_task_saki_info = 0;
    } else {
        *state = 0xFE;
    }
}
