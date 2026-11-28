#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct B3dParticle { B3dClump *clump; struct B3dParticle *next; s16 unk8; s16 unkA; s8 unkC; u8 padD[3]; B3dHAnimHierarchy *hierarchy[3]; s16 unk1C; s16 unk1E; u8 pad20[0x10]; } B3dParticle;
extern B3dParticle *D_00285E84;
/* code */
/* Destroys a particle's hierarchies and clump and unlinks it from the active particle list. */
s32 B3D_DelParticle(s32 handle)
{
    B3dParticle *particle;
    B3dParticle *prev;
    B3dHAnimHierarchy *hierarchy;
    s32 i;

    if (handle >= D_00443114 && handle < 0) {
        func_00121FE8("B3D_DelParticle::handle error %d\n", handle);
        return 0;
    }
    particle = &((B3dParticle *)D_004430E4)[handle];
    if (particle->clump == NULL) {
        func_00121FE8("B3D_DelParticle::particleData[%d].clump == NULL \n", handle);
        return 0;
    }
    hierarchy = func_0011BF18(particle->clump);
    if (hierarchy != NULL) {
        RpHAnimHierarchyDetach(hierarchy);
    }
    for (i = 0; i < 3; i++) {
        if (particle->hierarchy[i] != NULL) {
            RpHAnimHierarchyDestroy(particle->hierarchy[i]);
            particle->hierarchy[i] = NULL;
        }
    }
    if (particle == D_00285E84) {
        D_00285E84 = particle->next;
    } else {
        prev = D_00285E84;
        while (prev != NULL) {
            if (prev->next == particle) {
                prev->next = particle->next;
                break;
            }
            prev = prev->next;
        }
    }
    if (RpClumpDestroy(particle->clump) == 1) {
        particle->clump = NULL;
    } else {
        func_00121FE8("B3D_DelParticle::RpClumpDestroy error %d \n", handle);
        return -1;
    }
    return 1;
}
