#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SntanalysewWork { u8 state; u8 zeneiNum; u8 koeiNum; u8 pad3; s32 unk4; s16 unk8; s16 unkA; s32 unkC; s32 unk10; s32 unk14; u32 lastVsync; } SntanalysewWork;
extern Task *D_00601700;
extern WincmnTexRect D_005C69E0[];
extern WincmnLinkF4 D_005C6A00[];
extern WincmnLinkFT4 D_005C6D18[];
extern u8 D_005C6D58[];
/* code */
/* Creates the 2D prims of the all-units window: one 24-part panel sized for the front-line units, then one for the rear units. */
void func_00578AD8(void)
{
    SntanalysewWork *work;
    s32 oldCamera;
    s32 id;
    s32 i;
    s32 typeNo;
    s32 ft4Count;
    s32 f4Count;
    WincmnLinkFT4 *ft4;

    id = 0x267;
    typeNo = 0;
    f4Count = 0;
    ft4Count = 0;
    oldCamera = win_camH;
    work = (SntanalysewWork *)D_00601700->state;
    win_camH = work->unk14;
    for (i = 0; i < 24; i++) {
        switch (D_005C6D58[typeNo]) {
        case 0:
            WINCMN_drawLinkF4(&D_005C6A00[f4Count++], id, -0xF8, -(work->zeneiNum * 42 + 18) / 2);
            break;
        case 2:
            ft4 = &D_005C6D18[ft4Count++];
            WINCMN_drawLinkFT4(&D_005C69E0[ft4->unk4], ft4, id, -0xF8, -(work->zeneiNum * 42 + 18) / 2);
            break;
        }
        typeNo++;
        id++;
    }
    for (i = 0; i < 24; i++) {
        switch (D_005C6D58[typeNo]) {
        case 0:
            WINCMN_drawLinkF4(&D_005C6A00[f4Count++], id, -0xF8, -(work->koeiNum * 42 + 18) / 2);
            break;
        case 2:
            ft4 = &D_005C6D18[ft4Count++];
            WINCMN_drawLinkFT4(&D_005C69E0[ft4->unk4], ft4, id, -0xF8, -(work->koeiNum * 42 + 18) / 2);
            break;
        }
        typeNo++;
        id++;
    }
    win_camH = oldCamera;
}
