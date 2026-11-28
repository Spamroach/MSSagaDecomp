#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct EvmfMsgTable { u8 pad0[4]; u16 count; u16 keySize; u8 data[1]; } EvmfMsgTable;
extern s32 D_0063EE2C;
extern u16 D_00597818[];
typedef struct MrgArchive { u32 magic; u32 unk4; u32 count; u32 offsets[1]; } MrgArchive;
extern void *func_00561C70(MrgArchive *archive, s32 index);
extern MrgArchive *func_00560FD0(s32 code, EvmfMsgTable **outTable);
extern s32 MSF_MsgSetRegionFlag(s32 msg, u16 flag);
/* code */
void func_00560EE8(s32 code, s32 pos, s32 alt)
{
    MrgArchive *file = func_00560FD0(code, NULL);
    EvmfMsgTable *table;
    u8 *posTable;
    s32 index;

    if (file != NULL) {
        table = func_00561C70(file, 0);
        posTable = func_00561C70(file, 1);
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
        MSF_MsgSetRegionFlag(D_0063EE2C, D_00597818[pos]);
    }
}
