#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern B3dAlignedMatrix *func_00562BD0(B3dHAnimHierarchy *hierarchy, s32 nodeID);
/* code */
/* Returns the matrix of the hierarchy node with the given node ID (pMatrixArray sits at +8). */
B3dAlignedMatrix *func_00562BD0(B3dHAnimHierarchy *hierarchy, s32 nodeID)
{
    s32 index = RpHAnimIDGetIndex(hierarchy, nodeID);

    return *(B3dAlignedMatrix **)hierarchy->pad8 + index;
}
