// ref to 00106110 from 00100660 in GAME_Main

// ===== FUN_00106788 @ 00106788

void FUN_00106788(undefined4 *param_1,undefined4 param_2)

{
  param_1[3] = param_2;
  param_1[2] = 0;
  param_1[1] = &DAT_003cab68;
  *param_1 = &DAT_003cab68;
  DAT_003cab68 = param_1;
  DAT_003cab74 = 0x10;
  DAT_003cab70 = 1;
  DAT_003cab6c = param_1;
  return;
}



// ===== FUN_001067c0 @ 001067c0

undefined4 * FUN_001067c0(int param_1)

{
  undefined4 uVar1;
  int iVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  int iVar5;
  
  iVar5 = (param_1 + 0x7fU & 0xffffff80) + 0x80;
  if (DAT_003cab6c != &DAT_003cab68) {
    iVar2 = DAT_003cab6c[2];
    puVar4 = DAT_003cab6c;
    while( true ) {
      if (iVar2 == 0) {
        if (iVar5 <= (int)puVar4[3]) {
          if (puVar4[3] - iVar5 < 0x80) {
            puVar4[2] = 1;
          }
          else {
            puVar3 = (undefined4 *)((int)puVar4 + iVar5);
            puVar3[2] = 0;
            puVar3[3] = puVar4[3] - iVar5;
            puVar4[3] = iVar5;
            puVar4[2] = 1;
            *(undefined4 **)puVar4[1] = puVar3;
            uVar1 = puVar4[1];
            *puVar3 = puVar4;
            puVar3[1] = uVar1;
            puVar4[1] = puVar3;
          }
          return puVar4 + 0x20;
        }
        puVar4 = (undefined4 *)puVar4[1];
      }
      else {
        puVar4 = (undefined4 *)puVar4[1];
      }
      if (puVar4 == &DAT_003cab68) break;
      iVar2 = puVar4[2];
    }
  }
  return (undefined4 *)0x0;
}



// ===== FUN_00106860 @ 00106860

void FUN_00106860(int param_1)

{
  int iVar1;
  int iVar2;
  
  iVar2 = param_1 + -0x80;
  if (*(int *)(*(int *)(param_1 + -0x80) + 8) == 0) {
    *(undefined4 *)(*(int *)(param_1 + -0x80) + 4) = *(undefined4 *)(param_1 + -0x7c);
    **(undefined4 **)(param_1 + -0x7c) = *(undefined4 *)(param_1 + -0x80);
    *(int *)(*(int *)(param_1 + -0x80) + 0xc) =
         *(int *)(*(int *)(param_1 + -0x80) + 0xc) + *(int *)(param_1 + -0x74);
    iVar2 = *(int *)(param_1 + -0x80);
  }
  iVar1 = *(int *)(iVar2 + 4);
  if (*(int *)(iVar1 + 8) == 0) {
    *(int *)(iVar2 + 0xc) = *(int *)(iVar2 + 0xc) + *(int *)(iVar1 + 0xc);
    **(int **)(iVar1 + 4) = iVar2;
    *(undefined4 *)(iVar2 + 4) = *(undefined4 *)(*(int *)(iVar2 + 4) + 4);
  }
  *(undefined4 *)(iVar2 + 8) = 0;
  return;
}



// ===== SYS_ResizeDLLBuf @ 00106710

void SYS_ResizeDLLBuf(undefined4 param_1)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  int iVar3;
  undefined4 *puVar4;
  
  DAT_003cab60 = 0;
  DAT_003cab64 = &DAT_003ca960;
  puVar4 = &DAT_003cab50;
  iVar3 = 0x1e;
  puVar2 = &DAT_003cab40;
  do {
    *puVar2 = puVar4;
    puVar1 = DAT_003cab6c;
    iVar3 = iVar3 + -1;
    puVar2 = puVar2 + -4;
    puVar4 = puVar4 + -4;
  } while (-1 < iVar3);
  DAT_003cab50 = 0;
  DAT_003cab6c[3] = param_1;
  puVar1[1] = &DAT_003cab68;
  *puVar1 = &DAT_003cab68;
  puVar1[2] = 0;
  DAT_003cab68 = DAT_003cab6c;
  return;
}



// ===== SYS_GetDLLFileSize @ 00106928

int SYS_GetDLLFileSize(int param_1)

{
  int *piVar1;
  int iVar2;
  
  iVar2 = 0;
  piVar1 = &dll_fileInfo;
  do {
    iVar2 = iVar2 + 1;
    if (*piVar1 == param_1) {
      return piVar1[1];
    }
    piVar1 = piVar1 + 2;
  } while (iVar2 < 8);
  return 0;
}



// ===== SYS_DelDLL @ 001062b8

void SYS_DelDLL(int param_1,int param_2)

{
  undefined4 *puVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = 0;
  if (0 < param_2) {
    do {
      iVar2 = iVar3 * 4;
      iVar3 = iVar3 + 1;
      for (puVar1 = DAT_003cab60; puVar1 != (undefined4 *)0x0; puVar1 = (undefined4 *)*puVar1) {
        if (puVar1[2] == *(int *)(iVar2 + param_1)) {
          if (*(char *)((int)puVar1 + 0xf) == '\0') {
            *(undefined1 *)((int)puVar1 + 0xf) = 1;
          }
          else {
            PS2_SysError3(0x3b3520,puVar1[2],0,0,0);
          }
          if (puVar1 != (undefined4 *)0x0) goto LAB_00106374;
          break;
        }
      }
      PS2_SysError3(0x3b3548,*(undefined4 *)(iVar2 + param_1),0,0,0);
LAB_00106374:
    } while (iVar3 < param_2);
  }
  return;
}



// ===== SYS_IsReadyDLL @ 001063b0

undefined4 SYS_IsReadyDLL(int *param_1,int param_2)

{
  int iVar1;
  undefined4 *puVar2;
  int iVar3;
  
  iVar3 = 0;
  if (0 < param_2) {
    do {
      for (puVar2 = DAT_003cab60; puVar2 != (undefined4 *)0x0; puVar2 = (undefined4 *)*puVar2) {
        if (puVar2[2] == *param_1) {
          if (*(char *)(puVar2 + 3) != '\x02') {
            return 0;
          }
          if (puVar2 != (undefined4 *)0x0) goto LAB_00106440;
          iVar1 = *param_1;
          goto LAB_00106428;
        }
      }
      iVar1 = *param_1;
LAB_00106428:
      PS2_SysError3(0x3b3568,iVar1,0,0,0);
LAB_00106440:
      iVar3 = iVar3 + 1;
      param_1 = param_1 + 1;
    } while (iVar3 < param_2);
  }
  return 1;
}



// ===== GAME_Main @ 001003f0

void GAME_Main(int param_1)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  byte bVar3;
  char cVar4;
  short sVar5;
  undefined1 *puVar6;
  long lVar7;
  undefined4 *puVar8;
  int iVar9;
  undefined1 uStack_60;
  byte bStack_5f;
  byte bStack_5e;
  byte bStack_5d;
  byte bStack_5b;
  byte bStack_5a;
  byte bStack_59;
  
  bVar3 = bRam01fff5ae;
  puVar1 = *(undefined1 **)(param_1 + 4);
  switch(*puVar1) {
  case 0:
    SYS_SetValResetKyokaFlag(0);
    iVar9 = 5;
    bRam01fff5ae = 0;
    bRam01fff5ad = 0;
    sceCdReadClock(&uStack_60);
    RND_Randomize((uint)bStack_5f << 0x1a | (uint)bStack_5e << 0x14 | (uint)bStack_5d << 0xf |
                  (uint)bStack_5b << 10 | (uint)bStack_5a << 6 | bStack_59 & 0x3f);
    SWEF_SwEffectReset();
    puVar6 = &DAT_0028530d;
    do {
      *puVar6 = 0xff;
      iVar9 = iVar9 + -1;
      puVar6 = puVar6 + -1;
    } while (-1 < iVar9);
    iVar9 = 0x4e;
    puVar8 = &DAT_00516928;
    do {
      *puVar8 = 0xffffffff;
      iVar9 = iVar9 + -1;
      puVar8 = puVar8 + -1;
    } while (-1 < iVar9);
    GAME_PlayTimeCountStop();
    DAT_003c9b10 = 0;
    *puVar1 = 1;
    break;
  case 1:
    lVar7 = SNDDRV_RegistSndData_SYS(0x13e);
    if (lVar7 == 0) {
      *puVar1 = 2;
    }
    break;
  case 2:
    lVar7 = SNDDRV_RegistEndChk(0x13e);
    if (lVar7 == 1) {
      *puVar1 = 3;
    }
    break;
  case 3:
    sVar5 = _DISC_RegistReadFile(0xb,4,puVar1 + 8);
    *(short *)(puVar1 + 2) = sVar5;
    if (sVar5 != -1) {
      *puVar1 = 4;
    }
    break;
  case 4:
    lVar7 = DISC_ReadEndChk(puVar1[2]);
    if (lVar7 == 1) {
      SYS_MakeDLLFileInfo(puVar1 + 8);
      *puVar1 = 5;
    }
    break;
  case 5:
    LDBN_TaskStart(0xff);
    LDBN_SetBone(1);
    LDMS_Init();
    LDBA_Init();
    LDBE_Init();
    *puVar1 = 6;
    break;
  case 6:
    lVar7 = LDBN_IsEnd();
    if (lVar7 == 1) {
      LDBN_TaskClose();
      *puVar1 = 7;
    }
    break;
  case 7:
    FONT_LoadStart();
    *puVar1 = 8;
    break;
  case 8:
    lVar7 = FONT_IsEndLoad();
    if (lVar7 != 0) {
      *puVar1 = 9;
      bRam01fff5ae = 0;
      bRam01fff5ad = 0;
      *(undefined4 *)(puVar1 + 4) = DAT_00285720;
    }
    break;
  case 9:
    SYS_RgstDLL(puVar1 + 4,1,0);
    *puVar1 = 10;
    break;
  case 10:
    lVar7 = SYS_IsReadyDLL(puVar1 + 4,1);
    if (lVar7 == 1) {
      *puVar1 = (&DAT_00285740)[bRam01fff5ae];
    }
    break;
  case 0xb:
    GAME_PlayTimeCountStop();
    DAT_003c9b10 = 0;
    SYS_VsyncWakeUp(2);
    B3D_VsyncCntSet(2);
    EvtInit(0x2854a0,0x1fff5b4);
    func_0x00000000();
    func_0x00000000();
    *puVar1 = 0xc;
    break;
  case 0xc:
    lVar7 = func_0x00000000();
    if (lVar7 != 0) {
      func_0x00000000();
      iVar9 = 5;
      func_0x00000000(0);
      puVar8 = &DAT_00516808;
      do {
        iVar9 = iVar9 + -1;
        if (puVar8[-6] != -1) {
          B3D_DelTexture();
          B3D_DelTexture(*puVar8);
          puVar8[-6] = 0xffffffff;
          *puVar8 = 0xffffffff;
        }
        puVar8 = puVar8 + 1;
      } while (-1 < iVar9);
      *puVar1 = 0xd;
    }
    break;
  case 0xd:
    SYS_SetValResetKyokaFlag(1);
    bVar3 = bRam01fff5ae;
    bRam01fff5ae = bRam01fff5ad;
    bRam01fff5ad = bVar3;
    func_0x00000000(DAT_00285747);
    DAT_00285747 = 1;
    *puVar1 = 0x14;
    break;
  case 0xe:
    GAME_PlayTimeCountStop();
    bVar3 = bRam01fff5ae;
    bRam01fff5ae = bRam01fff5ad;
    bRam01fff5ad = bVar3;
    func_0x00000000();
    *puVar1 = 0x15;
    break;
  case 0xf:
    bRam01fff5ae = bRam01fff5ad;
    bRam01fff5ad = bVar3;
    func_0x00000000();
    *puVar1 = 0x16;
    break;
  case 0x10:
    bRam01fff5ae = bRam01fff5ad;
    bRam01fff5ad = bVar3;
    func_0x00000000();
    *puVar1 = 0x17;
    break;
  case 0x11:
    bRam01fff5ae = bRam01fff5ad;
    bRam01fff5ad = bVar3;
    func_0x00000000();
    *puVar1 = 0x18;
    break;
  case 0x12:
    bRam01fff5ae = bRam01fff5ad;
    bRam01fff5ad = bVar3;
    func_0x00000000();
    *puVar1 = 0x19;
    break;
  case 0x13:
    bRam01fff5ae = bRam01fff5ad;
    bRam01fff5ad = bVar3;
    func_0x00000000();
    *puVar1 = 0x1a;
    break;
  case 0x14:
    lVar7 = func_0x00000000();
    if (lVar7 != 0) {
      SYS_DelDLL(puVar1 + 4,1);
      *(undefined4 *)(puVar1 + 4) = (&DAT_00285720)[bRam01fff5ae];
      GAME_PlayTimeCountStart();
      *puVar1 = 9;
    }
    break;
  case 0x15:
    lVar7 = func_0x00000000();
    if (lVar7 == 0) break;
    goto LAB_00100984;
  case 0x16:
    lVar7 = func_0x00000000();
    goto joined_r0x001008e8;
  case 0x17:
    lVar7 = func_0x00000000();
    goto joined_r0x001008e8;
  case 0x18:
    lVar7 = func_0x00000000();
joined_r0x001008e8:
    if (lVar7 != 0) break;
    goto LAB_00100984;
  case 0x19:
    cVar4 = func_0x00000000();
    if (2 < (byte)(cVar4 - 1U)) break;
    goto LAB_00100984;
  case 0x1a:
    lVar7 = func_0x00000000();
    if (lVar7 != 1) break;
LAB_00100984:
    SYS_DelDLL(puVar1 + 4,1);
    uVar2 = (&DAT_00285720)[bRam01fff5ae];
    *puVar1 = 9;
    *(undefined4 *)(puVar1 + 4) = uVar2;
  }
  if ((DAT_003c9b04 != '\0') && (uRam01fff460 != 0x3b63)) {
    DAT_003c9b08 = SYS_GetVsyncCnt();
    DAT_003c9b10 = DAT_003c9b10 + (DAT_003c9b08 - DAT_003c9b0c);
    if (0x3c < DAT_003c9b10) {
      DAT_003c9b10 = DAT_003c9b10 - 0x3c;
      cRam01fff462 = cRam01fff462 + '\x01';
    }
    DAT_003c9b0c = DAT_003c9b08;
    if (cRam01fff462 == '<') {
      cRam01fff462 = '\0';
      cVar4 = uRam01fff460._1_1_ + '\x01';
      uRam01fff460 = CONCAT11(cVar4,(char)uRam01fff460);
      if (cVar4 == '<') {
        uRam01fff460 = (ushort)(byte)((char)uRam01fff460 + 1);
      }
    }
  }
  return;
}


