#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapTaskWork { u8 state; u8 flags; u8 pad2[4]; s16 unk6; s16 unk8; u8 padA[2]; s32 unkC; s32 unk10; u8 pad14[4]; u8 unk18; u8 pad19[3]; s16 unk1C; u8 pad1E[0x22]; s16 unk40[4]; s16 unk48[4]; u8 pad50[4]; s32 camera[1]; s32 unk58[1]; s32 unk5C[3]; s32 unk68; f32 unk6C; f32 unk70; f32 unk74; s16 unk78; u8 pad7A[2]; union { s32 unk7C; f32 moveDistance; }; s32 unk80; s32 unk84; f32 unk88; s16 unk8C; s16 unk8E; s16 unk90; u8 pad92[2]; f32 unk94; s16 unk98; s16 unk9A[4]; s16 unkA2[10]; s16 unkB6[10]; s16 unkCA[10]; s16 unkDE[10]; s16 unkF2; u8 padF4; u8 unkF5; s16 unkF6; f32 unkF8; f32 unkFC; f32 unk100; s16 unk104; u8 pad106[6]; s16 unk10C[6]; } FmapTaskWork;
typedef struct FmapEncount { FmapEncountTeam team; s16 unkE; s16 unk10[5]; u8 unk1A; s8 unk1B; s16 unk1C; s16 unk1E; s16 unk20; s16 unk22; s16 unk24; } FmapEncount;
typedef struct FmapEncRate { s16 dist; s16 limit; } FmapEncRate;
typedef struct FmapEncCell { s16 group[12]; } FmapEncCell;
typedef struct FmapEncGroup { s16 team[10]; } FmapEncGroup;
typedef struct FmapEncTeam { s16 unk0; u16 member[5]; } FmapEncTeam;
typedef struct FmapEncArea { u32 tag; u8 pad4[0x16]; u16 unk1A; u8 pad1C[4]; f32 yMax; f32 yMin; f32 x; f32 z; f32 width; f32 depth; s16 unk38; s16 unk3A; FmapEncRate rate[12]; FmapEncCell grid[1]; } FmapEncArea;
/* code */
/* Per-frame encounter check: finds the encounter area under the player, picks the pending enemy team and decides when the battle starts. */
void func_00520C78(s32 arg0, s32 arg1)
{
    FmapTaskWork *work;
    FmapMapData *map;
    FmapEncArea *area;
    FmapEncCell *cell;
    FmapEncGroup *groups;
    FmapEncTeam *teams;
    s16 count;
    s16 zokusei;
    s16 group;
    s16 num;
    s16 i;
    s16 teamNo;
    s16 noEntry = 0; /* "none" value for the area, attribute and group ids */
    s8 noState = 0;  /* "none" value for the encounter state */
    s32 steps;
    s32 sel;
    s32 handle;
    s32 limit;
    f32 minDist;
    f32 maxDist;

    FMAP_glb_encount.team.unk0 = 0xFF;
    FMAP_glb_encount.team.unkC = -1;
    work = (FmapTaskWork *)FMAP_glb_task_info->state;
    work->unk84 = 0;
    map = FMAP_maddress(work->unk68);
    if (map->type == 1) {
        return;
    }
    if (GLB_DATA->unkB8F & 0x80) {
        FMAP_glb_encount.unk1B = -1;
        FMAP_glb_encount.unkE = -1;
        FMAP_glb_encount.unk1C = -1;
        FMAP_glb_encount.unk20 = -1;
        work->unk88 = 0;
        work->unk80 = 0;
        work->unk84 = 0;
        return;
    }
    zokusei = FMAP_GetTikeiZokusei(FMAP_glb_player.pos);
    if (FMAP_glb_encount.unkE != zokusei) {
        FMAP_glb_encount.unk1B = -1;
        FMAP_glb_encount.unkE = -1;
        FMAP_glb_encount.unk1C = -1;
        FMAP_glb_encount.unk20 = -1;
        work->unk80 = 0;
        work->unk84 = 0;
    }
    if (zokusei != -1) {
        count = 0;
        if (!func_00534038(work->unk68)) {
            for (handle = map->unk90; !func_00534038(handle); handle = func_00534040(handle)) {
                area = func_00533FF8(handle);
                if (area->tag != 0x434E45) {
                    continue;
                }
                count++;
                if (!(FMAP_glb_player.pos[1] <= area->yMax) || !(area->yMin <= FMAP_glb_player.pos[1])
                    || !(area->x <= FMAP_glb_player.pos[0]) || !(FMAP_glb_player.pos[0] < area->x + area->width)
                    || !(area->z <= FMAP_glb_player.pos[2]) || !(FMAP_glb_player.pos[2] < area->z + area->depth)) {
                    continue;
                }
                cell = &area->grid[(s16)(area->unk38 * (FMAP_glb_player.pos[0] - area->x) / area->width) * area->unk3A
                                   + (s16)(area->unk3A * (FMAP_glb_player.pos[2] - area->z) / area->depth)];
                if (map->type == 0) {
                    group = cell->group[zokusei - 1];
                } else if (map->type >= 0) {
                    if (map->type < 3) {
                        group = cell->group[EvtGetHensu(0x1F)];
                    }
                }
                if (group == -1 || FMAP_glb_encount.unk20 != count || FMAP_glb_encount.unk1C != group) {
                    /* the reset inside the area loop goes through the two locals: with plain -1 constants the
                       compiler keeps -1 in a saved register for the whole loop, which the original does not */
                    noState = -1;
                    FMAP_glb_encount.unk1B = noState;
                    noEntry = -1;
                    FMAP_glb_encount.unkE = noEntry;
                    FMAP_glb_encount.unk1C = noEntry;
                    FMAP_glb_encount.unk20 = noEntry;
                    work->unk80 = 0;
                    work->unk84 = 0;
                }
                if (group == -1 || FMAP_glb_encount.unkE != -1) {
                    continue;
                }
                groups = (FmapEncGroup *)((u32)&area->grid[area->unk38 * area->unk3A] + 1 & ~1);
                teams = (FmapEncTeam *)((u32)&groups[area->unk1A] + 1 & ~1);
                num = 0;
                for (i = 0; i < 8; i++) {
                    if (groups[group].team[i] != -1) {
                        num++;
                    }
                }
                sel = ((RND_Godo0() >> 8) * 100) >> 24;
                if (groups[group].team[8] != -1 && groups[group].team[9] != -1) {
                    if (sel < 5) {
                        sel = 8;
                    } else if (sel < 7) {
                        sel = 9;
                    } else {
                        sel = num * (sel - 7) / 93;
                    }
                } else if (groups[group].team[8] != -1) {
                    if (sel < 5) {
                        sel = 8;
                    } else {
                        sel = num * (sel - 5) / 95;
                    }
                } else if (groups[group].team[9] != -1) {
                    if (sel < 2) {
                        sel = 9;
                    } else {
                        sel = num * (sel - 2) / 98;
                    }
                } else {
                    sel = num * sel / 100;
                }
                if (sel < 8) {
                    num = sel + 1;
                    for (i = 0; i < 8; i++) {
                        if (groups[group].team[i] != -1) {
                            num--;
                            if (num <= 0) {
                                sel = i;
                                break;
                            }
                        }
                    }
                }
                teamNo = groups[group].team[sel];
                for (i = 0; i < 5; i++) {
                    FMAP_glb_encount.unk10[i] = teams[teamNo].member[i];
                }
                FMAP_glb_encount.unk1C = group;
                FMAP_glb_encount.unk1B = 1;
                FMAP_glb_encount.unk1E = teamNo;
                FMAP_glb_encount.unk20 = count;
                FMAP_glb_encount.unkE = zokusei;
                break;
            }
        }
        if (count == 0) {
            FMAP_glb_encount.unk1B = -1;
            FMAP_glb_encount.unkE = -1;
            FMAP_glb_encount.unk1C = -1;
            FMAP_glb_encount.unk20 = -1;
            work->unk80 = 0;
            work->unk84 = 0;
        }
    }
    work->unk6C += work->moveDistance;
    if ((s16)GLB_DATA->unk22D1C > 0) {
        work->unk74 += work->moveDistance;
        while (work->unk74 > 1.0) {
            work->unk74 -= 1.0;
            if ((s16)--GLB_DATA->unk22D1C <= 0) {
                FMAP_EncountHendou(100, 100, 0, 0);
                GLB_DATA->unk22D20 |= 0x80;
                break;
            }
        }
    } else {
        GLB_DATA->unk22D1C = 0;
    }
    if (FMAP_glb_encount.unk1B == -1) {
        return;
    }
    count = 0;
    if (!func_00534038(work->unk68)) {
        map = FMAP_maddress(work->unk68);
        for (handle = map->unk90; !func_00534038(handle); handle = func_00534040(handle)) {
            area = func_00533FF8(handle);
            if (area->tag != 0x434E45) {
                continue;
            }
            count++;
            if (!(FMAP_glb_player.pos[1] <= area->yMax) || !(area->yMin <= FMAP_glb_player.pos[1])
                || !(area->x <= FMAP_glb_player.pos[0]) || !(FMAP_glb_player.pos[0] < area->x + area->width)
                || !(area->z <= FMAP_glb_player.pos[2]) || !(FMAP_glb_player.pos[2] < area->z + area->depth)) {
                continue;
            }
            if (zokusei < 13) {
                minDist = area->rate[zokusei - 1].dist * (s16)GLB_DATA->unk22D1E / 100 - 40;
                if (minDist < 10.0f) {
                    minDist = 10.0f;
                }
                maxDist = area->rate[zokusei - 1].dist * (s16)GLB_DATA->unk22D1E / 100;
                limit = area->rate[zokusei - 1].limit;
            } else {
                minDist = area->rate[0].dist * (s16)GLB_DATA->unk22D1E / 100 - 40;
                if (minDist < 10.0f) {
                    minDist = 10.0f;
                }
                maxDist = area->rate[0].dist * (s16)GLB_DATA->unk22D1E / 100;
                limit = area->rate[0].limit;
            }
            break;
        }
    }
    if (count == 0) {
        if (map->type == 0) {
            minDist = 50.0f;
            maxDist = 150.0f;
            limit = 400;
        } else if (map->type >= 0) {
            if (map->type < 3) {
                minDist = 10.0f;
                limit = 300;
                maxDist = 50.0f;
            }
        }
    }
    if ((s16)GLB_DATA->unk22D1C > 0) {
        limit = limit * 100 / (s16)GLB_DATA->unk22D1A;
    }
    if (work->unk78 > 0) {
        work->unk88 = work->unk78 * 100.0f / limit;
    } else {
        work->unk88 = 0;
    }
    if (maxDist < work->unk6C) {
        work->unk70 += work->moveDistance;
        while (work->unk70 > 10.0) {
            work->unk70 -= 10.0;
            steps = (u16)work->unk78 + 1;
            work->unk78 = steps;
            if (func_00520BD0(limit) < (s16)steps) {
                work->unk80 = 1;
                work->unk84 = 0;
                FMAP_glb_encount.team.unk0 = func_00523580(FMAP_glb_encount.unkE);
                FMAP_glb_encount.team.unkC = FMAP_glb_encount.unk1B;
                for (i = 0; i < 5; i++) {
                    FMAP_glb_encount.team.unk2[i] = FMAP_glb_encount.unk10[i];
                }
                FMAP_glb_encount.unk22 = maxDist;
                FMAP_glb_encount.unk24 = limit;
                return;
            }
        }
    }
    if (minDist < work->unk6C && work->unk80 == 0 && FMAP_glb_encount.unk1B != -1) {
        work->unk80 = 1;
        work->unk84 = 1;
        FMAP_glb_encount.team.unk0 = func_00523580(FMAP_glb_encount.unkE);
        FMAP_glb_encount.team.unkC = FMAP_glb_encount.unk1B;
        for (i = 0; i < 5; i++) {
            FMAP_glb_encount.team.unk2[i] = FMAP_glb_encount.unk10[i];
        }
        FMAP_glb_encount.unk24 = limit;
        FMAP_glb_encount.unk22 = maxDist;
    }
}
