#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern Task *D_005950B4;
typedef struct SesMainWork { u8 unk0; u8 unk1; u8 step; u8 unk3; u8 unk4; u8 unk5; u8 unk6; u8 pad7[3]; u8 unkA; } SesMainWork;
/* code */
/* Removes the blur effect and tells the battle-scene main task to finish. */
void SES_MainTaskEnd(void)
{
    SesMainWork *work = (SesMainWork *)D_005950B4->state;

    SWEF_BlurRemove();
    work->unk1 = 3;
}
