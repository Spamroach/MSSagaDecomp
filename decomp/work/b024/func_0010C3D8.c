#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct DiscPtHeader { u8 pad0[0x11A]; u16 fileSize[0x6591]; } DiscPtHeader;
typedef struct DiscPtTable { u16 count; u8 id; u8 pad3[1]; DiscPtHeader header; } DiscPtTable;
extern void ADXT_StartAfs(s32 adxt, s32 patid, s32 fid);
extern void ADXT_StartMem(s32 adxt, s32 addr);
extern s32 ADXT_GetOutVol(s32 adxt);
extern void ADXT_SetOutVol(s32 adxt, s32 vol);
extern s32 func_0010CAE8(s32 vol, s32 target, s32 fadeOut);
/* code */
/* Starts stream channels that are ready to play (AFS or memory source) and steps their volume fades. */
void func_0010C3D8(void)
{
    s32 i;
    s32 pt;
    s32 id;
    s32 handle;
    u16 fileNo;
    s8 bank;
    s32 frames;
    s32 *pFrames;
    s32 *pTarget;
    s32 *pMode;

    for (i = 0; i < 2; i++) {
        if (D_003D7958[i].unkC == 0) {
            continue;
        }
        if (D_003D7958[i].unk4 == 3) {
            if (D_003D7958[i].unk2 == 0) {
                fileNo = D_003D7958[i].unk0;
                for (pt = 0; pt < 1; pt++) {
                    if (fileNo <= D_003CAC78[pt].count) {
                        bank = D_003CAC78[pt].id;
                        if (pt > 0) {
                            fileNo -= D_003CAC78[pt - 1].count;
                        }
                        break;
                    }
                }
                if (pt >= 1) {
                    while (1) {
                    }
                }
                ADXT_StartAfs(D_003D7958[i].unkC, bank, fileNo);
                D_003D7958[i].unk4 = 4;
            } else {
                if (D_003D7958[i].unk2 == 1) {
                    id = D_003D7958[i].unk0 + 0x6590;
                    handle = FIFO_GetHandle(id);
                    if (FIFO_CheckIDLock(id) == 0) {
                        FIFO_LockMemory(handle);
                    }
                    D_003D7958[i].unk8 = (s32)FIFO_GetAddress(handle);
                }
                ADXT_StartMem(D_003D7958[i].unkC, D_003D7958[i].unk8);
                D_003D7958[i].unk4 = 4;
            }
        } else if (D_003D7958[i].unk4 == 4) {
            pFrames = &D_00437D48[i * 3];
            frames = *pFrames;
            if (frames != 0) {
                pTarget = &D_00437D48[i * 3 + 1];
                pMode = &D_00437D48[i * 3 + 2];
                *pFrames = frames - 1;
                ADXT_SetOutVol(D_003D7958[i].unkC,
                               func_0010CAE8(ADXT_GetOutVol(D_003D7958[i].unkC), *pTarget, *pMode != 0));
                if (*pFrames == 0 && *pMode == 3) {
                    *pFrames = 0;
                    *pTarget = 0;
                    D_003D7958[i].unk4 = 6;
                    *pMode = 0;
                }
            }
        }
    }
}
