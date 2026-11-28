#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
extern void func_0051B6A0(u16 item, s16 count);
extern s32 GLB_CheckItemAdd(s32 itemNo);
/* code */
/* Puts the first character into the party and adds every party member's starting equipment to the item stock. */
void GLB_StartGameData(void)
{
    s32 i;
    s32 j;
    u8 charaNo;

    GLB_DATA->unkB90[0].unk0 = 0;
    GLB_DATA->unkB90[0].unk1 = GLB_DATA->unk1DA8[0].unk15;
    GLB_DATA->unkB90[0].unk2 = GLB_DATA->unk1880[0].unk14[0];
    GLB_DATA->unkB90[0].unk4 = GLB_DATA->unk1DA8[0].unk16[0];
    for (i = 0; i < 6; i++) {
        if (GLB_DATA->unkB90[i].unk0 != 0xFF) {
            charaNo = GLB_DATA->unkB90[i].unk0;
            func_0051B6A0(GLB_DATA->unk1DA8[charaNo].unk52[0], 1);
            if (GLB_DATA->unk1DA8[charaNo].unk52[1] != 0xFFFF) {
                func_0051B6A0(GLB_DATA->unk1DA8[charaNo].unk52[1], 1);
            }
            if (GLB_DATA->unk1DA8[charaNo].unk52[2] != 0xFFFF) {
                func_0051B6A0(GLB_DATA->unk1DA8[charaNo].unk52[2], 1);
            }
            func_0051B6A0(GLB_DATA->unk1DA8[charaNo].unk52[3], 1);
            func_0051B6A0(GLB_DATA->unk1DA8[charaNo].unk52[4], 1);
            func_0051B6A0(GLB_DATA->unk1DA8[charaNo].unk52[5], 1);
            for (j = 0; j < 4; j++) {
                if (GLB_DATA->unk1DA8[charaNo].unk52[j + 6] != 0xFFFF) {
                    func_0051B6A0(GLB_DATA->unk1DA8[charaNo].unk52[j + 6], 1);
                }
            }
            for (j = 0; j < 6; j++) {
                if (GLB_DATA->unk1DA8[charaNo].unk22[j].type != 0xFFFF) {
                    if (GLB_CheckItemAdd(GLB_DATA->unk1DA8[charaNo].unk22[j].part) == 1) {
                        func_0051B6A0(GLB_DATA->unk1DA8[charaNo].unk22[j].part, 1);
                    }
                }
            }
        }
    }
}
