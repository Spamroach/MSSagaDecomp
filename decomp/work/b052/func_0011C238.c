#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct B3dHAnimNodeInfo { s32 nodeID; s32 nodeIndex; s32 flags; void *frame; } B3dHAnimNodeInfo;
typedef struct B3dHAnimNodeTable { s32 flags; s32 numNodes; void *matrixArray; void *matrixArrayUnaligned; B3dHAnimNodeInfo *nodeInfo; } B3dHAnimNodeTable;
extern s32 RpHAnimIDGetIndex(void *hierarchy, s32 nodeID);
extern void *func_0011C238(void *hierarchy, s32 nodeID);
/* code */
/* Returns the frame of the HAnim hierarchy node with the given ID (NULL if absent). */
void *func_0011C238(void *hierarchy, s32 nodeID)
{
    void *frame;
    s32 index;

    frame = NULL;
    if (hierarchy != NULL) {
        index = RpHAnimIDGetIndex(hierarchy, nodeID);
        if (index >= 0) {
            frame = ((B3dHAnimNodeTable *)hierarchy)->nodeInfo[index].frame;
        }
    }
    return frame;
}
