#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct EvpfPakSndTable { u16 unk0; u16 count; u16 offset[1]; } EvpfPakSndTable;
extern s32 func_0056BA48(s32 charaNo, void *data, s32 mode, s32 arg3);
/* code */
/* Looks up sound code `code` in a pack table and starts the matching lip-sync pack for a character. */
s32 EVPF_PakStartSnd(s32 charaNo, EvpfPakSndTable *table, s32 code)
{
    s32 index;

    if (charaNo >= 0) {
        index = FSF_BSearchSJ_asm(code, &table->offset[table->count], table->count);
        if (index >= 0) {
            return func_0056BA48(charaNo, (u8 *)table + table->offset[index], 0, -1);
        }
    }
    return 0;
}
