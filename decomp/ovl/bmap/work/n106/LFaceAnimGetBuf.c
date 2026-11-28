#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct LFaceAnimJoint { B3dQuat rotFrom; B3dQuat rotTo; B3dV3d posFrom; B3dV3d posTo; f32 duration; f32 time; u32 flags; } LFaceAnimJoint;
typedef struct LFaceAnimBuf { s32 handle; s32 state; LFaceAnimJoint joint[21]; } LFaceAnimBuf;
extern LFaceAnimBuf D_00649658[32];
/* code */
/* Returns face animation buffer number no. */
LFaceAnimBuf *LFaceAnimGetBuf(s32 no)
{
    return &D_00649658[no];
}
