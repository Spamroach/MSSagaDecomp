#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct EvmfMsgTable { u8 pad0[4]; u16 count; u16 keySize; u8 data[1]; } EvmfMsgTable;
extern s32 D_005E1C94;
extern u16 D_0059D190[];
typedef struct MrgArchive { u32 magic; u32 unk4; u32 count; u32 offsets[1]; } MrgArchive;
extern void *func_005557F8(MrgArchive *archive, s32 index);
extern MrgArchive *func_00554B58(s32 code, EvmfMsgTable **outTable);
extern s32 MSF_MsgSetRegionFlag(s32 msg, u16 flag);
/* code */
/* Sets the message window position for message code: pos < 0 looks it up in the message file's position table (default 1, or 7 when alt). */
void func_00554A70(s32 code, s32 pos, s32 alt)
{
    MrgArchive *file = func_00554B58(code, NULL);
    EvmfMsgTable *table;
    u8 *posTable;
    s32 index;

    if (file != NULL) {
        table = func_005557F8(file, 0);
        posTable = func_005557F8(file, 1);
        if (pos < 0) {
            index = FSF_BSearchSJ_asm(code, (u8 *)table + (table->count * table->keySize + 8), table->count);
            if (index >= 0) {
                pos = posTable[index];
            } else {
                pos = 0xFF;
            }
            if (pos == 0xFF) {
                pos = alt ? 7 : 1;
            }
        }
        MSF_MsgSetRegionFlag(D_005E1C94, D_0059D190[pos]);
    }
}
