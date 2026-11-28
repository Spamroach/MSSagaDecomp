#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct EvpfPakShape { u8 mouth : 4; u64 open : 4; } __attribute__((packed)) EvpfPakShape;
typedef struct EvpfPakChar { u8 mouth : 2; u8 unk2 : 2; u64 open : 2; u64 unk6 : 2; } __attribute__((packed)) EvpfPakChar;
typedef struct EvpfPakData { u8 pad0[0xE]; u16 count; u16 code[1]; } EvpfPakData;
extern EvpfPakData *D_0059E1F8;
extern s32 func_0056BA48(s32 charaNo, void *data, s32 mode, s32 arg3);
/* code */
/* Builds the mouth-shape table of a message (one mouth/open nibble pair per character) and starts it for a character. */
void EVPF_PakStart(s32 charaNo, u8 *text, s32 arg2)
{
    EvpfPakData *pak;
    EvpfPakShape *shape;
    EvpfPakChar *ch;
    s32 len;
    s32 i;

    if (charaNo < 0 || text == NULL) {
        return;
    }
    pak = D_0059E1F8;
    len = (pak->count + 1) >> 1;
    shape = (EvpfPakShape *)&pak->code[pak->count];
    /* skip the speaker name up to its terminator */
    for (i = 0; i < 64 && *text != 0xFF && *text != 0xFE; i++) {
        text++;
    }
    text++;
    for (i = 0; i < len; i++) {
        ch = (EvpfPakChar *)text;
        if (i != 0 && !(((u8 *)shape)[i - 1] & 0xF0)) {
            shape[i].mouth = 1;
        } else {
            shape[i].mouth = ch->mouth;
        }
        if (shape[i].mouth == 0) {
            shape[i].open = 1;
        } else {
            shape[i].open = ch->open;
        }
        text++;
    }
    func_0056BA48(charaNo, pak, 1, arg2);
}
