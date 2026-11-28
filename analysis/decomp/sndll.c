
// ===== FUN_00131650 @ 00131650

undefined4 FUN_00131650(uint *param_1)

{
  undefined4 uVar1;
  
  if ((*param_1 & 0xffffff) != 0x524e53) {
    return 1;
  }
  uVar1 = 4;
  if (*(char *)((int)param_1 + 3) != '1') {
    return 2;
  }
  if ((param_1[10] - 1 & (uint)param_1) == 0) {
    uVar1 = 0;
  }
  return uVar1;
}



// ===== FUN_00131ef8 @ 00131ef8

undefined4 FUN_00131ef8(int param_1,int param_2)

{
  int iVar1;
  long lVar2;
  int *piVar3;
  int iVar4;
  
  if (*(int *)(param_1 + 4) != 0) {
    *(int *)(param_1 + 4) = *(int *)(param_1 + 4) + param_2;
  }
  if (*(int *)(param_1 + 0xc) != 0) {
    *(int *)(param_1 + 0xc) = *(int *)(param_1 + 0xc) + param_2;
  }
  if (*(int *)(param_1 + 0x14) != 0) {
    *(int *)(param_1 + 0x14) = *(int *)(param_1 + 0x14) + param_2;
  }
  if (*(int *)(param_1 + 0x18) != 0) {
    *(int *)(param_1 + 0x18) = *(int *)(param_1 + 0x18) + param_2;
  }
  if (*(int *)(param_1 + 0x1c) != 0) {
    *(int *)(param_1 + 0x1c) = *(int *)(param_1 + 0x1c) + param_2;
  }
  if (*(int *)(param_1 + 0x20) != 0) {
    *(int *)(param_1 + 0x20) = *(int *)(param_1 + 0x20) + param_2;
  }
  iVar4 = *(int *)(param_1 + 0x10);
  *(undefined4 *)(param_1 + 0x30) = 0;
  piVar3 = *(int **)(param_1 + 0xc);
  if (iVar4 != 0) {
    iVar1 = *piVar3;
    while( true ) {
      *(undefined1 *)((int)piVar3 + 0xb) = 0;
      *piVar3 = iVar1 + param_2;
      switch(*(undefined1 *)((int)piVar3 + 10)) {
      case 0:
        piVar3[1] = piVar3[1] + param_2;
        break;
      case 1:
        iVar1 = FUN_001316a8(*piVar3,(short)piVar3[2]);
        piVar3[1] = iVar1;
        break;
      case 2:
        piVar3[1] = piVar3[1] + param_2;
        lVar2 = FUN_00131bb8(piVar3);
        if (lVar2 == 0) {
          return 8;
        }
        break;
      case 3:
        piVar3[1] = piVar3[1] + param_2;
        FUN_00131c90(piVar3);
        break;
      case 4:
        lVar2 = FUN_00131bb8(piVar3);
        if (lVar2 == 0) {
          return 9;
        }
        break;
      default:
        return 7;
      }
      piVar3 = piVar3 + 3;
      iVar4 = iVar4 + -1;
      if (iVar4 == 0) break;
      iVar1 = *piVar3;
    }
  }
  iVar4 = *(int *)(param_1 + 8);
  piVar3 = *(int **)(param_1 + 4);
  while( true ) {
    if (iVar4 == 0) {
      piVar3 = *(int **)(param_1 + 0x20);
      for (iVar4 = *(int *)(param_1 + 0x24); iVar4 != 0; iVar4 = iVar4 + -1) {
        if (*piVar3 != 0) {
          *piVar3 = *piVar3 + param_2;
        }
        piVar3 = piVar3 + 1;
      }
      if (*(int *)(PTR_sn_dll_header_root_0028acc0 + 0x30) == 0) {
        *(int *)(PTR_sn_dll_header_root_0028acc0 + 0x30) = param_1;
      }
      else {
        for (iVar4 = *(int *)(PTR_sn_dll_header_root_0028acc0 + 0x30); *(int *)(iVar4 + 0x30) != 0;
            iVar4 = *(int *)(iVar4 + 0x30)) {
        }
        *(int *)(iVar4 + 0x30) = param_1;
      }
      FlushCache(0);
      FlushCache(2);
      return 0;
    }
    iVar1 = *piVar3;
    *piVar3 = param_2 + iVar1;
    lVar2 = FUN_00131758(param_2 + iVar1,piVar3[1] & 0xff,
                         *(int *)(((uint)piVar3[1] >> 8) * 0xc + *(int *)(param_1 + 0xc) + 4) +
                         piVar3[2]);
    iVar4 = iVar4 + -1;
    if (lVar2 == 0) break;
    piVar3 = piVar3 + 3;
  }
  return 10;
}



// ===== FUN_00132148 @ 00132148

undefined4 FUN_00132148(uint param_1,uint param_2)

{
  uint uVar1;
  uint *puVar2;
  int iVar3;
  uint *puVar4;
  
  uVar1 = 0;
  if (SN_LOADED_RELMODS != 0) {
    puVar4 = &DAT_00287cc4;
    iVar3 = 0;
    puVar2 = puVar4;
    do {
      if (*puVar2 == 0) {
        *(uint *)((int)&DAT_00287cc0 + iVar3) = param_1;
        *puVar4 = param_2;
        *(uint *)((int)&DAT_00287cc8 + iVar3) = param_1 ^ param_2 ^ 0x31415926;
        return 0;
      }
      uVar1 = uVar1 + 1;
      puVar4 = puVar4 + 3;
      iVar3 = iVar3 + 0xc;
      puVar2 = puVar2 + 3;
    } while (uVar1 < SN_LOADED_RELMODS);
  }
  if (SN_LOADED_RELMODS == 0x400) {
    return 6;
  }
  (&DAT_00287cc0)[SN_LOADED_RELMODS * 3] = param_1;
  (&DAT_00287cc4)[SN_LOADED_RELMODS * 3] = param_2;
  (&DAT_00287cc8)[SN_LOADED_RELMODS * 3] = param_1 ^ param_2 ^ 0x31415926;
  SN_LOADED_RELMODS = SN_LOADED_RELMODS + 1;
  DAT_00287cbc = SN_LOADED_RELMODS ^ 0x31415926;
  return 0;
}



// ===== FUN_001316a8 @ 001316a8

undefined4 FUN_001316a8(char *param_1,short param_2)

{
  int iVar1;
  undefined4 *puVar2;
  int iVar3;
  undefined *puVar4;
  
  if (PTR_sn_dll_header_root_0028acc0 != (undefined *)0x0) {
    iVar3 = *(int *)(PTR_sn_dll_header_root_0028acc0 + 0x10);
    puVar4 = PTR_sn_dll_header_root_0028acc0;
    while( true ) {
      puVar2 = *(undefined4 **)(puVar4 + 0xc);
      for (; iVar3 != 0; iVar3 = iVar3 + -1) {
        if (((*(char *)((int)puVar2 + 0xb) != '\0') && (*(short *)(puVar2 + 2) == param_2)) &&
           (iVar1 = strcmp((char *)*puVar2,param_1), iVar1 == 0)) {
          return puVar2[1];
        }
        puVar2 = puVar2 + 3;
      }
      puVar4 = *(undefined **)(puVar4 + 0x30);
      if (puVar4 == (undefined *)0x0) break;
      iVar3 = *(int *)(puVar4 + 0x10);
    }
  }
  return 0;
}


