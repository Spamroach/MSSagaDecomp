#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SefModel { u8 state; u8 pad1[2]; u8 flags; u8 callback; u8 pad5[0x15B]; s32 handle; s32 txd; s32 anim; } SefModel;
typedef struct SefCallback { u8 used; u8 slot; u8 pad2[0x12]; } SefCallback;
typedef struct SefRec5F01F0 { u8 unk0; u8 pad1[3]; u16 unk4; u8 pad6[0xE]; } SefRec5F01F0;
typedef struct SefRec5F02D0 { u8 unk0; u8 pad1[0x2F]; } SefRec5F02D0;
extern u16 D_005ED178[100];
extern u8 D_005ED240;
extern SefCallback D_005ED248[30];
extern SefRec5F01F0 D_005F01F0[11];
extern SefRec5F02D0 D_005F02D0[44];
extern SefModel D_005F1090[100];
extern u32 D_005F9EC0[4];
extern u32 D_005F9ED0[4];
extern u32 D_005F9EE0[4];
extern u32 D_005F9EF0[4];
extern u32 D_005F9F00[4];
extern u8 D_005F9F18[0x1518];
extern u8 D_005FB430[0x1068];
extern u8 D_005FC498[0x960];
extern u8 D_005FCDF8[0x640];
extern u8 D_005FD438[0x1068];
extern u8 D_005FE4A0[0xFA0];
extern u8 D_005FF440[0xBB8];
extern u8 D_005FFFF8[0x578];
extern u8 D_00600570[0x1068];
/* code */
/* Clears all battle effect slots, model tables, resource pools and in-use bitmaps. */
void SEF_Init(void)
{
    s32 i;

    D_005ED240 = 0;
    for (i = 0; i < 100; i++) {
        D_005ED178[i] = 0xFFFF;
    }
    memset(D_005F9F18, 0, 0x1518);
    memset(D_005FB430, 0, 0x1068);
    memset(D_005FC498, 0, 0x960);
    memset(D_005FCDF8, 0, 0x640);
    memset(D_005FD438, 0, 0x1068);
    memset(D_005FE4A0, 0, 0xFA0);
    memset(D_005FF440, 0, 0xBB8);
    memset(D_005FFFF8, 0, 0x578);
    memset(D_00600570, 0, 0x1068);
    for (i = 0; i < 11; i++) {
        D_005F01F0[i].unk0 = 0;
        D_005F01F0[i].unk4 = 0xFFFF;
    }
    for (i = 0; i < 44; i++) {
        D_005F02D0[i].unk0 = 0;
    }
    for (i = 0; i < 100; i++) {
        D_005F1090[i].state = 0;
    }
    for (i = 0; i < 4; i++) {
        D_005F9EC0[i] = 0;
        D_005F9ED0[i] = 0;
        D_005F9EE0[i] = 0;
        D_005F9EF0[i] = 0;
        D_005F9F00[i] = 0;
    }
    for (i = 0; i < 30; i++) {
        D_005ED248[i].used = 0;
    }
}
