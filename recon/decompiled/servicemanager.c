/* decompiled from servicemanager */
/* ==== _init @ 00010a74 size=8 ==== */

int _init(EVP_PKEY_CTX *ctx)

{
  return (int)ctx;
}


/* ==== main @ 00010be8 size=98 ==== */

undefined4 main(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  char *pcVar5;
  
  iVar1 = DAT_00010c4c;
  iVar2 = FUN_00011228(0x20000);
  if (iVar2 == 0) {
    __android_log_print(6,DAT_00010c50 + 0x10c04,DAT_00010c54 + 0x10c06);
  }
  else {
    iVar3 = FUN_0001131c();
    if (iVar3 == 0) {
      retainMinimalSystemCapabilities();
      **(undefined4 **)(iVar1 + 0x10bf8 + DAT_00010c60) = 0;
      FUN_0001168c(iVar2,*(undefined4 *)(iVar1 + 0x10bf8 + DAT_00010c64));
      return 0;
    }
    piVar4 = (int *)__get_errno_ptr();
    pcVar5 = strerror(*piVar4);
    __android_log_print(6,DAT_00010c58 + 0x10c28,DAT_00010c5c + 0x10c2a,pcVar5);
  }
  return 0xffffffff;
}


/* ==== entry @ 00010c68 size=164 ==== */

void processEntry entry(undefined4 param_1,int param_2,undefined1 param_3,undefined1 param_4)

{
  int *piVar1;
  int iVar2;
  
  piVar1 = (int *)(&param_4 + param_2 * 4);
  do {
    iVar2 = *piVar1;
    piVar1 = piVar1 + 1;
  } while (iVar2 != 0);
  _init_libc();
  iVar2 = DAT_00010d10 + 0x10cb0;
  _preinit_array(*(undefined4 *)(iVar2 + DAT_00010d14),*(undefined4 *)(iVar2 + DAT_00010d18));
  _fini_array(*(undefined4 *)(iVar2 + DAT_00010d1c),*(undefined4 *)(iVar2 + DAT_00010d20));
  _init_array(*(undefined4 *)(iVar2 + DAT_00010d24),*(undefined4 *)(iVar2 + DAT_00010d28));
  **(undefined4 **)(iVar2 + DAT_00010d2c) = 0;
  iVar2 = main(param_2,&param_3,&param_4 + param_2 * 4);
                    /* WARNING: Subroutine does not return */
  exit(iVar2);
}


/* ==== _FINI_0 @ 00010d30 size=56 ==== */

void _FINI_0(void)

{
  int iVar1;
  
  iVar1 = DAT_00010d6c + 0x10d3e;
  if (*(char *)(DAT_00010d68 + 0x10d3c) == '\0') {
    if (*(int *)(iVar1 + DAT_00010d70) != 0) {
      __cxa_finalize(*(undefined4 *)(DAT_00010d74 + 0x10d4c));
    }
    if (*(int *)(iVar1 + DAT_00010d78) != 0) {
      __deregister_frame_info(DAT_00010d7c + 0x10d5c);
    }
    *(undefined1 *)(DAT_00010d80 + 0x10d66) = 1;
  }
  return;
}


/* ==== _INIT_0 @ 00010d84 size=44 ==== */

void _INIT_0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  code *pcVar2;
  int iVar3;
  
  iVar3 = DAT_00010db0 + 0x10d90;
  iVar1 = *(int *)(iVar3 + DAT_00010db4);
  if (iVar1 != 0) {
    __register_frame_info(DAT_00010db8 + 0x10d9a,DAT_00010dbc + 0x10d9c,param_3,iVar1,param_4);
  }
  if ((*(int *)(DAT_00010dc0 + 0x10da4) != 0) &&
     (pcVar2 = *(code **)(iVar3 + DAT_00010dc4), pcVar2 != (code *)0x0)) {
    (*pcVar2)();
  }
  return;
}


/* ==== FUN_00010dc8 @ 00010dc8 size=42 ==== */

undefined * FUN_00010dc8(int param_1)

{
  short *psVar1;
  int iVar2;
  undefined1 *puVar3;
  
  if (param_1 == 0) {
    puVar3 = (undefined1 *)(DAT_00010df4 + 0x10dd0);
  }
  else {
    iVar2 = 0;
    puVar3 = (undefined1 *)(DAT_00010df8 + 0x10dde);
    while ((psVar1 = (short *)(param_1 + iVar2), *psVar1 != 0 && (iVar2 = iVar2 + 2, iVar2 != 0x100)
           )) {
      *puVar3 = (char)*psVar1;
      puVar3 = puVar3 + 1;
    }
  }
  iVar2 = DAT_00010dfc;
  *puVar3 = 0;
  return &UNK_00010df2 + iVar2;
}


/* ==== svcinfo_death @ 00010e00 size=46 ==== */

void svcinfo_death(undefined4 param_1,int param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 uVar1;
  
  uVar1 = FUN_00010dc8(param_2 + 0x18);
  __android_log_print(4,DAT_00010e30 + 0x10e1a,DAT_00010e34 + 0x10e1c,uVar1,param_4);
  if (*(int *)(param_2 + 4) != 0) {
    FUN_00011468(param_1);
    *(undefined4 *)(param_2 + 4) = 0;
  }
  return;
}


/* ==== FUN_00010e38 @ 00010e38 size=44 ==== */

int FUN_00010e38(ushort *param_1,char *param_2)

{
  char cVar1;
  ushort uVar2;
  int iVar3;
  
  while( true ) {
    uVar2 = *param_1;
    if (uVar2 == 0) {
      iVar3 = 1 - *param_2;
      if (1 < (uint)(int)*param_2) {
        iVar3 = 0;
      }
      return iVar3;
    }
    cVar1 = *param_2;
    if (cVar1 == '\0') break;
    param_2 = param_2 + 1;
    param_1 = param_1 + 1;
    if ((uint)uVar2 != (int)cVar1) {
      return 0;
    }
  }
  return 0;
}


/* ==== FUN_00010e64 @ 00010e64 size=66 ==== */

undefined4 FUN_00010e64(uint param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 extraout_r2;
  int iVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  
  uVar2 = 1 - param_1;
  if (1 < param_1) {
    uVar2 = 0;
  }
  if (param_1 == 1000) {
    uVar2 = uVar2 | 1;
  }
  if (uVar2 != 0) {
    return 1;
  }
  iVar4 = DAT_00010ea8 + 0x10e84;
  iVar3 = 0;
  while ((param_1 != *(uint *)(iVar3 + iVar4) ||
         (iVar1 = iVar4 + iVar3,
         iVar1 = FUN_00010e38(param_2,*(undefined4 *)(iVar1 + 4),param_3,iVar1,param_4),
         param_3 = extraout_r2, iVar1 == 0))) {
    iVar3 = iVar3 + 8;
    if (iVar3 == 0xa0) {
      return 0;
    }
  }
  return 1;
}


/* ==== FUN_00010eac @ 00010eac size=50 ==== */

undefined4 * FUN_00010eac(void *param_1,int param_2)

{
  int iVar1;
  undefined4 *puVar2;
  
  puVar2 = (undefined4 *)**(undefined4 **)(DAT_00010ee0 + 0x10ebc + DAT_00010ee4);
  while ((puVar2 != (undefined4 *)0x0 &&
         ((param_2 != puVar2[5] || (iVar1 = memcmp(param_1,puVar2 + 6,param_2 << 1), iVar1 != 0)))))
  {
    puVar2 = (undefined4 *)*puVar2;
  }
  return puVar2;
}


/* ==== FUN_00010ee8 @ 00010ee8 size=52 ==== */

int FUN_00010ee8(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  int extraout_r1;
  int iVar2;
  
  iVar1 = FUN_00010eac(param_2,param_3,param_3,param_4,param_4);
  iVar2 = 0;
  if ((((iVar1 != 0) && (iVar2 = *(int *)(iVar1 + 4), iVar2 != 0)) && (*(int *)(iVar1 + 0x10) == 0))
     && (__aeabi_uidivmod(param_4,DAT_00010f1c), extraout_r1 - 99000U < 1000)) {
    iVar2 = 0;
  }
  return iVar2;
}


/* ==== FUN_00010f20 @ 00010f20 size=260 ==== */

undefined8
FUN_00010f20(int param_1,void *param_2,uint param_3,int param_4,undefined4 param_5,
            undefined4 param_6)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 *puVar3;
  int iVar4;
  undefined4 *puVar5;
  uint uVar6;
  int iVar7;
  
  uVar6 = 1 - param_3;
  if (1 < param_3) {
    uVar6 = 0;
  }
  if (param_4 == 0) {
    uVar6 = uVar6 | 1;
  }
  iVar7 = DAT_00011024 + 0x10f44;
  iVar4 = param_1;
  if ((uVar6 == 0) && (param_3 < 0x80)) {
    uVar6 = param_3;
    iVar1 = FUN_00010e64(param_5);
    if (iVar1 != 0) {
      puVar3 = (undefined4 *)FUN_00010eac(param_2,param_3);
      if (puVar3 == (undefined4 *)0x0) {
        puVar3 = malloc((param_3 + 0xd) * 2);
        if (puVar3 == (undefined4 *)0x0) {
          uVar2 = FUN_00010dc8(param_2);
          iVar4 = DAT_00011038 + 0x10fcc;
          iVar7 = DAT_0001103c + 0x10fce;
          goto LAB_00010fcc;
        }
        puVar3[5] = param_3;
        puVar3[1] = param_4;
        memcpy(puVar3 + 6,param_2,(param_3 + 1) * 2);
        iVar1 = DAT_00011040;
        *(undefined2 *)((int)puVar3 + (param_3 + 0xc) * 2) = 0;
        uVar2 = *(undefined4 *)(iVar7 + iVar1);
        puVar3[3] = puVar3;
        puVar3[2] = uVar2;
        puVar3[4] = param_6;
        puVar5 = *(undefined4 **)(iVar7 + DAT_00011044);
        uVar2 = *puVar5;
        *puVar5 = puVar3;
        *puVar3 = uVar2;
      }
      else {
        if (puVar3[1] != 0) {
          uVar2 = FUN_00010dc8(param_2);
          iVar4 = param_4;
          __android_log_print(6,DAT_00011030 + 0x10f98,DAT_00011034 + 0x10f9a,uVar2,param_4,param_5,
                              uVar6);
          svcinfo_death(param_1,puVar3);
        }
        puVar3[1] = param_4;
      }
      FUN_00011430(param_1,param_4);
      FUN_000114a0(param_1,param_4,puVar3 + 2);
      uVar2 = 0;
      goto LAB_00011020;
    }
    uVar2 = FUN_00010dc8(param_2);
    iVar4 = DAT_00011028 + 0x10f70;
    iVar7 = DAT_0001102c + 0x10f72;
LAB_00010fcc:
    __android_log_print(6,iVar4,iVar7,uVar2,param_4,param_5,uVar6);
    iVar4 = param_4;
  }
  uVar2 = 0xffffffff;
LAB_00011020:
  return CONCAT44(iVar4,uVar2);
}


/* ==== svcmgr_handler @ 00011048 size=306 ==== */

void svcmgr_handler(undefined4 param_1,int *param_2,int param_3,undefined4 param_4)

{
  void *__s2;
  int iVar1;
  char *param2;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 *puVar5;
  int *piVar6;
  int iVar7;
  int local_28;
  int local_24;
  
  iVar7 = DAT_00011180 + 0x1105e;
  piVar6 = *(int **)(iVar7 + DAT_00011184);
  local_24 = *piVar6;
  local_28 = param_3;
  if (*param_2 == **(int **)(iVar7 + DAT_00011188)) {
    FUN_000119ae(param_3);
    __s2 = (void *)FUN_000119bc(param_3,&local_28);
    if ((local_28 == 0x1a) &&
       (iVar1 = memcmp(*(void **)(iVar7 + DAT_0001118c),__s2,0x34), iVar1 == 0)) {
      switch(param_2[2]) {
      case 1:
      case 2:
        uVar4 = FUN_000119bc(param_3,&local_28);
        iVar7 = FUN_00010ee8(param_1,uVar4,local_28,param_2[5]);
        if (iVar7 == 0) {
LAB_0001115a:
          FUN_000118b4(param_4,0);
        }
        else {
          FUN_000118e8(param_4,iVar7);
        }
        uVar4 = 0;
        goto LAB_0001116a;
      case 3:
        uVar4 = FUN_000119bc(param_3,&local_28);
        uVar2 = FUN_000119d6(param_3);
        iVar7 = FUN_000119ae(param_3);
        uVar3 = qnx_uid_to_android(param_2[5]);
        iVar7 = FUN_00010f20(param_1,uVar4,local_28,uVar2,uVar3,iVar7 != 0);
        if (iVar7 == 0) goto LAB_0001115a;
        break;
      case 4:
        iVar1 = FUN_000119ae(param_3);
        puVar5 = (undefined4 *)**(undefined4 **)(iVar7 + DAT_00011198);
        while (iVar1 != 0) {
          iVar1 = iVar1 + -1;
          if (puVar5 == (undefined4 *)0x0) goto LAB_00011166;
          puVar5 = (undefined4 *)*puVar5;
        }
        if (puVar5 != (undefined4 *)0x0) {
          FUN_00011918(param_4,puVar5 + 6);
          uVar4 = 0;
          goto LAB_0001116a;
        }
        break;
      default:
        __android_log_print(6,DAT_0001119c + 0x11154,DAT_000111a0 + 0x11156);
      }
    }
    else {
      param2 = (char *)FUN_00010dc8(__s2);
      fprintf(*(FILE **)(iVar7 + DAT_00011190),(char *)(DAT_00011194 + 0x110ae),param2);
    }
  }
LAB_00011166:
  uVar4 = 0xffffffff;
LAB_0001116a:
  if (local_24 != *piVar6) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar4);
  }
  return;
}


/* ==== FUN_000111a8 @ 000111a8 size=40 ==== */

int FUN_000111a8(int *param_1,int param_2)

{
  int iVar1;
  uint uVar2;
  
  uVar2 = param_2 + 3U & 0xfffffffc;
  if ((uint)param_1[2] < uVar2) {
    param_1[6] = param_1[6] | 2;
    return 0;
  }
  iVar1 = *param_1;
  *param_1 = iVar1 + uVar2;
  param_1[2] = param_1[2] - uVar2;
  return iVar1;
}


/* ==== FUN_000111d0 @ 000111d0 size=46 ==== */

int FUN_000111d0(int param_1)

{
  int iVar1;
  int *piVar2;
  
  iVar1 = FUN_000111a8(param_1,0x10);
  if ((iVar1 == 0) || (*(int *)(param_1 + 0xc) == 0)) {
    *(uint *)(param_1 + 0x18) = *(uint *)(param_1 + 0x18) | 2;
    return 0;
  }
  *(int *)(param_1 + 0xc) = *(int *)(param_1 + 0xc) + -1;
  piVar2 = *(int **)(param_1 + 4);
  *piVar2 = iVar1 - *(int *)(param_1 + 0x10);
  *(int **)(param_1 + 4) = piVar2 + 1;
  return iVar1;
}


/* ==== FUN_000111fe @ 000111fe size=42 ==== */

void FUN_000111fe(int *param_1,int param_2)

{
  uint uVar1;
  
  uVar1 = param_2 + 3U & 0xfffffffc;
  if ((uint)param_1[2] < uVar1) {
    param_1[2] = 0;
    param_1[6] = param_1[6] | 2;
    return;
  }
  *param_1 = *param_1 + uVar1;
  param_1[2] = param_1[2] - uVar1;
  return;
}


/* ==== FUN_00011228 @ 00011228 size=180 ==== */

void FUN_00011228(int param_1)

{
  int *__ptr;
  undefined4 *puVar1;
  int iVar2;
  int *piVar3;
  char *pcVar4;
  int iVar5;
  int iVar6;
  int *piVar7;
  undefined1 auStack_124 [256];
  int local_24;
  int local_20;
  int local_1c;
  
  iVar6 = DAT_000112e0 + 0x11238;
  piVar7 = *(int **)(iVar6 + DAT_000112e4);
  local_1c = *piVar7;
  __ptr = malloc(0xc);
  if (__ptr == (int *)0x0) {
    puVar1 = (undefined4 *)__get_errno_ptr();
    *puVar1 = 0xc;
  }
  else {
    iVar2 = open64((char *)(DAT_000112e8 + 0x11256),2);
    *__ptr = iVar2;
    if (iVar2 < 0) {
      piVar3 = (int *)__get_errno_ptr();
      pcVar4 = strerror(*piVar3);
      fprintf(*(FILE **)(iVar6 + DAT_000112ec),(char *)(DAT_000112f0 + 0x11274),pcVar4);
    }
    else {
      __ptr[2] = param_1;
      local_20 = param_1;
      iVar5 = ioctl_binder(iVar2,DAT_000112dc,auStack_124);
      iVar2 = DAT_000112f4;
      if (iVar5 != -1) {
        __ptr[1] = local_24;
        __android_log_print(4,iVar2 + 0x1129a,DAT_000112f8 + 0x1129c,local_24,local_20);
        if (__ptr[1] != -1) goto LAB_000112ca;
        piVar3 = (int *)__get_errno_ptr();
        pcVar4 = strerror(*piVar3);
        fprintf(*(FILE **)(iVar6 + DAT_000112ec),(char *)(DAT_000112fc + 0x112ba),pcVar4);
      }
      close(*__ptr);
    }
    free(__ptr);
    __ptr = (int *)0x0;
  }
LAB_000112ca:
  if (local_1c != *piVar7) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(__ptr);
  }
  return;
}


/* ==== FUN_00011300 @ 00011300 size=30 ==== */

void FUN_00011300(int *param_1)

{
  munmap((void *)param_1[1],param_1[2]);
  close(*param_1);
  (*(code *)PTR_free_00013064)(param_1);
  return;
}


/* ==== FUN_0001131c @ 0001131c size=38 ==== */

void FUN_0001131c(int *param_1)

{
  int *piVar1;
  int *piStack_10;
  int local_c;
  
  piVar1 = *(int **)(DAT_00011348 + 0x11326 + DAT_0001134c);
  local_c = *piVar1;
  piStack_10 = param_1;
  ioctl(*param_1,DAT_00011344,&piStack_10);
  if (local_c != *piVar1) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


/* ==== FUN_00011350 @ 00011350 size=88 ==== */

void FUN_00011350(undefined4 *param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  int *piVar2;
  char *param2;
  int iVar3;
  int *piVar4;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  int local_14;
  
  iVar3 = DAT_000113ac + 0x1135c;
  piVar4 = *(int **)(iVar3 + DAT_000113b0);
  local_14 = *piVar4;
  local_28 = 0;
  local_20 = 0;
  local_1c = 0;
  local_18 = 0;
  local_2c = param_3;
  local_24 = param_2;
  iVar1 = ioctl_binder(*param_1,DAT_000113a8,&local_2c);
  if (iVar1 < 0) {
    piVar2 = (int *)__get_errno_ptr();
    param2 = strerror(*piVar2);
    fprintf(*(FILE **)(iVar3 + DAT_000113b4),(char *)(DAT_000113b8 + 0x11394),param2);
  }
  if (local_14 != *piVar4) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(iVar1);
  }
  return;
}


/* ==== FUN_000113bc @ 000113bc size=100 ==== */

void FUN_000113bc(undefined4 param_1,int *param_2,undefined4 param_3,int param_4)

{
  int *piVar1;
  int local_44;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  int local_1c;
  int local_18;
  int *local_14;
  int local_10;
  int local_c;
  
  piVar1 = *(int **)(DAT_00011428 + 0x113ca + DAT_0001142c);
  local_c = *piVar1;
  local_40 = DAT_00011420;
  local_38 = DAT_00011424;
  local_10 = 0;
  local_34 = 0;
  local_30 = 0;
  local_2c = 0;
  if (param_4 == 0) {
    local_14 = (int *)param_2[4];
    local_1c = *param_2 - (int)local_14;
    local_10 = param_2[5];
    local_18 = param_2[1] - local_10;
    local_28 = 0;
  }
  else {
    local_18 = 0;
    local_28 = 8;
    local_1c = 4;
    local_14 = &local_44;
  }
  local_44 = param_4;
  local_3c = param_3;
  FUN_00011350(param_1,&local_40,0x34);
  if (local_c != *piVar1) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


/* ==== FUN_00011430 @ 00011430 size=42 ==== */

undefined8 FUN_00011430(undefined4 param_1,undefined4 param_2)

{
  int *piVar1;
  undefined4 local_14;
  undefined4 local_10;
  int local_c;
  
  piVar1 = *(int **)(DAT_00011460 + 0x1143a + DAT_00011464);
  local_c = *piVar1;
  local_14 = DAT_0001145c;
  local_10 = param_2;
  FUN_00011350(param_1,&local_14,8);
  if (local_c != *piVar1) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return CONCAT44(local_14,param_1);
}


/* ==== FUN_00011468 @ 00011468 size=42 ==== */

undefined8 FUN_00011468(undefined4 param_1,undefined4 param_2)

{
  int *piVar1;
  undefined4 local_14;
  undefined4 local_10;
  int local_c;
  
  piVar1 = *(int **)(DAT_00011498 + 0x11472 + DAT_0001149c);
  local_c = *piVar1;
  local_14 = DAT_00011494;
  local_10 = param_2;
  FUN_00011350(param_1,&local_14,8);
  if (local_c != *piVar1) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return CONCAT44(local_14,param_1);
}


/* ==== FUN_000114a0 @ 000114a0 size=44 ==== */

undefined8 FUN_000114a0(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int *piVar1;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  int local_c;
  
  piVar1 = *(int **)(DAT_000114d0 + 0x114aa + DAT_000114d4);
  local_c = *piVar1;
  local_18 = DAT_000114cc;
  local_14 = param_2;
  local_10 = param_3;
  FUN_00011350(param_1,&local_18,0xc);
  if (local_c != *piVar1) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return CONCAT44(local_14,local_18);
}


/* ==== FUN_000114d8 @ 000114d8 size=28 ==== */

void FUN_000114d8(undefined4 *param_1,int param_2)

{
  undefined4 uVar1;
  
  uVar1 = *(undefined4 *)(param_2 + 0x20);
  param_1[4] = uVar1;
  *param_1 = uVar1;
  uVar1 = *(undefined4 *)(param_2 + 0x24);
  param_1[5] = uVar1;
  param_1[1] = uVar1;
  param_1[2] = *(undefined4 *)(param_2 + 0x18);
  param_1[3] = *(uint *)(param_2 + 0x1c) >> 2;
  param_1[6] = 1;
  return;
}


/* ==== FUN_000114f4 @ 000114f4 size=42 ==== */

void FUN_000114f4(int *param_1,int param_2,uint param_3,int param_4)

{
  int iVar1;
  
  if (param_3 < (uint)(param_4 * 4)) {
    param_1[6] = 2;
    param_1[2] = 0;
    param_1[3] = 0;
    return;
  }
  iVar1 = param_2 + param_4 * 4;
  param_1[3] = param_4;
  param_1[4] = iVar1;
  *param_1 = iVar1;
  param_1[5] = param_2;
  param_1[1] = param_2;
  param_1[2] = param_3 + param_4 * -4;
  param_1[6] = 0;
  return;
}


/* ==== FUN_0001151e @ 0001151e size=318 ==== */

void FUN_0001151e(undefined4 param_1,int param_2,uint *param_3,uint param_4,code *param_5)

{
  uint uVar1;
  undefined4 uVar2;
  int iVar3;
  int *piVar4;
  uint uVar5;
  int iVar6;
  uint uVar7;
  uint *puVar8;
  undefined4 uVar9;
  uint *puVar10;
  undefined1 auStack_16c [32];
  undefined1 auStack_14c [32];
  undefined1 auStack_12c [256];
  int local_2c;
  
  uVar1 = DAT_00011670;
  puVar10 = (uint *)((param_4 & 0xfffffffc) + (int)param_3);
  uVar9 = 1;
  piVar4 = *(int **)(DAT_00011668 + 0x11536 + DAT_0001166c);
  local_2c = *piVar4;
  do {
    if (puVar10 <= param_3) {
LAB_00011646:
      if (local_2c != *piVar4) {
                    /* WARNING: Subroutine does not return */
        __stack_chk_fail(uVar9);
      }
      return;
    }
    puVar8 = param_3 + 1;
    uVar7 = *param_3;
    if (uVar7 == uVar1) {
      puVar8 = param_3 + 2;
      (**(code **)param_3[1])(param_1,((undefined4 *)param_3[1])[1]);
    }
    else if (uVar7 < uVar1) {
      if (uVar7 != 0x7206) {
        if (uVar7 < 0x7207) {
          uVar5 = 0x7205;
        }
        else {
          if (uVar7 == 0x720c) goto LAB_00011640;
          uVar5 = 0x7211;
        }
        if (uVar7 != uVar5) {
LAB_0001162c:
          __android_log_print(6,DAT_00011684 + 0x11636,DAT_00011688 + 0x11638);
          goto LAB_000115fe;
        }
        uVar9 = 0xffffffff;
      }
    }
    else {
      if (uVar7 == DAT_0001165c) {
        if (0x27 < ((int)puVar10 - (int)puVar8 & 0xfffffffcU)) {
          if (param_5 != (code *)0x0) {
            FUN_000114f4(auStack_14c,auStack_12c,0x100,4);
            FUN_000114d8(auStack_16c,puVar8);
            uVar2 = (*param_5)(param_1,puVar8,auStack_16c,auStack_14c);
            FUN_000113bc(param_1,auStack_14c,param_3[9],uVar2);
          }
          puVar8 = param_3 + 0xb;
          goto LAB_00011640;
        }
        iVar3 = DAT_00011674 + 0x115aa;
        iVar6 = DAT_00011678 + 0x115ac;
LAB_000115fa:
        __android_log_print(6,iVar3,iVar6);
LAB_000115fe:
        uVar9 = 0xffffffff;
        goto LAB_00011646;
      }
      if (uVar7 < DAT_0001165c) {
        if (3 < uVar7 + DAT_00011660) goto LAB_0001162c;
        puVar8 = param_3 + 3;
      }
      else {
        if (uVar7 != DAT_00011664) goto LAB_0001162c;
        if (((int)puVar10 - (int)puVar8 & 0xfffffffcU) < 0x28) {
          iVar3 = DAT_0001167c + 0x115fa;
          iVar6 = DAT_00011680 + 0x115fc;
          goto LAB_000115fa;
        }
        if (param_2 != 0) {
          FUN_000114d8(param_2,puVar8);
        }
        uVar9 = 0;
        puVar8 = param_3 + 0xb;
        param_2 = 0;
      }
    }
LAB_00011640:
    param_3 = puVar8;
  } while( true );
}


/* ==== FUN_0001168c @ 0001168c size=196 ==== */

void FUN_0001168c(undefined4 *param_1,undefined4 param_2)

{
  int iVar1;
  int *piVar2;
  char *pcVar3;
  int *piVar4;
  undefined4 local_bc;
  undefined4 local_b8;
  undefined4 local_b4;
  undefined4 local_b0;
  undefined4 local_ac;
  undefined4 *local_a8;
  undefined4 local_a4 [32];
  int local_24;
  
  piVar4 = *(int **)(DAT_00011754 + 0x1169a + DAT_00011758);
  local_bc = 0;
  local_b8 = 0;
  local_24 = *piVar4;
  local_b4 = 0;
  local_a4[0] = 0x630c;
  FUN_00011350(param_1,local_a4,4);
  while( true ) {
    local_b0 = 0x80;
    local_ac = 0;
    local_a8 = local_a4;
    iVar1 = ioctl_binder(*param_1,DAT_00011750,&local_bc);
    if (iVar1 < 0) {
      piVar2 = (int *)__get_errno_ptr();
      pcVar3 = strerror(*piVar2);
      __android_log_print(6,DAT_0001175c + 0x116f4,DAT_00011760 + 0x116f6,pcVar3);
      goto LAB_0001173c;
    }
    iVar1 = FUN_0001151e(param_1,0,local_a4,local_ac,param_2);
    if (iVar1 == 0) break;
    if (iVar1 < 0) {
      piVar2 = (int *)__get_errno_ptr();
      pcVar3 = strerror(*piVar2);
      __android_log_print(6,DAT_0001176c + 0x11738,DAT_00011770 + 0x1173a,iVar1,pcVar3);
LAB_0001173c:
      if (local_24 != *piVar4) {
                    /* WARNING: Subroutine does not return */
        __stack_chk_fail();
      }
      return;
    }
  }
  __android_log_print(6,DAT_00011764 + 0x11718,DAT_00011768 + 0x1171a);
  goto LAB_0001173c;
}


/* ==== FUN_00011774 @ 00011774 size=210 ==== */

void FUN_00011774(undefined4 *param_1,int *param_2,void *param_3,undefined4 param_4,
                 undefined4 param_5)

{
  int iVar1;
  int *piVar2;
  char *param2;
  undefined4 uVar3;
  int *piVar4;
  int iVar5;
  undefined4 local_f0;
  undefined4 local_ec;
  undefined4 local_e4;
  undefined4 local_e0;
  int local_d4;
  int local_d0;
  int local_cc;
  int local_c8;
  undefined8 local_c0;
  undefined4 *local_b8;
  undefined4 local_b4;
  undefined4 local_b0;
  undefined1 *local_ac;
  undefined1 auStack_a4 [128];
  int local_24;
  
  iVar5 = DAT_00011858 + 0x11786;
  piVar4 = *(int **)(iVar5 + DAT_0001185c);
  local_24 = *piVar4;
  if ((param_2[6] & 2U) == 0) {
    local_f0 = DAT_00011850;
    local_cc = param_2[4];
    local_e4 = param_5;
    local_d4 = *param_2 - local_cc;
    local_c8 = param_2[5];
    local_d0 = param_2[1] - local_c8;
    local_b8 = &local_f0;
    local_c0 = DAT_00011848;
    local_e0 = 0;
    local_ec = param_4;
    do {
      local_b4 = 0x80;
      local_b0 = 0;
      local_ac = auStack_a4;
      iVar1 = ioctl_binder(*param_1,DAT_00011854,&local_c0);
      if (iVar1 < 0) {
        piVar2 = (int *)__get_errno_ptr();
        param2 = strerror(*piVar2);
        fprintf(*(FILE **)(iVar5 + DAT_00011860),(char *)(DAT_00011868 + 0x11806),param2);
        break;
      }
      iVar1 = FUN_0001151e(param_1,param_3,auStack_a4,local_b0,0);
      uVar3 = 0;
      if (iVar1 == 0) goto LAB_00011832;
    } while (-1 < iVar1);
  }
  else {
    fputs((char *)(DAT_00011864 + 0x117a0),*(FILE **)(iVar5 + DAT_00011860));
  }
  memset(param_3,0,0x20);
  uVar3 = 0xffffffff;
  *(undefined4 *)((int)param_3 + 0x18) = 4;
LAB_00011832:
  if (local_24 != *piVar4) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar3);
  }
  return;
}


/* ==== FUN_000118b4 @ 000118b4 size=16 ==== */

void FUN_000118b4(undefined4 param_1,undefined4 param_2)

{
  undefined4 *puVar1;
  
  puVar1 = (undefined4 *)FUN_000111a8(param_1,4);
  if (puVar1 != (undefined4 *)0x0) {
    *puVar1 = param_2;
  }
  return;
}


/* ==== FUN_000118c4 @ 000118c4 size=26 ==== */

void FUN_000118c4(undefined4 param_1,undefined4 param_2)

{
  undefined8 uVar1;
  undefined8 *puVar2;
  
  puVar2 = (undefined8 *)FUN_000111d0();
  uVar1 = DAT_000118e0;
  if (puVar2 != (undefined8 *)0x0) {
    *(undefined4 *)(puVar2 + 1) = param_2;
    *(undefined4 *)((int)puVar2 + 0xc) = 0;
    *puVar2 = uVar1;
  }
  return;
}


/* ==== FUN_000118e8 @ 000118e8 size=36 ==== */

void FUN_000118e8(undefined4 param_1,int param_2)

{
  undefined8 uVar1;
  undefined8 *puVar2;
  
  if (param_2 == 0) {
    puVar2 = (undefined8 *)FUN_000111a8(param_1,0x10);
  }
  else {
    puVar2 = (undefined8 *)FUN_000111d0();
  }
  uVar1 = DAT_00011910;
  if (puVar2 != (undefined8 *)0x0) {
    *(int *)(puVar2 + 1) = param_2;
    *(undefined4 *)((int)puVar2 + 0xc) = 0;
    *puVar2 = uVar1;
  }
  return;
}


/* ==== FUN_00011918 @ 00011918 size=80 ==== */

void FUN_00011918(undefined4 param_1,short *param_2)

{
  int iVar1;
  short *psVar2;
  uint uVar3;
  int iVar4;
  
  if (param_2 != (short *)0x0) {
    uVar3 = 0;
    psVar2 = param_2;
    while (*psVar2 != 0) {
      uVar3 = uVar3 + 1;
      psVar2 = psVar2 + 1;
    }
    if (uVar3 < 0x20000000) {
      iVar4 = (uVar3 + 1) * 2;
      FUN_000118b4(param_1,uVar3);
      iVar1 = FUN_000111a8(param_1,iVar4);
      if (iVar1 == 0) {
        return;
      }
      (*(code *)PTR_memcpy_00013070)(iVar1,param_2,iVar4);
      return;
    }
  }
  FUN_000118b4(param_1,0xffffffff);
  return;
}


/* ==== FUN_00011966 @ 00011966 size=72 ==== */

void FUN_00011966(undefined4 param_1,byte *param_2)

{
  size_t sVar1;
  ushort *puVar2;
  
  if ((param_2 == (byte *)0x0) || (sVar1 = strlen((char *)param_2), 0x1fffffff < sVar1)) {
    FUN_000118b4(param_1,0xffffffff);
    return;
  }
  FUN_000118b4(param_1,sVar1);
  puVar2 = (ushort *)FUN_000111a8(param_1,(sVar1 + 1) * 2);
  if (puVar2 != (ushort *)0x0) {
    while( true ) {
      if (*param_2 == 0) break;
      *puVar2 = (ushort)*param_2;
      puVar2 = puVar2 + 1;
      param_2 = param_2 + 1;
    }
    *puVar2 = 0;
  }
  return;
}


/* ==== FUN_000119ae @ 000119ae size=14 ==== */

undefined4 FUN_000119ae(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  
  puVar1 = (undefined4 *)FUN_000111fe(param_1,4,param_3,param_4,param_4);
  uVar2 = 0;
  if (puVar1 != (undefined4 *)0x0) {
    uVar2 = *puVar1;
  }
  return uVar2;
}


/* ==== FUN_000119bc @ 000119bc size=26 ==== */

void FUN_000119bc(undefined4 param_1,int *param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  undefined4 extraout_r2;
  
  iVar1 = FUN_000119ae();
  if (param_2 != (int *)0x0) {
    *param_2 = iVar1;
  }
  FUN_000111fe(param_1,(iVar1 + 1) * 2,extraout_r2,param_4);
  return;
}


/* ==== FUN_000119d6 @ 000119d6 size=70 ==== */

int FUN_000119d6(int *param_1)

{
  int *piVar1;
  int iVar2;
  
  iVar2 = 0;
  while( true ) {
    if (iVar2 == param_1[3]) {
      param_1[2] = 0;
      param_1[6] = param_1[6] | 2;
      return 0;
    }
    if (*(int *)(param_1[1] + iVar2 * 4) == *param_1 - param_1[4]) break;
    iVar2 = iVar2 + 1;
  }
  piVar1 = (int *)FUN_000111fe(param_1,0x10);
  if (piVar1 == (int *)0x0) {
    return 0;
  }
  if (*piVar1 == DAT_00011a1c) {
    iVar2 = piVar1[2];
  }
  else {
    iVar2 = 0;
  }
  return iVar2;
}


/* ==== _fini @ 00011a20 size=8 ==== */

void _fini(void)

{
  return;
}


