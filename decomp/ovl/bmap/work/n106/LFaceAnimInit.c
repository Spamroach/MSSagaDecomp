#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct LFaceAnimJoint { B3dQuat rotFrom; B3dQuat rotTo; B3dV3d posFrom; B3dV3d posTo; f32 duration; f32 time; u32 flags; } LFaceAnimJoint;
typedef struct LFaceAnimBuf { s32 handle; s32 state; LFaceAnimJoint joint[21]; } LFaceAnimBuf;
extern LFaceAnimBuf D_00649658[32];
/* code */
/* Clears all 32 lip/face animation buffers: no model, idle, every joint's flags off. */
s32 LFaceAnimInit(void)
{
    u32 i;
    u32 j;

    for (i = 0; i < 32; i++) {
        D_00649658[i].handle = -1;
        D_00649658[i].state = 0;
        for (j = 0; j < 21; j++) {
            D_00649658[i].joint[j].flags = 0;
        }
    }
    return 1;
}
