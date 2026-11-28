#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern Task *D_005950B4;
typedef struct SesMainWork { u8 unk0; u8 unk1; u8 step; u8 unk3; u8 unk4; u8 unk5; u8 unk6; u8 pad7[3]; u8 unkA; } SesMainWork;
typedef struct SesCursor { u8 unk0; u8 unk1; u8 pad2[4]; u16 prim; u8 partMask; u8 pad9[0xE3]; } SesCursor;
typedef struct SesCursorPart { s16 unk0; s16 primOfs; s32 unk4; } SesCursorPart;
extern SesCursor D_005DD9F0[11];
extern SesCursorPart D_00595310[5];
/* code */
/* Unlinks the 2D prims of every shown battle cursor (frame and parts) and marks the cursors free. */
void SES_CursorErase(void)
{
    SesMainWork *work = (SesMainWork *)D_005950B4->state;
    SesCursor *cursor = D_005DD9F0;
    SesCursorPart *part;
    u8 i;
    s32 j;
    u8 freeMark = 0xFF;

    for (i = 0; i < 11; i++, cursor++) {
        if (cursor->unk1 != freeMark) {
            for (j = 0; j < 4; j++) {
                if (j == 3 && cursor->unk1 < 6) {
                    break;
                }
                B3D_UnLink2DDrawPrim(cursor->prim + j);
            }
            if (cursor->unk1 >= 6) {
                part = D_00595310;
                for (j = 0; j < 5; j++, part++) {
                    if ((cursor->partMask >> j) & 1) {
                        B3D_UnLink2DDrawPrim(cursor->prim + 4 + part->primOfs);
                    }
                }
            }
            cursor->partMask = 0;
            cursor->unk1 = 0xFF;
        }
    }
    work->unk4 = 0;
}
