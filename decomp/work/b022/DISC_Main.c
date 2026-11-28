#include "common.h"
#include "game_decls.h"
/* decls */
extern void func_0010B280(void);
extern void func_0010C3D8(void);
extern void func_0010C658(void);
extern void func_0010B430(void);
extern void func_0010B8B8(void);
extern s32 func_0010BAE8(void);
extern void func_0010C0A0(void);
extern s8 D_003D7942;
/* code */
/* Per-frame disc system update: runs the read, stream and sound sub-updates. */
void DISC_Main(void)
{
    func_0010B280();
    func_0010C3D8();
    func_0010C658();
    func_0010B430();
    func_0010B8B8();
    func_0010BAE8();
    if (D_003D7942 != 0) {
        func_0010C0A0();
    }
}
