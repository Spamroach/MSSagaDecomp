#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct EvmfMsgTable { u8 pad0[4]; u16 count; u16 keySize; u8 data[1]; } EvmfMsgTable;
extern s32 D_00597164;
extern s16 D_00597168;
extern s16 D_0059716A;
extern s32 D_0063EE2C;
extern s16 D_0063EE38[1];
extern s32 D_0063EE3C;
extern u8 *D_0063EE40;
extern f32 EVMA_msg_speed[];
extern void func_00560D98(s32 flagOn, s32 waitKey, s32 offset, f32 speed, f32 fade);
extern void func_00560EE8(s32 code, s32 pos, s32 alt);
extern void *func_00560FD0(s32 code, EvmfMsgTable **outTable);
extern s32 MSF_MsgOn(s32 id, s32 msg);
extern s32 MSF_MsgGetStatus(s32 id);
extern s32 MSF_MsgGeBusy(s32 id);
extern void EVPF_PakStart(s32 pakNo, u8 *data, s32 arg2);
extern void EVPF_PakStop(s32 arg0);
extern void EVPF_PakPause(s32 pause);
/* code */
s32 EVMF_SetCharMsg(s32 pakNo, s32 msgNo, s32 fadeIn, s32 autoWait)
{
    s16 state = D_0063EE38[D_0063EE2C];
    s32 status;
    s32 pos;
    s32 flagOn;
    s32 waitKey;
    f32 speed;
    f32 fade;
    EvmfMsgTable *table;
    u8 *pakData;
    s32 index;

    switch (state) {
    case 0:
        if (fadeIn) {
            pos = -1;
            D_00597164 = -1;
            speed = 0.0f;
            fade = 0.05f;
            flagOn = 1;
        } else if (autoWait) {
            D_00597164 = autoWait;
            fade = 0.0f;
            speed = EVMA_msg_speed[*(u8 *)0x01FFF573];
            flagOn = 0;
            pos = -1;
        } else {
            fade = 0.0f;
            D_00597164 = 0;
            flagOn = 1;
            speed = fade;
            pos = 9;
        }
        waitKey = 0;
        if (autoWait) {
            waitKey = 1;
        }
        func_00560D98(flagOn, waitKey, 20, speed, fade);
        func_00560EE8(msgNo, pos, 0);
        MSF_MsgOn(D_0063EE2C, msgNo);
        D_0063EE3C = pakNo;
        if (pakNo >= 0 && autoWait) {
            table = NULL;
            pakData = NULL;
            func_00560FD0(msgNo, &table);
            if (table != NULL) {
                index = FSF_BSearchSJ_asm(msgNo, (u8 *)table + (table->count * table->keySize + 8), table->count);
                pakData = (u8 *)table + ((u16 *)table->data)[index];
            }
            D_0063EE40 = pakData;
            EVPF_PakStart(pakNo, pakData, -1);
            D_00597168 = 0;
            D_0059716A = 1;
            EVPF_PakPause(1);
        }
        D_0063EE38[D_0063EE2C]++;
        break;
    case 1:
        status = MSF_MsgGetStatus(D_0063EE2C);
        if (D_0063EE3C >= 0) {
            if (D_00597164 != 0 && D_0059716A != 0 && D_00597168 != 0) {
                EVPF_PakPause(0);
            }
            if (D_0063EE3C >= 0 && (u32)(status - 1) < 2) {
                if (status == 2 || (u32)(MSF_MsgGeBusy(D_0063EE2C) - 1) < 2) {
                    if (EVPF_PakQuery() == 1) {
                        EVPF_PakStop(0);
                        D_0063EE38[D_0063EE2C]++;
                    }
                }
                break;
            }
        }
        if (status == 0) {
            EVPF_PakStop(0);
            D_00597164 = -1;
            D_0063EE38[D_0063EE2C] = 0;
            return 0;
        }
        break;
    case 2:
        status = MSF_MsgGetStatus(D_0063EE2C);
        if ((u32)(status - 1) < 2) {
            if (status == state) {
                D_0063EE3C = -1;
                goto done;
            }
            if ((u32)(MSF_MsgGeBusy(D_0063EE2C) - 1) < 2) {
                break;
            }
        }
        EVPF_PakStart(D_0063EE3C, D_0063EE40, -1);
        D_0059716A = 1;
        D_00597168 = 0;
        EVPF_PakPause(0);
    done:
        D_0063EE38[D_0063EE2C]--;
        break;
    }
    return 1;
}
