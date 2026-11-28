
// ===== PS_DecSlide @ 0010d1d0

int PS_DecSlide(byte *param_1,int param_2)

{
  byte bVar1;
  byte bVar2;
  int iVar3;
  int iVar4;
  byte *pbVar5;
  byte *pbVar6;
  byte *pbVar7;
  int iVar8;
  uint uVar9;
  uint uVar10;
  int iVar11;
  int iVar12;
  
  iVar3 = *(int *)(param_2 + 8);
  pbVar6 = (byte *)(param_2 + 0xc);
  iVar12 = iVar3;
LAB_0010d1e0:
  bVar1 = *pbVar6;
  do {
    uVar10 = (uint)bVar1;
    iVar11 = 8;
    pbVar6 = pbVar6 + 1;
    do {
      if (uVar10 == 0) break;
      if ((uVar10 & 1) == 0) {
        pbVar7 = pbVar6 + 1;
        *param_1 = *pbVar6;
        iVar12 = iVar12 + -1;
        param_1 = param_1 + 1;
LAB_0010d4bc:
        pbVar6 = pbVar7;
      }
      else {
        bVar1 = *pbVar6;
        bVar2 = pbVar6[1];
        uVar9 = bVar1 & 0xf;
        pbVar7 = pbVar6 + 2;
        if (uVar9 == 2) {
          iVar4 = (uint)bVar2 * 0x10 + (uint)(bVar1 >> 4);
          iVar12 = iVar12 - (iVar4 + 0x12);
          iVar4 = iVar4 + 2;
          do {
            iVar8 = iVar4;
            *param_1 = *pbVar7;
            param_1[1] = pbVar7[1];
            param_1[2] = pbVar7[2];
            param_1[3] = pbVar7[3];
            param_1[4] = pbVar7[4];
            param_1[5] = pbVar7[5];
            param_1[6] = pbVar7[6];
            param_1[7] = pbVar7[7];
            param_1[8] = pbVar7[8];
            param_1[9] = pbVar7[9];
            param_1[10] = pbVar7[10];
            param_1[0xb] = pbVar7[0xb];
            param_1[0xc] = pbVar7[0xc];
            param_1[0xd] = pbVar7[0xd];
            pbVar6 = pbVar7 + 0xf;
            param_1[0xe] = pbVar7[0xe];
            pbVar7 = pbVar7 + 0x10;
            param_1[0xf] = *pbVar6;
            param_1 = param_1 + 0x10;
            iVar4 = iVar8 + -0x10;
          } while (-1 < iVar8 + -0x10);
          if (iVar8 < 1) {
            pbVar6 = pbVar7;
          }
          else {
            do {
              bVar1 = *pbVar7;
              iVar8 = iVar8 + -1;
              pbVar7 = pbVar7 + 1;
              *param_1 = bVar1;
              param_1 = param_1 + 1;
            } while (0 < iVar8);
            pbVar6 = pbVar7;
          }
        }
        else if (uVar9 == 1) {
          iVar4 = (bVar1 >> 4) + 3;
          iVar12 = iVar12 - iVar4;
          if (iVar4 == 0) goto LAB_0010d4bc;
          do {
            *param_1 = bVar2;
            iVar4 = iVar4 + -1;
            param_1 = param_1 + 1;
          } while (0 < iVar4);
          pbVar6 = pbVar7;
        }
        else {
          iVar4 = (uint)bVar2 * 0x10;
          if ((bVar1 & 0xf) == 0) {
            iVar12 = iVar12 - (*pbVar7 + 0x10);
            pbVar5 = param_1 + -(iVar4 + (uint)(bVar1 >> 4));
            pbVar6 = pbVar6 + 3;
            iVar4 = *pbVar7 + 0xc;
            do {
              iVar8 = iVar4;
              *param_1 = *pbVar5;
              param_1[1] = pbVar5[1];
              pbVar7 = pbVar5 + 3;
              param_1[2] = pbVar5[2];
              pbVar5 = pbVar5 + 4;
              param_1[3] = *pbVar7;
              param_1 = param_1 + 4;
              iVar4 = iVar8 + -4;
            } while (-1 < iVar8 + -4);
            if (0 < iVar8) {
              do {
                bVar1 = *pbVar5;
                iVar8 = iVar8 + -1;
                pbVar5 = pbVar5 + 1;
                *param_1 = bVar1;
                param_1 = param_1 + 1;
              } while (0 < iVar8);
            }
          }
          else {
            pbVar6 = param_1 + -(iVar4 + (uint)(bVar1 >> 4));
            iVar12 = iVar12 - uVar9;
            if ((bVar1 & 0xf) == 0) goto LAB_0010d4bc;
            do {
              bVar1 = *pbVar6;
              uVar9 = uVar9 - 1;
              pbVar6 = pbVar6 + 1;
              *param_1 = bVar1;
              param_1 = param_1 + 1;
            } while (0 < (int)uVar9);
            pbVar6 = pbVar7;
          }
        }
      }
      uVar10 = uVar10 >> 1;
      iVar11 = iVar11 + -1;
    } while (0 < iVar11);
    if (iVar12 <= iVar11) {
      for (; 0 < iVar12; iVar12 = iVar12 + -1) {
        bVar1 = *pbVar6;
        pbVar6 = pbVar6 + 1;
        *param_1 = bVar1;
        param_1 = param_1 + 1;
      }
      return iVar3;
    }
    iVar12 = iVar12 - iVar11;
    if (iVar11 < 1) goto LAB_0010d1e0;
    do {
      bVar1 = *pbVar6;
      iVar11 = iVar11 + -1;
      pbVar6 = pbVar6 + 1;
      *param_1 = bVar1;
      param_1 = param_1 + 1;
    } while (0 < iVar11);
    bVar1 = *pbVar6;
  } while( true );
}



// ===== PS_DecRunlen @ 0010d078

int PS_DecRunlen(int param_1,int param_2)

{
  char cVar1;
  int iVar2;
  int iVar3;
  char cVar4;
  char *pcVar5;
  int iVar6;
  
  iVar6 = 0;
  iVar2 = *(int *)(param_2 + 8);
  if (0 < iVar2) {
    pcVar5 = (char *)(param_2 + 0xc);
    cVar4 = *pcVar5;
    while( true ) {
      if (cVar4 < '\0') {
        iVar3 = param_1 + iVar6;
        iVar6 = iVar6 + (uint)(byte)(2 - cVar4);
        FUN_0010df10(iVar3,pcVar5[1],(uint)(byte)(2 - cVar4));
        pcVar5 = pcVar5 + 2;
      }
      else {
        pcVar5 = pcVar5 + 1;
        for (cVar4 = cVar4 + '\x01'; cVar4 != '\0'; cVar4 = cVar4 + -1) {
          cVar1 = *pcVar5;
          pcVar5 = pcVar5 + 1;
          *(char *)(param_1 + iVar6) = cVar1;
          iVar6 = iVar6 + 1;
        }
      }
      if (iVar2 <= iVar6) break;
      cVar4 = *pcVar5;
    }
  }
  return iVar6;
}



// ===== PS_DecZero @ 0010ce68

int PS_DecZero(byte *param_1,int param_2)

{
  byte bVar1;
  byte *pbVar2;
  byte *pbVar3;
  byte *pbVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  
  iVar7 = *(int *)(param_2 + 8);
  pbVar3 = (byte *)(param_2 + 0xc);
  pbVar2 = param_1;
  do {
    bVar1 = *pbVar3;
    while( true ) {
      uVar5 = (uint)bVar1;
      if (uVar5 == 0) {
        bVar1 = pbVar3[1];
      }
      else {
        iVar7 = iVar7 - (uint)bVar1;
        if (0x14 < uVar5) {
          if (((uint)pbVar2 & 3) == 0) {
            uVar6 = bVar1 - 0x10;
          }
          else {
            do {
              uVar6 = uVar5;
              *pbVar2 = 0;
              pbVar2 = pbVar2 + 1;
              uVar5 = uVar6 - 1;
            } while (((uint)pbVar2 & 3) != 0);
            uVar6 = uVar6 - 0x11;
          }
          do {
            uVar5 = uVar6;
            pbVar2[0] = 0;
            pbVar2[1] = 0;
            pbVar2[2] = 0;
            pbVar2[3] = 0;
            pbVar2[4] = 0;
            pbVar2[5] = 0;
            pbVar2[6] = 0;
            pbVar2[7] = 0;
            pbVar2[8] = 0;
            pbVar2[9] = 0;
            pbVar2[10] = 0;
            pbVar2[0xb] = 0;
            pbVar2[0xc] = 0;
            pbVar2[0xd] = 0;
            pbVar2[0xe] = 0;
            pbVar2[0xf] = 0;
            pbVar2 = pbVar2 + 0x10;
            uVar6 = uVar5 - 0x10;
          } while (-1 < (int)(uVar5 - 0x10));
        }
        for (; 0 < (int)uVar5; uVar5 = uVar5 - 1) {
          *pbVar2 = 0;
          pbVar2 = pbVar2 + 1;
        }
        if (iVar7 < 1) {
          return (int)pbVar2 - (int)param_1;
        }
        bVar1 = pbVar3[1];
      }
      pbVar3 = pbVar3 + 2;
      if (bVar1 == 0) break;
      iVar7 = iVar7 - (uint)bVar1;
      uVar5 = (uint)bVar1;
      while (0 < (int)(uVar5 - 8)) {
        *pbVar2 = *pbVar3;
        pbVar2[1] = pbVar3[1];
        pbVar2[2] = pbVar3[2];
        pbVar2[3] = pbVar3[3];
        pbVar2[4] = pbVar3[4];
        pbVar2[5] = pbVar3[5];
        pbVar4 = pbVar3 + 7;
        pbVar2[6] = pbVar3[6];
        pbVar3 = pbVar3 + 8;
        pbVar2[7] = *pbVar4;
        pbVar2 = pbVar2 + 8;
        uVar5 = uVar5 - 8;
      }
      for (; 0 < (int)uVar5; uVar5 = uVar5 - 1) {
        bVar1 = *pbVar3;
        pbVar3 = pbVar3 + 1;
        *pbVar2 = bVar1;
        pbVar2 = pbVar2 + 1;
      }
      if (iVar7 < 1) {
        return (int)pbVar2 - (int)param_1;
      }
      bVar1 = *pbVar3;
    }
  } while( true );
}


