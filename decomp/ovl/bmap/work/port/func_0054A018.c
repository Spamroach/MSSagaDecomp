#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern Task *D_00632450;
extern s32 func_0054E8A0(void);
typedef struct SlFileHead { u8 unk0; char unk1[0xE]; char unkF[0x12]; u8 unk21; u8 unk22; u8 unk23; u8 unk24; u8 pad25; s16 unk26; u8 unk28; u8 unk29; u8 unk2A; u8 unk2B; u8 unk2C; u8 unk2D; } SlFileHead;
typedef struct SlLastSaveInfo { u8 pad0[0x25AD]; u8 unk25AD; u8 unk25AE; u8 pad25AF[0x2C1]; s16 unk2870; u8 pad2872[0x4B0]; u8 unk2D22; u8 pad2D23[9]; u8 slot; u8 unk2D2D; u8 unk2D2E; u8 unk2D2F; u8 unk2D30; u8 unk2D31; u8 unk2D32; } SlLastSaveInfo;
#define SL_LAST_SAVE ((SlLastSaveInfo *)0x01FFD000)
extern u8 D_00632C71;
typedef struct SlSaveFileEntry { char path[0x40]; u16 year; u8 month; u8 day; u8 hour; u8 min; u8 sec; u8 slot; } SlSaveFileEntry;
extern SlSaveFileEntry D_00632760[16];
typedef struct SlFileListWork { s32 state; s32 unk4; s32 unk8; s32 top; s32 cursor; s32 result; s32 unk18; s32 mode; } SlFileListWork;
extern SlFileHead D_00632480[];
extern void func_0054A918(Task *task);
/* code */
/* Starts the save-file list task and puts the cursor on the newest file (or, when saving, on the file last used). */
void func_0054A018(s32 mode)
{
    SlFileListWork *work;
    s32 file;
    s32 i;

    D_00632450 = SYS_RgstTask(func_0054A918, sizeof(SlFileListWork), 0xFF);
    work = (SlFileListWork *)D_00632450->state;
    work->unk18 = 0xFF;
    work->state = 0;
    work->unk4 = 0;
    work->unk8 = 0;
    work->result = -1;
    work->mode = mode;
    if (mode == 0) {
        file = func_0054E8A0();
    } else {
        file = func_0054E8A0();
        if ((s8)SL_LAST_SAVE->slot != -1) {
            for (i = 0; i < 16; i++) {
                if (D_00632760[i].slot == (s8)SL_LAST_SAVE->slot) {
                    SlFileHead *head = &D_00632480[i];

                    if (SL_LAST_SAVE->unk2D2D == head->unk28
                        && SL_LAST_SAVE->unk2D2E == head->unk29
                        && SL_LAST_SAVE->unk2D2F == head->unk2A
                        && SL_LAST_SAVE->unk2D30 == head->unk2B
                        && SL_LAST_SAVE->unk2D31 == head->unk2C
                        && SL_LAST_SAVE->unk2D32 == head->unk2D) {
                        file = i;
                    }
                }
            }
        }
    }
    if (file >= 5) {
        work->top = file - 4;
        work->cursor = file - work->top;
        if (file + 1 < D_00632C71) {
            work->top++;
            work->cursor--;
        }
    } else {
        work->top = 0;
        work->cursor = file;
        if (file == 4 && file + 1 < D_00632C71) {
            work->top++;
            work->cursor--;
        }
    }
}
