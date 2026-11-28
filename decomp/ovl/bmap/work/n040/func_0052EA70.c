#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapTaskWork { u8 state; u8 flags; u8 pad2[4]; s16 unk6; s16 unk8; u8 padA[2]; s32 unkC; s32 unk10; u8 pad14[4]; u8 unk18; u8 pad19[3]; s16 unk1C; u8 pad1E[0x22]; s16 unk40[4]; s16 unk48[4]; u8 pad50[4]; s32 camera[1]; s32 unk58[1]; s32 unk5C[3]; s32 unk68; s32 unk6C; f32 unk70; s32 unk74; s16 unk78; u8 pad7A[2]; f32 unk7C; s32 unk80; s32 unk84; s32 unk88; u8 pad8C[0x16]; s16 unkA2[10]; s16 unkB6[10]; s16 unkCA[10]; s16 unkDE[10]; u8 padF2[2]; u8 unkF4; s8 unkF5; s16 unkF6; f32 unkF8; f32 unkFC; f32 unk100; s16 unk104; u8 pad106[2]; s32 unk108; s16 unk10C[6]; } FmapTaskWork;
typedef struct FmapMapData { u8 pad0[0x10]; s8 type; u8 pad11[0x6F]; s32 mdlList; s32 hitList; s32 unk88; s32 evList; s32 encList; u8 pad94[4]; s8 objNum; s8 eventNum; s8 soundNum; u8 pad9B[5]; s16 width; s16 height; u8 padA4[4]; s16 grid[1]; } FmapMapData;
typedef struct FmapPlayerWork { u16 unk0; u16 unk2; s16 unk4; s16 unk6; s16 unk8; s16 unkA; u8 padC[4]; s16 unk10; u8 pad12[0xE]; f32 pos[4]; f32 rot[4]; } FmapPlayerWork;
typedef struct FmapNpcEntry { u16 type; u16 cond; u16 flags; s16 id; s16 msNo; u8 padA[2]; f32 unkC; u8 pad10[4]; f32 radius; f32 pos[3]; u8 pad24[0xC]; f32 ofs[3]; u16 flags2; u8 pad3E[0xC]; s16 face0; u8 pad4C[4]; s16 face1; u8 pad52[0xC]; s16 obj0; s16 obj1; u8 pad62[0x20]; s8 objStart; s8 objNum; u8 pad84[0x28]; } FmapNpcEntry;
typedef struct FmapNpcBlock { u8 pad0[0x10]; u16 cond[4]; u8 pad18[0x18]; s16 entryNum; u8 pad32[2]; FmapNpcEntry entry[1]; } FmapNpcBlock;
typedef struct FmapAnimSe { f32 time; u16 sound; u8 pad6[2]; } FmapAnimSe;
typedef struct FmapAnimBlend { u16 flags; s16 cur; s16 curSub; s16 next; s16 nextSub; s16 curExt; s16 nextExt; u8 padE[2]; f32 curTime; f32 curSpeed; f32 nextTime; f32 nextSpeed; f32 blendTime; f32 blend; FmapAnimSe *unk28; } FmapAnimBlend;
typedef struct FmapModelObj { u8 pad0[0x10]; u16 cond[3]; s16 animNo; s16 animHandle; s16 texNo; s16 texHandle; s16 type; s16 id; s16 handle; s16 kage; s16 node; f32 yOfs; s16 animeInit; s16 mdlTexNo; f32 pos[3]; f32 rot[4]; s32 animWork; s16 anime; u8 pad52[2]; s16 animeNext; u8 pad56[6]; f32 animeTime; u8 pad60[4]; f32 animeEnd; u8 pad68[4]; f32 animeDiv; f32 animeLen; u8 pad74[4]; s32 animSize; s32 texSize; s32 visible; } FmapModelObj;
typedef struct FmapBlockHead { u8 pad0[0x10]; u16 cond[4]; } FmapBlockHead;
typedef struct FmapEncBlock { u8 pad0[0x18]; s16 mapNo; } FmapEncBlock;
extern FmapMapData *FMAP_maddress(s16 mapNo);
extern FmapPlayerWork FMAP_glb_player;
extern s32 func_0051F8A0(u8 *a, u8 *b);
extern u16 func_00533BF0(u32 size, s16 handle);
extern void func_0052C458(FmapModelObj *obj, u8 *data);
extern void func_00534060(s32 *list, s32 handle);
extern s32 FMAP_ChkID(s16 id);
extern s32 func_0052A270(s32 handle, s32 flags, s32 msNo, s32 id, s32 objStart);
extern s32 func_0052E820(FmapAnimBlend *anim, s16 id, s32 mode, f32 speed, f32 blendTime);
extern s32 func_005388F0(s16 id, s16 a1);
extern void GM_SetFGMap(u8 *data);
extern void GM_SetDGMap(u8 *data, u16 a1);
extern void ESEF_LFilterMakeChunk(u8 *data);
extern f32 D_00630BE0;
extern u8 D_00626BE0[];
extern u8 D_0062E3E0[];
/* code */
/* Handles one chunk of a loaded field-map file by its tag (MDL, HIT, NPC, MOV, ENC, FGM, DGM, LFD, NAC, FAC): copies it to its buffer and links it into the current map. */
void func_0052EA70(u8 *data, s32 size, s16 mapNo, s16 newId)
{
    FmapTaskWork *work;
    FmapMapData *map;
    u8 *block;
    FmapModelObj *mdl;
    FmapNpcBlock *npcs;
    FmapNpcEntry *entry;
    s32 copySize;
    s32 i;
    s16 handle;
    s16 id;
    s32 index;
    s32 npc;
    s32 result;

    work = (FmapTaskWork *)FMAP_glb_task_info->state;
    map = FMAP_maddress(work->unk68);
    if (func_0051F8A0(data, "MDL")) {
        copySize = 0x84;
    } else if (func_0051F8A0(data, "FGM")) {
        copySize = 0;
    } else if (func_0051F8A0(data, "DGM")) {
        copySize = 0;
    } else if (func_0051F8A0(data, "NAC")) {
        block = D_00626BE0;
        for (i = 0; i < size - sizeof(u32); i += sizeof(u32)) {
            *(u32 *)(block + i) = *(u32 *)(data + i);
        }
        for (; i < size; i++) {
            block[i] = data[i];
        }
        copySize = 0;
    } else if (func_0051F8A0(data, "FAC")) {
        block = D_0062E3E0;
        for (i = 0; i < size - sizeof(u32); i += sizeof(u32)) {
            *(u32 *)(block + i) = *(u32 *)(data + i);
        }
        for (; i < size; i++) {
            block[i] = data[i];
        }
        copySize = 0;
    } else {
        copySize = size;
    }
    if (copySize > 0) {
        handle = func_00533BF0(copySize, -1);
        block = (u8 *)FMAP_maddress(handle);
        for (i = 0; i < copySize - sizeof(u32); i += sizeof(u32)) {
            *(u32 *)(block + i) = *(u32 *)(data + i);
        }
        for (; i < copySize; i++) {
            block[i] = data[i];
        }
    }
    if (func_0051F8A0(data, "HIT")) {
        func_00534060(&map->hitList, handle);
        ((FmapBlockHead *)block)->cond[2] = mapNo;
    } else if (func_0051F8A0(data, "MDL")) {
        mdl = (FmapModelObj *)block;
        mdl->cond[2] = mapNo;
        if (newId != -1) {
            if (mdl->animeInit == (mdl->animNo & 0x7FFF)) {
                mdl->animeInit = newId;
            }
            mdl->texNo = newId;
            mdl->cond[1] = newId | (mdl->cond[1] & 0x8000);
            mdl->cond[0] = newId;
            mdl->id = newId;
            mdl->animNo = newId | (mdl->animNo & 0x8000);
        }
        func_0052C458(mdl, data);
        func_00534060(&map->mdlList, handle);
        result = FMAP_ChkID(mdl->id);
        switch (result) {
        case 3:
            id = mdl->id;
            index = id - 2000;
            if (index < 0x100) {
                result = EvtGetHairetsu(0x60, index);
            } else if (index < 0x200) {
                result = EvtGetHairetsu(0x61, id - 0x8D0);
            } else {
                result = EvtGetHairetsu(0x62, id - 0x9D0);
            }
            if (result == 1) {
                npc = func_0052A270(map->unk88, -1, mdl->id, -1, -1);
                if (npc != 0) {
                    func_0052E820((FmapAnimBlend *)(npc + 0x54), mdl->id, 1, 1000.0f, 0.0f);
                } else {
                    func_0052E820((FmapAnimBlend *)&mdl->animWork, mdl->id, 1, 1000.0f, 0.0f);
                }
            }
            break;
        case 5:
            break;
        case 6:
            mdl->cond[0] = 0;
            mdl->cond[1] = 0x8000;
            break;
        }
    } else if (func_0051F8A0(data, "NPC")) {
        npcs = (FmapNpcBlock *)block;
        func_00534060(&map->unk88, handle);
        entry = npcs->entry;
        npcs->cond[2] = mapNo;
        for (i = 0; i < npcs->entryNum; i++) {
            entry->face1 = -1;
            if (map->type == 0) {
                if (entry->pos[0] > D_00630BE0) {
                    do {
                        entry->pos[0] -= D_00630BE0;
                    } while (D_00630BE0 < entry->pos[0]);
                }
                while (entry->pos[0] < 0.0) {
                    entry->pos[0] += D_00630BE0;
                }
                while (D_00630BE0 < entry->pos[2]) {
                    entry->pos[2] -= D_00630BE0;
                }
                while (entry->pos[2] < 0.0) {
                    entry->pos[2] += D_00630BE0;
                }
            }
            switch (entry->type) {
            case 0:
            case 1:
            case 2:
                if ((work->flags & 0x80) && func_005388F0(entry->id, FMAP_glb_player.unk4) == 0) {
                    entry->cond = 0;
                    entry->flags = 0x8000;
                    entry->id = -1;
                    entry->msNo = -1;
                }
                break;
            }
            switch (entry->type) {
            case 0:
            case 1:
            case 2:
                entry = (FmapNpcEntry *)((u8 *)entry + 0xAC);
                break;
            case 3:
                entry = (FmapNpcEntry *)((u8 *)entry + 8);
                break;
            }
        }
    } else if (func_0051F8A0(data, "MOV")) {
        func_00534060(&map->evList, handle);
        ((FmapBlockHead *)block)->cond[2] = mapNo;
    } else if (func_0051F8A0(data, "ENC")) {
        func_00534060(&map->encList, handle);
        ((FmapEncBlock *)block)->mapNo = mapNo;
    } else if (func_0051F8A0(data, "FGM")) {
        if (!(FMAP_glb_player.unk0 & 1)) {
            GM_SetFGMap(data);
            work->unkF4 = 1;
        }
    } else if (func_0051F8A0(data, "DGM")) {
        if (!(FMAP_glb_player.unk0 & 1)) {
            GM_SetDGMap(data, *(u16 *)0x01FFF57A);
            work->unkF4 = 2;
        }
    } else if (func_0051F8A0(data, "LFD")) {
        if (!(FMAP_glb_player.unk0 & 1)) {
            ESEF_LFilterMakeChunk(data);
        }
    } else if (func_0051F8A0(data, "NAC")) {
    } else if (func_0051F8A0(data, "FAC")) {
    }
}
