#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct BmapMapFileInfo { u8 pad0[6]; s16 unk6; s16 bgFileId; s16 sceneFileId; s16 unkC; s16 unkE; } BmapMapFileInfo;
extern BmapMapFileInfo *func_00551098(s32 kind);
extern s32 func_00551118(void);
extern s16 D_00595990[];
/* code */
/* Picks the BGM of the current field map: the map's default, overridden by the first matching conditional entry. */
s32 func_00551150(s32 kind, s32 checkFlag)
{
    s32 i;
    s16 result;
    s16 bgm;
    s32 hensu;
    s32 fmapNo;
    u16 mapNo;
    s16 value;
    s32 flagId;
    register s32 area __asm__("$2");
    register s32 track __asm__("$3");

    result = -1;
    mapNo = *(u16 *)0x01FFF57A;
    bgm = func_00551098(kind)->unk6;
    hensu = EvtGetHensu(6);
    fmapNo = func_00551118();
    i = 0;
    while ((area = D_00595990[i]) >= 0) {
        track = D_00595990[++i];
        if (area == fmapNo && track == bgm) {
            i++;
            switch (D_00595990[i++]) {
            case 0:
                if (hensu >= D_00595990[i + 1]) {
                    result = D_00595990[i];
                }
                break;
            case 1:
                if (mapNo >= D_00595990[i + 1] && mapNo <= D_00595990[i + 2]) {
                    result = D_00595990[i];
                }
                break;
            case 2:
                value = D_00595990[i++];
                while (D_00595990[i] >= 0) {
                    if (mapNo == D_00595990[i]) {
                        result = value;
                        break;
                    }
                    i++;
                }
                break;
            case 3:
                if (checkFlag != 0 && (*(u8 *)0x01FDDB8F & 0x80)) {
                    result = D_00595990[i];
                }
                break;
            }
        }
        while (D_00595990[i] >= 0) {
            i++;
        }
        i++;
    }
    if (result >= 0) {
        bgm = result;
    }
    if (kind == 2) {
        flagId = -1;
        switch (func_00551118()) {
        case 8:
            flagId = 8;
            break;
        case 9:
            flagId = 9;
            break;
        case 10:
            flagId = 10;
            break;
        case 11:
            flagId = 11;
            break;
        }
        if (flagId >= 0) {
            if (EvtGetHensu((u16)flagId) == -1) {
                bgm = 0x16;
            }
        }
    }
    return bgm;
}
