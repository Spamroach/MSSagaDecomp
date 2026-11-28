
// ===== FUN_00131758 @ 00131758

undefined4 FUN_00131758(uint *param_1,uint param_2,uint param_3)

{
  uint uVar1;
  uint uVar2;
  
  if (param_2 == 6) {
    if ((*param_1 & 0xfc00003f) == 0xd) {
      return 0;
    }
  }
  else {
    if (6 < param_2) {
      if (param_2 == 0x79) {
        uVar1 = *param_1 & 0x8000000f;
        param_3 = param_3 & 0x7ffffff0;
      }
      else {
        if (0x79 < param_2) {
          if (param_2 == 0x7a) {
            *param_1 = *param_1 & 0xfffff800 | param_3 >> 4 & 0x7ff;
            return 1;
          }
          if (param_2 != 0x7b) {
            return 0;
          }
          uVar2 = (param_3 >> 3 & 0x7800) << 10;
          uVar1 = *param_1 & 0xfe1ff800 | param_3 >> 3 & 0x7ff;
          goto LAB_00131948;
        }
        if (param_2 == 0x77) {
          *param_1 = *param_1 & 0xffe0003f | (param_3 & 0x3fff8) << 3;
          return 1;
        }
        if (param_2 != 0x78) {
          return 0;
        }
        param_3 = param_3 - (int)param_1 >> 3 & 0x7ff;
        uVar1 = *param_1 & 0xfffff800;
      }
      *param_1 = uVar1 | param_3;
      return 1;
    }
    if (param_2 == 2) {
      *param_1 = param_3;
      return 1;
    }
    if (2 < param_2) {
      if (param_2 != 4) {
        if (param_2 != 5) {
          return 0;
        }
        if ((*param_1 & 0xfc00003f) == 0xd) {
          return 0;
        }
        *(short *)param_1 = (short)(param_3 + 0x8000 >> 0x10);
        return 1;
      }
      if ((*param_1 & 0xfc00003f) == 0xd) {
        return 0;
      }
      uVar1 = *param_1 & 0xfc000000;
      uVar2 = param_3 >> 2 & 0x3ffffff;
LAB_00131948:
      *param_1 = uVar1 | uVar2;
      return 1;
    }
    if (param_2 == 0) {
      return 1;
    }
    if (param_2 != 1) {
      return 0;
    }
  }
  *(short *)param_1 = (short)param_3;
  return 1;
}



// ===== FUN_00131bb8 @ 00131bb8

undefined8 FUN_00131bb8(undefined8 param_1)

{
  int iVar1;
  undefined8 uVar2;
  undefined4 *puVar3;
  int iVar4;
  undefined *puVar5;
  
  if (PTR_sn_dll_header_root_0028acc0 != (undefined *)0x0) {
    iVar4 = *(int *)(PTR_sn_dll_header_root_0028acc0 + 0x10);
    puVar5 = PTR_sn_dll_header_root_0028acc0;
    while( true ) {
      puVar3 = *(undefined4 **)(puVar5 + 0xc);
      for (; iVar4 != 0; iVar4 = iVar4 + -1) {
        if (((*(char *)((int)puVar3 + 0xb) != '\0') &&
            (*(short *)(puVar3 + 2) == *(short *)((undefined4 *)param_1 + 2))) &&
           (iVar1 = strcmp((char *)*puVar3,(char *)*(undefined4 *)param_1), iVar1 == 0)) {
          if (*(char *)((int)puVar3 + 10) == '\x02') {
            return 1;
          }
          if (*(char *)((int)puVar3 + 10) == '\x04') {
            return 1;
          }
          *(undefined1 *)((int)puVar3 + 0xb) = 0;
          goto LAB_00131c60;
        }
        puVar3 = puVar3 + 3;
      }
      puVar5 = *(undefined **)(puVar5 + 0x30);
      if (puVar5 == (undefined *)0x0) break;
      iVar4 = *(int *)(puVar5 + 0x10);
    }
  }
LAB_00131c60:
  uVar2 = FUN_00131aa0(param_1);
  return uVar2;
}



// ===== FUN_00131c90 @ 00131c90

undefined8 FUN_00131c90(undefined8 param_1)

{
  int iVar1;
  undefined8 uVar2;
  undefined4 *puVar3;
  int iVar4;
  undefined *puVar5;
  
  if (PTR_sn_dll_header_root_0028acc0 != (undefined *)0x0) {
    iVar4 = *(int *)(PTR_sn_dll_header_root_0028acc0 + 0x10);
    puVar5 = PTR_sn_dll_header_root_0028acc0;
    while( true ) {
      puVar3 = *(undefined4 **)(puVar5 + 0xc);
      for (; iVar4 != 0; iVar4 = iVar4 + -1) {
        if (((*(char *)((int)puVar3 + 0xb) != '\0') &&
            (*(short *)(puVar3 + 2) == *(short *)((undefined4 *)param_1 + 2))) &&
           (iVar1 = strcmp((char *)*puVar3,(char *)*(undefined4 *)param_1), iVar1 == 0)) {
          return 1;
        }
        puVar3 = puVar3 + 3;
      }
      puVar5 = *(undefined **)(puVar5 + 0x30);
      if (puVar5 == (undefined *)0x0) break;
      iVar4 = *(int *)(puVar5 + 0x10);
    }
  }
  uVar2 = FUN_00131aa0(param_1);
  return uVar2;
}


