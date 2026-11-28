// ref to 003b38a8 from 003b38c0 in ?
// ref to 003b38b8 from 0010bb44 in FUN_0010bae8
// ref to 003b38b8 from 003b38c8 in ?

// ===== FUN_0010bae8 @ 0010bae8

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_0010bae8(void)

{
  char cVar1;
  int iVar2;
  void *__dest;
  undefined8 uVar3;
  long lVar4;
  undefined8 uVar5;
  undefined8 *puVar6;
  int iVar7;
  uint uVar8;
  int iVar9;
  short *psVar10;
  long unaff_s7;
  int iVar11;
  ulong in_hi;
  undefined8 uStack_c0;
  undefined *puStack_b8;
  int iStack_b0;
  uint uStack_ac;
  int iStack_a8;
  
  psVar10 = &DAT_003cabb0;
  iVar11 = 0;
  uStack_c0 = _PTR_PTR_003b38c0;
  puStack_b8 = PTR_PTR_003b38c8;
  uStack_ac = 0;
  iStack_b0 = 0;
  iStack_a8 = -1;
  do {
    if ((((*psVar10 != -1) && (*(char *)((int)psVar10 + 5) == '\x03')) && ((char)psVar10[3] == '\0')
        ) && ((*(byte *)((int)psVar10 + 7) < 2 &&
              (cVar1 = FUN_0010c7a0((char)psVar10[2]), cVar1 == '\0')))) {
      uVar3 = FIFO_GetHandle(*psVar10);
      lVar4 = FIFO_GetAddress(uVar3);
      iVar9 = 0;
      if (lVar4 == 0) {
        do {
                    /* WARNING: Do nothing block with infinite loop */
        } while( true );
      }
      puVar6 = &uStack_c0;
      for (; iVar9 < 3; iVar9 = iVar9 + 1) {
        iVar2 = strncmp((char *)lVar4,*(char **)puVar6,4);
        puVar6 = (undefined8 *)((int)puVar6 + 4);
        if (iVar2 == 0) {
          cVar1 = (char)iVar9;
          iVar9 = *(int *)((char *)lVar4 + 8);
          goto LAB_0010bc24;
        }
      }
      iVar9 = *(int *)(psVar10 + 6);
      cVar1 = '\x03';
LAB_0010bc24:
      iVar2 = *(int *)((int)&DAT_003cabb8 + iVar11);
      if (iVar2 == iStack_a8) {
        iVar7 = *(ushort *)((int)&DAT_003cabb0 + iVar11) + 26000;
        unaff_s7 = FIFO_GetMemory(iVar7,(long)iVar9);
        if (unaff_s7 == -1) goto LAB_0010be2c;
        unaff_s7 = FIFO_GetHandle(iVar7);
        FIFO_LockMemory(unaff_s7);
        __dest = (void *)FIFO_GetAddress(unaff_s7);
      }
      else {
        lVar4 = FUN_0010be78(iVar2);
        if (lVar4 < 0) {
          __dest = *(void **)((int)&DAT_003cabb8 + iVar11);
        }
        else {
          iVar7 = (int)lVar4 * 8;
          if ((&DAT_003d78bc)[iVar7] == '\x01') goto LAB_0010be2c;
          (&DAT_003d78bc)[iVar7] = 1;
          __dest = *(void **)(&DAT_003d78b8 + (int)lVar4 * 4);
        }
      }
      uVar3 = FIFO_GetHandle(*psVar10);
      FIFO_LockMemory(uVar3);
      uVar5 = FIFO_GetAddress(uVar3);
      if (cVar1 == '\x01') {
        PS_DecRunlen(__dest,uVar5);
      }
      else if (cVar1 < '\x02') {
        if (cVar1 == '\0') {
          PS_DecZero(__dest,uVar5);
        }
      }
      else if (cVar1 == '\x02') {
        PS_DecSlide(__dest,uVar5);
      }
      else if (cVar1 == '\x03') {
        memcpy(__dest,(void *)uVar5,(long)iVar9);
      }
      *(undefined1 *)(psVar10 + 3) = 2;
      uVar8 = uStack_ac + iVar9;
      FIFO_UnLockMemory(uVar3);
      FIFO_OpenMemory(uVar3);
      if (iVar2 == iStack_a8) {
        FIFO_UnLockMemory(unaff_s7);
        if ((*(byte *)(psVar10 + 2) & 0xf) == 0xc) {
          FUN_0010c010((char)psVar10[1]);
        }
        else {
          iVar9 = 0;
          if (*(char *)((int)psVar10 + 3) != '\0') {
            lVar4 = (in_hi | 0x3cabb0) + (long)(iStack_b0 * 0x14);
            in_hi = (ulong)(int)((ulong)lVar4 >> 0x20);
            do {
              iVar9 = iVar9 + 1;
              FIFO_CloseMemory(unaff_s7);
            } while (iVar9 < (int)(uint)*(byte *)((int)lVar4 + 3));
          }
        }
      }
      uStack_ac = uVar8;
      if (0x17ffff < uVar8) {
        return 1;
      }
    }
LAB_0010be2c:
    psVar10 = psVar10 + 10;
    iVar11 = iVar11 + 0x14;
    iStack_b0 = iStack_b0 + 1;
    if (9 < iStack_b0) {
      return 0;
    }
  } while( true );
}



// ===== DISC_RegistTenkai @ 00109700

undefined1 DISC_RegistTenkai(short param_1,char param_2,int param_3)

{
  undefined1 uVar1;
  undefined8 uVar2;
  long lVar3;
  short *psVar4;
  int iVar5;
  int iVar6;
  
  psVar4 = &DAT_003d78d0;
  iVar5 = 0;
  do {
    if (param_1 == *psVar4) {
      if (param_2 == '\x01') {
        uVar2 = FIFO_GetHandle(*psVar4);
        FIFO_OpenMemory(uVar2);
        FUN_0010bf68(param_1);
        return 0;
      }
      if (param_2 == '\0') {
        iVar5 = -1;
        psVar4 = &DAT_003cabb0;
        iVar6 = 0;
        break;
      }
    }
    iVar5 = iVar5 + 1;
    psVar4 = psVar4 + 2;
    if (0x13 < iVar5) {
      return 0xfe;
    }
  } while( true );
  do {
    if (*psVar4 == param_1) {
      lVar3 = FUN_0010c7a0((char)psVar4[2]);
      if ((*(int *)(psVar4 + 4) == param_3) && (lVar3 == 0)) {
        if (*(byte *)((int)psVar4 + 7) < 2) {
          *(char *)((int)psVar4 + 3) = *(char *)((int)psVar4 + 3) + '\x01';
          goto LAB_001098a0;
        }
        if (*(byte *)((int)psVar4 + 7) < 5) {
          return 0xff;
        }
      }
    }
    else if ((*psVar4 == -1) && (iVar5 < 0)) {
      iVar5 = iVar6;
    }
    iVar6 = iVar6 + 1;
    psVar4 = psVar4 + 10;
  } while (iVar6 < 10);
  uVar1 = 0xfd;
  if (-1 < iVar5) {
    lVar3 = FUN_0010beb8();
    if (lVar3 == -1) {
      do {
                    /* WARNING: Do nothing block with infinite loop */
      } while( true );
    }
    iVar6 = iVar5 * 0x14;
    psVar4 = &DAT_003cabb0 + iVar5 * 10;
    *psVar4 = param_1;
    (&DAT_003cabb3)[iVar6] = 1;
    (&DAT_003cabb8)[iVar5 * 5] = param_3;
    (&DAT_003cabb5)[iVar6] = 1;
    (&DAT_003cabb2)[iVar6] = (char)lVar3;
    (&DAT_003cabb4)[iVar6] = (&DAT_003cabb4)[iVar6] | 4;
LAB_001098a0:
    FUN_0010bf68(param_1);
    uVar1 = (undefined1)psVar4[1];
  }
  return uVar1;
}



// ===== DISC_Main @ 0010b220

void DISC_Main(void)

{
  FUN_0010b280();
  FUN_0010c3d8();
  FUN_0010c658();
  FUN_0010b430();
  FUN_0010b8b8();
  FUN_0010bae8();
  if (DAT_003d7942 != '\0') {
    FUN_0010c0a0();
  }
  return;
}



// ===== SYS_InitDLL @ 00106048

void SYS_InitDLL(void)

{
  undefined4 *puVar1;
  int iVar2;
  undefined4 *puVar3;
  
  DAT_003cab60 = 0;
  DAT_003cab64 = &DAT_003ca960;
  puVar3 = &DAT_003cab50;
  iVar2 = 0x1e;
  puVar1 = &DAT_003cab40;
  do {
    *puVar1 = puVar3;
    iVar2 = iVar2 + -1;
    puVar1 = puVar1 + -4;
    puVar3 = puVar3 + -4;
  } while (-1 < iVar2);
  DAT_003cab50 = 0;
  FUN_00106788(0x516a00,0x210000);
  snInitDllSystem(0);
  return;
}



// ===== SYS_RgstDLL @ 00106110

void SYS_RgstDLL(int param_1,long param_2,undefined1 param_3)

{
  bool bVar1;
  int iVar2;
  undefined4 *puVar3;
  int iVar4;
  int iVar5;
  undefined4 *puVar6;
  undefined4 *puVar7;
  undefined4 *puVar8;
  undefined4 *puStack_a8;
  
  if (0 < param_2) {
    iVar2 = 1;
    iVar5 = 0;
    do {
      iVar4 = iVar2;
      puVar6 = (undefined4 *)0x0;
      puVar8 = (undefined4 *)0x0;
      if (DAT_003cab60 != (undefined4 *)0x0) {
        iVar2 = DAT_003cab60[2];
        puVar3 = DAT_003cab60;
        puVar7 = puVar8;
        while( true ) {
          puVar8 = puVar3;
          if (iVar2 == *(int *)(iVar5 * 4 + param_1)) {
            if (*(char *)((int)puVar8 + 0xf) == '\x01') {
              *(undefined1 *)((int)puVar8 + 0xf) = 0;
              puVar6 = puVar8;
              puStack_a8 = puVar7;
            }
            else {
              PS2_SysError3(0x3b34d0,iVar2,0,0,0);
            }
          }
          puVar3 = (undefined4 *)*puVar8;
          if (puVar3 == (undefined4 *)0x0) break;
          iVar2 = puVar3[2];
          puVar7 = puVar8;
        }
      }
      if (puVar6 == (undefined4 *)0x0) {
        if (DAT_003cab64 == (undefined4 *)0x0) {
          PS2_SysError3(0x3b34f8,*(undefined4 *)(iVar5 * 4 + param_1),0,0,0);
        }
        puVar3 = DAT_003cab64;
        puVar6 = DAT_003cab64 + 3;
        DAT_003cab64 = (undefined4 *)*DAT_003cab64;
        *(undefined1 *)puVar6 = 0;
        *(undefined1 *)((int)puVar3 + 0xf) = 0;
        puVar3[2] = *(undefined4 *)(iVar5 * 4 + param_1);
        *(undefined1 *)((int)puVar3 + 0xd) = param_3;
        bVar1 = DAT_003cab60 == (undefined4 *)0x0;
        puVar3[1] = 0;
        if (bVar1) {
          DAT_003cab60 = puVar3;
        }
        else {
          *puVar8 = puVar3;
        }
        *puVar3 = 0;
      }
      else {
        puVar3 = (undefined4 *)*puVar6;
        if (puVar3 != (undefined4 *)0x0) {
          if (puVar6 == DAT_003cab60) {
            DAT_003cab60 = puVar3;
          }
          else {
            *puStack_a8 = puVar3;
          }
          *puVar8 = puVar6;
          *puVar6 = 0;
        }
      }
      iVar2 = iVar4 + 1;
      iVar5 = iVar4;
    } while (iVar4 < (int)param_2);
  }
  return;
}



// ===== SYS_DLLMain @ 00106478

void SYS_DLLMain(void)

{
  char cVar1;
  byte bVar2;
  undefined2 uVar3;
  undefined4 *puVar4;
  undefined1 uVar5;
  undefined8 uVar6;
  long lVar7;
  undefined4 uVar8;
  undefined4 *puVar9;
  undefined4 *puVar10;
  
  puVar10 = (undefined4 *)0x0;
  if (DAT_003cab60 != (undefined4 *)0x0) {
    cVar1 = *(char *)((int)DAT_003cab60 + 0xf);
    puVar9 = DAT_003cab60;
    do {
      if (cVar1 == '\x01') {
        if (*(char *)(puVar9 + 3) == '\x01') {
          lVar7 = DISC_ReadEndChk(*(undefined1 *)((int)puVar9 + 0xe));
          if (lVar7 == 1) {
            uVar6 = DISC_GetFifoId(*(undefined2 *)(puVar9 + 2));
            uVar6 = FIFO_GetHandle(uVar6);
            FIFO_OpenMemory(uVar6);
            FIFO_FreeMemory(uVar6);
            cVar1 = *(char *)((int)puVar9 + 0xd);
          }
          else {
            DISC_ReadCancel(*(undefined1 *)((int)puVar9 + 0xe));
            cVar1 = *(char *)((int)puVar9 + 0xd);
          }
          if (cVar1 == '\0') {
LAB_0010653c:
            FUN_00106860(puVar9[1]);
          }
        }
        else if (*(char *)(puVar9 + 3) == '\x02') {
          snDllUnload(puVar9[1]);
          if (*(char *)((int)puVar9 + 0xd) == '\0') goto LAB_0010653c;
          if (*(char *)((int)puVar9 + 0xd) == '\x01') {
            uVar6 = DISC_GetFifoId(*(undefined2 *)(puVar9 + 2));
            uVar6 = FIFO_GetHandle(uVar6);
            FIFO_UnLockMemory(uVar6);
            FIFO_OpenMemory(uVar6);
            FIFO_FreeMemory(uVar6);
          }
        }
        if (puVar10 == (undefined4 *)0x0) {
          DAT_003cab60 = (undefined4 *)*puVar9;
        }
        else {
          *puVar10 = (undefined4 *)*puVar9;
        }
        puVar4 = (undefined4 *)*puVar9;
        *puVar9 = DAT_003cab64;
        DAT_003cab64 = puVar9;
      }
      else {
        puVar10 = puVar9;
        puVar4 = (undefined4 *)*puVar9;
      }
      puVar9 = puVar4;
      if (puVar9 == (undefined4 *)0x0) break;
      cVar1 = *(char *)((int)puVar9 + 0xf);
    } while( true );
  }
  if (DAT_003cab60 == (undefined4 *)0x0) {
    return;
  }
  bVar2 = *(byte *)(DAT_003cab60 + 3);
  puVar10 = DAT_003cab60;
  do {
    if (bVar2 == 1) {
      lVar7 = DISC_ReadEndChk(*(undefined1 *)((int)puVar10 + 0xe));
      if (lVar7 != 1) {
        puVar10 = (undefined4 *)*puVar10;
        goto LAB_001066e8;
      }
      if (*(char *)((int)puVar10 + 0xd) == '\x01') {
        uVar6 = DISC_GetFifoId(*(undefined2 *)(puVar10 + 2));
        uVar6 = FIFO_GetHandle(uVar6);
        FIFO_LockMemory(uVar6);
        uVar8 = puVar10[1];
      }
      else {
        uVar8 = puVar10[1];
      }
      lVar7 = snDllLoaded(uVar8,0);
      if (lVar7 != 0) {
        PS2_SysError3(0x3b35b8,lVar7,0,0,0);
      }
      *(undefined1 *)(puVar10 + 3) = 2;
LAB_001066e4:
      puVar10 = (undefined4 *)*puVar10;
    }
    else if (bVar2 < 2) {
      if (bVar2 == 0) {
        if (*(char *)((int)puVar10 + 0xd) == '\0') {
          if (puVar10[1] == 0) {
            uVar6 = SYS_GetDLLFileSize(puVar10[2]);
            lVar7 = FUN_001067c0(uVar6);
            puVar10[1] = (int)lVar7;
            if (lVar7 == 0) {
              PS2_SysError3(0x3b3590,puVar10[2],0,0,0);
            }
            uVar3 = *(undefined2 *)(puVar10 + 2);
          }
          else {
            uVar3 = *(undefined2 *)(puVar10 + 2);
          }
          uVar8 = puVar10[1];
LAB_00106658:
          uVar5 = _DISC_RegistReadFile(uVar3,4,uVar8);
          *(undefined1 *)((int)puVar10 + 0xe) = uVar5;
          cVar1 = *(char *)((int)puVar10 + 0xe);
        }
        else {
          if (*(char *)((int)puVar10 + 0xd) == '\x01') {
            uVar3 = *(undefined2 *)(puVar10 + 2);
            uVar8 = 0xffffffff;
            goto LAB_00106658;
          }
          cVar1 = *(char *)((int)puVar10 + 0xe);
        }
        if (cVar1 != -1) {
          *(undefined1 *)(puVar10 + 3) = 1;
        }
        goto LAB_001066e4;
      }
      puVar10 = (undefined4 *)*puVar10;
    }
    else {
      puVar10 = (undefined4 *)*puVar10;
    }
LAB_001066e8:
    if (puVar10 == (undefined4 *)0x0) {
      return;
    }
    bVar2 = *(byte *)(puVar10 + 3);
  } while( true );
}



// ===== SYS_MakeDLLFileInfo @ 001068e0

void SYS_MakeDLLFileInfo(uint *param_1)

{
  uint uVar1;
  int iVar2;
  uint *puVar3;
  
  iVar2 = 7;
  puVar3 = &DAT_00285bac;
  do {
    iVar2 = iVar2 + -1;
    uVar1 = *param_1 + 0x7f & 0xffffff80;
    *param_1 = uVar1;
    *puVar3 = uVar1;
    param_1 = param_1 + 1;
    puVar3 = puVar3 + 2;
  } while (-1 < iVar2);
  return;
}



// ===== snInitDllSystem @ 00132298

undefined4 snInitDllSystem(long param_1)

{
  int iVar1;
  int iVar2;
  
  DAT_00287cbc = &DAT_31415926;
  SN_LOADED_RELMODS = 0;
  if (param_1 != 0) {
    *(undefined4 *)param_1 = PTR_DAT_003850a0;
  }
  iVar2 = *(int *)(PTR_sn_dll_header_root_0028acc0 + 0x10);
  iVar1 = *(int *)(PTR_sn_dll_header_root_0028acc0 + 0xc);
  do {
    if (iVar2 == 0) {
      return 0;
    }
    if (*(byte *)(iVar1 + 10) < 2) {
      *(undefined1 *)(iVar1 + 0xb) = 0;
    }
    else {
      if (4 < *(byte *)(iVar1 + 10)) {
        return 7;
      }
      *(undefined1 *)(iVar1 + 0xb) = 1;
    }
    iVar2 = iVar2 + -1;
    iVar1 = iVar1 + 0xc;
  } while( true );
}



// ===== snDllLoaded @ 00132318

long snDllLoaded(undefined8 param_1,long param_2)

{
  long lVar1;
  undefined4 uVar2;
  int iVar3;
  
  if (param_2 != 0) {
    *(undefined4 *)param_2 = 0;
  }
  lVar1 = FUN_00131650(param_1);
  if (lVar1 == 0) {
    snAllBreaksOut();
    lVar1 = FUN_00131ef8(param_1,param_1);
    if (lVar1 == 0) {
      iVar3 = (int)param_1;
      if (param_2 == 0) {
        uVar2 = *(undefined4 *)(iVar3 + 0x14);
      }
      else if (*(int *)(iVar3 + 0x24) == 0) {
        uVar2 = *(undefined4 *)(iVar3 + 0x14);
      }
      else {
        *(undefined4 *)param_2 = *(undefined4 *)(iVar3 + 0x20);
        uVar2 = *(undefined4 *)(iVar3 + 0x14);
      }
      lVar1 = FUN_00132148(uVar2,param_1);
      snAllBreaksIn();
      if (lVar1 == 0) {
        snNotifyDebugger();
        lVar1 = 0;
        if (*(code **)(iVar3 + 0x18) != (code *)0x0) {
          (**(code **)(iVar3 + 0x18))();
          lVar1 = 0;
        }
      }
    }
    else {
      snAllBreaksIn();
    }
  }
  return lVar1;
}



// ===== snDllMove @ 001324e0

long snDllMove(undefined8 param_1,undefined8 param_2,long param_3)

{
  undefined4 uVar1;
  long lVar2;
  void *__dest;
  void *__src;
  
  if (param_3 != 0) {
    *(undefined4 *)param_3 = 0;
  }
  lVar2 = snDllUnload(param_2);
  if (lVar2 == 0) {
    __src = (void *)param_2;
    __dest = (void *)param_1;
    memcpy(__dest,__src,(long)*(int *)((int)__src + 0x2c));
    lVar2 = FUN_00131650(param_1);
    if (lVar2 == 0) {
      snAllBreaksOut();
      lVar2 = FUN_00131ef8(param_1,(int)__dest - (int)__src);
      if (lVar2 == 0) {
        if (*(code **)((int)__dest + 0x18) != (code *)0x0) {
          (**(code **)((int)__dest + 0x18))();
        }
        if (param_3 == 0) {
          uVar1 = *(undefined4 *)((int)__dest + 0x14);
        }
        else {
          *(undefined4 *)param_3 = *(undefined4 *)((int)__dest + 0x20);
          uVar1 = *(undefined4 *)((int)__dest + 0x14);
        }
        lVar2 = FUN_00132148(uVar1,param_1);
        snAllBreaksIn();
        if (lVar2 == 0) {
          snNotifyDebugger();
          lVar2 = 0;
        }
      }
      else {
        snAllBreaksIn();
      }
    }
  }
  return lVar2;
}



// ===== snDllGetFunctionAddress @ 001325d8

void snDllGetFunctionAddress(char *param_1)

{
  char cVar1;
  short sVar2;
  char *pcVar3;
  
  sVar2 = 0;
  cVar1 = *param_1;
  pcVar3 = param_1;
  while (cVar1 != '\0') {
    cVar1 = *pcVar3;
    pcVar3 = pcVar3 + 1;
    sVar2 = (short)cVar1 + sVar2 * 0x1f;
    cVar1 = *pcVar3;
  }
  FUN_001316a8(param_1,sVar2);
  return;
}


