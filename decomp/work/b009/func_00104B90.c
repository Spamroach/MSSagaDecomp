#include "common.h"
#include "game_decls.h"
/* decls */
extern s32 B3D_CreateCamera(s32 camera);
typedef struct B3dCamera { s32 unk0; u8 pad4[0x1C]; s16 unk20; } B3dCamera;
/* code */
/* Creates camera 0x17 (used by the screen fade windows) if it does not exist yet. */
void func_00104B90(void)
{
    if (*(s32 *)B3D_GetCamera(0x17) == 0) {
        B3D_CreateCamera(0x17);
        ((B3dCamera *)B3D_GetCamera(0x17))->unk20 = 3;
    }
}
