#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct B3dBBox {
    B3dV3d sup;
    B3dV3d inf;
} B3dBBox;
extern void *RpWorldCreate(B3dBBox *boundingBox);
/* code */
/* Creates an empty scene (RpWorld) with the given bounding box in the given slot (or the first free one for a negative handle); returns the handle or -1. */
s32 B3D_MakeSceneSpace(B3dV3d *sup, B3dV3d *inf, s32 handle)
{
    B3dBBox bbox;
    s32 i;

    if (handle >= D_004430F0) {
        func_00121FE8("B3D_MakeSceneSpace::handle = %d \n", handle);
        return -1;
    }
    if (handle < 0) {
        for (i = 0; i < D_004430F0; i++) {
            if (D_004430C0[i].unk0 == NULL) {
                handle = i;
                break;
            }
        }
        if (handle < 0) {
            func_00121FE8("B3D_MakeSceneSpace::No Space sceneData\n");
            return -1;
        }
    }
    if (D_004430C0[handle].unk0 != NULL) {
        func_00121FE8("B3D_MakeSceneSpace::sceneData[%d] Used\n", handle);
        return -1;
    }
    bbox.inf.x = inf->x;
    bbox.inf.y = inf->y;
    bbox.inf.z = inf->z;
    bbox.sup.x = sup->x;
    bbox.sup.y = sup->y;
    bbox.sup.z = sup->z;
    if ((D_004430C0[handle].unk0 = RpWorldCreate(&bbox)) == NULL) {
        func_00121FE8("B3D_MakeSceneSpace::RpWorldCreate error\n");
        return -1;
    }
    return handle;
}
