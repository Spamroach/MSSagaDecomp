#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct MeffectSozai { u8 stat; u8 refCount; u8 pad2[2]; s32 handle; } MeffectSozai;
extern MeffectSozai D_006562C0[0x1B2];
extern u8 D_00656228[10];
extern u8 D_00656238[15];
extern u8 D_00656248[20];
extern u8 D_00656260[60];
extern s32 D_005A3670[][5];
/* code */
/* Cancels a material registration: drops one reference, abandoning pending loads and freeing loaded materials nobody uses. */
s32 MEFFECT_SozaiRegistCancel(s32 effectNo)
{
    u32 i;
    u32 j;
    s32 group;
    s32 sozaiNo;
    MeffectSozai *sozai;
    s8 type;

    for (i = 0; i < 5; i++) {
        group = D_005A3670[effectNo][i];
        if (group == -1) {
            continue;
        }
        for (j = 0; j < 6; j++) {
            sozaiNo = D_005A2A58[group][j];
            if (sozaiNo == -1) {
                continue;
            }
            sozai = &D_006562C0[sozaiNo];
            if (sozai->stat == 2) {
                if (--sozai->refCount == 0) {
                    sozai->stat = 3;
                }
            } else if (sozai->stat == 5) {
                if (--sozai->refCount == 0) {
                    type = D_005A28A0[sozaiNo];
                    sozai->stat = 0;
                    if (type == 0) {
                        B3D_DelTexture(D_006562C0[sozaiNo].handle);
                        D_00656228[D_006562C0[sozaiNo].handle - 0xA5] = 0;
                    } else if (type == 1) {
                        B3D_DelTextureDictionary(D_006562C0[sozaiNo].handle);
                        D_00656238[D_006562C0[sozaiNo].handle - 0x6A] = 0;
                    } else if (type == 2) {
                        B3D_DelAnimation(D_006562C0[sozaiNo].handle);
                        D_00656248[D_006562C0[sozaiNo].handle - 2] = 0;
                    } else if (type == 3) {
                        u8 *slots;
                        register s32 handle __asm__("$3");
                        register u8 *entry __asm__("$3");

                        B3D_DelDMorphAnim(D_006562C0[sozaiNo].handle);
                        handle = D_006562C0[sozaiNo].handle;
                        __asm__ ("la %0, %1" : "=r"(slots) : "i"(D_00656260), "r"(handle));
                        __asm__ ("" : "+r"(handle), "+r"(slots));
                        __asm__ ("addu %0, %1, %2" : "=r"(entry) : "r"(handle), "r"(slots));
                        *entry = 0;
                    } else {
                        FIFO_OpenMemory(FIFO_GetHandle(DISC_GetFifoId(D_005A2538[sozaiNo])));
                    }
                    D_006562C0[sozaiNo].handle = -1;
                }
            } else {
                func_005674B8("MEFFECT_SozaiRegistCancel::error");
            }
        }
    }
    return 1;
}
