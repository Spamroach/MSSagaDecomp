#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SesModelEntry { s32 modelID; u8 pad4[0x124]; } SesModelEntry;
extern SesModelEntry D_005DF058[11];
/* code */
/* Returns the battle model slot that uses model handle `modelID`, or 0xFF if none does. */
u8 SES_GetModelUser(s32 modelID)
{
    s32 i;

    for (i = 0; i < 11; i++) {
        if (D_005DF058[i].modelID == modelID) {
            return i;
        }
    }
    return 0xFF;
}
