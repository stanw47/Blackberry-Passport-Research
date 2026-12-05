/* decompiled from android_resmgr */
/* ==== _init @ 00011d28 size=8 ==== */

int _init(EVP_PKEY_CTX *ctx)

{
  return (int)ctx;
}


/* ==== main @ 00012278 size=152 ==== */

void main(void)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  undefined4 local_44;
  int local_40;
  undefined1 local_3c;
  int local_38;
  undefined4 local_34;
  undefined4 local_18;
  int local_14;
  
  iVar3 = DAT_00012310 + 0x1228a;
  piVar2 = *(int **)(iVar3 + DAT_00012314);
  local_14 = *piVar2;
  local_40 = DAT_00012318 + 0x12294;
  local_3c = 5;
  local_44 = 1;
  local_38 = DAT_0001231c + 0x122a4;
  local_34 = 2;
  iVar1 = slog2_register(&local_44,&local_18,0);
  if (iVar1 == -1) {
    fputs((char *)(DAT_00012324 + 0x122ba),*(FILE **)(iVar3 + DAT_00012320));
  }
  slog2_set_verbosity(local_18,local_3c);
  slog2_set_default_buffer(local_18);
  slog2c(0,0,5,DAT_00012328 + 0x122d8);
  setrootgroups();
  setregid(0,0);
  setreuid(0,0);
  retainAndroidResmgrSystemCapabilities();
  FUN_00012788();
  pause();
  FUN_0001279e();
  if (local_14 != *piVar2) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(0);
  }
  return;
}


/* ==== entry @ 0001232c size=164 ==== */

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
  iVar2 = DAT_000123d4 + 0x12374;
  _preinit_array(*(undefined4 *)(iVar2 + DAT_000123d8),*(undefined4 *)(iVar2 + DAT_000123dc));
  _fini_array(*(undefined4 *)(iVar2 + DAT_000123e0),*(undefined4 *)(iVar2 + DAT_000123e4));
  _init_array(*(undefined4 *)(iVar2 + DAT_000123e8),*(undefined4 *)(iVar2 + DAT_000123ec));
  **(undefined4 **)(iVar2 + DAT_000123f0) = 0;
  iVar2 = main(param_2,&param_3,&param_4 + param_2 * 4);
                    /* WARNING: Subroutine does not return */
  exit(iVar2);
}


/* ==== _FINI_0 @ 000123f4 size=56 ==== */

void _FINI_0(void)

{
  int iVar1;
  
  iVar1 = DAT_00012430 + 0x12402;
  if (*(char *)(DAT_0001242c + 0x12400) == '\0') {
    if (*(int *)(iVar1 + DAT_00012434) != 0) {
      __cxa_finalize(*(undefined4 *)(DAT_00012438 + 0x12410));
    }
    if (*(int *)(iVar1 + DAT_0001243c) != 0) {
      __deregister_frame_info(DAT_00012440 + 0x12420);
    }
    *(undefined1 *)(DAT_00012444 + 0x1242a) = 1;
  }
  return;
}


/* ==== _INIT_0 @ 00012448 size=44 ==== */

void _INIT_0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  code *pcVar2;
  int iVar3;
  
  iVar3 = DAT_00012474 + 0x12454;
  iVar1 = *(int *)(iVar3 + DAT_00012478);
  if (iVar1 != 0) {
    __register_frame_info(DAT_0001247c + 0x1245e,DAT_00012480 + 0x12460,param_3,iVar1,param_4);
  }
  if ((*(int *)(DAT_00012484 + 0x12468) != 0) &&
     (pcVar2 = *(code **)(iVar3 + DAT_00012488), pcVar2 != (code *)0x0)) {
    (*pcVar2)();
  }
  return;
}


/* ==== FUN_0001248c @ 0001248c size=162 ==== */

void FUN_0001248c(undefined4 *param_1)

{
  int *piVar1;
  char *pcVar2;
  int iVar3;
  int *piVar4;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 local_48;
  undefined4 local_44;
  undefined2 local_3c;
  undefined2 local_3a;
  undefined2 local_38;
  undefined2 local_36;
  int local_14;
  
  iVar3 = DAT_00012530 + 0x124a0;
  piVar4 = *(int **)(iVar3 + DAT_00012534);
  local_14 = *piVar4;
  memset(&local_58,0,0x44);
  local_58 = *param_1;
  local_54 = *(undefined4 *)(iVar3 + DAT_00012538);
  local_50 = *(undefined4 *)(iVar3 + DAT_0001253c);
  local_4c = *(undefined4 *)(iVar3 + DAT_00012540);
  local_48 = *(undefined4 *)(iVar3 + DAT_00012544);
  local_44 = *(undefined4 *)(iVar3 + DAT_00012548);
  local_3c = 1;
  local_3a = 1;
  local_38 = 4;
  local_36 = 0x32;
  iVar3 = thread_pool_create(&local_58);
  param_1[2] = iVar3;
  if (iVar3 == 0) {
    piVar1 = (int *)__get_errno_ptr();
    pcVar2 = strerror(*piVar1);
    slogf(0x2774,2,DAT_0001254c + 0x12504,pcVar2);
    resmgr_detach(*param_1,param_1[1],0);
    dispatch_destroy(*param_1);
  }
  thread_pool_start(param_1[2]);
  if (local_14 != *piVar4) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(0);
  }
  return;
}


/* ==== getAndroidPlayerGid @ 000125c0 size=22 ==== */

undefined4 getAndroidPlayerGid(void)

{
  pthread_once((pthread_once_t *)(DAT_000125d8 + 0x125ca),(__init_routine *)(DAT_000125dc + 0x125cc)
              );
  return *(undefined4 *)(DAT_000125e0 + 0x125d4);
}


/* ==== FUN_000125e4 @ 000125e4 size=356 ==== */

void FUN_000125e4(int *param_1)

{
  int iVar1;
  int *piVar2;
  undefined4 uVar3;
  char *pcVar4;
  int *piVar5;
  undefined1 auStack_b0 [156];
  int local_14;
  
  piVar5 = *(int **)(DAT_00012748 + 0x125f0 + DAT_0001274c);
  local_14 = *piVar5;
  if ((param_1[0x55] << 0x17 < 0) ||
     (iVar1 = stat64((char *)param_1[0x54],(stat64 *)auStack_b0), iVar1 != 0)) {
    iVar1 = dispatch_create();
    *param_1 = iVar1;
    if (iVar1 != 0) {
      iVar1 = resmgr_attach(iVar1,param_1 + 0x40,param_1[0x54],0,param_1[0x55],param_1 + 3,
                            param_1 + 0xc,param_1 + 0x2a);
      param_1[1] = iVar1;
      if (iVar1 == -1) {
        piVar2 = (int *)__get_errno_ptr();
        pcVar4 = strerror(*piVar2);
        slogf(0x2774,2,DAT_00012758 + 0x12686,pcVar4);
      }
      else {
        iVar1 = pthread_attr_init((pthread_attr_t *)(auStack_b0 + 0x50));
        if (iVar1 == 0) {
          iVar1 = pthread_attr_setdetachstate((pthread_attr_t *)(auStack_b0 + 0x50),1);
          if (iVar1 == 0) {
            iVar1 = pthread_create((pthread_t *)(auStack_b0 + 0x48),
                                   (pthread_attr_t *)(auStack_b0 + 0x50),
                                   (__start_routine *)(DAT_00012764 + 0x126de),param_1);
            if (iVar1 == 0) {
              auStack_b0._76_4_ = iVar1;
              pthread_attr_getstacksize
                        ((pthread_attr_t *)(auStack_b0 + 0x50),(size_t *)(auStack_b0 + 0x4c));
              pthread_setname_np(auStack_b0._72_4_,(char *)param_1[0x54]);
              pthread_attr_destroy((pthread_attr_t *)(auStack_b0 + 0x50));
              uVar3 = 0;
              goto LAB_00012738;
            }
            pthread_attr_destroy((pthread_attr_t *)(auStack_b0 + 0x50));
            piVar2 = (int *)__get_errno_ptr();
            pcVar4 = strerror(*piVar2);
            iVar1 = DAT_00012768 + 0x12702;
          }
          else {
            pthread_attr_destroy((pthread_attr_t *)(auStack_b0 + 0x50));
            piVar2 = (int *)__get_errno_ptr();
            pcVar4 = strerror(*piVar2);
            iVar1 = DAT_00012760 + 0x126d2;
          }
        }
        else {
          piVar2 = (int *)__get_errno_ptr();
          pcVar4 = strerror(*piVar2);
          iVar1 = DAT_0001275c + 0x126aa;
        }
        slogf(0x2774,2,iVar1,pcVar4);
        resmgr_detach(*param_1,param_1[1],0);
      }
      dispatch_destroy(*param_1);
      uVar3 = 0;
      goto LAB_00012738;
    }
    piVar2 = (int *)__get_errno_ptr();
    pcVar4 = strerror(*piVar2);
    iVar1 = DAT_00012754 + 0x1263a;
  }
  else {
    pcVar4 = (char *)param_1[0x54];
    iVar1 = DAT_00012750 + 0x1261a;
  }
  slogf(0x2774,2,iVar1,pcVar4);
  uVar3 = 0xffffffff;
LAB_00012738:
  if (local_14 != *piVar5) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar3);
  }
  return;
}


/* ==== FUN_0001276c @ 0001276c size=30 ==== */

void FUN_0001276c(int param_1)

{
  thread_pool_destroy(*(undefined4 *)(param_1 + 8));
  free(*(void **)(param_1 + 0x150));
  (*(code *)PTR_free_0001a158)(param_1);
  return;
}


/* ==== FUN_00012788 @ 00012788 size=86 ==== */

void FUN_00012788(void)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  
  FUN_00012b44();
  FUN_00014cdc();
  FUN_0001679e();
  piVar3 = (int *)(DAT_00016c00 + 0x16bc6);
  if (*piVar3 == 0) {
    iVar1 = FUN_00016ab8(DAT_00016c04 + 0x16bd0,DAT_00016c08 + 0x16bd2);
    *piVar3 = iVar1;
    if (iVar1 != 0) {
      FUN_000125e4();
    }
  }
  iVar1 = DAT_00016c0c;
  if (*(int *)(DAT_00016c0c + 0x16be6) == 0) {
    iVar2 = FUN_00016ab8(DAT_00016c10 + 0x16bec,DAT_00016c14 + 0x16bee);
    *(int *)(iVar1 + 0x16be6) = iVar2;
    if (iVar2 != 0) {
      FUN_000125e4();
      return;
    }
  }
  return;
}


/* ==== FUN_0001279e @ 0001279e size=58 ==== */

void FUN_0001279e(void)

{
  int iVar1;
  int *piVar2;
  
  FUN_00012ca0();
  FUN_00014e4c();
  FUN_000168a8();
  iVar1 = DAT_00016c3c;
  if (*(int *)(DAT_00016c3c + 0x16c24) != 0) {
    FUN_0001276c();
    *(undefined4 *)(iVar1 + 0x16c24) = 0;
  }
  piVar2 = (int *)(DAT_00016c40 + 0x16c30);
  if (*piVar2 != 0) {
    FUN_0001276c();
    *piVar2 = 0;
  }
  return;
}


/* ==== FUN_000127b4 @ 000127b4 size=48 ==== */

undefined4 FUN_000127b4(undefined4 *param_1,int param_2)

{
  void *pvVar1;
  int iVar2;
  size_t __size;
  
  __size = param_1[2];
  if ((int)__size < param_2) {
    do {
      iVar2 = (int)__size >> 1;
      if (__size == 0) {
        iVar2 = 0x40;
      }
      __size = __size + iVar2;
    } while ((int)__size < param_2);
    pvVar1 = realloc((void *)*param_1,__size);
    if (pvVar1 == (void *)0x0) {
      return 0xffffffff;
    }
    *param_1 = pvVar1;
    param_1[2] = __size;
  }
  return 0;
}


/* ==== FUN_000127e4 @ 000127e4 size=34 ==== */

undefined4 FUN_000127e4(undefined4 *param_1)

{
  undefined1 *puVar1;
  
  puVar1 = malloc(0x40);
  *param_1 = puVar1;
  if (puVar1 == (undefined1 *)0x0) {
    return 0xffffffff;
  }
  *puVar1 = 0;
  param_1[1] = 0;
  param_1[2] = 0x40;
  return 0;
}


/* ==== FUN_00012806 @ 00012806 size=104 ==== */

void FUN_00012806(int *param_1,char *param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  size_t __maxlen;
  undefined4 uStack_8;
  undefined4 uStack_4;
  
  piVar3 = *(int **)(DAT_00012870 + 0x12816 + DAT_00012874);
  iVar2 = *piVar3;
  uStack_8 = param_3;
  uStack_4 = param_4;
  do {
    __maxlen = param_1[2] - param_1[1];
    iVar1 = vsnprintf((char *)(*param_1 + param_1[1]),__maxlen,param_2,&uStack_8);
    if (iVar1 < 0) goto LAB_00012858;
    if (iVar1 < (int)__maxlen) {
      param_1[1] = param_1[1] + iVar1;
      goto LAB_00012858;
    }
    iVar1 = FUN_000127b4(param_1,param_1[1] + iVar1 + 1);
  } while (-1 < iVar1);
  iVar1 = -1;
LAB_00012858:
  if (iVar2 != *piVar3) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(iVar1);
  }
  return;
}


/* ==== FUN_00012878 @ 00012878 size=50 ==== */

undefined4 FUN_00012878(int *param_1,void *param_2,size_t param_3)

{
  int iVar1;
  
  iVar1 = FUN_000127b4(param_1,param_3 + param_1[1]);
  if (iVar1 < 0) {
    return 0xffffffff;
  }
  memcpy((void *)(*param_1 + param_1[1]),param_2,param_3);
  param_1[1] = param_1[1] + param_3;
  return 0;
}


/* ==== FUN_000128c2 @ 000128c2 size=22 ==== */

void FUN_000128c2(int param_1)

{
  if (*(void **)(param_1 + 0x20) != (void *)0x0) {
    free(*(void **)(param_1 + 0x20));
  }
  (*(code *)PTR_free_0001a158)(param_1);
  return;
}


/* ==== FUN_000128d8 @ 000128d8 size=188 ==== */

int FUN_000128d8(undefined4 *param_1,int param_2,int *param_3,code *param_4)

{
  char cVar1;
  int iVar2;
  int *piVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  
  if (param_3[6] == 0) {
    iVar2 = (*param_4)(param_1,param_3 + 8,param_3 + 7,param_4,param_4);
    if (iVar2 != 0) {
      piVar3 = (int *)__get_errno_ptr();
      return *piVar3;
    }
    param_3[6] = 1;
  }
  iVar2 = iofunc_read_verify(param_1,param_2,param_3,0);
  if (iVar2 != 0) {
    return iVar2;
  }
  cVar1 = *(char *)(param_2 + 8);
  if (cVar1 == '\x05') {
    uVar4 = *(uint *)(param_2 + 0x10);
    iVar2 = *(int *)(param_2 + 0x14);
  }
  else {
    if (cVar1 != '\0') {
      return 0x59;
    }
    uVar4 = param_3[2];
    iVar2 = param_3[3];
  }
  if ((iVar2 < 0) || ((int)(uint)(uVar4 < (uint)param_3[7]) <= iVar2)) {
    uVar5 = 0;
  }
  else {
    uVar5 = param_3[7] - uVar4;
  }
  uVar6 = *(uint *)(param_2 + 4);
  if ((int)uVar5 < (int)*(uint *)(param_2 + 4)) {
    uVar6 = uVar5;
  }
  if ((int)uVar6 < 1) {
    MsgReply(*param_1,0,0,0);
  }
  else {
    MsgReply(*param_1,uVar6,param_3[8] + uVar4,uVar6);
    *(uint *)(*param_3 + 4) = *(uint *)(*param_3 + 4) | 0x42;
    if (cVar1 != '\0') {
      return -0x80000000;
    }
    uVar4 = param_3[2];
    param_3[2] = uVar4 + uVar6;
    param_3[3] = param_3[3] + ((int)uVar6 >> 0x1f) + (uint)CARRY4(uVar4,uVar6);
  }
  return -0x80000000;
}


/* ==== FUN_00012994 @ 00012994 size=16 ==== */

void FUN_00012994(void)

{
  FUN_000128d8();
  return;
}


/* ==== FUN_00012b44 @ 00012b44 size=318 ==== */

void FUN_00012b44(char *param_1,undefined4 param_2,undefined4 param_3)

{
  void *__s;
  int *piVar1;
  undefined4 uVar2;
  int *piVar3;
  char *pcVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  
  piVar3 = (int *)(DAT_00012c84 + 0x12b5e);
  iVar6 = DAT_00012c88 + 0x12b5e;
  iVar7 = DAT_00012c8c + 0x12b60;
  iVar8 = DAT_00012c90 + 0x12b62;
  do {
    pcVar4 = (char *)piVar3[-2];
    if (pcVar4 == (char *)0x0) {
      return;
    }
    if (*piVar3 == 0) {
      iVar5 = piVar3[-1];
      __s = malloc(0x158);
      if (__s == (void *)0x0) {
        piVar1 = (int *)__get_errno_ptr();
        pcVar4 = strerror(*piVar1);
        slogf(0x2774,2,DAT_00012c98 + 0x12ba0,pcVar4,param_1,param_2,param_3);
      }
      else {
        memset(__s,0,0x158);
        *(undefined4 *)((int)__s + 0x104) = 1;
        *(undefined4 *)((int)__s + 0x108) = 0x8000;
        iofunc_func_init(8,(int)__s + 0xc,0x1d,(int)__s + 0x30);
        *(int *)((int)__s + 0x34) = iVar5;
        iofunc_attr_init((int)__s + 0xa8,0x8120,0,0);
        *(undefined4 *)((int)__s + 0xe0) = 0x32a;
        uVar2 = getAndroidPlayerGid();
        *(undefined4 *)((int)__s + 0x138) = 5;
        *(int *)((int)__s + 0x130) = (int)__s + 0x138;
        *(int *)((int)__s + 0xa8) = (int)__s + 0x120;
        *(undefined4 *)((int)__s + 0xe4) = uVar2;
        *(int *)((int)__s + 0x13c) = iVar7;
        *(int *)((int)__s + 0x140) = iVar8;
        *(undefined4 *)((int)__s + 0xd0) = 0;
        *(undefined4 *)((int)__s + 0xd4) = 0;
        pcVar4 = strdup(pcVar4);
        *(char **)((int)__s + 0x150) = pcVar4;
        if (pcVar4 != (char *)0x0) {
          *piVar3 = (int)__s;
          FUN_000125e4(__s);
          goto LAB_00012c72;
        }
        free(__s);
        piVar1 = (int *)__get_errno_ptr();
        uVar2 = *(undefined4 *)((int)__s + 0x150);
        pcVar4 = strerror(*piVar1);
        slogf(0x2774,2,DAT_00012c9c + 0x12c46,uVar2,pcVar4);
      }
      iVar5 = piVar3[-2];
      piVar1 = (int *)__get_errno_ptr();
      param_1 = strerror(*piVar1);
      slogf(0x2774,2,iVar6,iVar5,param_1);
    }
    else {
      slogf(0x2774,2,DAT_00012c94 + 0x12b74,pcVar4,param_1,param_2,param_3);
    }
LAB_00012c72:
    piVar3 = piVar3 + 3;
  } while( true );
}


/* ==== FUN_00012ca0 @ 00012ca0 size=30 ==== */

void FUN_00012ca0(void)

{
  int *piVar1;
  
  for (piVar1 = (int *)(DAT_00012cc0 + 0x12caa); *piVar1 != 0; piVar1 = piVar1 + 3) {
    if (piVar1[2] != 0) {
      FUN_0001276c();
      piVar1[2] = 0;
    }
  }
  return;
}


/* ==== FUN_00012cdc @ 00012cdc size=28 ==== */

undefined4 FUN_00012cdc(undefined4 *param_1,uint param_2)

{
  int iVar1;
  
  while( true ) {
    if (param_1 == (undefined4 *)0x0) {
      return 0;
    }
    iVar1 = param_1[3];
    if (((iVar1 != 0) && (*(char *)(iVar1 + 1) == '\x12')) && (*(ushort *)(iVar1 + 2) == param_2))
    break;
    param_1 = (undefined4 *)*param_1;
  }
  return param_1[1];
}


/* ==== FUN_00012ce2 @ 00012ce2 size=64 ==== */

void FUN_00012ce2(undefined4 param_1,int param_2)

{
  FUN_00012806(param_1,DAT_00012d24 + 0x12d1a,*(undefined4 *)(param_2 + 0x30),param_2,
               *(undefined4 *)(param_2 + 0x40),*(undefined4 *)(param_2 + 0x44),
               *(undefined4 *)(param_2 + 0x38),*(undefined4 *)(param_2 + 0x3c),0,0,0,0,0);
  return;
}


/* ==== FUN_00012d28 @ 00012d28 size=164 ==== */

void FUN_00012d28(undefined4 param_1,int param_2)

{
  undefined2 uVar1;
  undefined2 uVar2;
  int iVar3;
  undefined4 *puVar4;
  int *piVar5;
  int iVar6;
  bool bVar7;
  undefined1 local_45;
  undefined4 uStack_44;
  undefined4 local_40;
  undefined4 uStack_3c;
  undefined4 uStack_38;
  undefined4 uStack_34;
  undefined4 local_30;
  undefined4 uStack_2c;
  undefined4 uStack_28;
  int local_24;
  
  piVar5 = *(int **)(DAT_00012dcc + 0x12d38 + DAT_00012dd0);
  uVar1 = *(undefined2 *)(param_2 + 0x4a);
  local_24 = *piVar5;
  uVar2 = *(undefined2 *)(param_2 + 0x152);
  iVar6 = DAT_00012dd4 + 0x12d52;
  uStack_44 = *(undefined4 *)(param_2 + 0x60);
  local_40 = *(undefined4 *)(param_2 + 0x150);
  uStack_3c = *(undefined4 *)(param_2 + 0x154);
  uStack_38 = *(undefined4 *)(param_2 + 0x158);
  uStack_34 = *(undefined4 *)(param_2 + 0x15c);
  local_30 = *(undefined4 *)(param_2 + 0x160);
  uStack_2c = *(undefined4 *)(param_2 + 0x164);
  uStack_28 = *(undefined4 *)(param_2 + 0x168);
  puVar4 = &uStack_44;
  iVar3 = 0xf;
  do {
    puVar4 = (undefined4 *)((int)puVar4 + -1);
    FUN_00012806(param_1,iVar6,*(undefined1 *)puVar4);
    bVar7 = iVar3 != 0;
    iVar3 = iVar3 + -1;
  } while (bVar7);
  puVar4 = &uStack_28;
  iVar3 = 0xf;
  iVar6 = DAT_00012dd8 + 0x12d98;
  FUN_00012806(param_1,DAT_00012ddc + 0x12d9a,uVar1);
  do {
    puVar4 = (undefined4 *)((int)puVar4 + -1);
    FUN_00012806(param_1,iVar6,*(undefined1 *)puVar4);
    bVar7 = iVar3 != 0;
    iVar3 = iVar3 + -1;
  } while (bVar7);
  FUN_00012806(param_1,DAT_00012de0 + 0x12db8,uVar2);
  if (local_24 != *piVar5) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


/* ==== FUN_00012de4 @ 00012de4 size=80 ==== */

void FUN_00012de4(undefined4 param_1,int param_2)

{
  undefined4 uVar1;
  
  uVar1 = 0;
  if (*(int *)(param_2 + 0x30) != 1) {
    uVar1 = 0xffffffff;
  }
  FUN_00012806(param_1,DAT_00012e34 + 0x12e2e,*(int *)(param_2 + 0x30),uVar1,
               *(undefined4 *)(param_2 + 0x40),*(undefined4 *)(param_2 + 0x44),
               *(undefined4 *)(param_2 + 0x38),*(undefined4 *)(param_2 + 0x3c),0,0,0,0,0);
  return;
}


/* ==== FUN_00012e38 @ 00012e38 size=78 ==== */

void FUN_00012e38(undefined4 param_1,undefined4 param_2,int param_3)

{
  FUN_00012806(param_2,DAT_00012e88 + 0x12e4a,param_1,param_1,param_1,param_2,param_3);
  FUN_00012806(param_2,DAT_00012e8c + 0x12e78,*(undefined4 *)(param_3 + 0x4c),
               *(undefined2 *)(param_3 + 0x4a),*(undefined4 *)(param_3 + 0x154),
               *(undefined2 *)(param_3 + 0x152));
  FUN_00012de4(param_2,param_3);
  return;
}


/* ==== FUN_00012e90 @ 00012e90 size=146 ==== */

void FUN_00012e90(undefined4 param_1,size_t *param_2)

{
  int iVar1;
  void *__oldval;
  int *piVar2;
  size_t __size;
  undefined4 local_40;
  int aiStack_3c [6];
  undefined4 local_24;
  undefined4 local_20;
  int local_1c;
  
  __oldval = (void *)0x0;
  piVar2 = *(int **)(DAT_00012f24 + 0x12e9e + DAT_00012f28);
  local_40 = 0;
  local_1c = *piVar2;
  *param_2 = 0;
  memset(aiStack_3c,0,0x20);
  iVar1 = sysctlnametomib(param_1,aiStack_3c,&local_40);
  if (iVar1 != 0) goto LAB_00012f0e;
  iVar1 = sysctl(aiStack_3c,8,(void *)0x0,param_2,(void *)0x0,0);
  if (iVar1 != -1) {
    __size = *param_2;
    __oldval = malloc(__size);
    if (__oldval == (void *)0x0) goto LAB_00012f0e;
    local_24 = 0x288;
    local_20 = __aeabi_uidiv(__size);
    iVar1 = sysctl(aiStack_3c,8,__oldval,param_2,(void *)0x0,0);
    if (iVar1 == 0) goto LAB_00012f0e;
    free(__oldval);
  }
  __oldval = (void *)0x0;
LAB_00012f0e:
  if (local_1c != *piVar2) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(__oldval);
  }
  return;
}


/* ==== getNetRoute @ 00012f2c size=668 ==== */

void getNetRoute(undefined4 param_1,undefined4 *param_2,undefined4 *param_3)

{
  uint uVar1;
  int iVar2;
  ushort *__oldval;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  uint uVar11;
  uint uVar12;
  undefined4 uVar13;
  ushort uVar14;
  int iVar15;
  int iVar16;
  int iVar17;
  ushort *puVar18;
  ushort *puVar19;
  ushort *puVar20;
  int *piVar21;
  ushort *puVar22;
  ushort *puVar23;
  ushort *puVar24;
  int iVar25;
  ushort *puVar26;
  undefined4 uVar27;
  undefined4 uVar28;
  undefined4 uVar29;
  undefined4 uVar30;
  undefined4 uVar31;
  undefined4 uVar32;
  undefined4 uVar33;
  undefined4 uVar34;
  undefined4 local_54;
  undefined4 local_50;
  size_t local_48;
  int local_44;
  undefined4 uStack_40;
  undefined4 uStack_3c;
  undefined4 uStack_38;
  undefined4 local_34;
  undefined4 uStack_30;
  int local_2c;
  
  piVar21 = *(int **)(DAT_000131c8 + 0x12f40 + DAT_000131cc);
  local_48 = 0;
  local_2c = *piVar21;
  local_44 = *(int *)(DAT_000131d0 + 0x12f4a);
  uStack_40 = *(undefined4 *)(DAT_000131d0 + 0x12f4e);
  uStack_3c = *(undefined4 *)(DAT_000131d0 + 0x12f52);
  uStack_38 = *(undefined4 *)(DAT_000131d0 + 0x12f56);
  local_34 = *(undefined4 *)(DAT_000131d0 + 0x12f5a);
  uStack_30 = *(undefined4 *)(DAT_000131d0 + 0x12f5e);
  iVar2 = sysctl(&local_44,6,(void *)0x0,&local_48,(void *)0x0,0);
  if (-1 < iVar2) {
    if (local_48 == 0) {
      __oldval = (ushort *)0x0;
      puVar26 = (ushort *)0x0;
LAB_00012fa2:
      iVar2 = FUN_000127e4(&local_54);
      if (-1 < iVar2) {
        iVar2 = DAT_000131d4 + 0x12fc4;
        uVar3 = 0x10;
        iVar15 = DAT_000131d8 + 0x12fca;
        iVar4 = DAT_000131dc + 0x12fd4;
        uVar31 = 0x10;
        iVar16 = DAT_000131e0 + 0x12fdc;
        uVar27 = 8;
        iVar5 = DAT_000131e4 + 0x12fe4;
        uVar28 = 8;
        uVar29 = 8;
        uVar30 = 8;
        iVar6 = DAT_000131e8 + 0x12ff0;
        uVar32 = 8;
        uVar33 = 8;
        uVar34 = 8;
        iVar7 = DAT_000131ec + 0x12ffc;
        iVar17 = DAT_000131f0 + 0x13004;
        iVar8 = DAT_000131f4 + 0x13008;
        iVar9 = DAT_000131fc + 0x13012;
        FUN_00012806(&local_54,DAT_00013200 + 0x13018,0x10,DAT_000131f8 + 0x13010,0x10,iVar15,0x10,
                     iVar16,8,iVar2,8,iVar4,8,iVar5,8,iVar6,0x10,iVar7,8,iVar8,8,iVar9,8,iVar17);
        iVar10 = DAT_00013204 + 0x13020;
        for (puVar20 = __oldval; puVar20 < puVar26;
            puVar20 = (ushort *)((int)puVar20 + (uint)*puVar20)) {
          if (*(char *)((int)puVar20 + 0x4d) == '\x02') {
            uVar12 = *(uint *)(puVar20 + 6);
            puVar19 = puVar20 + 0x26;
            puVar18 = puVar19;
            puVar22 = (ushort *)0x0;
            if ((uVar12 & 1) != 0) {
              if ((byte)puVar20[0x26] == 0) {
                uVar11 = 4;
              }
              else {
                uVar11 = (byte)puVar20[0x26] + 3 & 0xfffffffc;
              }
              puVar18 = (ushort *)((int)puVar19 + uVar11);
              puVar22 = puVar19;
            }
            puVar19 = puVar18;
            puVar24 = (ushort *)0x0;
            if ((uVar12 & 2) != 0) {
              if ((byte)*puVar18 == 0) {
                uVar11 = 4;
              }
              else {
                uVar11 = (byte)*puVar18 + 3 & 0xfffffffc;
              }
              puVar19 = (ushort *)((int)puVar18 + uVar11);
              puVar24 = puVar18;
            }
            puVar18 = puVar19;
            puVar23 = (ushort *)0x0;
            if ((uVar12 & 4) != 0) {
              if ((byte)*puVar19 == 0) {
                uVar11 = 4;
              }
              else {
                uVar11 = (byte)*puVar19 + 3 & 0xfffffffc;
              }
              puVar18 = (ushort *)((int)puVar19 + uVar11);
              puVar23 = puVar19;
            }
            if ((int)(uVar12 << 0x1c) < 0) {
              if ((byte)*puVar18 == 0) {
                uVar11 = 4;
              }
              else {
                uVar11 = (byte)*puVar18 + 3 & 0xfffffffc;
              }
              puVar18 = (ushort *)((int)puVar18 + uVar11);
            }
            puVar19 = (ushort *)0x0;
            if ((uVar12 & 0x10) != 0) {
              puVar19 = puVar18;
            }
            uVar12 = 1 - (int)puVar22;
            if ((ushort *)0x1 < puVar22) {
              uVar12 = 0;
            }
            if (puVar19 == (ushort *)0x0) {
              uVar12 = uVar12 | 1;
            }
            if (((uVar12 == 0) && (*(byte *)((int)puVar19 + 1) == 0x12)) &&
               (*(byte *)((int)puVar22 + 1) == 2)) {
              puVar18 = puVar19 + 4;
              FUN_00012806(&local_54,iVar10,0x10,*(byte *)((int)puVar19 + 5),puVar18,iVar15,uVar3,
                           iVar16,uVar27,iVar2,uVar28,iVar4,uVar29,iVar5,uVar30,iVar6,uVar31,iVar7,
                           uVar32,iVar8,uVar33,iVar9,uVar34,iVar17);
              iVar25 = DAT_00013208 + 0x130da;
              FUN_00012806(&local_54,iVar25,*(undefined4 *)(puVar22 + 2));
              uVar14 = (ushort)*(byte *)((int)puVar24 + 1);
              if (uVar14 == 2) {
                uVar14 = puVar24[2];
                uVar13 = *(undefined4 *)(puVar24 + 2);
              }
              else {
                uVar13 = 0;
              }
              FUN_00012806(&local_54,iVar25,uVar13,uVar14,puVar18,iVar15,uVar3,iVar16,uVar27,iVar2,
                           uVar28,iVar4,uVar29,iVar5,uVar30,iVar6,uVar31,iVar7,uVar32,iVar8,uVar33,
                           iVar9,uVar34,iVar17);
              uVar11 = *(uint *)(puVar20 + 4);
              uVar12 = uVar11 & 1;
              if ((int)(uVar11 << 0x1e) < 0) {
                uVar12 = uVar12 | 2;
              }
              if ((int)(uVar11 << 0x1d) < 0) {
                uVar12 = uVar12 | 4;
              }
              if ((int)(uVar11 << 0x1b) < 0) {
                uVar12 = uVar12 | 0x10;
              }
              if ((int)(uVar11 << 0x1a) < 0) {
                uVar12 = uVar12 | 0x20;
              }
              if ((int)(uVar11 << 0x1c) < 0) {
                uVar12 = uVar12 | 0x200;
              }
              FUN_00012806(&local_54,DAT_0001320c + 0x13136,uVar12,uVar11 << 0x1c,puVar18);
              FUN_00012806(&local_54,DAT_00013210 + 0x13140);
              uVar12 = 0xffffffff;
              if (puVar23 != (ushort *)0x0) {
                uVar11 = 0x18;
                uVar12 = 0;
                iVar25 = 0;
                while (0 < (int)(((byte)*puVar23 - 3) - (iVar25 + 1))) {
                  uVar1 = uVar11 & 0xff;
                  uVar11 = uVar11 - 8;
                  uVar12 = uVar12 | (int)(char)*(byte *)((int)puVar23 + iVar25 + 4) << uVar1;
                  iVar25 = iVar25 + 1;
                }
              }
              FUN_00012806(&local_54,DAT_00013214 + 0x13174,
                           uVar12 << 0x18 | (uVar12 >> 8 & 0xff) << 0x10 |
                           (uVar12 >> 0x10 & 0xff) << 8 | uVar12 >> 0x18);
              FUN_00012806(&local_54,DAT_00013218 + 0x13182,*(undefined4 *)(puVar20 + 0x14),
                           *(undefined4 *)(puVar20 + 0x20));
              FUN_00012806(&local_54,DAT_0001321c + 0x1318c);
            }
          }
        }
        free(__oldval);
        uVar3 = 0;
        *param_3 = local_50;
        *param_2 = local_54;
        goto LAB_000131b4;
      }
    }
    else {
      __oldval = malloc(local_48);
      if (__oldval == (ushort *)0x0) goto LAB_000131b0;
      iVar2 = sysctl(&local_44,6,__oldval,&local_48,(void *)0x0,0);
      if (-1 < iVar2) {
        puVar26 = (ushort *)((int)__oldval + local_48);
        goto LAB_00012fa2;
      }
    }
    free(__oldval);
  }
LAB_000131b0:
  uVar3 = 0xffffffff;
LAB_000131b4:
  if (local_2c != *piVar21) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar3);
  }
  return;
}


/* ==== getNetArp @ 00013220 size=552 ==== */

void getNetArp(undefined4 param_1,undefined4 *param_2,undefined4 *param_3)

{
  int iVar1;
  ushort *__oldval;
  int iVar2;
  char *pcVar3;
  int iVar4;
  undefined4 uVar5;
  uint uVar6;
  int *piVar7;
  uint uVar8;
  sockaddr *__sa;
  ushort *puVar9;
  ushort *puVar10;
  int iVar11;
  int iVar12;
  void *local_464;
  undefined4 local_460;
  size_t local_458 [2];
  undefined4 local_450 [2];
  int local_448;
  undefined4 uStack_444;
  undefined4 uStack_440;
  undefined4 uStack_43c;
  undefined4 local_438;
  undefined4 uStack_434;
  char acStack_430 [1028];
  int local_2c;
  
  piVar7 = *(int **)(DAT_00013448 + 0x13238 + DAT_0001344c);
  local_458[0] = 0;
  local_2c = *piVar7;
  local_448 = *(int *)(DAT_00013450 + 0x1325a);
  uStack_444 = *(undefined4 *)(DAT_00013450 + 0x1325e);
  uStack_440 = *(undefined4 *)(DAT_00013450 + 0x13262);
  uStack_43c = *(undefined4 *)(DAT_00013450 + 0x13266);
  local_438 = *(undefined4 *)(DAT_00013450 + 0x1326a);
  uStack_434 = *(undefined4 *)(DAT_00013450 + 0x1326e);
  iVar1 = sysctl(&local_448,6,(void *)0x0,local_458,(void *)0x0,0);
  if (-1 < iVar1) {
    if (local_458[0] == 0) {
      __oldval = (ushort *)0x0;
      puVar10 = (ushort *)0x0;
LAB_0001329c:
      iVar1 = FUN_000127e4(&local_464);
      if (-1 < iVar1) {
        FUN_00012806(&local_464,DAT_00013460 + 0x132ce,0x10,DAT_0001346c + 0x132de,8,
                     DAT_00013454 + 0x132b6,8,DAT_0001345c + 0x132c6,0x18,DAT_00013468 + 0x132d8,8,
                     DAT_00013458 + 0x132be,0x10,DAT_00013464 + 0x132d0);
        iVar1 = getifaddrs(local_450);
        if (iVar1 == 0) {
          iVar1 = DAT_00013470 + 0x132fc;
          iVar11 = DAT_00013474 + 0x132fe;
          iVar12 = DAT_00013478 + 0x13302;
          for (puVar9 = __oldval; puVar9 < puVar10; puVar9 = (ushort *)((int)puVar9 + (uint)*puVar9)
              ) {
            if ((byte)puVar9[0x26] == 0) {
              uVar8 = 4;
            }
            else {
              uVar8 = (byte)puVar9[0x26] + 3 & 0xfffffffc;
            }
            __sa = (sockaddr *)((int)puVar9 + uVar8 + 0x4c);
            if ((*(short *)__sa->sa_data != 0) &&
               (iVar2 = thunk_FUN_00012cdc(local_450[0]), iVar2 != 0)) {
              pcVar3 = inet_ntoa((in_addr)*(in_addr_t *)(puVar9 + 0x28));
              FUN_00012806(&local_464,iVar11,0x10,pcVar3);
              FUN_00012806(&local_464,iVar12);
              if (__sa->sa_data[4] == '\0') {
                uVar8 = 0;
              }
              else {
                uVar8 = 2;
              }
              if (*(int *)(puVar9 + 0x18) == 0) {
                uVar8 = uVar8 | 4;
              }
              if ((int)((uint)puVar9[0x2d] << 0x1f) < 0) {
                uVar8 = uVar8 | 8;
              }
              if (*(int *)(puVar9 + 6) << 0x1d < 0) {
                uVar6 = (uint)(byte)__sa->sa_family;
                if (uVar6 == 0) {
                  uVar6 = 4;
                }
                else {
                  uVar6 = uVar6 + 3 & 0xfffffffc;
                }
                if (*(int *)(__sa->sa_data + uVar6 + 2) == -1) {
                  uVar8 = uVar8 | 8;
                }
              }
              FUN_00012806(&local_464,iVar1,uVar8);
              iVar4 = getnameinfo(__sa,(uint)(byte)__sa->sa_family,acStack_430,0x401,(char *)0x0,0,2
                                 );
              if (iVar4 == 0) {
                pcVar3 = acStack_430;
                iVar4 = DAT_00013484 + 0x133dc;
              }
              else {
                iVar4 = DAT_0001347c + 0x133ce;
                pcVar3 = (char *)(DAT_00013480 + 0x133d0);
              }
              FUN_00012806(&local_464,iVar4,0x18,pcVar3);
              FUN_00012806(&local_464,DAT_00013488 + 0x133e6);
              FUN_00012806(&local_464,DAT_0001348c + 0x133f8,0x10,0x10,iVar2);
              FUN_00012806(&local_464,DAT_00013490 + 0x13402);
            }
          }
          freeifaddrs(local_450[0]);
          free(__oldval);
          uVar5 = 0;
          *param_3 = local_460;
          *param_2 = local_464;
          goto LAB_0001342e;
        }
        free(local_464);
      }
    }
    else {
      __oldval = malloc(local_458[0]);
      if (__oldval == (ushort *)0x0) goto LAB_0001342a;
      iVar1 = sysctl(&local_448,6,__oldval,local_458,(void *)0x0,0);
      if (-1 < iVar1) {
        puVar10 = (ushort *)((int)__oldval + local_458[0]);
        goto LAB_0001329c;
      }
    }
    free(__oldval);
  }
LAB_0001342a:
  uVar5 = 0xffffffff;
LAB_0001342e:
  if (local_2c != *piVar7) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar5);
  }
  return;
}


/* ==== getTcp4Info @ 00013494 size=210 ==== */

void getTcp4Info(undefined4 param_1,undefined4 *param_2,undefined4 *param_3)

{
  void *__ptr;
  int iVar1;
  uint uVar2;
  undefined4 uVar3;
  int *piVar4;
  void *pvVar5;
  uint uVar6;
  int iVar7;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_30;
  int local_2c;
  
  piVar4 = *(int **)(DAT_00013568 + 0x134a4 + DAT_0001356c);
  local_2c = *piVar4;
  __ptr = (void *)FUN_00012e90(DAT_00013570 + 0x134ae,&local_30);
  if (__ptr != (void *)0x0) {
    iVar1 = FUN_000127e4(&local_3c);
    if (iVar1 == 0) {
      FUN_00012806(&local_3c,DAT_00013574 + 0x134dc);
      pvVar5 = __ptr;
      iVar1 = 0;
      for (uVar6 = 0; uVar2 = __aeabi_uidiv(local_30,0x288), uVar6 < uVar2; uVar6 = uVar6 + 1) {
        iVar7 = iVar1;
        if (*(int *)((int)pvVar5 + 0x30) == 1) {
          iVar7 = iVar1 + 1;
          FUN_00012e38(iVar1,&local_3c,pvVar5);
        }
        pvVar5 = (void *)((int)pvVar5 + 0x288);
        iVar1 = iVar7;
      }
      pvVar5 = __ptr;
      for (uVar6 = 0; uVar2 = __aeabi_uidiv(local_30,0x288), uVar6 < uVar2; uVar6 = uVar6 + 1) {
        iVar7 = iVar1;
        if (*(int *)((int)pvVar5 + 0x30) != 1) {
          iVar7 = iVar1 + 1;
          FUN_00012e38(iVar1,&local_3c,pvVar5);
        }
        pvVar5 = (void *)((int)pvVar5 + 0x288);
        iVar1 = iVar7;
      }
      free(__ptr);
      uVar3 = 0;
      *param_3 = local_38;
      *param_2 = local_3c;
      goto LAB_00013552;
    }
    free(__ptr);
  }
  uVar3 = 0xffffffff;
LAB_00013552:
  if (local_2c != *piVar4) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar3);
  }
  return;
}


/* ==== getTcp6Info @ 00013578 size=252 ==== */

void getTcp6Info(undefined4 param_1,undefined4 *param_2,undefined4 *param_3)

{
  void *__ptr;
  int iVar1;
  uint uVar2;
  undefined4 uVar3;
  int *piVar4;
  void *pvVar5;
  uint uVar6;
  int iVar7;
  int iVar8;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_30;
  int local_2c;
  
  piVar4 = *(int **)(DAT_00013674 + 0x13588 + DAT_00013678);
  local_2c = *piVar4;
  __ptr = (void *)FUN_00012e90(DAT_0001367c + 0x13594,&local_30);
  if (__ptr != (void *)0x0) {
    iVar1 = FUN_000127e4(&local_3c);
    iVar7 = DAT_00013684;
    if (iVar1 == 0) {
      FUN_00012806(&local_3c,DAT_00013680 + 0x135c4);
      pvVar5 = __ptr;
      iVar1 = 0;
      for (uVar6 = 0; uVar2 = __aeabi_uidiv(local_30,0x288), uVar6 < uVar2; uVar6 = uVar6 + 1) {
        iVar8 = iVar1;
        if (*(int *)((int)pvVar5 + 0x30) == 1) {
          iVar8 = iVar1 + 1;
          FUN_00012806(&local_3c,iVar7 + 0x135ca,iVar1);
          FUN_00012d28(&local_3c,pvVar5);
          FUN_00012de4(&local_3c,pvVar5);
        }
        pvVar5 = (void *)((int)pvVar5 + 0x288);
        iVar1 = iVar8;
      }
      iVar7 = DAT_00013688 + 0x1360c;
      pvVar5 = __ptr;
      for (uVar6 = 0; uVar2 = __aeabi_uidiv(local_30,0x288), uVar6 < uVar2; uVar6 = uVar6 + 1) {
        iVar8 = iVar1;
        if (*(int *)((int)pvVar5 + 0x30) != 1) {
          iVar8 = iVar1 + 1;
          FUN_00012806(&local_3c,iVar7,iVar1);
          FUN_00012d28(&local_3c,pvVar5);
          FUN_00012de4(&local_3c,pvVar5);
        }
        pvVar5 = (void *)((int)pvVar5 + 0x288);
        iVar1 = iVar8;
      }
      free(__ptr);
      uVar3 = 0;
      *param_3 = local_38;
      *param_2 = local_3c;
      goto LAB_00013660;
    }
    free(__ptr);
  }
  uVar3 = 0xffffffff;
LAB_00013660:
  if (local_2c != *piVar4) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar3);
  }
  return;
}


/* ==== getUdp4Info @ 0001368c size=220 ==== */

void getUdp4Info(undefined4 param_1,undefined4 *param_2,undefined4 *param_3)

{
  int iVar1;
  int iVar2;
  void *__ptr;
  int iVar3;
  uint uVar4;
  undefined4 uVar5;
  int *piVar6;
  void *pvVar7;
  uint uVar8;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_30;
  int local_2c;
  
  piVar6 = *(int **)(DAT_00013768 + 0x1369c + DAT_0001376c);
  local_2c = *piVar6;
  __ptr = (void *)FUN_00012e90(DAT_00013770 + 0x136a6,&local_30);
  if (__ptr != (void *)0x0) {
    iVar3 = FUN_000127e4(&local_3c);
    iVar2 = DAT_0001377c;
    iVar1 = DAT_00013778;
    if (iVar3 == 0) {
      FUN_00012806(&local_3c,DAT_00013774 + 0x136da);
      pvVar7 = __ptr;
      for (uVar8 = 0; uVar4 = __aeabi_uidiv(local_30,0x288), uVar8 < uVar4; uVar8 = uVar8 + 1) {
        FUN_00012806(&local_3c,iVar1 + 0x136e0,uVar8);
        FUN_00012806(&local_3c,iVar2 + 0x136e2,*(undefined4 *)((int)pvVar7 + 0x4c),
                     *(undefined2 *)((int)pvVar7 + 0x4a),*(undefined4 *)((int)pvVar7 + 0x154),
                     *(undefined2 *)((int)pvVar7 + 0x152));
        FUN_00012ce2(&local_3c,pvVar7);
        pvVar7 = (void *)((int)pvVar7 + 0x288);
      }
      free(__ptr);
      uVar5 = 0;
      *param_3 = local_38;
      *param_2 = local_3c;
      goto LAB_00013754;
    }
    free(__ptr);
  }
  uVar5 = 0xffffffff;
LAB_00013754:
  if (local_2c != *piVar6) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar5);
  }
  return;
}


/* ==== getUdp6Info @ 00013780 size=298 ==== */

void getUdp6Info(undefined4 param_1,undefined4 *param_2,undefined4 *param_3)

{
  undefined2 uVar1;
  undefined2 uVar2;
  int iVar3;
  void *__ptr;
  int iVar4;
  uint uVar5;
  undefined4 uVar6;
  int iVar7;
  int iVar8;
  int *piVar9;
  void *pvVar10;
  uint uVar11;
  int iVar12;
  undefined4 *puVar13;
  bool bVar14;
  undefined4 local_74;
  undefined4 local_70;
  undefined4 local_68;
  undefined4 local_64;
  undefined4 uStack_60;
  undefined4 uStack_5c;
  undefined4 uStack_58;
  undefined4 local_54;
  undefined4 uStack_50;
  undefined4 uStack_4c;
  undefined4 local_48;
  undefined4 uStack_44;
  undefined4 uStack_40;
  undefined4 uStack_3c;
  undefined4 local_38;
  undefined4 uStack_34;
  undefined4 uStack_30;
  int local_2c;
  
  piVar9 = *(int **)(DAT_000138ac + 0x13794 + DAT_000138b0);
  local_2c = *piVar9;
  __ptr = (void *)FUN_00012e90(DAT_000138b4 + 0x1379a,&local_68);
  if (__ptr != (void *)0x0) {
    iVar4 = FUN_000127e4(&local_74);
    iVar3 = DAT_000138bc;
    if (iVar4 == 0) {
      FUN_00012806(&local_74,DAT_000138b8 + 0x137c8);
      iVar4 = DAT_000138c0 + 0x137d6;
      iVar7 = DAT_000138c4 + 0x137d8;
      iVar8 = DAT_000138c8 + 0x137dc;
      pvVar10 = __ptr;
      for (uVar11 = 0; uVar5 = __aeabi_uidiv(local_68,0x288), uVar11 < uVar5; uVar11 = uVar11 + 1) {
        FUN_00012806(&local_74,iVar3 + 0x137d0,uVar11);
        puVar13 = &uStack_4c;
        local_64 = *(undefined4 *)((int)pvVar10 + 0x48);
        uStack_60 = *(undefined4 *)((int)pvVar10 + 0x4c);
        uStack_5c = *(undefined4 *)((int)pvVar10 + 0x50);
        uStack_58 = *(undefined4 *)((int)pvVar10 + 0x54);
        local_54 = *(undefined4 *)((int)pvVar10 + 0x58);
        uStack_50 = *(undefined4 *)((int)pvVar10 + 0x5c);
        uStack_4c = *(undefined4 *)((int)pvVar10 + 0x60);
        uVar1 = *(undefined2 *)((int)pvVar10 + 0x4a);
        local_48 = *(undefined4 *)((int)pvVar10 + 0x150);
        uStack_44 = *(undefined4 *)((int)pvVar10 + 0x154);
        uStack_40 = *(undefined4 *)((int)pvVar10 + 0x158);
        uStack_3c = *(undefined4 *)((int)pvVar10 + 0x15c);
        local_38 = *(undefined4 *)((int)pvVar10 + 0x160);
        uStack_34 = *(undefined4 *)((int)pvVar10 + 0x164);
        uStack_30 = *(undefined4 *)((int)pvVar10 + 0x168);
        iVar12 = 0xf;
        uVar2 = *(undefined2 *)((int)pvVar10 + 0x152);
        do {
          puVar13 = (undefined4 *)((int)puVar13 + -1);
          FUN_00012806(&local_74,iVar4,*(undefined1 *)puVar13);
          bVar14 = iVar12 != 0;
          iVar12 = iVar12 + -1;
        } while (bVar14);
        puVar13 = &uStack_30;
        iVar12 = 0xf;
        FUN_00012806(&local_74,iVar7,uVar1);
        do {
          puVar13 = (undefined4 *)((int)puVar13 + -1);
          FUN_00012806(&local_74,iVar8,*(undefined1 *)puVar13);
          bVar14 = iVar12 != 0;
          iVar12 = iVar12 + -1;
        } while (bVar14);
        FUN_00012806(&local_74,DAT_000138cc + 0x13860,uVar2);
        FUN_00012ce2(&local_74,pvVar10);
        pvVar10 = (void *)((int)pvVar10 + 0x288);
      }
      free(__ptr);
      uVar6 = 0;
      *param_3 = local_70;
      *param_2 = local_74;
      goto LAB_00013896;
    }
    free(__ptr);
  }
  uVar6 = 0xffffffff;
LAB_00013896:
  if (local_2c != *piVar9) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar6);
  }
  return;
}


/* ==== getNetDev @ 000138d0 size=556 ==== */

void getNetDev(undefined4 param_1,undefined4 *param_2,undefined4 *param_3)

{
  int iVar1;
  ushort *__oldval;
  undefined4 uVar2;
  int *piVar3;
  ushort *puVar4;
  ushort *puVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  void *local_5c;
  undefined4 local_58;
  size_t local_50 [2];
  undefined4 local_48;
  int local_44;
  undefined4 uStack_40;
  undefined4 uStack_3c;
  undefined4 uStack_38;
  undefined4 local_34;
  undefined4 uStack_30;
  int local_2c;
  
  piVar3 = *(int **)(DAT_00013afc + 0x138e0 + DAT_00013b00);
  local_50[0] = 0;
  local_2c = *piVar3;
  local_44 = *(int *)(DAT_00013b04 + 0x13922);
  uStack_40 = *(undefined4 *)(DAT_00013b04 + 0x13926);
  uStack_3c = *(undefined4 *)(DAT_00013b04 + 0x1392a);
  uStack_38 = *(undefined4 *)(DAT_00013b04 + 0x1392e);
  local_34 = *(undefined4 *)(DAT_00013b04 + 0x13932);
  uStack_30 = *(undefined4 *)(DAT_00013b04 + 0x13936);
  iVar1 = sysctl(&local_44,6,(void *)0x0,local_50,(void *)0x0,0);
  if (-1 < iVar1) {
    if (local_50[0] == 0) {
      __oldval = (ushort *)0x0;
      puVar5 = (ushort *)0x0;
LAB_0001394c:
      iVar1 = FUN_000127e4(&local_5c);
      if (-1 < iVar1) {
        iVar8 = DAT_00013b10 + 0x1397a;
        iVar7 = DAT_00013b18 + 0x13988;
        iVar6 = DAT_00013b1c + 0x1398c;
        iVar1 = DAT_00013b20 + 0x1398e;
        FUN_00012806(&local_5c,DAT_00013b08 + 0x13966,10,DAT_00013b24 + 0x13990,0x30,
                     DAT_00013b0c + 0x1396c,10,DAT_00013b14 + 0x13980);
        FUN_00012806(&local_5c,DAT_00013b40 + 0x139da,8,DAT_00013b38 + 0x139cc,7,iVar8,4,iVar7,4,
                     iVar6,4,iVar1,5,DAT_00013b28 + 0x139a6,10,DAT_00013b3c + 0x139d0,9,
                     DAT_00013b30 + 0x139c0,8,DAT_00013b38 + 0x139cc,7,iVar8,4,iVar7,4,iVar6,4,iVar1
                     ,5,DAT_00013b2c + 0x139b6,7,DAT_00013b34 + 0x139c6,10,DAT_00013b3c + 0x139d0);
        iVar1 = getifaddrs(&local_48);
        if (iVar1 == 0) {
          iVar1 = DAT_00013b44 + 0x13a28;
          for (puVar4 = __oldval; puVar4 < puVar5; puVar4 = (ushort *)((int)puVar4 + (uint)*puVar4))
          {
            if (*(char *)((int)puVar4 + 3) == '\x0f') {
              uVar2 = thunk_FUN_00012cdc(local_48,puVar4[6]);
              FUN_00012806(&local_5c,iVar1,uVar2);
            }
          }
          freeifaddrs(local_48);
          free(__oldval);
          uVar2 = 0;
          *param_3 = local_58;
          *param_2 = local_5c;
          goto LAB_00013ae8;
        }
        free(local_5c);
      }
    }
    else {
      __oldval = malloc(local_50[0]);
      if (__oldval == (ushort *)0x0) goto LAB_00013ae4;
      iVar1 = sysctl(&local_44,6,__oldval,local_50,(void *)0x0,0);
      if (-1 < iVar1) {
        puVar5 = (ushort *)((int)__oldval + local_50[0]);
        goto LAB_0001394c;
      }
    }
    free(__oldval);
  }
LAB_00013ae4:
  uVar2 = 0xffffffff;
LAB_00013ae8:
  if (local_2c != *piVar3) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar2);
  }
  return;
}


/* ==== FUN_00013b48 @ 00013b48 size=172 ==== */

void FUN_00013b48(void)

{
  int iVar1;
  char *pcVar2;
  int *piVar3;
  bool bVar4;
  undefined1 auStack_4a8 [88];
  __mode_t local_450;
  char acStack_418 [30];
  char local_3fa;
  int local_14;
  
  piVar3 = *(int **)(DAT_00013bf4 + 0x13b56 + DAT_00013bf8);
  pcVar2 = (char *)(DAT_00013bfc + 0x13b5e);
  local_14 = *piVar3;
  iVar1 = stat64(pcVar2,(stat64 *)auStack_4a8);
  if (iVar1 == 0) {
    bVar4 = false;
    if ((auStack_4a8._44_4_ & 0xf000) == 0x4000) {
      strcpy(acStack_418,pcVar2);
      if (local_3fa == '/') {
        local_3fa = '\0';
      }
      pcVar2 = strrchr(acStack_418,0x2f);
      if (pcVar2 == (char *)0x0) {
        slogf(0x2774,2,DAT_00013c00 + 0x13ba8,acStack_418);
        bVar4 = false;
      }
      else {
        *pcVar2 = '\0';
        iVar1 = stat64(acStack_418,(stat64 *)(auStack_4a8 + 0x48));
        if (iVar1 == 0) {
          bVar4 = auStack_4a8._16_4_ != local_450;
        }
        else {
          bVar4 = false;
          slogf(0x2774,2,DAT_00013c04 + 0x13bca,acStack_418);
        }
      }
    }
  }
  else {
    bVar4 = false;
  }
  if (local_14 != *piVar3) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(bVar4);
  }
  return;
}


/* ==== FUN_00013c08 @ 00013c08 size=72 ==== */

void FUN_00013c08(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  
  iVar1 = FUN_00012806(param_1,DAT_00013c50 + 0x13c1a,param_2,param_4,param_1,param_2,param_3);
  FUN_00012806(param_1,DAT_00013c54 + 0x13c30,0x18U - iVar1 & ~((int)(0x18U - iVar1) >> 0x1f));
  FUN_00012806(param_1,DAT_00013c58 + 0x13c3c,DAT_00013c5c + 0x13c3e);
  FUN_00012806(param_1,DAT_00013c60 + 0x13c48);
  return;
}


/* ==== getAlarm @ 00013c64 size=60 ==== */

undefined4 getAlarm(undefined4 param_1,undefined4 *param_2,size_t *param_3,undefined4 param_4)

{
  char *pcVar1;
  int *piVar2;
  size_t sVar3;
  
  pcVar1 = strdup((char *)(DAT_00013ca0 + 0x13c70));
  *param_2 = pcVar1;
  if (pcVar1 == (char *)0x0) {
    piVar2 = (int *)__get_errno_ptr();
    pcVar1 = strerror(*piVar2);
    slogf(0x2774,2,DAT_00013ca4 + 0x13c8e,pcVar1,param_4);
    return 0xffffffff;
  }
  sVar3 = strlen(pcVar1);
  *param_3 = sVar3;
  return 0;
}


/* ==== getCarrierInfo @ 00013ca8 size=378 ==== */

void getCarrierInfo(undefined4 param_1,undefined4 *param_2,undefined4 *param_3)

{
  int iVar1;
  int *piVar2;
  char *pcVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  int *piVar7;
  void *__s;
  undefined1 auStack_10428 [65556];
  undefined4 local_414;
  undefined4 local_410;
  int local_408 [2];
  undefined1 auStack_400 [980];
  int local_2c;
  
  piVar7 = *(int **)(DAT_00013e24 + 0x13cba + DAT_00013e28);
  local_2c = *piVar7;
  local_408[0] = 0;
  __s = (void *)(((uint)auStack_10428 >> 3) << 3);
  iVar1 = FUN_000127e4(&local_414);
  if (iVar1 < 0) {
    piVar2 = (int *)__get_errno_ptr();
    pcVar3 = strerror(*piVar2);
    slogf(0x2774,2,DAT_00013e2c + 0x13cfe,pcVar3);
    uVar4 = 0xffffffff;
    goto LAB_00013e08;
  }
  memset(__s,0,0x10001);
  iVar1 = open64((char *)(DAT_00013e30 + 0x13d1a),0);
  if (iVar1 < 0) {
    piVar2 = (int *)__get_errno_ptr();
    pcVar3 = strerror(*piVar2);
    iVar1 = DAT_00013e34 + 0x13d3a;
LAB_00013d5e:
    slogf(0x2774,2,iVar1,pcVar3);
    iVar1 = -1;
  }
  else {
    pcVar3 = (char *)read(iVar1,__s,0x10000);
    if ((int)pcVar3 < 1) {
      close(iVar1);
      iVar1 = DAT_00013e38 + 0x13d60;
      goto LAB_00013d5e;
    }
    close(iVar1);
    pcVar3[((uint)auStack_10428 >> 3) * 8] = '\0';
    iVar1 = pps_decoder_initialize(auStack_400,0);
    if (iVar1 == 0) {
      iVar5 = pps_decoder_parse_pps_str(auStack_400,__s);
      if (iVar5 != 0) {
        iVar6 = DAT_00013e40 + 0x13da6;
        goto LAB_00013dbe;
      }
      iVar5 = pps_decoder_push(auStack_400,0);
      if (iVar5 != 0) {
        iVar6 = DAT_00013e44 + 0x13dc0;
        goto LAB_00013dbe;
      }
      pps_decoder_get_string(auStack_400,DAT_00013e48 + 0x13dd2,local_408,0);
    }
    else {
      iVar6 = DAT_00013e3c + 0x13d8c;
      iVar5 = iVar1;
LAB_00013dbe:
      slogf(0x2774,2,iVar6,iVar5);
    }
  }
  if (local_408[0] == 0) {
    iVar6 = DAT_00013e4c + 0x13de4;
    iVar5 = DAT_00013e50 + 0x13de6;
  }
  else {
    iVar6 = DAT_00013e54 + 0x13dec;
    iVar5 = local_408[0];
  }
  FUN_00012806(&local_414,iVar6,iVar5);
  uVar4 = 0;
  *param_3 = local_410;
  *param_2 = local_414;
  if (iVar1 == 0) {
    pps_decoder_cleanup(auStack_400);
    uVar4 = 0;
  }
LAB_00013e08:
  if (local_2c != *piVar7) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar4);
  }
  return;
}


/* ==== getMShopProperties @ 00013e58 size=408 ==== */

void getMShopProperties(undefined4 param_1,int *param_2,uint *param_3)

{
  int iVar1;
  int *piVar2;
  char *pcVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  uint uVar7;
  int *piVar8;
  void *__s;
  undefined1 auStack_10428 [65552];
  int local_418;
  uint local_414;
  int local_408 [2];
  undefined1 auStack_400 [980];
  int local_2c;
  
  piVar8 = *(int **)(DAT_00013ff0 + 0x13e6a + DAT_00013ff4);
  local_2c = *piVar8;
  local_408[0] = 0;
  __s = (void *)(((uint)auStack_10428 >> 3) << 3);
  iVar1 = FUN_000127e4(&local_418);
  if (iVar1 < 0) {
    piVar2 = (int *)__get_errno_ptr();
    pcVar3 = strerror(*piVar2);
    slogf(0x2774,2,DAT_00013ff8 + 0x13eae,pcVar3);
    uVar4 = 0xffffffff;
    goto LAB_00013fd6;
  }
  memset(__s,0,0x10001);
  iVar1 = open64((char *)(DAT_00013ffc + 0x13eca),0);
  if (iVar1 < 0) {
    piVar2 = (int *)__get_errno_ptr();
    pcVar3 = strerror(*piVar2);
    iVar1 = DAT_00014000 + 0x13eea;
LAB_00013f0e:
    slogf(0x2774,2,iVar1,pcVar3);
    iVar1 = -1;
  }
  else {
    pcVar3 = (char *)read(iVar1,__s,0x10000);
    if ((int)pcVar3 < 1) {
      close(iVar1);
      iVar1 = DAT_00014004 + 0x13f10;
      goto LAB_00013f0e;
    }
    close(iVar1);
    pcVar3[((uint)auStack_10428 >> 3) * 8] = '\0';
    iVar1 = pps_decoder_initialize(auStack_400,0);
    if (iVar1 == 0) {
      iVar5 = pps_decoder_parse_pps_str(auStack_400,__s);
      if (iVar5 != 0) {
        iVar6 = DAT_0001400c + 0x13f56;
        goto LAB_00013f6e;
      }
      iVar5 = pps_decoder_push(auStack_400,0);
      if (iVar5 != 0) {
        iVar6 = DAT_00014010 + 0x13f70;
        goto LAB_00013f6e;
      }
      pps_decoder_get_string(auStack_400,DAT_00014014 + 0x13f82,local_408,0);
    }
    else {
      iVar6 = DAT_00014008 + 0x13f3c;
      iVar5 = iVar1;
LAB_00013f6e:
      slogf(0x2774,2,iVar6,iVar5);
    }
  }
  if (local_408[0] == 0) {
    FUN_00012806(&local_418,DAT_00014018 + 0x13f96,DAT_0001401c + 0x13f98);
  }
  else {
    FUN_00012806(&local_418,DAT_00014020 + 0x13fa2);
    for (uVar7 = 0; uVar7 < local_414; uVar7 = uVar7 + 1) {
      if (*(char *)(local_418 + uVar7) == ';') {
        *(undefined1 *)(local_418 + uVar7) = 10;
      }
    }
  }
  uVar4 = 0;
  *param_3 = local_414;
  *param_2 = local_418;
  if (iVar1 == 0) {
    pps_decoder_cleanup(auStack_400);
    uVar4 = 0;
  }
LAB_00013fd6:
  if (local_2c != *piVar8) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar4);
  }
  return;
}


/* ==== getCpuInfo @ 00014024 size=186 ==== */

void getCpuInfo(undefined4 param_1,undefined4 *param_2,undefined4 *param_3)

{
  ushort uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int *piVar6;
  char *pcVar7;
  undefined4 uVar8;
  int iVar9;
  int *piVar10;
  undefined4 local_38;
  undefined4 local_34;
  int local_2c;
  
  iVar9 = DAT_000140e0 + 0x14038;
  piVar10 = *(int **)(iVar9 + DAT_000140e4);
  local_2c = *piVar10;
  iVar5 = FUN_000127e4(&local_38);
  iVar4 = DAT_000140f8;
  iVar3 = DAT_000140f4;
  iVar2 = DAT_000140f0;
  if (iVar5 < 0) {
    piVar6 = (int *)__get_errno_ptr();
    pcVar7 = strerror(*piVar6);
    slogf(0x2774,2,DAT_000140e8 + 0x1405e,pcVar7);
    uVar8 = 0xffffffff;
  }
  else {
    FUN_00012806(&local_38,DAT_000140ec + 0x14074);
    uVar1 = *(ushort *)(**(int **)(iVar9 + DAT_000140fc) + 6);
    for (iVar5 = 0; iVar5 < (int)(uint)uVar1; iVar5 = iVar5 + 1) {
      FUN_00012806(&local_38,iVar2 + 0x1407e,iVar5);
      FUN_00012806(&local_38,iVar3 + 0x14080);
      FUN_00012806(&local_38,iVar4 + 0x14082);
    }
    FUN_00012806(&local_38,DAT_00014100 + 0x140b2);
    FUN_00012806(&local_38,DAT_00014104 + 0x140bc);
    uVar8 = 0;
    *param_3 = local_34;
    *param_2 = local_38;
  }
  if (local_2c != *piVar10) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar8);
  }
  return;
}


/* ==== getVersion @ 00014108 size=60 ==== */

undefined4 getVersion(undefined4 param_1,undefined4 *param_2,size_t *param_3,undefined4 param_4)

{
  char *pcVar1;
  int *piVar2;
  size_t sVar3;
  
  pcVar1 = strdup((char *)(DAT_00014144 + 0x14114));
  *param_2 = pcVar1;
  if (pcVar1 == (char *)0x0) {
    piVar2 = (int *)__get_errno_ptr();
    pcVar1 = strerror(*piVar2);
    slogf(0x2774,2,DAT_00014148 + 0x14132,pcVar1,param_4);
    return 0xffffffff;
  }
  sVar3 = strlen(pcVar1);
  *param_3 = sVar3;
  return 0;
}


/* ==== getMounts @ 0001414c size=114 ==== */

undefined4 getMounts(undefined4 param_1,undefined4 *param_2,int *param_3)

{
  int iVar1;
  char *pcVar2;
  int *piVar3;
  undefined4 uVar4;
  size_t __size;
  undefined4 *puVar5;
  
  __size = 0x27d;
  puVar5 = param_2;
  iVar1 = FUN_00013b48();
  if (iVar1 == 0) {
    __size = 0x1ee;
  }
  pcVar2 = malloc(__size);
  if (pcVar2 == (char *)0x0) {
    piVar3 = (int *)__get_errno_ptr();
    pcVar2 = strerror(*piVar3);
    slogf(0x2774,2,DAT_000141c0 + 0x14188,pcVar2,param_1);
    uVar4 = 0xffffffff;
  }
  else {
    if (iVar1 == 0) {
      iVar1 = DAT_000141c8 + 0x141a2;
    }
    else {
      iVar1 = DAT_000141c4 + 0x1419c;
    }
    snprintf(pcVar2,__size,(char *)(DAT_000141cc + 0x141b0),DAT_000141d0 + 0x141b2,iVar1,puVar5);
    uVar4 = 0;
    *param_2 = pcVar2;
    *param_3 = __size - 1;
  }
  return uVar4;
}


/* ==== getMemInfo @ 000141d4 size=542 ==== */

void getMemInfo(undefined4 param_1,__time_t *param_2,long *param_3)

{
  ushort uVar1;
  ushort uVar2;
  undefined8 uVar3;
  int iVar4;
  undefined4 uVar5;
  int iVar6;
  undefined8 *puVar7;
  int *piVar8;
  uint uVar9;
  char *__s2;
  uint uVar10;
  uint uVar11;
  uint uVar12;
  uint uVar13;
  ulonglong uVar14;
  undefined8 uVar15;
  undefined1 auStack_88 [8];
  uint local_80;
  __ino_t _Stack_7c;
  __time_t local_40;
  long local_3c;
  int local_34;
  
  iVar6 = DAT_00014408 + 0x141e4;
  piVar8 = *(int **)(iVar6 + DAT_0001440c);
  local_34 = *piVar8;
  iVar4 = FUN_000127e4(&local_40);
  uVar3 = DAT_000143f8;
  if (iVar4 < 0) {
    uVar5 = 0xffffffff;
  }
  else {
    uVar12 = 0;
    uVar13 = 0;
    __s2 = (char *)(DAT_00014414 + 0x1421a);
    iVar4 = **(int **)(iVar6 + DAT_00014410);
    uVar1 = *(ushort *)(iVar4 + 0xe);
    uVar2 = *(ushort *)(iVar4 + 0x30);
    puVar7 = (undefined8 *)(iVar4 + (uint)*(ushort *)(iVar4 + 0xc));
    for (uVar9 = 0; uVar1 >> 5 != uVar9; uVar9 = uVar9 + 1) {
      iVar6 = strcmp((char *)((uint)*(ushort *)((int)puVar7 + 0x12) + (uint)uVar2 + iVar4),__s2);
      if (iVar6 == 0) {
        uVar15 = VectorAdd(CONCAT44(uVar13,uVar12),uVar3,8);
        uVar15 = VectorAdd(uVar15,puVar7[1],8);
        uVar15 = VectorSub(uVar15,*puVar7,8);
        uVar13 = (uint)((ulonglong)uVar15 >> 0x20);
        uVar12 = (uint)uVar15;
      }
      puVar7 = puVar7 + 4;
    }
    uVar9 = 0;
    iVar6 = 0;
    uVar12 = uVar12 >> 10 | uVar13 << 0x16;
    iVar4 = stat64((char *)(DAT_00014418 + 0x14272),(stat64 *)auStack_88);
    if (-1 < iVar4) {
      uVar14 = CONCAT44((int)_Stack_7c >> 0x1f,(int)_Stack_7c >> 0x1f) & DAT_00014400;
      uVar9 = (uint)uVar14;
      iVar4 = _Stack_7c + (int)(uVar14 >> 0x20) + (uint)CARRY4(local_80,uVar9);
      iVar6 = iVar4 >> 10;
      uVar9 = local_80 + uVar9 >> 10 | iVar4 * 0x400000;
    }
    uVar10 = uVar12 - uVar9;
    uVar11 = ((uVar13 >> 10) - iVar6) - (uint)(uVar12 < uVar9);
    FUN_00013c08(&local_40,DAT_0001441c + 0x142b4,uVar12,uVar13 >> 10);
    FUN_00013c08(&local_40,DAT_00014420 + 0x142c8,uVar9,iVar6);
    FUN_00013c08(&local_40,DAT_00014424 + 0x142d6,0,0);
    FUN_00013c08(&local_40,DAT_00014428 + 0x142e4,0,0);
    FUN_00013c08(&local_40,DAT_0001442c + 0x142f2,0,0);
    FUN_00013c08(&local_40,DAT_00014430 + 0x14300,0,0);
    FUN_00013c08(&local_40,DAT_00014434 + 0x1430e,uVar10,uVar11);
    FUN_00013c08(&local_40,DAT_00014438 + 0x1431c,0,0);
    FUN_00013c08(&local_40,DAT_0001443c + 0x1432e,uVar10 >> 2 | uVar11 * 0x40000000,uVar11 >> 2);
    FUN_00013c08(&local_40,DAT_00014440 + 0x1433c,0,0);
    uVar9 = uVar11 * 3 + (uint)CARRY4(uVar10,uVar10) + (uint)CARRY4(uVar10 * 2,uVar10);
    FUN_00013c08(&local_40,DAT_00014444 + 0x1435a,uVar10 * 3 >> 2 | uVar9 * 0x40000000,uVar9 >> 2);
    FUN_00013c08(&local_40,DAT_00014448 + 0x14368,0,0);
    FUN_00013c08(&local_40,DAT_0001444c + 0x14376,0,0);
    FUN_00013c08(&local_40,DAT_00014450 + 0x14384,0,0);
    FUN_00013c08(&local_40,DAT_00014454 + 0x14392,0,0);
    FUN_00013c08(&local_40,DAT_00014458 + 0x143a0,0,0);
    FUN_00013c08(&local_40,DAT_0001445c + 0x143ae,0,0);
    FUN_00013c08(&local_40,DAT_00014460 + 0x143bc,0,0);
    FUN_00013c08(&local_40,DAT_00014464 + 0x143ca,uVar10,uVar11);
    uVar5 = 0;
    *param_3 = local_3c;
    *param_2 = local_40;
  }
  if (local_34 != *piVar8) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar5);
  }
  return;
}


/* ==== getCpuCount @ 00014468 size=64 ==== */

undefined4
getCpuCount(undefined4 param_1,undefined4 *param_2,undefined4 *param_3,undefined4 param_4)

{
  char *pcVar1;
  int *piVar2;
  
  pcVar1 = malloc(8);
  *param_2 = pcVar1;
  if (pcVar1 == (char *)0x0) {
    piVar2 = (int *)__get_errno_ptr();
    pcVar1 = strerror(*piVar2);
    slogf(0x2774,2,DAT_000144a8 + 0x14490,pcVar1,param_4);
    return 0xffffffff;
  }
  strcpy(pcVar1,(char *)(DAT_000144ac + 0x1449e));
  *param_3 = 4;
  return 0;
}


/* ==== getCpuMaxFreq @ 000144b0 size=84 ==== */

undefined4 getCpuMaxFreq(undefined4 param_1,undefined4 *param_2,int *param_3)

{
  char *pcVar1;
  int *piVar2;
  int iVar3;
  
  iVar3 = DAT_00014504;
  pcVar1 = malloc(0x40);
  *param_2 = pcVar1;
  if (pcVar1 == (char *)0x0) {
    piVar2 = (int *)__get_errno_ptr();
    pcVar1 = strerror(*piVar2);
    slogf(0x2774,2,DAT_00014508 + 0x144dc,pcVar1);
    return 0xffffffff;
  }
  iVar3 = **(int **)(iVar3 + 0x144c2 + DAT_0001450c);
  iVar3 = sprintf(pcVar1,(char *)(DAT_00014510 + 0x144ee),
                  *(int *)(iVar3 + (uint)*(ushort *)(iVar3 + 0x18) + 4) * 1000);
  *param_3 = iVar3;
  return 0;
}


/* ==== getCpuTimeInState @ 00014514 size=86 ==== */

undefined4 getCpuTimeInState(undefined4 param_1,undefined4 *param_2,int *param_3)

{
  char *pcVar1;
  int *piVar2;
  uint param2;
  int iVar3;
  
  iVar3 = DAT_0001456c;
  pcVar1 = malloc(0x40);
  *param_2 = pcVar1;
  if (pcVar1 == (char *)0x0) {
    piVar2 = (int *)__get_errno_ptr();
    pcVar1 = strerror(*piVar2);
    slogf(0x2774,2,DAT_00014570 + 0x14540,pcVar1);
    return 0xffffffff;
  }
  iVar3 = **(int **)(iVar3 + 0x14526 + DAT_00014574);
  param2 = *(int *)(iVar3 + (uint)*(ushort *)(iVar3 + 0x18) + 4) * 1000;
  iVar3 = sprintf(pcVar1,(char *)(DAT_00014578 + 0x14552),param2,param2 >> 1);
  *param_3 = iVar3;
  return 0;
}


/* ==== getStat @ 0001457c size=750 ==== */

void getStat(undefined4 param_1,undefined4 *param_2,undefined4 *param_3)

{
  uint *puVar1;
  longlong lVar2;
  ulonglong uVar3;
  undefined4 uVar4;
  int iVar5;
  undefined4 uVar6;
  uint uVar7;
  int iVar8;
  int *piVar9;
  uint *puVar10;
  uint uVar11;
  int iVar12;
  uint uVar13;
  bool bVar14;
  undefined8 uVar15;
  longlong lVar16;
  uint auStack_c0 [16];
  int *local_80;
  undefined4 *local_7c;
  undefined4 *local_78;
  uint *local_74;
  uint local_70;
  uint local_6c;
  uint local_68;
  int local_64;
  undefined8 local_60;
  undefined8 local_58;
  undefined8 local_50;
  undefined4 local_44;
  undefined4 local_40;
  uint local_38;
  int iStack_34;
  int local_2c;
  
  iVar8 = DAT_00014878 + 0x14590;
  piVar9 = *(int **)(iVar8 + DAT_0001487c);
  local_2c = *piVar9;
  local_7c = param_3;
  local_78 = param_2;
  iVar5 = FUN_000127e4(&local_44);
  local_80 = piVar9;
  if (iVar5 < 0) {
    uVar6 = 0xffffffff;
  }
  else {
    uVar11 = 0;
    iVar12 = 0;
    piVar9 = *(int **)(iVar8 + DAT_00014880);
    uVar13 = (uint)*(ushort *)(*piVar9 + 6);
    iVar5 = -(uVar13 * 8 + 8);
    puVar1 = (uint *)((int)auStack_c0 + iVar5 + 0x38);
    iVar8 = 0;
    puVar10 = puVar1;
    local_74 = puVar1;
    while (iVar8 < (int)uVar13) {
      uVar6 = ClockId(1,iVar8 + 1);
      ClockTime(uVar6,0,puVar1 + iVar8 * 2);
      uVar15 = *(undefined8 *)puVar10;
      puVar10 = puVar10 + 2;
      uVar7 = (uint)uVar15;
      bVar14 = CARRY4(uVar11,uVar7);
      uVar11 = uVar11 + uVar7;
      iVar12 = iVar12 + (int)((ulonglong)uVar15 >> 0x20) + (uint)bVar14;
      iVar8 = iVar8 + 1;
    }
    uVar6 = ClockId(1,0);
    ClockTime(uVar6,0,&local_38);
    iVar8 = *piVar9 + (uint)*(ushort *)(*piVar9 + 0x20);
    local_68 = *(uint *)(iVar8 + 0x10);
    local_64 = *(int *)(iVar8 + 0x14);
    local_50._0_4_ = local_38;
    local_50._4_4_ = iStack_34;
    uVar7 = (uint)((ulonglong)uVar13 * (ulonglong)local_68);
    lVar2 = (ulonglong)(uVar7 - local_38) * 100;
    local_58 = __aeabi_uldivmod((int)lVar2,
                                (((uVar13 * local_64 +
                                  (int)((ulonglong)uVar13 * (ulonglong)local_68 >> 0x20)) -
                                 iStack_34) - (uint)(uVar7 < local_38)) * 100 +
                                (int)((ulonglong)lVar2 >> 0x20),DAT_00014870,DAT_00014874);
    lVar2 = (ulonglong)((uint)local_50 - uVar11) * 100;
    local_50 = __aeabi_uldivmod((int)lVar2,
                                ((local_50._4_4_ - iVar12) - (uint)((uint)local_50 < uVar11)) * 100
                                + (int)((ulonglong)lVar2 >> 0x20),DAT_00014870,DAT_00014874);
    uVar3 = (ulonglong)local_50 >> 0x20;
    uVar6 = (undefined4)local_50;
    *(undefined4 *)((int)auStack_c0 + iVar5) = 0;
    *(undefined4 *)((int)auStack_c0 + iVar5 + 8) = uVar6;
    *(int *)((int)auStack_c0 + iVar5 + 0xc) = (int)uVar3;
    uVar15 = __aeabi_uldivmod((int)((ulonglong)uVar11 * 100),
                              iVar12 * 100 + (int)((ulonglong)uVar11 * 100 >> 0x20),DAT_00014870,
                              DAT_00014874);
    *(int *)((int)auStack_c0 + iVar5 + 0x10) = (int)uVar15;
    *(int *)((int)auStack_c0 + iVar5 + 0x14) = (int)((ulonglong)uVar15 >> 0x20);
    uVar4 = local_58._4_4_;
    uVar6 = (undefined4)local_58;
    *(undefined4 *)((int)auStack_c0 + iVar5 + 0x18) = 0;
    *(undefined4 *)((int)auStack_c0 + iVar5 + 0x1c) = 0;
    *(undefined4 *)((int)auStack_c0 + iVar5 + 0x20) = 0;
    *(undefined4 *)((int)auStack_c0 + iVar5 + 0x24) = 0;
    *(undefined4 *)((int)auStack_c0 + iVar5 + 0x28) = 0;
    *(undefined4 *)((int)auStack_c0 + iVar5 + 0x2c) = 0;
    FUN_00012806(&local_44,DAT_00014884 + 0x146b6,uVar6,uVar4);
    local_60 = VectorAdd(local_50,local_58,8);
    if ((int)((ulonglong)local_60 >> 0x20) == 0 && (int)local_60 == 0) {
      local_60 = 1;
    }
    auStack_c0[0xf] = DAT_00014888 + 0x146f0;
    for (iVar8 = 0; iVar8 < (int)uVar13; iVar8 = iVar8 + 1) {
      local_70 = *local_74;
      local_6c = local_74[1];
      lVar2 = (ulonglong)(local_68 - local_70) * 100;
      local_74 = local_74 + 2;
      lVar16 = __aeabi_uldivmod((int)lVar2,
                                ((local_64 - local_6c) - (uint)(local_68 < local_70)) * 100 +
                                (int)((ulonglong)lVar2 >> 0x20),DAT_00014870,DAT_00014874);
      uVar15 = __aeabi_uldivmod((int)(lVar16 * local_58),
                                (int)((ulonglong)(lVar16 * local_58) >> 0x20),(undefined4)local_60,
                                local_60._4_4_);
      *(int *)((int)auStack_c0 + iVar5) = (int)uVar15;
      *(int *)((int)auStack_c0 + iVar5 + 4) = (int)((ulonglong)uVar15 >> 0x20);
      lVar2 = local_50;
      *(undefined4 *)((int)auStack_c0 + iVar5 + 8) = 0;
      uVar15 = __aeabi_uldivmod((int)(lVar16 * lVar2),(int)((ulonglong)(lVar16 * lVar2) >> 0x20),
                                (undefined4)local_60,local_60._4_4_);
      uVar7 = local_6c;
      uVar11 = local_70;
      *(int *)((int)auStack_c0 + iVar5 + 0x10) = (int)uVar15;
      *(int *)((int)auStack_c0 + iVar5 + 0x14) = (int)((ulonglong)uVar15 >> 0x20);
      uVar15 = __aeabi_uldivmod((int)((ulonglong)uVar11 * 100),
                                uVar7 * 100 + (int)((ulonglong)uVar11 * 100 >> 0x20),DAT_00014870,
                                DAT_00014874);
      *(int *)((int)auStack_c0 + iVar5 + 0x18) = (int)uVar15;
      *(int *)((int)auStack_c0 + iVar5 + 0x1c) = (int)((ulonglong)uVar15 >> 0x20);
      uVar11 = auStack_c0[0xf];
      *(undefined4 *)((int)auStack_c0 + iVar5 + 0x20) = 0;
      *(undefined4 *)((int)auStack_c0 + iVar5 + 0x24) = 0;
      *(undefined4 *)((int)auStack_c0 + iVar5 + 0x28) = 0;
      *(undefined4 *)((int)auStack_c0 + iVar5 + 0x2c) = 0;
      *(undefined4 *)((int)auStack_c0 + iVar5 + 0x30) = 0;
      *(undefined4 *)((int)auStack_c0 + iVar5 + 0x34) = 0;
      FUN_00012806(&local_44,uVar11,iVar8);
    }
    iVar5 = 0x331;
    iVar8 = DAT_0001488c + 0x147a6;
    FUN_00012806(&local_44,DAT_00014890 + 0x147a8,0);
    do {
      FUN_00012806(&local_44,iVar8,0);
      iVar12 = DAT_00014898;
      iVar5 = iVar5 + -1;
    } while (iVar5 != 0);
    FUN_00012806(&local_44,DAT_00014894 + 0x147c6);
    FUN_00012806(&local_44,DAT_0001489c + 0x147d6,0);
    FUN_00012806(&local_44,DAT_000148a0 + 0x147e8,
                 *(undefined4 *)(*piVar9 + (uint)*(ushort *)(*piVar9 + 0x20) + 0x1c));
    FUN_00012806(&local_44,DAT_000148a4 + 0x147fa,1);
    FUN_00012806(&local_44,DAT_000148a8 + 0x14808,1);
    FUN_00012806(&local_44,DAT_000148ac + 0x14816,0);
    iVar5 = 0xb;
    FUN_00012806(&local_44,DAT_000148b0 + 0x14826,0);
    do {
      FUN_00012806(&local_44,iVar12 + 0x147d4,0);
      iVar5 = iVar5 + -1;
    } while (iVar5 != 0);
    FUN_00012806(&local_44,DAT_000148b4 + 0x14842);
    *local_7c = local_40;
    *local_78 = local_44;
    uVar6 = 0;
  }
  if (local_2c != *local_80) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar6);
  }
  return;
}


/* ==== FUN_00014968 @ 00014968 size=100 ==== */

void FUN_00014968(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  int *__ptr;
  uint uVar4;
  uint uVar5;
  undefined8 uVar6;
  
  while( true ) {
    __ptr = *(int **)(param_1 + 0x38);
    if (__ptr == (int *)0x0) {
      return;
    }
    uVar4 = *(uint *)(param_1 + 0x40);
    uVar5 = *(uint *)(param_1 + 0x44);
    uVar1 = __ptr[2] + uVar4;
    uVar2 = __ptr[3] + uVar5 + CARRY4(__ptr[2],uVar4);
    if ((uVar1 & uVar2) == 0xffffffff || uVar2 <= uVar5 && (uint)(uVar4 <= uVar1) <= uVar2 - uVar5)
    break;
    iVar3 = *__ptr;
    *(int *)(param_1 + 0x38) = iVar3;
    if (iVar3 == 0) {
      *(undefined4 *)(param_1 + 0x3c) = 0;
    }
    iVar3 = __ptr[1];
    uVar6 = VectorAdd(*(undefined8 *)(param_1 + 0x40),*(undefined8 *)(__ptr + 2),8);
    *(undefined8 *)(param_1 + 0x40) = uVar6;
    MsgReply_r(iVar3,8,0,0,param_4);
    free(__ptr);
  }
  return;
}


/* ==== FUN_000149cc @ 000149cc size=94 ==== */

void FUN_000149cc(undefined4 param_1,int param_2,undefined4 param_3)

{
  int iVar1;
  int *piVar2;
  undefined8 uVar3;
  undefined8 local_20;
  undefined4 uStack_18;
  int local_14;
  
  piVar2 = *(int **)(DAT_00014a2c + 0x149d6 + DAT_00014a30);
  local_14 = *piVar2;
  if ((*(uint *)(param_2 + 0x48) & 1) == 0) {
    local_20 = *(undefined8 *)(param_2 + 0x40);
  }
  else {
    local_20 = 1;
  }
  uVar3 = VectorSub(*(undefined8 *)(param_2 + 0x40),local_20,8);
  *(undefined8 *)(param_2 + 0x40) = uVar3;
  uStack_18 = param_3;
  iVar1 = MsgReply_r(param_1,8,&local_20,8);
  if (iVar1 < 0) {
    iVar1 = -iVar1;
  }
  else {
    iVar1 = -0x80000000;
  }
  if (local_14 != *piVar2) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(iVar1);
  }
  return;
}


/* ==== FUN_00014a34 @ 00014a34 size=46 ==== */

void FUN_00014a34(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  int *__ptr;
  
  while ((__ptr = *(int **)(param_1 + 0x30), __ptr != (int *)0x0 &&
         (*(int *)(param_1 + 0x40) != 0 || *(int *)(param_1 + 0x44) != 0))) {
    iVar1 = *__ptr;
    *(int *)(param_1 + 0x30) = iVar1;
    if (iVar1 == 0) {
      *(undefined4 *)(param_1 + 0x34) = 0;
    }
    FUN_000149cc(__ptr[1],param_1,*(int *)(param_1 + 0x40),iVar1,param_4);
    free(__ptr);
  }
  return;
}


/* ==== FUN_00014a62 @ 00014a62 size=122 ==== */

void FUN_00014a62(int param_1)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  
  if ((*(int *)(param_1 + 0x40) != 0 || *(int *)(param_1 + 0x44) != 0) &&
     (*(int *)(param_1 + 0x18) != 0 && *(int *)(param_1 + 0x18) < 2)) {
    iofunc_notify_trigger(param_1 + 0x18,1,0);
  }
  uVar1 = *(uint *)(param_1 + 0x40);
  uVar2 = *(uint *)(param_1 + 0x44);
  uVar3 = (uint)DAT_00014ae0 + uVar1;
  uVar4 = (int)((ulonglong)DAT_00014ae0 >> 0x20) + uVar2 + CARRY4((uint)DAT_00014ae0,uVar1);
  if (((uVar3 & uVar4) == 0xffffffff || uVar4 <= uVar2 && (uint)(uVar1 <= uVar3) <= uVar4 - uVar2)
     || (1 < *(int *)(param_1 + 0x20))) {
    return;
  }
  (*(code *)PTR_iofunc_notify_trigger_0001a030)(param_1 + 0x18,1,1);
  return;
}


/* ==== FUN_00014ae8 @ 00014ae8 size=328 ==== */

void FUN_00014ae8(undefined4 *param_1,int param_2,int param_3)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  undefined4 uVar4;
  undefined4 *puVar5;
  uint uVar6;
  uint uVar7;
  int *piVar8;
  uint uVar9;
  uint uVar10;
  uint local_38;
  int iStack_34;
  int local_30;
  undefined4 local_2c;
  undefined4 local_28;
  int local_24;
  
  piVar8 = *(int **)(DAT_00014c30 + 0x14af8 + DAT_00014c34);
  local_24 = *piVar8;
  iVar1 = iofunc_write_verify(param_1,param_2,param_3,&local_30);
  if (iVar1 != 0) goto LAB_00014c1a;
  if (7 < *(uint *)(param_2 + 4)) {
    iVar2 = resmgr_msgread(param_1,&local_38,8,0x10);
    if (iVar2 < 0) {
LAB_00014b58:
      piVar3 = (int *)__get_errno_ptr();
      iVar1 = -*piVar3;
      goto LAB_00014c1a;
    }
    if (7 < iVar2) {
      if (local_38 != 0xffffffff || iStack_34 != -1) {
        uVar6 = *(uint *)(param_3 + 0x40);
        uVar7 = *(uint *)(param_3 + 0x44);
        uVar9 = local_38 + uVar6;
        uVar10 = iStack_34 + uVar7 + CARRY4(local_38,uVar6);
        if ((uVar9 & uVar10) == 0xffffffff ||
            uVar10 <= uVar7 && (uint)(uVar6 <= uVar9) <= uVar10 - uVar7) {
          if (local_30 == 0) {
            puVar5 = malloc(0x10);
            if (puVar5 == (undefined4 *)0x0) {
              iVar1 = 0xc;
            }
            else {
              uVar4 = *param_1;
              *puVar5 = 0;
              puVar5[1] = uVar4;
              puVar5[2] = local_38;
              puVar5[3] = iStack_34;
              if (*(undefined4 **)(param_3 + 0x3c) == (undefined4 *)0x0) {
                *(ulonglong *)(param_3 + 0x38) = CONCAT44(puVar5,puVar5);
              }
              else {
                **(undefined4 **)(param_3 + 0x3c) = puVar5;
                *(undefined4 **)(param_3 + 0x3c) = puVar5;
              }
              iVar1 = -0x80000000;
            }
          }
          else {
            iVar1 = 0xb;
          }
        }
        else {
          uVar4 = *param_1;
          *(uint *)(param_3 + 0x40) = uVar9;
          *(uint *)(param_3 + 0x44) = uVar10;
          iVar2 = MsgReply_r(uVar4,8,0,0);
          iVar1 = -iVar2;
          if (-1 < iVar2) {
            iVar1 = -0x80000000;
          }
          FUN_00014a34(param_3);
          FUN_00014a62(param_3);
        }
        goto LAB_00014c1a;
      }
      if (0xf < *(uint *)(param_2 + 4)) {
        iVar2 = resmgr_msgread(param_1,&local_2c,8,0x18);
        if (iVar2 < 0) goto LAB_00014b58;
        if (7 < iVar2) {
          *(undefined4 *)(param_3 + 0x44) = 0;
          *(undefined4 *)(param_3 + 0x40) = local_2c;
          *(undefined4 *)(param_3 + 0x48) = local_28;
          FUN_00014968(param_3);
          FUN_00014a34(param_3);
          FUN_00014a62(param_3);
          param_1[0x12] = 0x10;
          goto LAB_00014c1a;
        }
      }
    }
  }
  iVar1 = 0x16;
LAB_00014c1a:
  if (local_24 != *piVar8) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(iVar1);
  }
  return;
}


/* ==== FUN_00014c38 @ 00014c38 size=154 ==== */

void FUN_00014c38(undefined4 *param_1,int param_2,int param_3)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 uVar3;
  int *piVar4;
  undefined4 *local_20;
  int local_1c;
  
  piVar4 = *(int **)(DAT_00014cd4 + 0x14c48 + DAT_00014cd8);
  local_1c = *piVar4;
  local_20 = param_1;
  iVar1 = iofunc_read_verify(param_1,param_2,param_3,&local_20);
  if (iVar1 == 0) {
    if (*(uint *)(param_2 + 4) < 8) {
      iVar1 = 0x16;
    }
    else if (*(int *)(param_3 + 0x40) == 0 && *(int *)(param_3 + 0x44) == 0) {
      if (local_20 == (undefined4 *)0x0) {
        puVar2 = malloc(8);
        if (puVar2 == (undefined4 *)0x0) {
          iVar1 = 0xc;
        }
        else {
          uVar3 = *param_1;
          *puVar2 = 0;
          puVar2[1] = uVar3;
          if (*(undefined4 **)(param_3 + 0x34) == (undefined4 *)0x0) {
            *(ulonglong *)(param_3 + 0x30) = CONCAT44(puVar2,puVar2);
          }
          else {
            **(undefined4 **)(param_3 + 0x34) = puVar2;
            *(undefined4 **)(param_3 + 0x34) = puVar2;
          }
          iVar1 = -0x80000000;
        }
      }
      else {
        iVar1 = 0xb;
      }
    }
    else {
      iVar1 = FUN_000149cc(*param_1,param_3);
      FUN_00014968(param_3);
      FUN_00014a62(param_3);
    }
  }
  if (local_1c != *piVar4) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(iVar1);
  }
  return;
}


/* ==== FUN_00014cdc @ 00014cdc size=312 ==== */

void FUN_00014cdc(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  int iVar2;
  void *__ptr;
  int *piVar3;
  char *pcVar4;
  undefined4 uVar5;
  
  if (*(int *)(DAT_00014e14 + 0x14ce4) != 0) {
    (*(code *)PTR_slogf_0001a0bc)(0x2774,2,DAT_00014e18 + 0x14cf4,DAT_00014e1c + 0x14cf6);
    return;
  }
  __ptr = calloc(1,0x158);
  if (__ptr == (void *)0x0) {
    piVar3 = (int *)__get_errno_ptr();
    pcVar4 = strerror(*piVar3);
    slogf(0x2774,2,DAT_00014e20 + 0x14d24,pcVar4);
  }
  else {
    *(undefined4 *)((int)__ptr + 0x104) = 1;
    *(undefined4 *)((int)__ptr + 0x108) = 0x8000;
    iofunc_func_init(8,(int)__ptr + 0xc,0x1d,(int)__ptr + 0x30,param_1,param_2);
    iVar1 = DAT_00014e28;
    *(int *)((int)__ptr + 0x34) = DAT_00014e24 + 0x14d58;
    *(int *)((int)__ptr + 0x38) = DAT_00014e2c + 0x14d60;
    *(int *)((int)__ptr + 0x44) = DAT_00014e30 + 0x14d66;
    iofunc_attr_init((int)__ptr + 0xa8,0x81b0,0,0);
    *(undefined4 *)((int)__ptr + 0xe0) = 0x32a;
    uVar5 = getAndroidPlayerGid();
    *(undefined4 *)((int)__ptr + 0x138) = 5;
    iVar2 = DAT_00014e34;
    *(undefined4 *)((int)__ptr + 0xe4) = uVar5;
    *(int *)((int)__ptr + 0x13c) = iVar2 + 0x14d8c;
    *(int *)((int)__ptr + 0x140) = DAT_00014e38 + 0x14d94;
    *(int *)((int)__ptr + 0x130) = (int)__ptr + 0x138;
    *(int *)((int)__ptr + 0xa8) = (int)__ptr + 0x120;
    *(undefined4 *)((int)__ptr + 0xd0) = 0;
    *(undefined4 *)((int)__ptr + 0xd4) = 0;
    pcVar4 = strdup((char *)(iVar1 + 0x14d5e));
    *(char **)((int)__ptr + 0x150) = pcVar4;
    if (pcVar4 == (char *)0x0) {
      free(__ptr);
      piVar3 = (int *)__get_errno_ptr();
      pcVar4 = strerror(*piVar3);
      slogf(0x2774,2,DAT_00014e3c + 0x14dda,(char *)(iVar1 + 0x14d5e),pcVar4);
      __ptr = (void *)0x0;
    }
  }
  *(void **)(DAT_00014e40 + 0x14de2) = __ptr;
  if (__ptr == (void *)0x0) {
    piVar3 = (int *)__get_errno_ptr();
    pcVar4 = strerror(*piVar3);
    slogf(0x2774,2,DAT_00014e44 + 0x14dfe,DAT_00014e48 + 0x14e00,pcVar4);
    return;
  }
  FUN_000125e4(__ptr);
  return;
}


/* ==== FUN_00014e4c @ 00014e4c size=18 ==== */

void FUN_00014e4c(void)

{
  undefined4 *puVar1;
  
  puVar1 = (undefined4 *)(DAT_00014e60 + 0x14e54);
  FUN_0001276c(*puVar1);
  *puVar1 = 0;
  return;
}


/* ==== FUN_00014efc @ 00014efc size=206 ==== */

void FUN_00014efc(undefined4 param_1,undefined4 param_2,undefined8 *param_3)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined1 *puVar4;
  uint uVar5;
  int *piVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined8 uVar9;
  undefined8 uVar10;
  undefined4 local_130;
  undefined4 uStack_12c;
  undefined1 auStack_128 [268];
  int local_1c;
  
  piVar6 = *(int **)(DAT_00014fd0 + 0x14f0a + DAT_00014fd4);
  local_1c = *piVar6;
  local_130 = *(undefined4 *)param_3;
  uStack_12c = *(undefined4 *)((int)param_3 + 4);
  if ((*(uint *)(param_3 + 2) & 0x1000) == 0) {
    iVar1 = devctl(param_2,DAT_00014fcc,&local_130,0x110,0);
    puVar4 = auStack_128;
    if (iVar1 != 0) {
      puVar4 = (undefined1 *)(DAT_00014fd8 + 0x14f3a);
    }
  }
  else {
    puVar4 = (undefined1 *)(DAT_00014fdc + 0x14f40);
  }
  uVar9 = *param_3;
  uVar5 = *(uint *)(param_3 + 2);
  uVar10 = VectorAdd(uVar9,param_3[1],8);
  if ((uVar5 & 0x100) == 0) {
    uVar8 = 0x2d;
  }
  else {
    uVar8 = 0x72;
  }
  if ((uVar5 & 0x200) == 0) {
    uVar7 = 0x2d;
  }
  else {
    uVar7 = 0x77;
  }
  if ((uVar5 & 0x400) == 0) {
    uVar2 = 0x2d;
  }
  else {
    uVar2 = 0x78;
  }
  if ((int)(uVar5 << 0x1e) < 0) {
    uVar3 = 0x70;
  }
  else if ((uVar5 & 1) == 0) {
    uVar3 = 0x2d;
  }
  else {
    uVar3 = 0x73;
  }
  FUN_00012806(param_1,DAT_00014fe0 + 0x14fb8,(int)uVar9,(int)((ulonglong)uVar9 >> 0x20),uVar10,
               uVar8,uVar7,uVar2,uVar3,*(undefined4 *)(param_3 + 3),
               *(undefined4 *)((int)param_3 + 0x1c),(*(uint *)((int)param_3 + 0x14) & 0xffff) >> 8,
               *(uint *)((int)param_3 + 0x14) & 0xff,*(undefined4 *)(param_3 + 4),
               *(undefined4 *)((int)param_3 + 0x24),puVar4);
  if (local_1c != *piVar6) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


/* ==== FUN_00015230 @ 00015230 size=116 ==== */

void FUN_00015230(undefined4 param_1,int param_2)

{
  int __fd;
  ssize_t sVar1;
  int *piVar2;
  char acStack_138 [255];
  undefined1 local_39;
  char acStack_34 [32];
  int local_14;
  
  piVar2 = *(int **)(DAT_000152a4 + 0x1523e + DAT_000152a8);
  local_14 = *piVar2;
  snprintf(acStack_34,0x20,(char *)(DAT_000152ac + 0x1524e),param_2);
  __fd = open64(acStack_34,0);
  if ((__fd < 0) || (sVar1 = read(__fd,acStack_138,0x100), sVar1 < 0)) {
    strcpy(acStack_138,(char *)(DAT_000152b0 + 0x15274));
    if (__fd < 0) goto LAB_00015288;
  }
  else {
    local_39 = 0;
  }
  close(__fd);
LAB_00015288:
  FUN_00012806(param_1,DAT_000152b4 + 0x15292,acStack_138);
  if (local_14 != *piVar2) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


/* ==== FUN_000152b8 @ 000152b8 size=166 ==== */

void FUN_000152b8(undefined4 param_1,int *param_2)

{
  int iVar1;
  int *piVar2;
  void *__ptr;
  int *piVar3;
  void *__ptr_00;
  int local_30 [2];
  int local_28;
  int local_24;
  
  piVar3 = *(int **)(DAT_00015364 + 0x152c6 + DAT_00015368);
  local_24 = *piVar3;
  iVar1 = devctl(param_1,DAT_00015360,0,0,local_30);
  if (iVar1 == 0) {
    local_28 = local_30[0] + 1;
    __ptr_00 = (void *)0x0;
    while (local_30[0] < local_28) {
      local_30[0] = local_28;
      __ptr = realloc(__ptr_00,local_28 * 0x30);
      if (__ptr == (void *)0x0) {
        free(__ptr_00);
        goto LAB_00015348;
      }
      iVar1 = devctl(param_1,DAT_00015360,__ptr,local_28 * 0x30,&local_28);
      if (iVar1 != 0) {
        free(__ptr);
        piVar2 = (int *)__get_errno_ptr();
        *piVar2 = iVar1;
        goto LAB_00015334;
      }
      __ptr_00 = __ptr;
    }
    *param_2 = local_28;
    __ptr = __ptr_00;
  }
  else {
    piVar2 = (int *)__get_errno_ptr();
    *piVar2 = iVar1;
LAB_00015334:
    __ptr = (void *)0x0;
  }
LAB_00015348:
  if (local_24 != *piVar3) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(__ptr);
  }
  return;
}


/* ==== FUN_0001536c @ 0001536c size=424 ==== */

void FUN_0001536c(undefined4 param_1,undefined4 param_2,uint param_3,uint param_4,uint *param_5)

{
  int iVar1;
  void *__ptr;
  int *piVar2;
  char *pcVar3;
  undefined4 uVar4;
  int iVar5;
  char *__s1;
  int iVar6;
  uint uVar7;
  uint uVar8;
  int *piVar9;
  int iVar10;
  char *pcVar11;
  undefined8 uVar12;
  undefined8 uVar13;
  int local_160;
  int iStack_15c;
  int local_148 [2];
  uint local_140;
  uint uStack_13c;
  char acStack_138 [268];
  int local_2c;
  
  piVar9 = *(int **)(DAT_00015518 + 0x15384 + DAT_0001551c);
  local_2c = *piVar9;
  __ptr = (void *)FUN_000152b8(param_1,local_148);
  iVar1 = DAT_00015524;
  if (__ptr == (void *)0x0) {
    piVar2 = (int *)__get_errno_ptr();
    pcVar3 = strerror(*piVar2);
    slogf(0x2774,2,DAT_00015520 + 0x153aa,pcVar3);
    uVar4 = 0xffffffff;
  }
  else {
    memset(param_5,0,0x30);
    local_160 = -1;
    iStack_15c = -1;
    piVar2 = (int *)((int)__ptr + 0x20);
    pcVar3 = (char *)(DAT_00015528 + 0x153e2);
    pcVar11 = (char *)(DAT_0001552c + 0x153e8);
    for (iVar10 = 0; iVar10 < local_148[0]; iVar10 = iVar10 + 1) {
      local_140 = piVar2[-8];
      uStack_13c = piVar2[-7];
      if ((uStack_13c < param_4 || param_4 - uStack_13c < (uint)(local_140 <= param_3)) &&
         (uVar8 = piVar2[-5] + uStack_13c + CARRY4(piVar2[-6],local_140),
         param_4 <= uVar8 && (uint)(piVar2[-6] + local_140 <= param_3) <= param_4 - uVar8)) {
        local_160 = *piVar2;
        iStack_15c = piVar2[1];
      }
      uVar8 = piVar2[-6];
      if ((piVar2[-4] & 0x1000U) == 0) {
        iVar5 = devctl(param_1,DAT_00015514,&local_140,0x110,0);
        if (iVar5 == 0) {
          __s1 = acStack_138;
        }
        else {
          __s1 = pcVar11;
        }
      }
      else {
        __s1 = (char *)(iVar1 + 0x153dc);
      }
      iVar6 = strcmp(__s1,pcVar3);
      iVar5 = (int)uVar8 >> 0x1f;
      if (iVar6 == 0) {
        if (piVar2[-4] << 0x17 < 0) {
          uVar7 = param_5[2];
          param_5[2] = uVar7 + uVar8;
          param_5[3] = param_5[3] + iVar5 + (uint)CARRY4(uVar7,uVar8);
        }
      }
      else if (piVar2[-4] << 0x13 < 0) {
        uVar7 = param_5[4];
        param_5[4] = uVar7 + uVar8;
        param_5[5] = param_5[5] + iVar5 + (uint)CARRY4(uVar7,uVar8);
      }
      else if ((local_160 == -1 && iStack_15c == -1) ||
              (*piVar2 != local_160 || piVar2[1] != iStack_15c)) {
        uVar7 = param_5[8];
        param_5[8] = uVar7 + uVar8;
        param_5[9] = param_5[9] + iVar5 + (uint)CARRY4(uVar7,uVar8);
      }
      else {
        uVar7 = param_5[6];
        param_5[6] = uVar7 + uVar8;
        param_5[7] = param_5[7] + iVar5 + (uint)CARRY4(uVar7,uVar8);
      }
      uVar7 = *param_5;
      piVar2 = piVar2 + 0xc;
      *param_5 = uVar7 + uVar8;
      param_5[1] = param_5[1] + iVar5 + (uint)CARRY4(uVar7,uVar8);
    }
    uVar12 = *(undefined8 *)(param_5 + 2);
    uVar13 = VectorAdd(uVar12,uVar12,8);
    uVar12 = VectorAdd(uVar13,uVar12,8);
    uVar8 = (uint)((ulonglong)uVar12 >> 0x20);
    param_5[10] = (uint)uVar12 >> 2 | uVar8 << 0x1e;
    param_5[0xb] = uVar8 >> 2;
    free(__ptr);
    uVar4 = 0;
  }
  if (local_2c != *piVar9) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar4);
  }
  return;
}


/* ==== FUN_0001566c @ 0001566c size=54 ==== */

undefined8 FUN_0001566c(sigset_t *param_1)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint __signo;
  
  uVar2 = 0;
  uVar3 = 0;
  uVar4 = 0;
  while( true ) {
    __signo = uVar4 + 1;
    iVar1 = sigismember(param_1,__signo);
    if (iVar1 != 0) {
      uVar4 = 1 << (uVar4 & 0xff);
      uVar3 = uVar3 | (int)uVar4 >> 0x1f;
      uVar2 = uVar2 | uVar4;
    }
    if (__signo == 0x40) break;
    uVar4 = __signo;
  }
  return CONCAT44(uVar3,uVar2);
}


/* ==== FUN_00015a10 @ 00015a10 size=1118 ==== */

void FUN_00015a10(undefined4 *param_1)

{
  int iVar1;
  char *pcVar2;
  undefined4 uVar3;
  undefined4 *puVar4;
  void *__ptr;
  int iVar5;
  undefined1 uVar6;
  uint uVar7;
  size_t __size;
  int *piVar8;
  undefined4 *puVar9;
  void *pvVar10;
  uint uVar11;
  int iVar12;
  undefined8 uVar13;
  uint *puVar14;
  uint local_2c0;
  uint uStack_2bc;
  uint local_2b8;
  uint local_2b4;
  uint local_2b0;
  uint local_2ac;
  uint local_2a8;
  uint local_2a4;
  uint local_2a0;
  uint local_29c;
  uint local_298;
  uint local_294;
  undefined4 local_290;
  undefined4 local_28c;
  uint local_288;
  undefined4 local_260;
  undefined4 local_25c;
  undefined4 local_258;
  undefined4 local_254;
  undefined4 local_250;
  undefined4 local_24c;
  undefined1 auStack_248 [16];
  undefined1 auStack_238 [12];
  uint local_22c;
  undefined4 local_228;
  undefined1 auStack_180 [4];
  undefined4 local_17c;
  undefined1 auStack_138 [156];
  undefined2 local_9c;
  undefined2 local_9a;
  undefined4 local_98;
  int local_68;
  undefined2 *local_44;
  undefined4 local_40;
  void *local_3c;
  size_t local_38;
  undefined2 *local_34;
  undefined4 local_30;
  int local_2c;
  
  iVar12 = DAT_00015c34 + 0x15a26;
  piVar8 = *(int **)(iVar12 + DAT_00015c38);
  local_2c = *piVar8;
  iVar1 = devctl(*param_1,DAT_00015c2c,&local_290,0x110,0);
  if (iVar1 == 0) {
    local_17c = 1;
    iVar1 = devctl(*param_1,DAT_00015c30,auStack_180,0xe0,0);
    if (iVar1 == 0) {
      puVar9 = param_1 + 6;
      FUN_00012806(puVar9,DAT_00015c44 + 0x15a8e);
      FUN_00015230(puVar9,local_290);
      FUN_00012806(puVar9,DAT_00015c48 + 0x15aa0);
      uVar6 = 0x5a;
      if ((local_288 & 8) == 0) {
        if ((int)(local_288 << 0x1d) < 0) {
          uVar6 = 0x58;
        }
        else if ((local_288 & 0x80) == 0) {
          uVar6 = 0x52;
        }
        else {
          uVar6 = 0x54;
        }
      }
      if ((local_288 & 8) == 0) {
        if ((int)(local_288 << 0x1d) < 0) {
          iVar1 = DAT_00015c54 + 0x15ae0;
        }
        else if ((int)(local_288 << 0x17) < 0) {
          iVar1 = DAT_00015c58 + 0x15ae6;
        }
        else if ((int)(local_288 << 0x18) < 0) {
          iVar1 = DAT_00015c4c + 0x15ad4;
        }
        else {
          iVar1 = DAT_00015c5c + 0x15aec;
        }
      }
      else {
        iVar1 = DAT_00015c50 + 0x15ada;
      }
      FUN_00012806(puVar9,DAT_00015c60 + 0x15af2,uVar6,iVar1);
      FUN_00012806(puVar9,DAT_00015c64 + 0x15afe,local_290);
      FUN_00012806(puVar9,DAT_00015c68 + 0x15b0a,local_290);
      FUN_00012806(puVar9,DAT_00015c6c + 0x15b16,local_28c);
      FUN_00012806(puVar9,DAT_00015c70 + 0x15b22,0);
      FUN_00012806(puVar9,DAT_00015c74 + 0x15b34,local_260,local_258,local_250,local_258);
      FUN_00012806(puVar9,DAT_00015c78 + 0x15b48,local_25c,local_254,local_24c,local_254);
      for (uVar7 = 8; uVar7 < local_22c; uVar7 = uVar7 << 1) {
      }
      uVar11 = 0;
      FUN_00012806(puVar9,DAT_00015c7c + 0x15b6a,uVar7,local_22c,local_24c,local_254);
      local_9c = 0x13;
      local_9a = 0;
      local_98 = local_290;
      iVar1 = MsgSendnc(0x40000000,&local_9c,0x14,&local_9c,0x58);
      if (iVar1 == -1) {
        puVar4 = (undefined4 *)__get_errno_ptr();
        uVar3 = *puVar4;
        iVar1 = DAT_00015c80 + 0x15ba0;
LAB_00015bc8:
        slogf(0x2774,2,iVar1,local_290,uVar3);
      }
      else {
        __size = (local_68 + 7) * 4;
        __ptr = malloc(__size);
        if (__ptr == (void *)0x0) {
          puVar4 = (undefined4 *)__get_errno_ptr();
          uVar3 = *puVar4;
          iVar1 = DAT_00015c84 + 0x15bc8;
          goto LAB_00015bc8;
        }
        local_30 = 0x14;
        local_40 = 0x1c;
        local_9c = 0x13;
        local_9a = 0;
        local_98 = local_290;
        local_44 = &local_9c;
        local_3c = __ptr;
        local_38 = __size;
        local_34 = &local_9c;
        iVar5 = MsgSendvnc(0x40000000,&local_34,1,&local_44,2,local_254,__size);
        iVar1 = DAT_00015c90;
        if (iVar5 == -1) {
          puVar4 = (undefined4 *)__get_errno_ptr();
          slogf(0x2774,2,DAT_00015c88 + 0x15c12,local_290,*puVar4);
        }
        else {
          FUN_00012806(puVar9,DAT_00015c8c + 0x15c26);
          pvVar10 = __ptr;
          for (; uVar11 < *(uint *)((int)__ptr + 0x18); uVar11 = uVar11 + 1) {
            FUN_00012806(puVar9,(int)&DAT_00015c2c + iVar1,*(undefined4 *)((int)pvVar10 + 0x1c));
            pvVar10 = (void *)((int)pvVar10 + 4);
          }
          FUN_00012806(puVar9,DAT_00015ed8 + 0x15cb0);
        }
        free(__ptr);
      }
      puVar14 = &local_2c0;
      FUN_0001536c(*param_1);
      FUN_00012806(puVar9,DAT_00015edc + 0x15cd6,local_2c0 >> 10 | uStack_2bc << 0x16,
                   uStack_2bc >> 10,puVar14);
      FUN_00012806(puVar9,DAT_00015ee0 + 0x15cec,local_2c0 >> 10 | uStack_2bc << 0x16,
                   uStack_2bc >> 10);
      FUN_00012806(puVar9,DAT_00015ee4 + 0x15d00,0,0);
      FUN_00012806(puVar9,DAT_00015ee8 + 0x15d0e,0,0);
      FUN_00012806(puVar9,DAT_00015eec + 0x15d1e,local_298 >> 10 | local_294 << 0x16,local_294 >> 10
                  );
      FUN_00012806(puVar9,DAT_00015ef0 + 0x15d34,local_298 >> 10 | local_294 << 0x16,local_294 >> 10
                  );
      FUN_00012806(puVar9,DAT_00015ef4 + 0x15d4a,local_2b8 >> 10 | local_2b4 << 0x16,local_2b4 >> 10
                  );
      FUN_00012806(puVar9,DAT_00015ef8 + 0x15d60,local_2b0 >> 10 | local_2ac << 0x16,local_2ac >> 10
                  );
      FUN_00012806(puVar9,DAT_00015efc + 0x15d76,local_2a8 >> 10 | local_2a4 << 0x16,local_2a4 >> 10
                  );
      FUN_00012806(puVar9,DAT_00015f00 + 0x15d8c,local_2a0 >> 10 | local_29c << 0x16,local_29c >> 10
                  );
      FUN_00012806(puVar9,DAT_00015f04 + 0x15da2,local_2c0 >> 0x15 | uStack_2bc << 0xb,
                   uStack_2bc >> 0x15);
      uVar7 = 1;
      FUN_00012806(puVar9,DAT_00015f08 + 0x15db8,0,0);
      FUN_00012806(puVar9,DAT_00015f0c + 0x15dc4,local_228);
      FUN_00012806(puVar9,DAT_00015f10 + 0x15dd4,0,0x3ffe);
      uVar13 = FUN_0001566c(auStack_238);
      FUN_00012806(puVar9,DAT_00015f14 + 0x15de8,(int)uVar13,(int)((ulonglong)uVar13 >> 0x20));
      uVar13 = FUN_0001566c(auStack_238);
      FUN_00012806(puVar9,DAT_00015f18 + 0x15dfc,(int)uVar13,(int)((ulonglong)uVar13 >> 0x20));
      uVar13 = FUN_0001566c(auStack_138);
      FUN_00012806(puVar9,DAT_00015f1c + 0x15e10,(int)uVar13,(int)((ulonglong)uVar13 >> 0x20));
      uVar13 = FUN_0001566c(auStack_248);
      FUN_00012806(puVar9,DAT_00015f20 + 0x15e24,(int)uVar13,(int)((ulonglong)uVar13 >> 0x20));
      FUN_00012806(puVar9,DAT_00015f24 + 0x15e32,0,0);
      FUN_00012806(puVar9,DAT_00015f28 + 0x15e40,0,0);
      FUN_00012806(puVar9,DAT_00015f2c + 0x15e4e,0,0);
      FUN_00012806(puVar9,DAT_00015f30 + 0x15e5c,0,0);
      FUN_00012806(puVar9,DAT_00015f34 + 0x15e6e,0xffffffff,0xffffffff);
      iVar1 = access((char *)(DAT_00015f38 + 0x15e78),4);
      if (iVar1 != 0) {
        uVar7 = (uint)*(ushort *)(**(int **)(iVar12 + DAT_00015f3c) + 6);
      }
      FUN_00012806(puVar9,DAT_00015f40 + 0x15e96,(1 << (uVar7 & 0xff)) + -1);
      FUN_00012806(puVar9,DAT_00015f44 + 0x15ea4,0,uVar7 - 1);
      FUN_00012806(puVar9,DAT_00015f48 + 0x15eb0,1);
      FUN_00012806(puVar9,DAT_00015f4c + 0x15ebc,1);
      uVar3 = 0;
      goto LAB_00015ec0;
    }
    pcVar2 = strerror(iVar1);
    iVar1 = DAT_00015c40 + 0x15a7a;
  }
  else {
    pcVar2 = strerror(iVar1);
    iVar1 = DAT_00015c3c + 0x15a52;
  }
  slogf(0x2774,2,iVar1,pcVar2);
  uVar3 = 0xffffffff;
LAB_00015ec0:
  if (local_2c != *piVar8) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar3);
  }
  return;
}


/* ==== FUN_00015f50 @ 00015f50 size=142 ==== */

void FUN_00015f50(undefined4 param_1,char *param_2)

{
  int iVar1;
  size_t sVar2;
  uint uVar3;
  uint __n;
  int *piVar4;
  int aiStack_28 [3];
  
  piVar4 = *(int **)(DAT_00015fe0 + 0x15f5e + DAT_00015fe4);
  aiStack_28[1] = *piVar4;
  sVar2 = strlen(param_2);
  __n = sVar2 + 0x1c & 0xfffffff8;
  if ((__n < 0xffffff79) && (uVar3 = __stackavail(), __n + 0x80 < uVar3)) {
    iVar1 = -(__n + 8);
    memset((void *)((int)aiStack_28 + iVar1),0,__n);
    strcpy((char *)((int)aiStack_28 + iVar1 + 0x14),param_2);
    sVar2 = strlen(param_2);
    *(short *)((int)aiStack_28 + iVar1 + 0x12) = (short)sVar2;
    *(undefined4 *)((int)aiStack_28 + iVar1) = 0;
    *(undefined4 *)((int)aiStack_28 + iVar1 + 4) = 0;
    *(short *)((int)aiStack_28 + iVar1 + 0x10) = (short)__n;
    FUN_00012878(param_1,(int)aiStack_28 + iVar1,__n);
  }
  if (aiStack_28[1] != *piVar4) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


/* ==== FUN_00016130 @ 00016130 size=174 ==== */

void FUN_00016130(int param_1)

{
  __uid_t _Var1;
  int iVar2;
  int *piVar3;
  char *pcVar4;
  undefined4 uVar5;
  int *piVar6;
  int local_20;
  int local_1c;
  
  piVar6 = *(int **)(DAT_000161e0 + 0x1613c + DAT_000161e4);
  local_1c = *piVar6;
  pthread_mutex_lock((pthread_mutex_t *)(DAT_000161e8 + 0x16146));
  _Var1 = geteuid();
  local_20 = 0;
  *(__uid_t *)(DAT_000161ec + 0x1615e) = _Var1;
  iVar2 = iofunc_client_info_ext(param_1,0,&local_20,0);
  if (iVar2 == 0) {
    _Var1 = qnx_uid_to_android(*(undefined4 *)(local_20 + 0x18));
    iofunc_client_info_ext_free(&local_20);
    iVar2 = seteuid(_Var1);
    uVar5 = 0;
    if (iVar2 == 0) goto LAB_000161ce;
    piVar3 = (int *)__get_errno_ptr();
    uVar5 = *(undefined4 *)(param_1 + 0xc);
    pcVar4 = strerror(*piVar3);
    slogf(0x2774,2,DAT_000161f0 + 0x161a0,_Var1,uVar5,pcVar4);
  }
  else {
    uVar5 = *(undefined4 *)(param_1 + 0xc);
    pcVar4 = strerror(iVar2);
    slogf(0x2774,2,DAT_000161f4 + 0x161ba,uVar5,pcVar4);
    piVar3 = (int *)__get_errno_ptr();
    *piVar3 = iVar2;
  }
  pthread_mutex_unlock((pthread_mutex_t *)(DAT_000161f8 + 0x161c8));
  uVar5 = 0xffffffff;
LAB_000161ce:
  if (local_1c != *piVar6) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar5);
  }
  return;
}


/* ==== FUN_000161fc @ 000161fc size=60 ==== */

void FUN_000161fc(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  int *piVar2;
  char *pcVar3;
  __uid_t *p_Var4;
  __uid_t _Var5;
  
  p_Var4 = (__uid_t *)(DAT_00016238 + 0x16204);
  iVar1 = seteuid(*p_Var4);
  if (iVar1 != 0) {
    piVar2 = (int *)__get_errno_ptr();
    _Var5 = *p_Var4;
    pcVar3 = strerror(*piVar2);
    slogf(0x2774,2,DAT_0001623c + 0x16226,_Var5,pcVar3,param_2);
  }
  (*(code *)PTR_pthread_mutex_unlock_0001a138)(DAT_00016240 + 0x1622e);
  return;
}


/* ==== FUN_00016244 @ 00016244 size=344 ==== */

void FUN_00016244(undefined4 *param_1,int param_2,int *param_3)

{
  undefined4 uVar1;
  int iVar2;
  undefined4 *puVar3;
  uint uVar4;
  int *piVar5;
  uint uVar6;
  uint *puVar7;
  uint uVar8;
  bool bVar9;
  uint uVar10;
  undefined8 uVar11;
  uint local_38;
  undefined4 uStack_34;
  int local_2c;
  
  piVar5 = *(int **)(DAT_000163b0 + 0x16254 + DAT_000163b4);
  local_2c = *piVar5;
  if (*(char *)(param_2 + 8) == '\0') {
    puVar7 = (uint *)(param_3 + 2);
  }
  else {
    uVar1 = 0x59;
    if (*(char *)(param_2 + 8) != '\x05') goto LAB_00016378;
    puVar7 = &local_38;
    local_38 = *(uint *)(param_2 + 0x10);
    uStack_34 = *(undefined4 *)(param_2 + 0x14);
  }
  if (-1 < param_3[0xb] << 0x1e) {
    iVar2 = FUN_00016130(param_1);
    if (-1 < iVar2) {
      iVar2 = (*(code *)param_3[7])(param_3 + 6);
      FUN_000161fc();
      if (iVar2 == 0) {
        param_3[0xb] = param_3[0xb] | 2;
        goto LAB_000162ae;
      }
    }
    puVar3 = (undefined4 *)__get_errno_ptr();
    uVar1 = *puVar3;
    goto LAB_00016378;
  }
LAB_000162ae:
  uVar8 = param_3[0xd];
  if ((param_3[0xb] & 1U) == 0) {
    uVar6 = *puVar7;
    uVar4 = puVar7[1];
    iVar2 = (int)uVar8 >> 0x1f;
    if ((int)((uVar4 - iVar2) - (uint)(uVar6 < uVar8)) < 0 ==
        (SBORROW4(uVar4,iVar2) != SBORROW4(uVar4 - iVar2,(uint)(uVar6 < uVar8)))) {
      uVar1 = *param_1;
      iVar2 = 0;
      uVar6 = 0;
      goto LAB_0001631e;
    }
    uVar4 = uVar8 - uVar6;
    if (*(uint *)(param_2 + 4) <= uVar8 - uVar6) {
      uVar4 = *(uint *)(param_2 + 4);
    }
    MsgReply(*param_1,uVar4,param_3[0xc] + uVar6,uVar4);
    *(uint *)(*param_3 + 4) = *(uint *)(*param_3 + 4) | 0x42;
    uVar8 = *puVar7;
    *puVar7 = uVar8 + uVar4;
    puVar7[1] = puVar7[1] + (uint)CARRY4(uVar8,uVar4);
  }
  else {
    uVar6 = param_3[0xc];
    uVar8 = uVar6 + uVar8;
    uVar11 = DAT_000163a0;
    for (; uVar6 < uVar8; uVar6 = uVar6 + (int)*(short *)(uVar6 + 0x10)) {
      uVar4 = puVar7[1];
      iVar2 = (int)((ulonglong)uVar11 >> 0x20);
      uVar10 = (uint)uVar11;
      uVar11 = VectorAdd(uVar11,DAT_000163a8,8);
      bVar9 = uVar10 < *puVar7;
      if ((int)((iVar2 - uVar4) - (uint)bVar9) < 0 ==
          (SBORROW4(iVar2,uVar4) != SBORROW4(iVar2 - uVar4,(uint)bVar9))) {
        if ((uint)(int)*(short *)(uVar6 + 0x10) <= *(uint *)(param_2 + 4)) {
          uVar11 = VectorAdd(*(undefined8 *)puVar7,DAT_000163a8,8);
          *(undefined8 *)puVar7 = uVar11;
          *(undefined8 *)(uVar6 + 8) = uVar11;
          resmgr_endian_context(param_1,0x101,0x4000,0);
          iVar2 = (int)*(short *)(uVar6 + 0x10);
          uVar1 = *param_1;
          goto LAB_0001631e;
        }
        uVar1 = 0xf0;
        goto LAB_00016378;
      }
    }
    uVar1 = *param_1;
    uVar6 = 0;
    iVar2 = 0;
LAB_0001631e:
    MsgReply(uVar1,iVar2,uVar6,iVar2);
  }
  uVar1 = 0x80000000;
LAB_00016378:
  if (local_2c != *piVar5) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar1);
  }
  return;
}


/* ==== FUN_000163b8 @ 000163b8 size=42 ==== */

void FUN_000163b8(int *param_1)

{
  free((void *)param_1[6]);
  memset(param_1 + 6,0,0xc);
  if (*param_1 == -1) {
    return;
  }
  (*(code *)PTR_close_0001a0f8)();
  return;
}


/* ==== FUN_000163e0 @ 000163e0 size=22 ==== */

void FUN_000163e0(int param_1)

{
  FUN_000163b8(param_1 + 0x18);
  (*(code *)PTR_free_0001a158)(param_1);
  return;
}


/* ==== FUN_000163f6 @ 000163f6 size=84 ==== */

void FUN_000163f6(undefined4 *param_1,char *param_2,int param_3)

{
  size_t __n;
  int iVar1;
  char *__s;
  
  for (; __s = (char *)*param_1, __s != (char *)0x0; param_1 = param_1 + 4) {
    __n = strlen(__s);
    iVar1 = strncmp(param_2,__s,__n);
    if (iVar1 == 0) {
      if (param_2[__n] == '\0') {
        *(undefined4 *)(param_3 + 4) = param_1[1];
        *(undefined4 *)(param_3 + 0x14) = param_1[3];
      }
      else if ((((int)(param_1[3] << 0x1f) < 0) && (param_2[__n] == '/')) &&
              ((code *)param_1[2] != (code *)0x0)) {
        (*(code *)param_1[2])(param_2 + __n + 1,param_3);
      }
    }
  }
  return;
}


/* ==== FUN_0001644a @ 0001644a size=172 ==== */

void FUN_0001644a(char *param_1,undefined4 *param_2)

{
  char cVar1;
  char *pcVar2;
  ulong uVar3;
  int iVar4;
  undefined4 uVar5;
  int *piVar6;
  int iVar7;
  char *local_108 [2];
  undefined1 auStack_100 [4];
  ulong local_fc;
  int local_1c;
  
  iVar7 = DAT_000164fc + 0x1645a;
  piVar6 = *(int **)(iVar7 + DAT_00016500);
  local_1c = *piVar6;
  if ((byte)(*param_1 - 0x30U) < 10) {
    uVar3 = strtoul(param_1,local_108,10);
    cVar1 = *local_108[0];
    if (cVar1 == '/' || cVar1 == '\0') {
      if (cVar1 == '/') {
        local_108[0] = local_108[0] + 1;
      }
      else if (cVar1 != '\0') goto LAB_000164e2;
      pcVar2 = local_108[0];
      memset(auStack_100,0,0xe0);
      local_fc = uVar3;
      iVar4 = devctl(*param_2,DAT_000164f8,auStack_100,0xe0,0);
      if ((iVar4 == 0) && (uVar3 == local_fc)) {
        param_2[3] = uVar3;
        iVar4 = DAT_00016508;
        uVar5 = *(undefined4 *)(iVar7 + DAT_00016504);
        if (*pcVar2 == '\0') {
          param_2[4] = uVar5;
          param_2[1] = iVar4 + 0x164de;
          param_2[5] = 1;
        }
        else {
          FUN_000163f6(uVar5,pcVar2,param_2);
        }
      }
    }
  }
LAB_000164e2:
  if (local_1c != *piVar6) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


/* ==== FUN_0001650c @ 0001650c size=306 ==== */

void FUN_0001650c(int param_1,char *param_2,int *param_3)

{
  char cVar1;
  char *__s1;
  int iVar2;
  size_t __n;
  int iVar3;
  undefined4 uVar4;
  char *__s;
  ulong param3;
  int iVar5;
  int *piVar6;
  int iVar7;
  char *local_434 [2];
  char acStack_42c [1024];
  int local_2c;
  
  iVar5 = DAT_00016640 + 0x16524;
  piVar6 = *(int **)(iVar5 + DAT_00016644);
  local_2c = *piVar6;
  local_434[0] = param_2;
  iVar2 = strncmp(param_2,(char *)(DAT_00016648 + 0x16530),4);
  if (iVar2 == 0) {
    local_434[0] = param_2 + 4;
    param3 = *(uint *)(param_1 + 0xc);
  }
  else {
    param3 = strtoul(param_2,local_434,10);
    if (param3 == 0) goto LAB_00016602;
  }
  if (*local_434[0] == '/') {
    local_434[0] = local_434[0] + 1;
  }
  __s1 = local_434[0];
  if (*local_434[0] != '\0') {
    iVar7 = 0;
    iVar2 = *(int *)(iVar5 + DAT_0001664c);
    while( true ) {
      __s = *(char **)(iVar7 * 0x10 + iVar2);
      iVar5 = iVar7 * 0x10 + iVar2;
      if (__s == (char *)0x0) break;
      __n = strlen(__s);
      iVar3 = strncmp(__s1,__s,__n);
      if ((iVar3 == 0) &&
         ((cVar1 = __s1[__n], cVar1 == '\0' ||
          (((*(int *)(iVar5 + 0xc) << 0x1f < 0 && (cVar1 == '/')) && (*(int *)(iVar5 + 8) != 0))))))
      {
        snprintf(acStack_42c,0x400,(char *)(DAT_00016654 + 0x16622),param3);
        iVar5 = FUN_00016130(param_1);
        if (-1 < iVar5) {
          iVar5 = open64(acStack_42c,0);
          *param_3 = iVar5;
          FUN_000161fc();
          if (*param_3 != -1) {
            param_3[2] = param3;
            if (*local_434[0] == '\0') {
              param_3[1] = DAT_00016650 + 0x165f0;
              param_3[5] = 1;
              param_3[4] = iVar2;
            }
            else {
              FUN_000163f6(iVar2,local_434[0],param_3);
            }
            if (param_3[1] == 0) {
              uVar4 = 2;
            }
            else {
              uVar4 = 0;
            }
            goto LAB_00016604;
          }
        }
        break;
      }
      iVar7 = iVar7 + 1;
    }
  }
LAB_00016602:
  uVar4 = 2;
LAB_00016604:
  if (local_2c != *piVar6) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar4);
  }
  return;
}


/* ==== FUN_00016658 @ 00016658 size=310 ==== */

void FUN_00016658(undefined4 *param_1,int param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  undefined4 uVar4;
  int *piVar5;
  bool bVar6;
  undefined4 local_70;
  code *local_6c;
  undefined4 local_68;
  undefined4 local_64;
  undefined4 local_60;
  int local_5c;
  char *local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined1 auStack_48 [4];
  undefined4 local_44;
  undefined1 local_40;
  undefined2 local_36;
  undefined1 *local_34;
  undefined4 local_30;
  char *local_2c;
  undefined4 local_28;
  int local_24;
  
  piVar5 = *(int **)(DAT_00016794 + 0x1666e + DAT_00016798);
  local_24 = *piVar5;
  memset(&local_70,0,0x24);
  local_70 = 0xffffffff;
  local_64 = 0xffffffff;
  local_68 = 0xffffffff;
  iVar1 = FUN_0001650c(param_1,param_2 + 0x28,&local_70);
  if (iVar1 == 0) {
    if ((*(short *)(param_2 + 2) == 6) ||
       ((local_5c << 0x1d < 0 && ((*(uint *)(param_2 + 0x18) & 0xf000) != 0xa000)))) {
      if (local_5c << 0x1d < 0) {
        if (*(int *)(param_2 + 0x14) << 0x13 < 0) {
          iVar1 = 0x5a;
        }
        else {
          iVar1 = FUN_00016130(param_1);
          if (-1 < iVar1) {
            iVar1 = (*local_6c)(&local_70);
            FUN_000161fc();
            if (iVar1 == 0) {
              if ((local_58 == (char *)0x0) || (*local_58 != '/')) {
                iVar1 = 2;
              }
              else {
                memset(auStack_48,0,0x14);
                local_40 = *(undefined1 *)(param_2 + 0x24);
                local_44 = *(undefined4 *)(param_2 + 4);
                local_30 = 0x14;
                local_2c = local_58;
                local_36 = (undefined2)local_54;
                local_28 = local_54;
                bVar6 = *(short *)(param_2 + 2) != 6;
                if (bVar6) {
                  uVar4 = DAT_00016790;
                }
                else {
                  uVar4 = 0;
                }
                iVar1 = -0x80000000;
                if (bVar6) {
                  param_1[0x12] = uVar4;
                }
                local_34 = auStack_48;
                MsgReplyv(*param_1,uVar4,&local_34,2);
              }
              goto LAB_00016758;
            }
          }
          piVar2 = (int *)__get_errno_ptr();
          iVar1 = *piVar2;
        }
      }
      else {
        iVar1 = 0x16;
      }
    }
    else {
      iVar1 = iofunc_open_default(param_1,param_2,param_3,param_4);
      if (iVar1 == 0) {
        iVar3 = resmgr_ocb(param_1);
        *(undefined4 *)(iVar3 + 0x18) = local_70;
        *(code **)(iVar3 + 0x1c) = local_6c;
        *(undefined4 *)(iVar3 + 0x20) = local_68;
        *(undefined4 *)(iVar3 + 0x24) = local_64;
        *(undefined4 *)(iVar3 + 0x28) = local_60;
        *(int *)(iVar3 + 0x2c) = local_5c;
        *(char **)(iVar3 + 0x30) = local_58;
        *(undefined4 *)(iVar3 + 0x34) = local_54;
        *(undefined4 *)(iVar3 + 0x38) = local_50;
        goto LAB_00016778;
      }
    }
  }
LAB_00016758:
  FUN_000163b8(&local_70);
LAB_00016778:
  if (local_24 != *piVar5) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(iVar1);
  }
  return;
}


/* ==== FUN_0001679e @ 0001679e size=226 ==== */

void FUN_0001679e(void)

{
  void *pvVar1;
  int *piVar2;
  int iVar3;
  char *pcVar4;
  int iVar5;
  char *in_r3;
  
  iVar5 = DAT_00016880;
  if (*(int *)(DAT_00016880 + 0x167aa) == 0) {
    pvVar1 = calloc(1,0x158);
    *(void **)(iVar5 + 0x167aa) = pvVar1;
    if (pvVar1 != (void *)0x0) {
      *(undefined4 *)((int)pvVar1 + 0x104) = 1;
      *(undefined4 *)((int)pvVar1 + 0x108) = 0x8000;
      iofunc_func_init(8,(int)pvVar1 + 0xc,0x1d,(int)pvVar1 + 0x30);
      iVar3 = *(int *)(iVar5 + 0x167aa);
      *(int *)(iVar3 + 0x10) = DAT_0001688c + 0x16812;
      *(int *)(iVar3 + 0x20) = DAT_00016890 + 0x16818;
      *(int *)(iVar3 + 0x34) = DAT_00016894 + 0x1681e;
      *(int *)(iVar3 + 0x40) = DAT_00016898 + 0x16824;
      iofunc_attr_init(iVar3 + 0xa8,0x816d,0,0);
      iVar3 = DAT_0001689c;
      iVar5 = *(int *)(iVar5 + 0x167aa);
      *(undefined4 *)(iVar5 + 0x138) = 5;
      *(int *)(iVar5 + 0x13c) = DAT_000168a0 + 0x16840;
      *(int *)(iVar5 + 0x140) = DAT_000168a4 + 0x16848;
      *(int *)(iVar5 + 0x130) = iVar5 + 0x138;
      *(undefined4 *)(iVar5 + 0x124) = 4;
      *(int *)(iVar5 + 0xa8) = iVar5 + 0x120;
      *(undefined4 *)(iVar5 + 0xd0) = 0;
      *(undefined4 *)(iVar5 + 0xd4) = 0;
      pcVar4 = strdup((char *)(iVar3 + 0x1683e));
      *(char **)(iVar5 + 0x150) = pcVar4;
      *(undefined4 *)(iVar5 + 0x154) = 0x102;
      FUN_000125e4(iVar5);
      return;
    }
    piVar2 = (int *)__get_errno_ptr();
    in_r3 = strerror(*piVar2);
    iVar5 = DAT_00016888 + 0x167e0;
  }
  else {
    iVar5 = DAT_00016884 + 0x167b4;
  }
  (*(code *)PTR_slogf_0001a0bc)(0x2774,2,iVar5,in_r3);
  return;
}


/* ==== FUN_000168a8 @ 000168a8 size=38 ==== */

void FUN_000168a8(void)

{
  int iVar1;
  
  iVar1 = DAT_000168d0;
  if (*(int *)(DAT_000168d0 + 0x168b4) == 0) {
    (*(code *)PTR_slogf_0001a0bc)(0x2774,2,DAT_000168d4 + 0x168be);
    return;
  }
  FUN_0001276c();
  *(undefined4 *)(iVar1 + 0x168b4) = 0;
  return;
}


/* ==== FUN_000168d8 @ 000168d8 size=112 ==== */

void FUN_000168d8(undefined4 *param_1,int param_2,char *param_3)

{
  undefined4 uVar1;
  size_t sVar2;
  int *piVar3;
  undefined1 auStack_40 [4];
  undefined4 local_3c;
  undefined1 local_38;
  undefined2 local_2e;
  undefined1 *local_2c;
  undefined4 local_28;
  char *local_24;
  uint local_20;
  int local_1c;
  
  piVar3 = *(int **)(DAT_0001694c + 0x168e8 + DAT_00016950);
  local_1c = *piVar3;
  memset(auStack_40,0,0x14);
  local_38 = *(undefined1 *)(param_2 + 0x24);
  local_3c = *(undefined4 *)(param_2 + 4);
  sVar2 = strlen(param_3);
  uVar1 = DAT_00016948;
  local_20 = sVar2 + 1 & 0xffff;
  local_2e = (undefined2)(sVar2 + 1);
  param_1[0x12] = DAT_00016948;
  local_28 = 0x14;
  local_2c = auStack_40;
  local_24 = param_3;
  MsgReplyv(*param_1,uVar1,&local_2c,2);
  if (local_1c != *piVar3) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(0x80000000);
  }
  return;
}


/* ==== FUN_00016ab8 @ 00016ab8 size=118 ==== */

void * FUN_00016ab8(undefined4 param_1,char *param_2)

{
  void *pvVar1;
  int *piVar2;
  char *pcVar3;
  
  pvVar1 = calloc(1,0x158);
  if (pvVar1 == (void *)0x0) {
    piVar2 = (int *)__get_errno_ptr();
    pcVar3 = strerror(*piVar2);
    slogf(0x2774,2,DAT_00016b30 + 0x16ae4,pcVar3);
  }
  else {
    *(undefined4 *)((int)pvVar1 + 0x104) = 1;
    *(undefined4 *)((int)pvVar1 + 0x108) = 0x8000;
    iofunc_func_init(8,(int)pvVar1 + 0xc,0x1d,(int)pvVar1 + 0x30);
    iofunc_attr_init((int)pvVar1 + 0xa8,0x4000,0,0);
    *(undefined4 *)((int)pvVar1 + 0x154) = 0x102;
    *(undefined4 *)((int)pvVar1 + 0x10) = param_1;
    pcVar3 = strdup(param_2);
    *(char **)((int)pvVar1 + 0x150) = pcVar3;
  }
  return pvVar1;
}


/* ==== _fini @ 00016c44 size=8 ==== */

void _fini(void)

{
  return;
}


