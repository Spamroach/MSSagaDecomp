#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
typedef struct SlFileHead { u8 unk0; char unk1[0xE]; char unkF[0x12]; u8 unk21; u8 unk22; u8 pad23; u8 unk24; u8 pad25; s16 unk26; u8 unk28; u8 unk29; u8 unk2A; u8 unk2B; u8 unk2C; u8 unk2D; } SlFileHead;
extern SlFileHead D_00545100[];
/* code */
/* Marks all 16 save headers as not loaded (0xFE). */
void func_00520578(void)
{
    s32 i;

    for (i = 0; i < 16; i++) {
        D_00545100[i].unk0 = 0xFE;
    }
}
