#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
/* code */
/* Gives every item its sort category (unk1E) from its kind and the sub-type of the record it refers to. */
void func_0051BDC8(void)
{
    s32 i;

    for (i = 0; i < 983; i++) {
        switch (GLB_DATA->unk22FC[i].unk1F) {
        case 0:
            switch (GLB_DATA->unkBC94[GLB_DATA->unk22FC[i].unk20].unk1) {
            case 0:
            case 1:
            case 2:
                GLB_DATA->unk22FC[i].unk1E = 0;
                break;
            case 3:
                GLB_DATA->unk22FC[i].unk1E = 1;
                break;
            case 4:
            case 5:
                GLB_DATA->unk22FC[i].unk1E = 2;
                break;
            case 6:
            case 7:
                GLB_DATA->unk22FC[i].unk1E = 13;
                break;
            }
            break;
        case 1:
            switch (GLB_DATA->unkBFA8[GLB_DATA->unk22FC[i].unk20].unkE) {
            case 0:
                switch (GLB_DATA->unkBFA8[GLB_DATA->unk22FC[i].unk20].unkF) {
                case 1:
                    GLB_DATA->unk22FC[i].unk1E = 3;
                    break;
                case 2:
                    GLB_DATA->unk22FC[i].unk1E = 4;
                    break;
                case 3:
                    GLB_DATA->unk22FC[i].unk1E = 5;
                    break;
                default:
                    GLB_DATA->unk22FC[i].unk1E = 11;
                    break;
                }
                break;
            case 1:
                GLB_DATA->unk22FC[i].unk1E = 6;
                break;
            case 2:
                GLB_DATA->unk22FC[i].unk1E = 7;
                break;
            case 3:
                switch (GLB_DATA->unkBFA8[GLB_DATA->unk22FC[i].unk20].unkF) {
                case 0x11:
                case 0x12:
                case 0x13:
                case 0x14:
                    GLB_DATA->unk22FC[i].unk1E = 8;
                    break;
                case 0x1C:
                case 0x1E:
                    GLB_DATA->unk22FC[i].unk1E = 10;
                    break;
                }
                break;
            case 4:
                GLB_DATA->unk22FC[i].unk1E = 9;
                break;
            case 5:
                switch (GLB_DATA->unkBFA8[GLB_DATA->unk22FC[i].unk20].unkF) {
                case 4:
                    GLB_DATA->unk22FC[i].unk1E = 11;
                    break;
                case 0x1F:
                case 0x20:
                case 0x21:
                case 0x22:
                    GLB_DATA->unk22FC[i].unk1E = 8;
                    break;
                default:
                    GLB_DATA->unk22FC[i].unk1E = 0;
                    break;
                }
                break;
            }
            break;
        case 2:
            switch (GLB_DATA->unkF6A8[GLB_DATA->unk22FC[i].unk20].unk0) {
            case 0:
                GLB_DATA->unk22FC[i].unk1E = 14;
                break;
            case 1:
                GLB_DATA->unk22FC[i].unk1E = 15;
                break;
            case 2:
                GLB_DATA->unk22FC[i].unk1E = 17;
                break;
            case 3:
                GLB_DATA->unk22FC[i].unk1E = 16;
                break;
            case 4:
                GLB_DATA->unk22FC[i].unk1E = 19;
                break;
            case 5:
                GLB_DATA->unk22FC[i].unk1E = 18;
                break;
            case 6:
            case 7:
            case 8:
            case 9:
            case 10:
            case 11:
            case 12:
                GLB_DATA->unk22FC[i].unk1E = 20;
                break;
            }
            break;
        }
    }
    GLB_DATA->unk22FC[553].unk1E = 4;
    GLB_DATA->unk22FC[560].unk1E = 4;
}
