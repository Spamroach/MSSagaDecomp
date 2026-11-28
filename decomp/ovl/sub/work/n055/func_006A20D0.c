#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct WinPadWork { s16 unk0; s16 unk2; s16 unk4; s16 unk6; s16 unk8; s16 cursor; } WinPadWork;
typedef struct ZukanListWinWork { u8 state; s8 fade; s8 unk2; s8 unk3; WinPadWork pad; s32 unk10; s32 result; s32 camera; s32 unk1C; } ZukanListWinWork;
extern ZukanEnemyEntry D_006ACD00[];
extern Task *D_006C6C30;
extern s8 D_006C6C88[];
extern void func_006A3B48(Task *task);
extern void INFOW_ChangeMessage(s32 msgNo, s32 *args);
/* code */
/* Opens the encyclopedia's enemy list window with the cursor on the given entry; marks which enemies are known. */
void func_006A20D0(s32 cursor)
{
    ZukanListWinWork *work;
    s32 i;
    s32 kind;
    s32 id;

    if (D_006C6C30 != NULL) {
        work = (ZukanListWinWork *)D_006C6C30->state;
        work->state = 1;
        work->result = -1;
    } else {
        D_006C6C30 = SYS_RgstTask(func_006A3B48, 0x20, 0xFE);
        work = (ZukanListWinWork *)D_006C6C30->state;
        for (i = 0; i < 0x10E; i++) {
            if (D_006ACD00[i].id < 0x100) {
                kind = 0x67;
                id = D_006ACD00[i].id;
            } else {
                kind = 0x68;
                id = D_006ACD00[i].id - 0x100;
            }
            if (EvtGetHairetsu(kind, id) != 0) {
                D_006C6C88[i] = 1;
            } else {
                D_006C6C88[i] = 0;
            }
        }
        work->fade = 4;
        work->result = -1;
        work->camera = 3;
        work->pad.unk0 = 0xD;
        work->pad.unk2 = 0x87;
        work->state = 0;
        work->unk3 = 0;
        work->unk2 = 0;
        work->unk1C = 0;
        if (0x87 - cursor / 2 >= 0xD) {
            if (cursor & 1) {
                work->pad.unk6 = cursor - 1;
                work->pad.cursor = 1;
                work->pad.unk4 = cursor - 1;
                work->pad.unk8 = 1;
            } else {
                work->pad.unk6 = cursor;
                work->pad.cursor = 0;
                work->pad.unk4 = cursor;
                work->pad.unk8 = 0;
            }
        } else {
            work->pad.unk6 = 0xF4;
            work->pad.cursor = cursor - 0xF4;
            work->pad.unk4 = 0xF4;
            work->pad.unk8 = cursor - 0xF4;
        }
        INFOW_ChangeMessage(0x1A, NULL);
    }
}
