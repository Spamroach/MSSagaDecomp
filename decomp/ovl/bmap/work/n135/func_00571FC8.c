#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct MakeMsWork { u16 stat; u16 unitNo; u8 readId; s8 cloned; u8 unk6; u8 unk7; u16 unk8[3][16]; u8 unk68[16]; s8 unk78[16]; u16 unk88[3][16]; u8 unkE8[16]; s16 unkF8[16]; s8 unk118[16]; } MakeMsWork;
extern LdmsPartFile D_00599050[];
extern LdmsPartFile D_00599750[];
extern LdmsPartFile D_00599848[];
extern u8 D_005995D0[];
extern u8 D_005995D8[][3];
extern void func_00572248(MakeMsWork *work, u8 part);
extern void func_00572748(MakeMsWork *work, u8 part);
extern B3dChunkHeader *func_00572B38(B3dChunkHeader *data, s32 index);
#define MKMS_PART_HANDLE(handle, part, id) if ((part) < 6) { handle = FIFO_GetHandle(DISC_GetFifoId(D_00599050[id].fileId)); } else if ((part) < 12) { handle = FIFO_GetHandle(DISC_GetFifoId(D_00599848[(id) - 0x19C].fileId)); } else { handle = FIFO_GetHandle(DISC_GetFifoId(D_00599750[(id) - 0x15F].fileId)); }
/* code */
/* Loads the model and texture dictionary of MS part slot `part` into the build model (and the body's weapon sub models). */
void func_00571FC8(MakeMsWork *work, u8 part)
{
    s32 modelHandle;
    s32 txdHandle;
    B3dChunkHeader *txd;
    B3dChunkHeader *model;
    s32 i;
    s32 txdNo;
    s32 modelNo;
    u8 sub;

    modelHandle = work->unk8[1][part];
    if (work->unk8[0][part] == 0xFFFF) {
        MKMS_PART_HANDLE(modelHandle, part, modelHandle)
    } else {
        func_00572748(work, part);
        MKMS_PART_HANDLE(modelHandle, part, modelHandle)
    }
    txdHandle = FIFO_GetHandle(DISC_GetFifoId(work->unk88[1][part]));
    txd = FIFO_GetAddress(txdHandle);
    if (part == 0) {
        model = func_00572B38(FIFO_GetAddress(modelHandle), 0);
    } else {
        model = FIFO_GetAddress(modelHandle);
    }
    B3D_SetTextureDictionary(txd, part + 0x26);
    B3D_SetModel(model, part + 0x26, 0xD);
    func_00572248(work, part);
    if (part == 0 && work->unk6 == 0) {
        txdNo = 0x36;
        modelNo = 10;
        for (i = 0; i < 3; i++) {
            sub = D_005995D8[work->unk8[1][0]][i];
            if (sub != 0) {
                model = func_00572B38(FIFO_GetAddress(modelHandle), sub);
                B3D_SetTextureDictionary(func_00572B38(FIFO_GetAddress(modelHandle), sub + 1), txdNo);
                B3D_SetModel(model, txdNo, modelNo);
                txdNo++;
                B3D_JointModel(3, modelNo, D_005995D0[i], D_005995D0[i]);
                modelNo++;
            }
        }
    }
    FIFO_UnLockMemory(txdHandle);
    FIFO_OpenMemory(txdHandle);
    FIFO_UnLockMemory(modelHandle);
    FIFO_OpenMemory(modelHandle);
}
