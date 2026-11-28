#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapCustomMs { u8 used; u8 pad1[0x1F]; s16 msNo; s16 model; u8 pad24[0x2C]; s16 anim; u8 pad52[2]; s16 nextAnim; u8 pad56[6]; f32 animTime; u8 pad60[4]; f32 nextAnimTime; u8 pad68[4]; f32 animSpeed; f32 animScale; u8 pad74[0x10]; } FmapCustomMs;
extern FmapCustomMs FMAP_glb_customMsModel[6];
extern Task *FMAP_glb_task_info;
extern void FMAP_LDMS_RemoveModel(u8 no);
/* code */
/* Removes the loaded models of all custom MS slots. */
void FMAP_MsFree(void)
{
    FmapCustomMs *slot;
    s16 i;

    if (FMAP_glb_task_info != NULL) {
        slot = FMAP_glb_customMsModel;
        for (i = 0; i < 6; i++, slot++) {
            if (slot->used != 0 && slot->msNo != -1) {
                switch (LDMS_GetMSStat(slot->model)) {
                case 0:
                    break;
                case 1:
                case 2:
                case 3:
                    FMAP_LDMS_RemoveModel(slot->model);
                    break;
                }
            }
        }
    }
}
