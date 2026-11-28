#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct B3dRpAtomic { u8 pad0[0x18]; void *geometry; } B3dRpAtomic;
extern void *RpSkinGeometryGetSkin(void *geometry);
extern void *RpSkinAtomicSetHAnimHierarchy(void *atomic, void *hierarchy);
extern void *func_0011BFA0(void *atomic, void *data);
/* code */
/* Atomic callback: attaches the HAnim hierarchy (data) to the atomic if its geometry is skinned. */
void *func_0011BFA0(void *atomic, void *data)
{
    if (RpSkinGeometryGetSkin(((B3dRpAtomic *)atomic)->geometry) != NULL) {
        RpSkinAtomicSetHAnimHierarchy(atomic, data);
    }
    return atomic;
}
