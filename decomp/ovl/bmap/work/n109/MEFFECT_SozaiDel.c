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
extern const s32 D_005A3670[][5];
extern const s32 D_005A2A58[][6];
extern const s8 D_005A28A0[];
extern const u16 D_005A2538[];
extern void func_005674B8(const char *fmt, ...);
/* code */
/* Releases one reference to every material of an effect and frees the materials nobody uses any more. */
s32 MEFFECT_SozaiDel(s32 effectNo)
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
            if (sozai->stat == 5) {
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
                        B3D_DelDMorphAnim(D_006562C0[sozaiNo].handle);
                        D_00656260[D_006562C0[sozaiNo].handle] = 0;
                    } else {
                        FIFO_OpenMemory(FIFO_GetHandle(DISC_GetFifoId(D_005A2538[sozaiNo])));
                    }
                    D_006562C0[sozaiNo].handle = -1;
                }
            } else {
                func_005674B8("MEFFECT_SozaiDel::error \n");
            }
        }
    }
    return 1;
}
