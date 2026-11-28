#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct B3dParticle { B3dClump *clump; struct B3dParticle *next; s16 unk8; s16 unkA; s8 unkC; u8 padD[3]; B3dHAnimHierarchy *hierarchy[3]; s16 unk1C; s16 unk1E; u8 pad20[0x10]; } B3dParticle;
typedef struct B3dStreamMemory { void *start; u32 length; } B3dStreamMemory;
extern B3dParticle *D_00285E84;
extern void *RwTexDictionaryCreate(void);
extern void *RwTexDictionarySetCurrent(void *dict);
extern s32 RwTexDictionaryDestroy(void *dict);
extern void *RpClumpStreamRead(void *stream);
extern B3dAnimInterpolator *RtAnimInterpolatorSetKeyFrameCallBacks(B3dAnimInterpolator *interp, s32 keyFrameTypeID);
extern B3dHAnimHierarchy *RpHAnimHierarchyAttach(B3dHAnimHierarchy *hierarchy);
extern B3dHAnimHierarchy *RpHAnimHierarchyCreateFromHierarchy(B3dHAnimHierarchy *hierarchy, s32 flags, s32 maxKeyFrameSize);
/* code */
/* Loads a particle clump from an in-memory RenderWare stream into a particle slot, sets up its hierarchies and links it. */
s32 B3D_SetParticle(B3dChunkHeader *data, s32 texDicHandle, s32 handle)
{
    B3dParticle *particle;
    B3dParticle *prev;
    B3dHAnimHierarchy *hierarchy;
    B3dStreamMemory memory;
    void *stream;
    s32 flags;
    s32 maxKeyFrameSize;
    s32 i;

    if (handle >= D_00443114 || handle < 0) {
        func_00121FE8("B3D_SetParticle::handle = %d \n", handle);
        return -1;
    }
    particle = &((B3dParticle *)D_004430E4)[handle];
    if (particle->clump != NULL) {
        func_00121FE8("B3D_SetParticle:: particleData[%d] Used \n", handle);
        return -1;
    }
    if (texDicHandle < 0) {
        RwTexDictionarySetCurrent(RwTexDictionaryCreate());
    } else if (texDicHandle >= D_00443104) {
        func_00121FE8("B3D_SetParticle::texdicHn invalid. [%d]\n", handle);
    } else if (D_004430D4[texDicHandle].unk0 != NULL) {
        RwTexDictionarySetCurrent(D_004430D4[texDicHandle].unk0);
    } else {
        func_00121FE8("B3D_SetParticle::texdicHn invalid. [%d]\n", handle);
    }
    memory.start = data;
    memory.length = data->length + sizeof(B3dChunkHeader);
    stream = RwStreamOpen(3, 1, &memory);
    if (stream == NULL) {
        func_00121FE8("B3D_ParticleStreamIn::RwStreamOpen error \n");
        return -1;
    }
    if (RwStreamFindChunk(stream, 0x10, NULL, NULL) == 0) {
        func_00121FE8("B3D_ParticleStreamIn::RwStreamFindChunk error\n");
        return -1;
    }
    particle->clump = RpClumpStreamRead(stream);
    RwStreamClose(stream, &memory);
    if (particle->clump == NULL) {
        func_00121FE8("B3D_ParticleStreamIn::RpClumpStreamRead error\n");
        return -1;
    }
    hierarchy = func_0011BF18(particle->clump);
    particle->hierarchy[0] = hierarchy;
    if (hierarchy != NULL) {
        flags = hierarchy->flags | 0x3000;
        hierarchy->flags = flags;
        RtAnimInterpolatorSetKeyFrameCallBacks(particle->hierarchy[0]->interpolator, 1);
        RpHAnimHierarchyAttach(particle->hierarchy[0]);
        maxKeyFrameSize = particle->hierarchy[0]->interpolator->unk20;
        particle->hierarchy[1] = RpHAnimHierarchyCreateFromHierarchy(particle->hierarchy[0], flags, maxKeyFrameSize);
        if (particle->hierarchy[1] != NULL) {
            RtAnimInterpolatorSetKeyFrameCallBacks(particle->hierarchy[1]->interpolator, 1);
        } else {
            func_00121FE8("B3D_ParticleStreamIn::pp->hierarchy[1] == NULL\n");
        }
        particle->hierarchy[2] = RpHAnimHierarchyCreateFromHierarchy(particle->hierarchy[0], flags, maxKeyFrameSize);
        if (particle->hierarchy[2] != NULL) {
            RtAnimInterpolatorSetKeyFrameCallBacks(particle->hierarchy[2]->interpolator, 1);
        } else {
            func_00121FE8("B3D_ParticleStreamIn::pp->hierarchy[2] == NULL\n");
        }
    }
    RpClumpForAllAtomics(particle->clump, func_0011C020, NULL);
    RpClumpForAllAtomics(particle->clump, func_0011BFE8, NULL);
    if (handle != 0) {
        for (i = handle - 1; ; i--) {
            if (i < 0) {
                goto first;
            }
            prev = B3D_GetParticle(i);
            if (prev->clump != NULL) {
                break;
            }
        }
        particle->next = prev->next;
        prev->next = particle;
        goto linked;
    }
first:
    particle->next = D_00285E84;
    D_00285E84 = particle;
linked:
    particle->unkA = 0;
    particle->unk1C = particle->unk1E = -1;
    if (texDicHandle < 0) {
        RwTexDictionaryDestroy(RwTexDictionaryGetCurrent());
    }
    return handle;
}
