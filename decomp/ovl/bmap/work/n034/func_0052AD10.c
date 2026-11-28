#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapMapData { u8 pad0[0x10]; s8 type; u8 pad11[0x6F]; s32 mdlList; s32 hitList; s32 unk88; s32 unk8C; s32 encList; u8 pad94[4]; s8 objNum; s8 eventNum; s8 soundNum; u8 pad9B[5]; s16 width; s16 height; u8 padA4[4]; s16 grid[1]; } FmapMapData;
typedef struct FmapTaskWork { u8 state; u8 flags; u8 pad2[4]; s16 unk6; s16 unk8; u8 padA[2]; s32 unkC; s32 unk10; u8 pad14[4]; u8 unk18; u8 pad19[3]; s16 unk1C; u8 pad1E[0x22]; s16 unk40[4]; u8 pad48[0xC]; s32 camera[1]; s32 unk58[1]; s32 unk5C[3]; s32 unk68; s32 unk6C; f32 unk70; s32 unk74; s16 unk78; u8 pad7A[2]; s32 unk7C; s32 unk80; s32 unk84; s32 unk88; u8 pad8C[0x16]; s16 unkA2[10]; s16 unkB6[10]; s16 unkCA[10]; s16 unkDE[10]; u8 padF2[3]; u8 unkF5; s16 unkF6; u8 padF8[0xC]; s16 unk104; u8 pad106[6]; s16 unk10C[6]; } FmapTaskWork;
extern FmapMapData *FMAP_maddress(s16 mapNo);
extern s32 func_00534038(s32 handle);
extern void *func_00533FF8(s32 handle);
extern s32 func_00534040(s32 handle);
extern u16 *func_0052ACC0(u16 *cmd);
/* code */
/* Clears (sets to -1) the value of every command 0x10 in the map's event lists that matches id and value (-1 = any). */
void func_0052AD10(s16 id, s16 value)
{
    FmapTaskWork *work;
    s32 handle;
    u16 *cmd;

    work = (FmapTaskWork *)FMAP_glb_task_info->state;
    if (func_00534038(work->unk68) != 0) {
        return;
    }
    for (handle = FMAP_maddress(work->unk68)->unk8C; func_00534038(handle) == 0; handle = func_00534040(handle)) {
        cmd = (u16 *)((u8 *)func_00533FF8(handle) + 0x18);
        while (1) {
            while (*cmd != 0x10 && *cmd != 0) {
                cmd = func_0052ACC0(cmd);
            }
            if (*cmd == 0) {
                break;
            }
            if ((id == -1 || (s16)cmd[1] == id) && (value == -1 || (s16)cmd[2] == value)) {
                ((s16 *)cmd)[2] = -1;
            }
            cmd += 6;
        }
    }
}
