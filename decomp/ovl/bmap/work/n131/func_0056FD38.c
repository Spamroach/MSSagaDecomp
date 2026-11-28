#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct GmenuWinInfo { s32 result; s32 itemNo; s32 locked; } GmenuWinInfo;
typedef struct BmapEcapShopWork { s16 done; s16 state; s16 kind; u8 pad6[2]; u16 itemNo; u16 flags; GmenuWinInfo info; u8 pad18[0x14]; s32 msgId; s32 msgBase; s32 unk34; } BmapEcapShopWork;
extern void GMENU_WinOpen(s32 kind);
extern void GMENU_WinClose(void);
extern void GMENU_WinSuspendON(void);
extern void GMENU_WinSuspendOFF(void);
extern void ECAPW_WinOpen(u16 itemNo);
extern void ECAPW_WinClose(void);
extern void ECAPW_WinSuspendON(void);
extern void ECAPW_WinSuspendOFF(void);
extern s32 func_0();
/* a second unresolved import at address 0: the original calls a different (void) import here than func_0 */
extern void func_00000000();
/* code */
/* Opens, closes, suspends or resumes the item menu and the E-CAP window of the exchange shop. */
void func_0056FD38(BmapEcapShopWork *work, s32 mode)
{
    switch (mode) {
    case 1:
        GMENU_WinOpen(work->kind);
        ECAPW_WinOpen(work->kind < 0 ? 0x37C : 0x37B);
        if (work->kind >= 0) {
            func_0(0xFFFF);
        }
        break;
    case 0:
        GMENU_WinClose();
        ECAPW_WinClose();
        if (work->kind >= 0) {
            func_00000000();
        }
        break;
    case 2:
        GMENU_WinSuspendON();
        ECAPW_WinSuspendON();
        if (work->kind >= 0) {
            func_0();
        }
        break;
    case 3:
        GMENU_WinSuspendOFF();
        ECAPW_WinSuspendOFF();
        if (work->kind >= 0) {
            func_0();
        }
        break;
    }
}
