#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */
extern char *strcpy(char *dst, const char *src);
extern Task *D_0064FAB8;
typedef struct InputNameWork { u8 state; u8 suspend; u8 tab; u8 mode; u8 name[0x12]; s16 unk16; s16 cursorAnim; s16 cursor; s16 col; s16 row; s32 titleMsg; s32 readId; s32 texture[2]; s32 result; s32 primBase; s32 unk38; s32 unk3C; } InputNameWork;
/* code */
/* Copies the entered name to the caller's buffer. */
void INPUTNAME_GetName(char *dst)
{
    InputNameWork *work = (InputNameWork *)D_0064FAB8->state;

    strcpy(dst, (char *)work->name);
}
