
// ===== DISC_SysInit @ 00109128

void DISC_SysInit(void)

{
  undefined4 *puVar1;
  long lVar2;
  undefined2 *puVar3;
  undefined1 *puVar4;
  int iVar5;
  int iVar6;
  undefined *puVar7;
  undefined **ppuVar8;
  undefined4 uStack_a0;
  undefined4 uStack_9c;
  undefined4 uStack_98;
  undefined4 uStack_94;
  undefined4 uStack_90;
  char acStack_80 [16];
  
  iVar5 = 0;
  memset(&uStack_a0,0,0x14);
  uStack_94 = 1;
  uStack_98 = 0xff;
  uStack_a0 = 0;
  uStack_9c = 0;
  uStack_90 = 0;
  ADXPS2_SetupDvdFs(&uStack_a0);
  memset(&DAT_003d7948,0,0x10);
  DAT_003d7948 = s__0flistdv_dir_003b3878;
  DAT_003d794c = 0x20;
  DAT_003d7954 = 0x668;
  DAT_003d7950 = malloc(0x668);
  ADXPS2_LoadFcacheDvd(0x3d7948);
  ADXPS2_SetOutputDebugLevel(2);
  DAT_00437d60 = 0;
  ADXM_SetupThrd(0);
  AddIntcHandler(2,0x1090e8,0);
  EnableIntc(2);
  ADXPS2_SetupVoice(2,0);
  ADXT_Init();
  puVar7 = &DAT_003cac7c;
  ppuVar8 = &afsname;
  puVar4 = &DAT_003cac7a;
  do {
    ADXF_LoadPartitionNw(iVar5,*ppuVar8,0,puVar7);
    ppuVar8 = ppuVar8 + 1;
    *puVar4 = (char)iVar5;
    acStack_80[iVar5] = '\0';
    puVar4 = puVar4 + 0xcc40;
    iVar5 = iVar5 + 1;
    puVar7 = puVar7 + 0xcc40;
  } while (iVar5 < 1);
  do {
    iVar5 = 0;
    ADXM_ExecMain();
    do {
      lVar2 = ADXF_GetPtStat(iVar5);
      if (lVar2 == 3) {
        acStack_80[iVar5] = '\x01';
      }
      iVar5 = iVar5 + 1;
    } while (iVar5 < 1);
    iVar5 = 0;
    if (acStack_80[0] != '\0') {
      for (iVar5 = 1; (iVar5 < 1 && (acStack_80[iVar5] != '\0')); iVar5 = iVar5 + 1) {
      }
    }
  } while (iVar5 != 1);
  iVar5 = 0;
  puVar3 = &DAT_003cac78;
  iVar6 = 0;
  do {
    iVar6 = iVar6 + -1;
    iVar5 = iVar5 + *(int *)(puVar3 + 6);
    *puVar3 = (short)iVar5;
    puVar3 = puVar3 + 0x6620;
  } while (-1 < iVar6);
  iVar5 = 9;
  puVar3 = &DAT_003cac64;
  do {
    *puVar3 = 0xffff;
    iVar5 = iVar5 + -1;
    *(undefined1 *)(puVar3 + 1) = 0xff;
    *(undefined1 *)((int)puVar3 + 3) = 0;
    *(undefined4 *)(puVar3 + 4) = 0;
    *(undefined1 *)(puVar3 + 2) = 0;
    *(undefined1 *)((int)puVar3 + 5) = 0;
    *(undefined1 *)(puVar3 + 3) = 0;
    *(undefined1 *)((int)puVar3 + 7) = 0;
    *(undefined4 *)(puVar3 + 6) = 0;
    *(undefined4 *)(puVar3 + 8) = 0;
    puVar3 = puVar3 + -10;
  } while (-1 < iVar5);
  iVar5 = 9;
  do {
    puVar4 = (undefined1 *)((int)&DAT_003d78c0 + iVar5);
    iVar5 = iVar5 + -1;
    *puVar4 = 0;
  } while (-1 < iVar5);
  iVar5 = 0x13;
  puVar3 = &DAT_003d791c;
  do {
    *puVar3 = 0xffff;
    iVar5 = iVar5 + -1;
    puVar3[1] = 0;
    puVar3 = puVar3 + -2;
  } while (-1 < iVar5);
  iVar5 = 0;
  puVar1 = (undefined4 *)&DAT_003d78b8;
  do {
    *puVar1 = 0;
    iVar5 = iVar5 + -1;
    *(undefined1 *)(puVar1 + 1) = 0;
    puVar1 = puVar1 + -2;
  } while (-1 < iVar5);
  DAT_003d793c = 0;
  DAT_003d7940 = 10;
  DAT_003d7941 = 0;
  DAT_003d7942 = 0;
  DAT_00437d64 = 0;
  DAT_003d7928 = 1;
  DAT_003d7924 = 1;
  DAT_003d7938 = CreateSema(0x3d7920);
  return;
}


