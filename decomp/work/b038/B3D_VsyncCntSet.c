#include "common.h"
#include "game_decls.h"
/* decls */
extern void _rwDMAMinVsyncCntSet(u8 count);
/* code */
/* Sets the minimum vsync count per frame for the RenderWare DMA. */
void B3D_VsyncCntSet(u8 count)
{
    _rwDMAMinVsyncCntSet(count);
}
