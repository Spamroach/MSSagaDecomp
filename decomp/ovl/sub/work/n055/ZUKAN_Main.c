#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct Sub6A2358Work { u8 state; u8 unk1; s16 unk2; s16 fade; u8 pad6[2]; s32 unk8; s32 unkC; s32 unk10; u32 lastVsync; } Sub6A2358Work;
typedef struct ZukanListWinResult { s32 result; s32 index; s32 column; } ZukanListWinResult;
extern ZukanEnemyEntry D_006ACD00[];
extern Task *D_006C6C30;
extern Task *D_006C6C34;
extern s32 D_006C6C78;
extern s32 D_006C6D98;
extern u16 sys_padTrig[2];
extern void func_006A20D0(s32 cursor);
extern void func_006A2078(u32 enemyNo);
extern void func_006A2268(void);
extern u8 func_006A3598(void);
extern void func_006A35C0(void);
extern void func_006A39D0(void);
extern void func_006A40F8(void);
extern void func_006A4110(ZukanListWinResult *out);
extern s32 func_006A4148(u32 enemyNo);
extern s32 func_517EF8(s16 model);
/* code */
/* Enemy encyclopedia main: enemy list, then the enemy's data window and model viewer (L1/R1 step to the previous/next known enemy); returns 1 when left. */
s32 ZUKAN_Main(void)
{
    ZukanListWinResult win;
    s32 old;
    s32 id;
    s32 kind;

    if (D_006C6C78 == 0) {
        if (D_006C6C34 != NULL) {
            PS2_SysError2("zukan:task error 1 (ZUKAN_Start)\n");
        }
        if (D_006C6C30 != NULL) {
            PS2_SysError2("zukan:task error 2 (ZUKAN_Start)\n");
        }
        func_006A20D0(D_006C6D98);
        D_006C6C78 = 1;
    } else if (D_006C6C78 == 1) {
        func_006A4110(&win);
        if (win.result == 2) {
            func_006A39D0();
            func_006A2268();
            return 1;
        }
        if (win.result == 1) {
            func_006A40F8();
            D_006C6D98 = win.index;
            func_006A2078(win.index);
            D_006C6C78 = 2;
        }
    } else if (D_006C6C78 == 2) {
        if (func_006A3598() == 2) {
            func_006A4148(D_006C6D98);
            D_006C6C78 = 3;
        }
    } else if (D_006C6C78 == 3) {
        if (func_006A4148(D_006C6D98) != 0) {
            func_006A35C0();
            func_517EF8(2);
            D_006C6C78 = 4;
        } else {
            if (sys_padTrig[0] & 4) {
                old = D_006C6D98;
                do {
                    D_006C6D98--;
                    if (D_006C6D98 < 0) {
                        D_006C6D98 = 0x10D;
                    }
                    id = D_006ACD00[D_006C6D98].id;
                    kind = 0x67;
                    if (id >= 0x100) {
                        id -= 0x100;
                        kind = 0x68;
                    }
                } while (EvtGetHairetsu(kind, id) == 0);
                if (old != D_006C6D98) {
                    ((Sub6A2358Work *)D_006C6C34->state)->unk2 = D_006C6D98;
                    func_517EF8(2);
                    B3D_DelAnimation(0x16);
                    SNDDRV_StartSound(0xFC);
                }
            } else if (sys_padTrig[0] & 8) {
                old = D_006C6D98;
                do {
                    D_006C6D98++;
                    if (D_006C6D98 >= 0x10E) {
                        D_006C6D98 = 0;
                    }
                    id = D_006ACD00[D_006C6D98].id;
                    kind = 0x67;
                    if (id >= 0x100) {
                        id -= 0x100;
                        kind = 0x68;
                    }
                } while (EvtGetHairetsu(kind, id) == 0);
                if (old != D_006C6D98) {
                    ((Sub6A2358Work *)D_006C6C34->state)->unk2 = D_006C6D98;
                    func_517EF8(2);
                    B3D_DelAnimation(0x16);
                    SNDDRV_StartSound(0xFC);
                }
            }
        }
    } else if (D_006C6C78 == 4) {
        D_006C6C78 = 1;
        B3D_DelAnimation(0x16);
        func_006A20D0(D_006C6D98);
    }
    return 0;
}
