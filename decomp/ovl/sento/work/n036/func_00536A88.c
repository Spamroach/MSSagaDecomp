#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef void (*SesModelCallback)(void);
typedef struct SesModelEntry { s32 modelID; u8 pad4[0x124]; } SesModelEntry;
extern SesModelCallback D_005DE418[][20];
extern SesModelEntry D_005DF058[11];
/* code */
/* Calls every registered callback of the battle model slot whose model ID is `modelID`. */
void func_00536A88(s32 modelID)
{
    s32 slot;
    s32 i;

    for (slot = 0; slot < 11; slot++) {
        if (D_005DF058[slot].modelID == modelID) {
            for (i = 0; i < 20; i++) {
                if (D_005DE418[slot][i] != 0) {
                    ((void (*)(s32, u8))D_005DE418[slot][i])(modelID, i);
                }
            }
        }
    }
}
