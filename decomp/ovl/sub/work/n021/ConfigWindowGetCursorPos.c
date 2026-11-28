#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct ConfigWindowWork { s8 unk0; s8 cursor; u8 pad2[0x12]; u8 unk14; u8 pad15[4]; u8 unk19; u8 unk1A; u8 unk1B; s32 mode; s32 unk20; s32 unk24; } ConfigWindowWork;
extern s32 D_006A6C84;
extern Task *D_006C3A04;
/* code */
/* Returns the config window's current cursor row. */
s32 ConfigWindowGetCursorPos(void)
{
    return ((ConfigWindowWork *)D_006C3A04->state)->cursor;
}
