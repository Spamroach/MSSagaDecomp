#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct SubMainWork { s16 unk0; s16 unk2; s16 unk4; s16 unk6; u16 unk8; u8 padA[0xA]; u16 unk14; u8 pad16[0x10]; u8 unk26; u8 pad27[0x31]; s16 unk58; u8 pad5A[2]; } SubMainWork;
extern Task *D_006A6610;
typedef struct SbmMapItem { u16 unk0; u16 unk2; u16 unk4; u8 unk6; u8 unk7; u16 unk8; s16 unkA; } SbmMapItem;
extern SbmMapItem SBMV_mapitem;
extern void SUBGAMEN_SelectTownWinClose(void);
extern void SUBGAMEN_SelectItemWinClose(void);
extern void SUBGAMEN_SelectTechWinClose(void);
extern void SUBGAMEN_BGClose(void);
extern void INFOW_Close(void);
extern void func_00680D30(SubMainWork *work);
extern void func_00682C18(SubMainWork *work);
extern s32 (*D_006A6680[])(void);
/* code */
/* Sub-screen state 1 (leaving): closes the open windows, then waits until every window reports its close animation finished and deletes the main task. */
s32 func_0067F188(SubMainWork *work)
{
    s32 busy;
    s32 i;

    switch (work->unk2) {
    case 0:
        switch (work->unk58) {
        case 0:
            break;
        case 2:
            SUBGAMEN_SelectTownWinClose();
        case 1:
            SUBGAMEN_SelectItemWinClose();
            break;
        case 4:
            SUBGAMEN_SelectTownWinClose();
        case 3:
            SUBGAMEN_SelectTechWinClose();
            break;
        }
        func_00680D30(work);
        SUBGAMEN_BGClose();
        INFOW_Close();
        func_00682C18(work);
        SBMV_mapitem.unk7 = work->unk26;
        work->unk2++;
        break;
    case 1:
        busy = 0;
        for (i = 0; D_006A6680[i] != NULL; i++) {
            if (D_006A6680[i]() == 0) {
                busy = 1;
            }
        }
        if (!busy) {
            SYS_DelTask(D_006A6610);
            D_006A6610 = NULL;
        }
        break;
    }
    return 1;
}
