#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct SndRpcClient { u8 pad0[0x24]; s32 serve; u8 pad28[0x18]; s32 unk40; u8 pad44[0x3C]; s32 serverId; } SndRpcClient;
typedef struct SndCslBuffCtx { s32 sema; void *buff; } SndCslBuffCtx;
typedef struct SndCslBuffGrp { s32 buffNum; SndCslBuffCtx *buffCtx; } SndCslBuffGrp;
typedef struct SndCslCtx { s32 buffGrpNum; SndCslBuffGrp *buffGrp; void *conf; void *callBack; char **extmod; } SndCslCtx;
typedef struct SndSeMsgBuf { s32 unk0; s32 unk4; u8 data[0xF4]; s32 unkFC; } SndSeMsgBuf;
extern void sceSifInitRpc(u32 mode);
extern s32 sceSifBindRpc(void *cd, u32 request, u32 mode);
extern void sceSdRemoteInit(void);
extern s32 sceMSIn_Init(void *ctx);
extern SndCslBuffGrp D_00442DE8[2];
extern SndCslBuffCtx D_00442DF8[1];
/* code */
/* Initializes the sound system: binds the IOP sound RPC server, sets up the SPU2 volumes, the CSL context of
 * the MIDI stream input (sceMSIn) and the SE slots, and resets the driver state. `mode` (0 or 1) selects the
 * output mode.
 * Matching notes: sceSifInitRpc must be declared void (as in the SDK; with an s32 result $v0 counts as set by
 * the call and the two address registers after it swap). sceMSIn_Init takes the context only. The reply word
 * is stored inside the reply loops. The "slot = wait" in the delay loop is a real (dead) assignment of the
 * original: without a use of the counter the compiler turns the loop into a count-down. */
s32 SND_Init(u32 mode)
{
    s32 i;
    s32 wait;
    s32 slot;

    if (mode >= 2) {
        return -1;
    }
    D_0044308C = mode;
    sceSifInitRpc(0);
    D_00442FC0.serverId = 0x7073;
    for (;;) {
        if (sceSifBindRpc(&D_00442FC0, D_00442FC0.serverId, 0) < 0) {
            return -1;
        }
        if (D_00442FC0.serve != 0) {
            break;
        }
        for (wait = 0; wait < 1000; wait++) {
            slot = wait;
        }
    }
    sceSdRemoteInit();
    sceSdRemote(1, 0x8000, 0);
    for (i = 0; i < 2; i++) {
        if (i != mode) {
            sceSdRemote(1, 0x8010, i | 0x980, 0x3FFF);
            sceSdRemote(1, 0x8010, i | 0xA80, 0x3FFF);
        } else {
            sceSdRemote(1, 0x8010, i | 0x980, 0x3FFF);
            sceSdRemote(1, 0x8010, i | 0xA80, 0x3FFF);
        }
    }
    sceSdRemote(1, 0x8010, 0xD81, 0x7FFF);
    sceSdRemote(1, 0x8010, 0xE81, 0x7FFF);
    for (;;) {
        SND_ExecRPC(&D_00442FC0, 0x80000000, 0);
        if (D_00442FC0.unk40 != 0) {
            D_00443088 = D_00442FC0.unk40;
            break;
        }
    }
    ((SndCslCtx *)D_00442DD0)->extmod = 0;
    ((SndCslCtx *)D_00442DD0)->callBack = 0;
    ((SndCslCtx *)D_00442DD0)->conf = 0;
    ((SndCslCtx *)D_00442DD0)->buffGrpNum = 2;
    ((SndCslCtx *)D_00442DD0)->buffGrp = D_00442DE8;
    D_00442DE8[0].buffNum = 0;
    D_00442DE8[0].buffCtx = 0;
    D_00442DE8[1].buffNum = 1;
    D_00442DE8[1].buffCtx = D_00442DF8;
    D_00442DF8[0].sema = 0;
    D_00442DF8[0].buff = &D_00442E00;
    D_00442E00.unk0 = 0xF4;
    D_00442E00.unk4 = 0;
    D_00442E00.unkFC = 1;
    if (sceMSIn_Init(D_00442DD0) != 0) {
        return -1;
    }
    if (sceMSIn_PutMsg(D_00442DD0, 0, (u8)(mode | 0xC0)) != 0) {
        return -1;
    }
    for (i = 0; i < 1; i++) {
        D_00442DC8[i] = 0;
    }
    for (slot = 0; slot < 12; slot++) {
        D_00442F00[slot].seNo = -1;
        D_00442F00[slot].key = 0xFF;
        D_00442F00[slot].volume = 0;
        D_00442F00[slot].state = 0;
    }
    D_00443094 = 0;
    for (;;) {
        SND_ExecRPC(&D_00442FC0, 0x8000000E, 0);
        if (D_00442FC0.unk40 != 0) {
            D_00443088 = D_00442FC0.unk40;
            break;
        }
    }
    D_00443080 = 0;
    D_00443084 = 0;
    D_00443090 = 0;
    while (SND_ExecRPC(&D_00442FC0, 0xA, 0x2018) < 0) {
    }
    while (SND_ExecRPC(&D_00442FC0, 6, 0x300) < 0) {
    }
    SND_SetEffect(0);
    return 0;
}
