#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern Task *D_005950B4;
typedef struct SesMainWork { u8 unk0; u8 unk1; u8 step; u8 unk3; u8 unk4; u8 unk5; u8 unk6; u8 pad7[3]; u8 unkA; } SesMainWork;
/* code */
/* Returns the current action state of the battle-scene main task. */
u8 SES_ActionStatGet(void)
{
    return ((SesMainWork *)D_005950B4->state)->unkA;
}
