#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */
extern Task *D_0064FAB8;
extern s32 D_00590D58[2];
typedef struct InputNameWork { u8 state; u8 suspend; u8 tab; u8 mode; u8 name[0x12]; s16 unk16; s16 cursorAnim; s16 cursor; s16 col; s16 row; s32 titleMsg; s32 readId; s32 texture[2]; s32 result; s32 primBase; s32 unk38; s32 unk3C; } InputNameWork;
extern char *strcpy(char *dst, const char *src);
extern void func_00568670(Task *task);
typedef struct InputNameCharaRec { u8 name[0x52]; u16 nameMsg; u8 pad54[0x28]; } InputNameCharaRec;
typedef struct InputNameMsRec { u8 name[0x20]; u16 nameMsg; u8 pad22[0x26]; } InputNameMsRec;
typedef struct InputNameGlbData { u8 pad0[0xBD8]; InputNameMsRec ms[62]; u8 pad1D48[0x60]; InputNameCharaRec chara[1]; } InputNameGlbData;
#define INPUTNAME_GLB ((InputNameGlbData *)0x01FDD000)
/* code */
/* Starts the name input task: mode 0 names the hero, otherwise a character (id >= 0) or mobile suit (id < 0). */
void INPUTNAME_Open(s32 mode, s32 id)
{
    InputNameWork *work;
    s32 i;
    u16 nameMsg;

    D_0064FAB8 = SYS_RgstTask(func_00568670, 0x40, 0xFE);
    if (D_0064FAB8 == NULL) {
        PS2_SysError2("INPUTNAME_OPEN::RGST TASK FAILED\n");
    }
    work = (InputNameWork *)D_0064FAB8->state;
    work->result = -1;
    work->state = 0;
    work->mode = mode;
    if (mode == 0) {
        strcpy((char *)work->name, "            ");
        strcpy((char *)work->name, "Tristan");
        work->titleMsg = D_00590D58[0] + id;
    } else {
        strcpy((char *)work->name, "                ");
        i = 0;
        if (id >= 0) {
            for (; INPUTNAME_GLB->chara[id].name[i] != 0; i++) {
                work->name[i] = INPUTNAME_GLB->chara[id].name[i];
            }
        } else {
            for (; INPUTNAME_GLB->ms[-id - 1].name[i] != 0; i++) {
                work->name[i] = INPUTNAME_GLB->ms[-id - 1].name[i];
            }
        }
        if (id >= 0) {
            nameMsg = GAME_FIXED_DATA->unit[id].modelId;
        } else {
            nameMsg = GAME_FIXED_DATA->ms[~id].modelId;
        }
        work->titleMsg = D_00590D58[mode] + nameMsg;
    }
    work->texture[0] = -1;
    work->texture[1] = -1;
    work->readId = -1;
    work->suspend = 0;
    work->unk16 = 4;
    work->primBase = 0x3FB;
    work->unk3C = 3;
    work->unk38 = 0x80;
}
