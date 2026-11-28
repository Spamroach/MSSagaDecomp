#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern u8 D_0058EBE8[];
extern u8 D_0058EBF8[];
/* code */
/* Maps an MS number to its light-model id and shows the light model of slot no when id or mode changed. */
void FMAP_LDMS_LightModelDisp(s16 no, s16 msNo, s16 disp, s16 mode)
{
    s16 lightNo;

    if ((u16)(msNo - 0x44C) < 6) {
        lightNo = msNo - 0x44C;
    } else if ((u16)(msNo - 0x446) < 6) {
        lightNo = msNo - 0x446;
    } else if (msNo >= 0x401 && msNo < 0x40C) {
        lightNo = msNo - 0x3FB;
    } else if (msNo >= 0x40C && msNo < 0x417) {
        lightNo = msNo - 0x406;
    } else if (msNo >= 0x41A && msNo < 0x447) {
        lightNo = msNo - 0x400;
    } else if (msNo >= 0x2EE && msNo < 0x3FD) {
        lightNo = msNo - 0x2A7;
    }
    if (D_0058EBE8[no] != lightNo || D_0058EBF8[no] != mode) {
        LDMS_LightModelDisp(no, lightNo, disp, mode);
        D_0058EBF8[no] = mode;
    }
}
