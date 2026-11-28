#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct B3dLightEntry { B3dLight *light; struct B3dLightEntry *next; s8 unk8; u8 unk9; s16 unkA; f32 unkC; u8 pad10[4]; B3dMatrix *matrix; u8 r; u8 g; u8 b; u8 a; s32 unk1C; u8 pad20[0x20]; } B3dLightEntry;
extern B3dLightEntry *D_00285E7C;
extern void *_rwObjectHasFrameSetFrame(void *object, B3dFrame *frame);
extern s32 RwFrameDestroy(B3dFrame *frame);
extern s32 RpLightDestroy(B3dLight *light);
/* code */
/* Destroys a light (and its frame) and unlinks its slot from the active light list. */
s32 B3D_DelLight(s32 handle)
{
    B3dLightEntry *slot;
    B3dLightEntry *prev;
    B3dFrame *frame;

    if (handle >= D_00443108 || handle < 0 || (slot = &((B3dLightEntry *)D_004430D8)[handle])->light == NULL) {
        func_00121FE8("B3D_DelLight::handle error...\n");
        return 0;
    }
    frame = slot->light->frame;
    if (frame != NULL) {
        _rwObjectHasFrameSetFrame(slot->light, NULL);
        if (!RwFrameDestroy(frame)) {
            func_00121FE8("B3D_DelLight::RwFrameDestroy error %d \n", handle);
            return -1;
        }
    }
    if (RpLightDestroy(slot->light) != 1) {
        func_00121FE8("B3D_DelLight::RpLightDestroy error %d \n", handle);
        return -1;
    }
    slot->light = NULL;
    if (slot == D_00285E7C) {
        D_00285E7C = slot->next;
    } else {
        prev = D_00285E7C;
        while (prev != NULL) {
            if (prev->next == slot) {
                prev->next = slot->next;
                break;
            }
            prev = prev->next;
        }
    }
    return 1;
}
