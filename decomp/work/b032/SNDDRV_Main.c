#include "common.h"
#include "game_decls.h"
/* decls */
extern void func_001110A8(void);
extern void func_00111250(void);
extern void func_001112F8(void);
extern void func_00111380(void);
extern void SND_Main(void);
/* code */
/* Per-frame sound driver update: runs the driver sub-steps, then the SE/sound core. */
void SNDDRV_Main(void)
{
    func_001110A8();
    func_00111250();
    func_001112F8();
    func_00111380();
    SND_Main();
}
