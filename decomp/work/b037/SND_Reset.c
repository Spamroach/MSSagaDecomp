#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct SndSeSlot {
    s32 volume;
    s16 seNo;
    u8 unk6;
    u8 unk7;
    u8 key;
    u8 state;
    u8 panpot;
    u8 padB;
} SndSeSlot;
typedef struct SndBankInfo {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} SndBankInfo;
extern SndSeSlot D_00442F00[];
extern SndBankInfo D_00442D80[];
extern u8 D_00442DC8[];
extern s32 D_00443080;
extern s32 D_00443084;
extern s32 D_00443090;
extern void SND_StopAllSE(void);
extern void SND_SetEffect(s32 depth);
extern s32 sceSifFreeIopHeap(void *addr);
/* code */
/* Stops all sound effects, frees the IOP sound data and turns the reverb effect off. */
void SND_Reset(void)
{
    s32 i;

    SND_StopAllSE();
    for (i = 0; i < 1; i++) {
        sceSifFreeIopHeap((void *)D_00442D80[i].unk0);
        D_00442F00[i].state = 0;
        D_00442DC8[i] = 0;
    }
    D_00443084 = 0;
    D_00443080 = 0;
    D_00443090 = 0;
    SND_SetEffect(0);
}
