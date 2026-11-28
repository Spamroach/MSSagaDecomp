#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern s32 openMsModel2(s16 id, s16 msNo, s16 scene, s16 flags);
/* code */
/* Opens an MS model slot in the scene of the given camera with the default setting. */
s32 openMsModel(s16 id, s16 msNo, s16 camera)
{
    return openMsModel2(id, msNo, ((B3dCamera *)B3D_GetCamera(camera))->unk11, 0x27);
}
