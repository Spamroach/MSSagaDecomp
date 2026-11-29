#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s32 func_00570DA0(u16 msNo);
/* code */
/* Returns the follow-up camera of the first enemy on the field that has an opening camera (-1 when none has). */
s16 func_00571128(void)
{
    s32 i;
    s32 opCamera;

    for (i = 0; i < 5; i++) {
        if (GLB_DATA->unk12F60[i].unk0 != 0xFFFF) {
            opCamera = func_00570DA0(GLB_DATA->unk12FB0[GLB_DATA->unk12F60[i].unk0].unk2);
            if (opCamera != -1) {
                return D_005A29C0[opCamera].nextCamera;
            }
        }
    }
    return -1;
}
