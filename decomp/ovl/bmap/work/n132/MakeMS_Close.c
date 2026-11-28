#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct MakeMsWork { u16 stat; u16 unitNo; u8 readId; s8 cloned; u8 unk6; u8 unk7; u16 unk8[3][16]; u8 unk68[16]; s8 unk78[16]; u16 unk88[3][16]; u8 unkE8[16]; s16 unkF8[16]; s8 unk118[16]; } MakeMsWork;
extern Task *D_0059AB9C;
/* code */
/* Asks the MS model build task to close. */
s32 MakeMS_Close(void)
{
    ((MakeMsWork *)D_0059AB9C->state)->stat = 2;
    return 1;
}
