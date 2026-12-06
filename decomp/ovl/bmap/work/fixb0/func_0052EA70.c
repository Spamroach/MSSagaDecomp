#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapTaskWork { u8 state; u8 flags; u8 pad2[4]; s16 unk6; s16 unk8; u8 padA[2]; s32 unkC; s32 unk10; u8 pad14[4]; u8 unk18; u8 pad19[3]; s16 unk1C; u8 pad1E[0x22]; union { s16 unk40[4]; struct { s16 pad40[2]; s16 unk44[2]; }; }; s16 unk48[4]; u8 pad50[4]; s32 camera[1]; s32 unk58[1]; s32 unk5C[3]; s32 unk68; f32 unk6C; f32 unk70; f32 unk74; s16 unk78; u8 pad7A[2]; union { s32 unk7C; f32 moveDistance; }; s32 unk80; s32 unk84; f32 unk88; s16 unk8C; s16 unk8E; s16 unk90; u8 pad92[2]; f32 unk94; s16 unk98; s16 unk9A[4]; s16 unkA2[10]; s16 unkB6[10]; s16 unkCA[10]; s16 unkDE[10]; s16 unkF2; u8 unkF4; u8 unkF5; s16 unkF6; f32 unkF8; f32 unkFC; f32 unk100; s16 unk104; s16 unk106; s32 unk108; s16 unk10C[6]; } FmapTaskWork;
typedef struct FmapBlockHead { u8 pad0[0x10]; u16 cond[4]; } FmapBlockHead;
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
        func_00534060(&map->unk8C, handle);
        ((FmapBlockHead *)block)->cond[2] = mapNo;
    } else if (func_0051F8A0(data, "ENC")) {
        func_00534060(&map->unk90, handle);
        ((FmapEncBlock *)block)->mapNo = mapNo;
    } else if (func_0051F8A0(data, "FGM")) {
        if (!(FMAP_glb_player.unk0 & 1)) {
            GM_SetFGMap(data);
            work->unkF4 = 1;
        }
    } else if (func_0051F8A0(data, "DGM")) {
        if (!(FMAP_glb_player.unk0 & 1)) {
            GM_SetDGMap((f32 *)data, *(u16 *)0x01FFF57A);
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
