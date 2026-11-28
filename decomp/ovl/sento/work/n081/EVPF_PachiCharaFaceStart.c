#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct EvpfPachiChara { s32 charaNo; s32 model; u8 pad8[0x60]; } EvpfPachiChara;
typedef struct EvpfPachiFace { s32 faceNo; s16 state; s16 unk6; u16 flags; s16 wait; s32 face; s16 unk10; u16 anime; u8 pad14[8]; } EvpfPachiFace;
typedef struct EvpfPachiWork { EvpfPachiChara chara[13]; EvpfPachiFace face[13]; } EvpfPachiWork;
typedef struct EvpfPachiAnimeEntry { s16 code; u16 anime; } EvpfPachiAnimeEntry;
extern Task *D_0059E1CC;
extern EvpfPachiAnimeEntry D_0059E208[];
extern void EVPF_PachiCharaSleep(s32 charaNo, s32 wait, s32 sleep);
/* code */
/* Starts a face animation on a character: wakes it and looks up the animation for the voice code. */
void EVPF_PachiCharaFaceStart(s32 charaNo, s32 wait, s32 face, s32 code)
{
    EvpfPachiWork *work;
    s32 i;
    s32 j;

    if (D_0059E1CC == NULL) {
        return;
    }
    work = (EvpfPachiWork *)D_0059E1CC->state;
    for (i = 0; i < 12; i++) {
        if (charaNo == work->chara[i].charaNo) {
            EVPF_PachiCharaSleep(charaNo, wait, 1);
            code += 0x1324;
            work->face[i].flags = (work->face[i].flags | 0x2000) & ~0x1000;
            work->face[i].face = face;
            work->face[i].anime = 0;
            for (j = 0; D_0059E208[j].code >= 0; j++) {
                if (D_0059E208[j].code == code) {
                    work->face[i].anime = D_0059E208[j].anime;
                    break;
                }
            }
            work->face[i].unk10 = 0;
            return;
        }
    }
}
