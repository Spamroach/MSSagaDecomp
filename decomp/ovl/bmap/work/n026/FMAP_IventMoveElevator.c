#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapTaskWork { u8 state; u8 flags; u8 pad2[4]; s16 unk6; s16 unk8; u8 padA[2]; s32 unkC; s32 unk10; u8 pad14[4]; u8 unk18; u8 pad19[3]; s16 unk1C; u8 pad1E[0x22]; s16 unk40[4]; u8 pad48[0xC]; s32 camera[1]; s32 unk58[1]; s32 unk5C[3]; s32 unk68; s32 unk6C; f32 unk70; s32 unk74; s16 unk78; u8 pad7A[2]; s32 unk7C; s32 unk80; s32 unk84; s32 unk88; u8 pad8C[0x16]; s16 unkA2[10]; s16 unkB6[10]; s16 unkCA[10]; s16 unkDE[10]; u8 padF2[3]; u8 unkF5; s16 unkF6; u8 padF8[0xC]; s16 unk104; s16 unk106; u8 pad108[4]; s16 unk10C[6]; } FmapTaskWork;
typedef struct FmapMapData { u8 pad0[0x10]; s8 type; u8 pad11[0x6F]; s32 mdlList; s32 hitList; s32 unk88; u8 pad8C[0xC]; s8 objNum; s8 eventNum; s8 soundNum; u8 pad9B[5]; s16 width; s16 height; u8 padA4[4]; s16 grid[1]; } FmapMapData;
extern FmapMapData *FMAP_maddress(s16 mapNo);
extern void *FMAP_getNpcData(s32 a0, s32 a1, s32 a2);
extern void FMAP_setNpcMoveAUTO(void *npc);
extern void func_0052AE28(s16 id, s16 msNo);
extern void func_005244B8(s16 id);
/* code */
/* Starts the elevator ride to floor `floor`: picks the elevator event, sets the player NPC moving and flags the ride (FmapTaskWork.flags bit 0x10). */
s32 FMAP_IventMoveElevator(s16 floor)
{
    s16 event;
    FmapTaskWork *work;
    s16 mode;

    switch (floor) {
    case 0:
        event = 0xED8;
        break;
    case 127:
        event = 0xEE3;
        break;
    case -1:
        event = 0xED9;
        break;
    case -999:
        event = 0xED9;
        break;
    case 1:
        event = 0xEDA;
        break;
    case -998:
        event = 0xEDA;
        break;
    case 2:
        event = 0xEDB;
        break;
    case -997:
        event = 0xEDB;
        break;
    case 3:
        event = 0xEDC;
        break;
    case -996:
        event = 0xEDC;
        break;
    case 4:
        event = 0xEDD;
        break;
    case -995:
        event = 0xEDD;
        break;
    case 5:
        event = 0xEDE;
        break;
    case -994:
        event = 0xEDE;
        break;
    case 6:
        event = 0xEDF;
        break;
    case -993:
        event = 0xEDF;
        break;
    case 7:
        event = 0xEE0;
        break;
    case -992:
        event = 0xEE0;
        break;
    }
    work = (FmapTaskWork *)FMAP_glb_task_info->state;
    switch (FMAP_maddress(work->unk68)->type) {
    case 1:
        mode = 1;
        break;
    case 0:
    case 2:
        mode = 0x44C;
        break;
    }
    FMAP_setNpcMoveAUTO(FMAP_getNpcData(-1, -1, mode));
    work->unk106 = event;
    func_0052AE28(event, mode);
    func_005244B8(event);
    work->flags |= 0x10;
    return 1;
}
