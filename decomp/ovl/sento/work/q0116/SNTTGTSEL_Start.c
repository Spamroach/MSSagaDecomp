#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SnttgtselWork {
    u8 unk0;
    s8 cursor;
    u8 side;
    u8 pad3;
    s32 invalid[2][5];
    s32 koeiInvalid[3];
    u8 fixedTarget;
    u8 scope;
    u8 pad3A[6];
    s32 result;
} SnttgtselWork;
extern Task *D_0060286C;
extern u8 tekiHenkanIdx[];
extern void func_005863D0(Task *task);
/* code */
/* Starts the target selection for a weapon (0), item (1), technique (2) or charge skill (3): marks which units can be targeted and places the cursor. */
void SNTTGTSEL_Start(u8 id, s32 kind, s32 no)
{
    Task *task;
    SnttgtselWork *work;
    s32 zeneiNum;
    s32 tekiNum;
    s32 koeiNum;
    s32 i;
    s32 scope;

    task = SYS_RgstTask(func_005863D0, 0x44, 0xFC);
    work = (SnttgtselWork *)task->state;
    D_0060286C = task;
    work->unk0 = 0;
    zeneiNum = WINCMN_GetZeneiNum();
    tekiNum = WINCMN_GetTekiNum();
    koeiNum = WINCMN_GetKoeiNum();
    work->fixedTarget = 0xFF;
    for (i = 0; i < 5; i++) {
        work->invalid[0][i] = -1;
        work->invalid[1][i] = -1;
    }
    for (i = 0; i < 3; i++) {
        work->koeiInvalid[i] = -1;
    }
    switch (kind) {
    case 0:
        scope = 0;
        for (i = 0; i < tekiNum; i++) {
            work->invalid[1][i] = SentoNaibu_SelectBukiTaishoChk(id, tekiHenkanIdx[i], no);
        }
        break;
    case 1:
        scope = GLB_DATA->unkBC94[GLB_DATA->unk22FC[no].unk20].unk2;
        if (scope == 10) {
            scope = 1;
        }
        if (scope == 2) {
            work->invalid[0][id] = SentoNaibu_SelectItemTaishoChk(id, no);
        }
        if (scope == 3 || scope == 4 || scope == 5) {
            for (i = 0; i < zeneiNum; i++) {
                work->invalid[0][i] = SentoNaibu_SelectItemTaishoChk(i, no);
            }
            for (i = 0; i < koeiNum; i++) {
                work->koeiInvalid[i] = SentoNaibu_SelectItemTaishoChk(i + 3, no);
            }
        }
        if (scope == 0 || scope == 1 || scope == 5) {
            for (i = 0; i < tekiNum; i++) {
                work->invalid[1][i] = SentoNaibu_SelectItemTaishoChk(tekiHenkanIdx[i], no);
            }
        }
        break;
    case 3:
        if (no == 0x0F || no == 0x21 || no == 0x1D || no == 0x1F) {
            scope = 1;
            if (no == 0x0F) {
                work->fixedTarget = id;
            }
        } else if (no == 0x24 || no == 0x27 || no == 0x23) {
            scope = 4;
        } else {
            scope = GLB_DATA->unk12024[no].unk1B;
        }
        if (scope == 10) {
            scope = 1;
        }
        if (scope == 2) {
            work->invalid[0][id] = SentoNaibu_SelectChargeTaishoChk(id, id, no);
        }
        if (scope == 3 || scope == 4 || scope == 5) {
            for (i = 0; i < zeneiNum; i++) {
                work->invalid[0][i] = SentoNaibu_SelectChargeTaishoChk(id, i, no);
            }
            for (i = 0; i < koeiNum; i++) {
                work->koeiInvalid[i] = SentoNaibu_SelectChargeTaishoChk(id, i + 3, no);
            }
        }
        if (scope == 0 || scope == 1 || scope == 5) {
            for (i = 0; i < tekiNum; i++) {
                work->invalid[1][i] = SentoNaibu_SelectChargeTaishoChk(id, tekiHenkanIdx[i], no);
            }
        }
        break;
    case 2:
        scope = GLB_DATA->unk116D8[no].unk1B;
        if (scope == 10) {
            scope = 1;
        }
        if (scope == 2) {
            work->invalid[0][id] = SentoNaibu_SelectTechTaishoChk(id, id, no);
        }
        if (scope == 3 || scope == 4 || scope == 5) {
            for (i = 0; i < zeneiNum; i++) {
                work->invalid[0][i] = SentoNaibu_SelectTechTaishoChk(id, i, no);
            }
            for (i = 0; i < koeiNum; i++) {
                work->koeiInvalid[i] = SentoNaibu_SelectTechTaishoChk(id, i + 3, no);
            }
        }
        if (scope == 0 || scope == 1 || scope == 5) {
            for (i = 0; i < tekiNum; i++) {
                work->invalid[1][i] = SentoNaibu_SelectTechTaishoChk(id, tekiHenkanIdx[i], no);
            }
        }
        break;
    }
    if (scope >= 2 && scope <= 5) {
        work->side = 0;
    } else {
        work->side = 1;
    }
    work->cursor = 0;
    if (scope == 3 || scope == 0) {
        for (i = 0; i < 5 && work->invalid[work->side][work->cursor] != 0; i++) {
            work->cursor = (work->cursor + 1) % 5;
        }
    } else if (scope == 2) {
        work->cursor = id;
    }
    work->scope = scope;
    work->result = -1;
}
