#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern u16 D_00587F34;
extern void func_00539610(void);
extern void func_00539CA8(void);
extern void func_00539E28(void);
extern void func_0053A1C8(void);
extern void func_0053A480(void);
extern void func_0053AE08(void);
extern void func_0053B860(void);
extern void func_0053BB38(void);
extern void func_0053BCE0(void);
extern void func_0053C738(void);
extern void func_0053C920(void);
/* code */
/* Per-frame map effects: runs the animated-model/particle effect routine that belongs to the current map. */
void FMAP_effect_task(void)
{
    switch ((s16)D_00587F34) {
    case 0:
        func_00539610();
        func_00539CA8();
        func_00539E28();
        break;
    case 0xCE ... 0xD3:
        func_0053B860();
        break;
    case 0x10F ... 0x116:
        func_0053AE08();
    case 0x160 ... 0x162:
        func_0053C738();
        break;
    case 0xA1 ... 0xA6:
    case 0xDA:
    case 0x118 ... 0x11B:
    case 0x11D ... 0x11F:
    case 0x121 ... 0x125:
    case 0x163 ... 0x165:
        func_0053C920();
        break;
    case 0xE3:
        func_0053BB38();
        break;
    case 0xF9 ... 0xFB:
    case 0xFD:
    case 0x100 ... 0x101:
        func_0053BCE0();
        break;
    default:
        func_0053A480();
        func_0053AE08();
        func_0053A1C8();
        break;
    }
}
