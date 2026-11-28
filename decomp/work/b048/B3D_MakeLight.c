#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct B3dLightEntry { B3dLight *light; struct B3dLightEntry *next; s8 unk8; u8 unk9; s16 unkA; f32 unkC; u8 pad10[4]; B3dMatrix *matrix; u8 r; u8 g; u8 b; u8 a; s32 unk1C; u8 pad20[0x20]; } B3dLightEntry;
extern B3dLightEntry *D_00285E7C;
extern B3dLight *RpLightCreate(s32 type);
extern B3dFrame *RwFrameCreate(void);
extern void *_rwObjectHasFrameSetFrame(void *object, B3dFrame *frame);
/* code */
/* Creates a light of the given kind (0 ambient, 1 directional, 2 point, 3 spot) in a slot and links it into the light list. */
s32 B3D_MakeLight(s32 kind, s32 handle)
{
    B3dLightEntry *light = NULL;
    B3dFrame *frame;
    s32 i;

    if (handle >= D_00443108) {
        func_00121FE8("B3D_MakeLight::handle error...\n");
        return 0;
    }
    if (handle < 0) {
        for (i = 0; i < D_00443108; i++) {
            light = &((B3dLightEntry *)D_004430D8)[i];
            if (light->light == NULL) {
                handle = i;
                break;
            }
        }
    } else {
        light = &((B3dLightEntry *)D_004430D8)[handle];
    }
    if (light == NULL || light->light != NULL) {
        func_00121FE8("B3D_MakeLight::handle error...\n");
        return 0;
    }
    if (kind == 1) {
        light->light = RpLightCreate(1);
    } else if (kind == 2) {
        light->light = RpLightCreate(0x80);
    } else if (kind == 3) {
        light->light = RpLightCreate(0x81);
    } else if (kind == 0) {
        light->light = RpLightCreate(2);
    }
    if (light->light == NULL) {
        func_00121FE8("B3D_MakeLight::object create error...\n");
        return 0;
    }
    if (kind >= 1 && kind <= 3) {
        frame = RwFrameCreate();
        _rwObjectHasFrameSetFrame(light->light, frame);
        light->matrix = &frame->modelling;
    } else {
        light->matrix = NULL;
    }
    light->unk8 = -1;
    light->unkA = 0;
    light->r = 0xFF;
    light->g = 0xFF;
    light->b = 0xFF;
    light->a = 0xFF;
    light->unk1C = 0;
    if (handle == 0) {
        light->next = D_00285E7C;
        D_00285E7C = light;
    } else {
        for (i = handle - 1; i >= 0; i--) {
            if (((B3dLightEntry *)D_004430D8)[i].light != NULL) {
                light->next = ((B3dLightEntry *)D_004430D8)[i].next;
                ((B3dLightEntry *)D_004430D8)[i].next = light;
                break;
            }
        }
        if (i < 0) {
            light->next = D_00285E7C;
            D_00285E7C = light;
        }
    }
    return handle;
}
