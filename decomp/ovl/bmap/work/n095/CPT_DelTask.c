#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern Task *D_0063E248;
extern s32 D_005967C0[8];
extern s32 D_005967E0[8];
/* code */
/* Deletes the cockpit task with the scene spaces, lights and cameras of its five model slots. */
void CPT_DelTask(void)
{
    s32 i;
    s32 j;

    for (i = 0; i < 5; i++) {
        B3D_DelScene(i + 8);
        for (j = 0; j < 2; j++) {
            B3D_DelLight(i * 2 + 6 + j);
        }
    }
    for (i = 0; i < 8; i++) {
        B3D_DelCamera(D_005967C0[i]);
        if (D_005967E0[i] != -1) {
            B3D_DelCamera(D_005967E0[i]);
        }
    }
    SYS_DelTask(D_0063E248);
}
