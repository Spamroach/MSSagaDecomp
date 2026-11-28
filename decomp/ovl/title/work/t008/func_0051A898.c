#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
extern u8 *func_0051C1F8(void *data, s32 index);
extern void func_0051B6A0(u16 item, s16 count);
extern void func_0051B730(u16 item);
/* code */
/* Resets money and party state, then adds the initial items listed in section 11 of the global data file. */
void func_0051A898(void *data)
{
    s16 *entry = (s16 *)func_0051C1F8(data, 0xB);
    u16 item;
    u16 id;

    GLB_DATA->unk0 = 200;
    GLB_DATA->unkB89[0] = 0;
    GLB_DATA->unkB8F = 0;
    while (id = *(u16 *)entry, (s16)id != -1) {
        item = id;
        func_0051B6A0(item, entry[1]);
        entry += 2;
        func_0051B730(item);
    }
    item = 0; /* dead store, but needed: it keeps "item" a register of its own (s0) */
}
