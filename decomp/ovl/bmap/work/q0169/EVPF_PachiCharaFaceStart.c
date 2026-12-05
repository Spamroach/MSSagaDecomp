#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct EvpfPachiAnimeEntry { s16 code; u16 anime; } EvpfPachiAnimeEntry;
extern EvpfPachiAnimeEntry D_0059AD60[];
extern void EVPF_PachiCharaSleep(s32 charaNo, s32 time, s32 sleep);
/* code */
/* Starts a face animation on a character: wakes it and looks up the animation for the voice code. */
void EVPF_PachiCharaFaceStart(s32 charaNo, s32 wait, u8 *anim, s32 code)
{
    EvpfPachiWork *work;
    s32 i;
    s32 j;

    if (D_0059AD24 == NULL) {
        return;
    }
    work = (EvpfPachiWork *)D_0059AD24->state;
    for (i = 0; i < 12; i++) {
        if (charaNo == work->chara[i].charaNo) {
            EVPF_PachiCharaSleep(charaNo, wait, 1);
            code += 0x1324;
            work->slot[i].flags = (work->slot[i].flags | 0x2000) & ~0x1000;
            work->slot[i].anim = anim;
            work->slot[i].unk12 = 0;
            for (j = 0; D_0059AD60[j].code >= 0; j++) {
                if (D_0059AD60[j].code == code) {
                    work->slot[i].unk12 = D_0059AD60[j].anime;
                    break;
                }
            }
            work->slot[i].frame = 0;
            return;
        }
    }
}
