#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SesModelEntry { s32 modelID; u8 pad4[0x124]; } SesModelEntry;
extern SesModelEntry D_005DF058[11];
/* code */
/* Returns the B3D model handle of battle model slot `slot`. */
s32 SES_GetModelID(u8 slot)
{
    return D_005DF058[slot].modelID;
}
