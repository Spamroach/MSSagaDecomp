#ifndef FMAP_DECLS_H
#define FMAP_DECLS_H

/* Declarations shared by the decompiled game code (maintained by tools/merge.py; edit freely,
 * but keep one declaration per name). */

#include "game_decls.h"

/* BEGIN */
extern Task *CMMV_taskcmain;
extern void CMMF_CMapMainBoot(s32 arg);
extern void FMMF_FMapMainBoot(void);
extern s32 BIT_ADDSUM(u16 *src, u8 *work, u8 *dst, s32 size, u16 key);
extern s32 BIT_CHKSUM(u8 *src, u8 *work, u16 *dst, s32 size);
typedef struct GlbRecB90 { u8 unk0; u8 unk1; u16 unk2; u16 unk4; u16 unk6; s32 unk8; } GlbRecB90;
typedef struct GlbRec12024 { u8 unk0; u8 pad1[0x17]; u8 unk18; u8 unk19; u8 unk1A; u8 unk1B; u8 unk1C[3]; u8 unk1F; u8 unk20; u8 unk21; u8 unk22; } GlbRec12024;
typedef struct GlbRecF6A8 { u8 unk0; u8 unk1; u16 unk2; u8 unk4; u8 pad5; u16 unk6; u16 unk8; u16 unkA; u16 unkC; u16 unkE; s32 unk10; } GlbRecF6A8;
typedef struct GlbRec22B34 { s32 unk0; s32 unk4; s32 unk8; } GlbRec22B34;
typedef struct GlbRecBC94 { u8 unk0; u8 unk1; u8 unk2; u8 unk3[2]; u8 unk5; } GlbRecBC94;
typedef struct GlbPartEntry { u16 type; u16 part; } GlbPartEntry;
typedef struct GlbRec1BAE8 { u8 unk0; u8 pad1[0x12]; u8 unk13; s32 unk14; u16 unk18[4]; u16 unk20; GlbPartEntry unk22[6]; u16 unk3A[10]; u8 unk4E[11]; u8 pad59[3]; s32 unk5C; s32 unk60; } GlbRec1BAE8;
typedef struct GlbRecBD8 { u8 unk0; u8 pad1[0x11]; u8 unk12; u8 unk13; u8 unk14; u8 unk15; u16 unk16[5]; u16 unk20[10]; u8 unk34[11]; u8 pad3F; s32 unk40; s32 unk44; } GlbRecBD8;
typedef struct GlbRec22FC { u8 unk0; u8 pad1[0x1D]; u8 unk1E; u8 unk1F; u16 unk20; u8 pad22[2]; s32 unk24; } GlbRec22FC;
typedef struct GlbRec12F60 { u16 unk0; u16 unk2; s32 unk4; u8 unk8; u8 pad9; u16 unkA; s32 unkC; } GlbRec12F60;
typedef struct GlbRecBFA8 { u8 unk0; u8 pad1; u16 unk2; u8 unk4; u8 unk5; u8 unk6; u8 unk7; u16 unk8; u16 unkA; u16 unkC; u8 unkE; u8 unkF; s32 unk10; u8 unk14; u8 pad15; u16 unk16; u16 unk18; u8 unk1A; u8 unk1B; u8 unk1C; u8 pad1D[3]; } GlbRecBFA8;
typedef struct GlbRec12FB0 { u16 unk0; u16 unk2; u16 unk4; u16 unk6; u16 unk8; u8 unkA; u8 unkB; u16 unkC; u16 unkE; u8 unk10; u8 unk11; u8 unk12; u8 unk13; } GlbRec12FB0;
typedef struct GlbRec1DA8 { u8 unk0; u8 pad1[0x11]; u8 unk12; u8 unk13; u8 unk14; u8 unk15; u16 unk16[5]; u8 unk20; u8 unk21; GlbPartEntry unk22[6]; GlbPartEntry unk3A[6]; u16 unk52[10]; u8 unk66[11]; u8 pad71[3]; s32 unk74; s32 unk78; } GlbRec1DA8;
typedef struct GlbRec144C8 { u8 unk0; u8 pad1[0xD]; u8 unkE; u8 padF; u16 unk10[6]; u16 unk1C[28]; u16 unk54[14]; } GlbRec144C8;
typedef struct GlbRec116D8 { u8 unk0; u8 pad1[0x17]; u8 unk18; u8 unk19; u8 unk1A; u8 unk1B; u8 unk1C[3]; u8 unk1F; u8 unk20; u8 unk21; } GlbRec116D8;
typedef struct GlbRec1880 { u8 unk0; u8 pad1[0xD]; u8 unkE; u8 unkF; s32 unk10; u16 unk14[6]; u16 unk20[28]; u16 unk58[14]; u8 unk74; u8 unk75; u16 unk76; } GlbRec1880;
typedef struct GlbData { s32 unk0; u16 unk4[983]; u8 unk7B2[983]; u8 unkB89[6]; u8 unkB8F; GlbRecB90 unkB90[6]; GlbRecBD8 unkBD8[45]; GlbRec1880 unk1880[11]; GlbRec1DA8 unk1DA8[11]; GlbRec22FC unk22FC[983]; GlbRecBC94 unkBC94[131]; u8 padBFA6[2]; GlbRecBFA8 unkBFA8[440]; GlbRecF6A8 unkF6A8[412]; GlbRec116D8 unk116D8[70]; GlbRec12024 unk12024[111]; u8 pad12F51; u8 unk12F52; u8 unk12F53; u16 unk12F54[4]; u16 unk12F5C; u8 unk12F5E; u8 pad12F5F; GlbRec12F60 unk12F60[5]; GlbRec12FB0 unk12FB0[270]; GlbRec144C8 unk144C8[270]; GlbRec1BAE8 unk1BAE8[270]; u8 playHour; u8 playMinute; u8 playSecond; u8 unk22463[270]; u8 unk22571; u8 unk22572; u8 unk22573; u8 unk22574; u8 unk22575; u8 unk22576; u8 unk22577; u8 unk22578; u8 pad22579; u16 unk2257A; s32 unk2257C[3]; s32 unk22588[3]; s32 unk22594[3]; s32 unk225A0[3]; u8 unk225AC; u8 unk225AD; u8 unk225AE; u8 unk225AF; u8 unk225B0; u8 pad225B1[3]; s32 unk225B4[175]; u16 unk22870; u16 unk22872; u16 unk22874; u8 pad22876[2]; s32 unk22878; s32 unk2287C; u8 unk22880[683]; u8 pad22B2B; s32 unk22B2C; s32 unk22B30; GlbRec22B34 unk22B34[27]; u8 unk22C78; u8 unk22C79[6]; u8 unk22C7F[6][2]; u8 pad22C8B; u16 unk22C8C[6][2]; u16 unk22CA4[6][2]; u16 unk22CBC[6][2]; u16 unk22CD4[6][2]; u16 unk22CEC[2]; u16 unk22CF0[6][2]; u16 unk22D08[2]; u16 unk22D0C[2]; u16 unk22D10[2]; u16 unk22D14[2]; u8 unk22D18; u8 pad22D19; u16 unk22D1A; u16 unk22D1C; u16 unk22D1E; u8 unk22D20; u8 unk22D21; u8 unk22D22; u8 unk22D23; u16 unk22D24; u8 pad22D26[2]; s32 unk22D28; s8 unk22D2C; u8 unk22D2D[6]; u8 pad22D33; s32 unk22D34[3]; } GlbData;
#define GLB_DATA ((GlbData *)0x01FDD000)
extern void CHARFACE_DelTexture(void);
extern Task *D_00577680;
extern s32 CHARFACE_IsEndLoad(void);
extern void func_00516C20(Task *task);
typedef struct CharFaceWork { u8 state; u8 pad1[3]; s32 unk4; s32 unk8; s32 readId; } CharFaceWork;
extern void CHARFACE_LoadStart(void);
extern s32 D_00587B3C;
extern s32 ENCRADAR_RegistCheck(void);
extern void EVMF_SetInsVal(void);
extern void EVMF_SetInsWord(void);
extern Task *D_00589ED4;
extern s32 EVPF_PachiQuery(void);
extern void func_00570300(void);
extern void EVPF_PachiStop(void);
extern Task *D_00589ED0;
extern s32 EVPF_PakQuery(void);
extern void func_005308A8(void);
extern void FMAP_PreloadObjCancelAll(void);
extern Task *FMAP_glb_task_info;
extern void FMAP_TaskInit(void);
extern void FMAP_TaskStatusChk(void);
extern void FMAP_TaskSleep(void);
extern s32 FMAP_glb_task_saki_info;
extern s32 FMAP_sakiyomi_closeIsEnd(void);
extern s32 FMMF_FMapMainQuery(void);
#define GLB_ITEM_INFONO(row) (*(u16 *)&(row)->data[0x231C])
typedef struct GlbItemRow { u8 data[0x28]; } GlbItemRow;
#define GLB_FIXED_BASE 0x01FDD000
#define GLB_ITEM_ROW(no) ((GlbItemRow *)GLB_FIXED_BASE + (no))
typedef struct GlbEquipRow { u8 data[0x20]; } GlbEquipRow;
#define GLB_EQUIP_JOINT(infoNo) (((GlbEquipRow *)GLB_FIXED_BASE)[infoNo].data[0xBFB6])
#define GLB_ITEM_KIND(row) ((row)->data[0x231B])
extern s32 GLB_CheckItemAdd(s32 itemNo);
typedef struct GlbItemRowH { u16 data[0x14]; } GlbItemRowH;
#define GLB_ITEM_INFONO_OF(no) (((GlbItemRowH *)GLB_FIXED_BASE)[no].data[0x231C / 2])
typedef struct GlbWeaponRowH { u16 data[0xA]; } GlbWeaponRowH;
#define GLB_PARTS_EXSOBI(infoNo) (((GlbWeaponRowH *)GLB_FIXED_BASE)[infoNo].data[0xF6B6 / 2])
extern void GLB_SetCharaUnitExSobi(LdmsUnitModel *unit);
typedef struct GlbUnitSobi { u16 ichi; u16 itemNo; } GlbUnitSobi;
typedef struct GlbCharaUnit { u8 pad0[0x12]; u8 unk12; u8 unk13; u8 unk14; s8 unk15; s16 unk16; s16 unk18; s16 unk1A; s16 unk1C; s16 unk1E; u8 pad20[2]; GlbUnitSobi sobi[6]; u8 pad3A[0x18]; u16 parts[6]; u16 weapons[4]; u8 pad66[0x16]; } GlbCharaUnit;
typedef struct GlbEquipInfo { u8 pad0[8]; u16 unk8; u16 unkA; u16 unkC; u8 unkE; u8 unkF; u8 pad10[0x10]; } GlbEquipInfo;
typedef struct GlbPartsInfo { u8 pad0[2]; s16 unk2; s8 unk4; u8 pad5; s16 unk6; s16 unk8; s16 unkA; s16 unkC; u16 unkE; s32 unk10; } GlbPartsInfo;
typedef struct GlbItemInfo { u16 infoNo; u8 pad2[0x26]; } GlbItemInfo;
typedef struct GlbFixedData { u8 pad0[0x231C]; GlbItemInfo item[1001]; u8 padBF84[0x24]; GlbEquipInfo equip[440]; GlbPartsInfo parts[1]; } GlbFixedData;
#define GLB_FIXED ((GlbFixedData *)0x01FDD000)
static inline GlbFixedData *GLB_GetFixedData(void) { return GLB_FIXED; };
#define GLB_PARTS(no) (((GlbFixedData *)((u8 *)GLB_GetFixedData() + (no) * sizeof(GlbPartsInfo)))->parts[0])
#define GLB_ITEM(no) (&(&GLB_GetFixedData()->item[0])[no])
extern void GLB_SetCharaUnitSobiIchi(GlbCharaUnit *unit, s32 slot);
extern void GLB_SetCharaUnitStatus(GlbCharaUnit *unit);
typedef struct McWinWork { s32 state; s32 message; s32 key; s32 dataSize; s32 unk10; s32 unk14; s32 unk18; u8 unk1C; u8 unk1D; u8 unk1E; } McWinWork;
extern Task *D_00621000;
extern void MCW_CloseMcWindow(void);
typedef struct McWinParam { u8 unk0; char text[0x100]; } McWinParam;
extern McWinParam gMCWIN_PARAM[];
extern void func_00549728(Task *task);
extern void MCW_OpenMcWindow(s32 message);
extern s32 MCW_OpenMcWindowIsEnd(void);
extern Task *D_00589658;
extern s32 MNMF_MapMenuMainQuery(void);
extern Task *D_006202C8;
extern void SL_EndGameDataLoad(void);
extern void SL_EndGameDataSave(void);
extern Task *D_006202C4;
extern void SL_EndSaveKakunin(void);
typedef struct WinPadWork { s16 unk0; s16 unk2; s16 unk4; s16 unk6; s16 unk8; s16 cursor; } WinPadWork;
typedef struct ItemSortWinWork { u8 state; s8 fade; s8 cursorAnim; u8 pad3; WinPadWork pad; s32 closing; s32 result; s32 camera; } ItemSortWinWork;
extern void SL_GameDataLoadPadOn(void);
extern void SL_GameDataSavePadOn(void);
typedef struct SlLoadWork { s32 state; s32 nextState; s32 retryState; s32 stat; s32 padOn; s32 unk14; s32 unk18; } SlLoadWork;
extern s32 SL_GetGameDataLoadStat(void);
extern s32 SL_GetGameDataSaveStat(void);
extern u8 D_00620F88;
extern void SL_SlotSosaDispOn(void);
extern s32 D_006202DC;
extern s32 D_006202D8;
extern void func_00546B10(Task *task);
extern void SL_StartGameDataLoad(void);
typedef struct SlSaveWork { s32 unk0; s32 nextState; s32 retryState; s32 stat; s32 padOn; s32 unk14; s32 unk18; s32 unk1C; s16 unk20; s16 unk22; } SlSaveWork;
extern void func_00547AC8(Task *task);
extern void SL_StartGameDataSave(s16 arg0, s16 arg1);
typedef struct SlKakuninWork { s32 state; s32 stat; s32 padOn; s32 unkC; } SlKakuninWork;
extern void func_00547470(Task *task);
extern void SL_StartSaveKakunin(void);
extern s32 D_00585BBC;
extern s32 SMENU_IsEndLoad(void);
extern void SMENU_LoadInit(void);
extern s32 SNTEND_IsEndLoad(void);
extern s32 D_006210B0;
extern s32 SUBGAMEN_IsEndLoad(void);
extern s32 win_texHTop;
extern void *func_683230(void *file, s32 index);
extern u8 D_006463B2;
extern void func_0051C8F0(void);
extern u8 *func_0053B9C0(void *data, s32 index);
extern Task *D_0061EDB8;
typedef struct McCheckWork { s32 state; s32 nextState; s32 isEnd; s32 unkC; s32 message; } McCheckWork;
extern s32 func_0053C118(void);
extern Task *D_006202D4;
typedef struct SlFadeWork { s32 mode; s32 alpha; s32 done; } SlFadeWork;
extern void func_00543840(Task *task);
extern void func_00543730(s8 fadeOut);
extern s32 func_005438D8(void);
extern u8 *func_00546AF0(void *data, s32 index);
extern void func_00543928(u16 fileNo);
extern void func_00543CD8(void);
typedef struct SlSaveFileEntry { char path[0x40]; u16 year; u8 month; u8 day; u8 hour; u8 min; u8 sec; u8 slot; } SlSaveFileEntry;
extern SlSaveFileEntry D_006205E0[16];
extern void func_00543D50(void);
extern s32 D_005846B8;
extern char D_00620AB0[0x40];
typedef struct SlMcDate { u8 resv; u8 sec; u8 min; u8 hour; u8 day; u8 month; u16 year; } SlMcDate;
typedef struct SlMcDirEntry { SlMcDate created; SlMcDate modified; u32 size; u16 attr; u16 unk16; u32 unk18; u32 unk1C; char name[0x20]; } SlMcDirEntry;
extern SlMcDirEntry D_0061F180[16];
extern SlMcDirEntry D_0061F580[6];
extern s32 D_0061F9C0;
extern char *strcpy(char *dst, const char *src);
extern void func_00543D88(void);
typedef struct SlFileHead { u8 unk0; char unk1[0xE]; char unkF[0x12]; u8 unk21; u8 unk22; u8 unk23; u8 unk24; u8 pad25; s16 unk26; u8 unk28; u8 unk29; u8 unk2A; u8 unk2B; u8 unk2C; u8 unk2D; } SlFileHead;
extern u8 D_0061F980[0x40];
extern SlFileHead D_00620300[];
extern char *strcat(char *dst, const char *src);
extern u8 D_00620AF0;
extern s32 func_00543DC0(void);
extern void func_00544308(void);
typedef struct SlPortSelWork { s32 state; s32 result; s32 cursor; s32 slot; s32 done; u8 pad14[0x14C]; } SlPortSelWork;
extern void func_005446F0(Task *task);
extern Task *D_006202CC;
extern void func_00544640(void);
extern s32 func_00544698(s32 *result);
extern u8 D_00620C08[2][0x1E];
extern B3dRGBA D_00584668[4];
extern u8 D_00620B78[2][0x48];
typedef struct WinNormalParam { s32 unk0; s32 unk4; s32 unk8; s32 unkC; s32 unk10; s32 unk14; s32 unk18; s32 unk1C; s32 unk20; s32 unk24; s32 unk28; s32 unk2C; s32 unk30; s32 unk34; u8 *unk38; u8 *unk3C; } WinNormalParam;
extern void func_6855B0(WinNormalParam *param);
extern WinNormalParam D_00620AF8[2];
extern void func_684F10(WinNormalParam *param);
typedef struct SlLastSaveInfo { u8 pad0[0x25AD]; u8 unk25AD; u8 unk25AE; u8 pad25AF[0x2C1]; s16 unk2870; u8 pad2872[0x4B0]; u8 unk2D22; u8 pad2D23[9]; u8 slot; u8 unk2D2D; u8 unk2D2E; u8 unk2D2F; u8 unk2D30; u8 unk2D31; u8 unk2D32; } SlLastSaveInfo;
#define SL_LAST_SAVE ((SlLastSaveInfo *)0x01FFD000)
extern Task *D_006202D0;
extern u8 D_00620AF1;
extern void func_005454D8(Task *task);
typedef struct SlFileListWork { s32 state; s32 unk4; s32 unk8; s32 top; s32 cursor; s32 result; s32 unk18; s32 mode; } SlFileListWork;
extern s32 func_00549460(void);
extern void func_00544BD8(s32 mode);
extern void func_6858E0(WinNormalParam *param);
extern WinNormalParam D_00620C48[];
extern void func_00544D98(void);
extern s32 func_00544EE0(void);
extern B3dRGBA D_00584678[4][4];
extern void func_00544F00(void);
extern void func_005451F0(void);
extern s32 D_006202E0;
extern s32 D_006202E8;
extern s32 func_00544EC8(void);
extern s32 D_006202E4;
extern void func_68DB08(void);
extern s32 MCW_GetMcWindowKey(void);
extern s32 MCW_CloseMcWindowIsEnd(void);
extern char D_0061F9C8[];
extern void func_00549370(void);
extern s8 D_00620F87;
extern void func_68D610(s32 msgNo, s32 *args);
extern s32 func_68DB20(void);
extern void func_68D2A0(s32 msgNo, s32 *args);
extern s32 func_005485F8(s32 overwrite, s16 arg1, s16 arg2);
extern u8 *func_00549220(void);
extern u8 D_00620F86;
extern u8 D_00621048[];
extern u8 D_00621090[];
extern WinNormalParam D_00621008;
typedef struct SubMainWork { s16 unk0; s16 unk2; s16 unk4; s16 unk6; u16 unk8; s16 unkA; u16 unkC; s16 unkE; u8 pad10[2]; s16 unk12; u16 unk14; u16 unk16; u16 unk18; u16 unk1A; u16 unk1C; u8 pad1E[2]; s16 unk20; s16 unk22; s8 unk24; s8 unk25; u8 unk26; u8 pad27; s32 unk28; s32 unk2C; s32 unk30[3]; u8 pad3C[0xC]; s32 unk48[3]; s32 unk54; s16 unk58; u8 pad5A[2]; } SubMainWork;
extern s32 (*D_00587150[])(SubMainWork *work);
extern void func_0054B0C8(Task *task);
extern void func_0054F728(void);
extern void func_0054F870(void);
extern Task *D_00585C74;
extern s32 func_0054FB20(void);
extern void func_0054FB30(void);
extern void func_0054FBC0(void);
extern s32 (*D_00589D80[])(SubMainWork *work);
extern void func_00567B70(Task *task);
/* END */

#endif
