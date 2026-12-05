/* decompiled from binder */
/* ==== _init @ 00011264 size=8 ==== */

int _init(EVP_PKEY_CTX *ctx)

{
  return (int)ctx;
}


/* ==== _btext @ 00011640 size=152 ==== */

undefined8 _btext(int param_1,uint param_2,int param_3)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  
  piVar4 = (int *)(param_1 + 0x42c);
  iVar2 = 0;
  do {
    iVar3 = *piVar4;
    if (iVar3 == 0) {
      piVar1 = calloc(0x44,1);
      iVar3 = DAT_000116d8;
      if (piVar1 != (int *)0x0) {
        piVar1[4] = iVar2;
        piVar1[5] = 0;
        piVar1[6] = 0;
        iVar2 = *(int *)(iVar3 + 0x1172a);
        *piVar4 = (int)(piVar1 + 4);
        *(int *)(iVar3 + 0x1172a) = iVar2 + 1;
        FUN_00014ee0(piVar1 + 4,(int *)(param_1 + 0x42c));
        iVar2 = *(int *)(iVar3 + 0x11762);
        piVar1[7] = param_1;
        piVar1[0xc] = param_2;
        iVar2 = iVar2 + 1;
        *(int *)(iVar3 + 0x11762) = iVar2;
        *piVar1 = iVar2;
        piVar1[0xd] = param_3;
        piVar1[3] = 3;
        piVar1[1] = (int)(piVar1 + 1);
        piVar1[2] = (int)(piVar1 + 1);
        piVar1[0xf] = (int)(piVar1 + 0xf);
        piVar1[0x10] = (int)(piVar1 + 0xf);
      }
LAB_000116d2:
      return CONCAT44(param_1,piVar1);
    }
    if (param_2 < *(uint *)(iVar3 + 0x20)) {
      piVar4 = (int *)(iVar3 + 8);
    }
    else {
      if (param_2 == *(uint *)(iVar3 + 0x20)) {
        piVar1 = (int *)0x0;
        goto LAB_000116d2;
      }
      piVar4 = (int *)(iVar3 + 4);
    }
    iVar2 = iVar3;
  } while( true );
}


/* ==== main @ 000116dc size=510 ==== */

void main(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  char *pcVar5;
  int iVar6;
  undefined4 uVar7;
  int *piVar8;
  int iVar9;
  int local_c0;
  undefined4 local_bc;
  undefined4 local_b8;
  undefined4 local_b4;
  undefined4 local_b0;
  undefined4 local_ac;
  undefined2 local_a4;
  undefined2 local_a2;
  undefined2 local_a0;
  undefined2 local_9e;
  undefined4 local_7c;
  int local_78;
  undefined1 local_74;
  int local_70;
  undefined4 local_6c;
  undefined1 auStack_50 [4];
  undefined4 local_4c;
  undefined4 local_48;
  undefined4 local_30;
  int local_2c;
  
  iVar9 = DAT_000118dc + 0x116f0;
  piVar8 = *(int **)(iVar9 + DAT_000118e0);
  local_2c = *piVar8;
  local_78 = DAT_000118e4 + 0x116fc;
  local_74 = 5;
  local_7c = 1;
  local_70 = DAT_000118e8 + 0x1170c;
  local_6c = 2;
  iVar2 = slog2_register(&local_7c,&local_30,0);
  if (iVar2 == -1) {
    fputs((char *)(DAT_000118f0 + 0x11722),*(FILE **)(iVar9 + DAT_000118ec));
  }
  slog2_set_verbosity(local_30,local_74);
  slog2_set_default_buffer(local_30);
  slog2c(0,0,5,DAT_000118f4 + 0x11740);
  iVar3 = setgroups(0,(__gid_t *)0x0);
  iVar2 = DAT_000118fc;
  if (iVar3 == 0) {
    setregid(1000,1000);
    setreuid(1000,1000);
    FUN_00015318();
    *(int *)(iVar2 + 0x1185a) = iVar2 + 0x1185a;
    *(int *)(iVar2 + 0x1185e) = iVar2 + 0x1185a;
    iVar3 = dispatch_create();
    if (iVar3 != 0) {
      memset(auStack_50,0,0x20);
      local_48 = 0x800;
      local_4c = 1;
      memset(&local_c0,0,0x44);
      local_a0 = 0x20;
      local_a4 = 0x10;
      local_a2 = 0x10;
      local_9e = 0x200;
      local_b0 = *(undefined4 *)(iVar9 + DAT_00011904);
      local_bc = *(undefined4 *)(iVar9 + DAT_00011908);
      local_b8 = *(undefined4 *)(iVar9 + DAT_0001190c);
      local_b4 = *(undefined4 *)(iVar9 + DAT_00011910);
      local_ac = *(undefined4 *)(iVar9 + DAT_00011914);
      local_c0 = iVar3;
      iVar6 = thread_pool_create(&local_c0,2);
      if (iVar6 == 0) {
        piVar8 = (int *)__get_errno_ptr();
        pcVar5 = strerror(*piVar8);
        slog2f(0,0,2,DAT_00011918 + 0x1182e,pcVar5);
        iVar2 = 1;
      }
      else {
        iofunc_func_init(8,iVar2 + 0x118ba,0x1d,iVar2 + 0x118de);
        *(undefined4 *)((int)&DAT_000118f4 + iVar2 + 2) = *(undefined4 *)(iVar9 + DAT_0001191c);
        *(undefined4 *)((int)&DAT_000118f8 + iVar2 + 2) = *(undefined4 *)(iVar9 + DAT_00011920);
        iofunc_attr_init(iVar2 + 0x11862,0x51b0,0,0);
        uVar7 = getAndroidPlayerGid();
        iVar1 = DAT_00011928;
        iVar9 = DAT_00011924;
        *(undefined4 *)(iVar2 + 0x1189e) = uVar7;
        *(int *)(iVar2 + 0x11862) = iVar9 + 0x1187e;
        iVar2 = resmgr_attach(iVar3,auStack_50,iVar1 + 0x11884,0,0,iVar2 + 0x118ba,iVar2 + 0x118de,
                              iVar2 + 0x11862);
        if (iVar2 == -1) {
          piVar4 = (int *)__get_errno_ptr();
          pcVar5 = strerror(*piVar4);
          iVar2 = DAT_0001192c + 0x118aa;
          goto LAB_000118a8;
        }
        retainBinderSystemCapabilities();
        thread_pool_start(iVar6);
        thread_pool_destroy(iVar6);
        iVar2 = 0;
      }
                    /* WARNING: Subroutine does not return */
      exit(iVar2);
    }
    piVar4 = (int *)__get_errno_ptr();
    pcVar5 = strerror(*piVar4);
    iVar2 = DAT_00011900 + 0x117ae;
  }
  else {
    piVar4 = (int *)__get_errno_ptr();
    pcVar5 = strerror(*piVar4);
    iVar2 = DAT_000118f8 + 0x11766;
  }
LAB_000118a8:
  slog2f(0,0,2,iVar2,pcVar5);
  if (local_2c != *piVar8) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(1);
  }
  return;
}


/* ==== entry @ 00011930 size=164 ==== */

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
  iVar2 = DAT_000119d8 + 0x11978;
  _preinit_array(*(undefined4 *)(iVar2 + DAT_000119dc),*(undefined4 *)(iVar2 + DAT_000119e0));
  _fini_array(*(undefined4 *)(iVar2 + DAT_000119e4),*(undefined4 *)(iVar2 + DAT_000119e8));
  _init_array(*(undefined4 *)(iVar2 + DAT_000119ec),*(undefined4 *)(iVar2 + DAT_000119f0));
  **(undefined4 **)(iVar2 + DAT_000119f4) = 0;
  iVar2 = main(param_2,&param_3,&param_4 + param_2 * 4);
                    /* WARNING: Subroutine does not return */
  exit(iVar2);
}


/* ==== _FINI_0 @ 000119f8 size=56 ==== */

void _FINI_0(void)

{
  int iVar1;
  
  iVar1 = DAT_00011a34 + 0x11a06;
  if (*(char *)(DAT_00011a30 + 0x11a04) == '\0') {
    if (*(int *)(iVar1 + DAT_00011a38) != 0) {
      __cxa_finalize(*(undefined4 *)(DAT_00011a3c + 0x11a14));
    }
    if (*(int *)(iVar1 + DAT_00011a40) != 0) {
      __deregister_frame_info(DAT_00011a44 + 0x11a24);
    }
    *(undefined1 *)(DAT_00011a48 + 0x11a2e) = 1;
  }
  return;
}


/* ==== _INIT_0 @ 00011a4c size=44 ==== */

void _INIT_0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  code *pcVar2;
  int iVar3;
  
  iVar3 = DAT_00011a78 + 0x11a58;
  iVar1 = *(int *)(iVar3 + DAT_00011a7c);
  if (iVar1 != 0) {
    __register_frame_info(DAT_00011a80 + 0x11a62,DAT_00011a84 + 0x11a64,param_3,iVar1,param_4);
  }
  if ((*(int *)(DAT_00011a88 + 0x11a6c) != 0) &&
     (pcVar2 = *(code **)(iVar3 + DAT_00011a8c), pcVar2 != (code *)0x0)) {
    (*pcVar2)();
  }
  return;
}


/* ==== FUN_00011a90 @ 00011a90 size=18 ==== */

void FUN_00011a90(int *param_1)

{
  int iVar1;
  int *piVar2;
  
  iVar1 = *param_1;
  piVar2 = (int *)param_1[1];
  *(int **)(iVar1 + 4) = piVar2;
  *piVar2 = iVar1;
  iVar1 = DAT_00011aa8;
  *param_1 = DAT_00011aa4;
  param_1[1] = iVar1;
  return;
}


/* ==== FUN_00011aac @ 00011aac size=14 ==== */

void FUN_00011aac(int *param_1)

{
  int iVar1;
  int *piVar2;
  
  iVar1 = *param_1;
  piVar2 = (int *)param_1[1];
  *(int **)(iVar1 + 4) = piVar2;
  *piVar2 = iVar1;
  *param_1 = (int)param_1;
  param_1[1] = (int)param_1;
  return;
}


/* ==== FUN_00011aba @ 00011aba size=20 ==== */

void FUN_00011aba(int *param_1)

{
  int *piVar1;
  int iVar2;
  
  iVar2 = *param_1;
  piVar1 = (int *)param_1[1];
  *piVar1 = iVar2;
  if (iVar2 != 0) {
    *(int **)(iVar2 + 4) = piVar1;
  }
  *(undefined8 *)param_1 = DAT_00011ad0;
  return;
}


/* ==== FUN_00011ad8 @ 00011ad8 size=32 ==== */

int FUN_00011ad8(int param_1,uint param_2)

{
  int iVar1;
  
  iVar1 = *(int *)(param_1 + 0x42c);
  while( true ) {
    while( true ) {
      if (iVar1 == 0) {
        return 0;
      }
      if (*(uint *)(iVar1 + 0x20) <= param_2) break;
      iVar1 = *(int *)(iVar1 + 8);
    }
    if (param_2 == *(uint *)(iVar1 + 0x20)) break;
    iVar1 = *(int *)(iVar1 + 4);
  }
  return iVar1 + -0x10;
}


/* ==== FUN_00011af8 @ 00011af8 size=30 ==== */

int FUN_00011af8(int param_1,uint param_2)

{
  int iVar1;
  
  iVar1 = *(int *)(param_1 + 0x430);
  while( true ) {
    while( true ) {
      if (iVar1 == 0) {
        return 0;
      }
      if (*(uint *)(iVar1 + 0x28) <= param_2) break;
      iVar1 = *(int *)(iVar1 + 8);
    }
    if (param_2 == *(uint *)(iVar1 + 0x28)) break;
    iVar1 = *(int *)(iVar1 + 4);
  }
  return iVar1 + -4;
}


/* ==== FUN_00011b16 @ 00011b16 size=170 ==== */

void * FUN_00011b16(int *param_1,int param_2,int param_3)

{
  int iVar1;
  void *pvVar2;
  int *piVar3;
  int iVar4;
  
  piVar3 = (int *)(param_2 + 0x428);
  pvVar2 = (void *)0x0;
  iVar4 = 0;
  while (iVar1 = *piVar3, iVar1 != 0) {
    pvVar2 = (void *)(iVar1 + -0xc);
    iVar4 = iVar1;
    if (*param_1 < *(int *)(iVar1 + 0x10)) {
      piVar3 = (int *)(iVar1 + 8);
    }
    else {
      if (*param_1 <= *(int *)(iVar1 + 0x10)) break;
      piVar3 = (int *)(iVar1 + 4);
    }
  }
  if (iVar1 == 0 && param_3 != 0) {
    pvVar2 = calloc(0x110,1);
    iVar1 = DAT_00011bc0;
    if (pvVar2 != (void *)0x0) {
      *(int *)((int)pvVar2 + 8) = param_2;
      *(int *)(iVar1 + 0x11c06) = *(int *)(iVar1 + 0x11c06) + 1;
      *(int *)((int)pvVar2 + 0x1c) = *param_1;
      pthread_cond_init((pthread_cond_t *)((int)pvVar2 + 0x3c),(pthread_condattr_t *)0x0);
      *(int *)((int)pvVar2 + 0x2c) = (int)pvVar2 + 0x2c;
      *(int *)((int)pvVar2 + 0x30) = (int)pvVar2 + 0x2c;
      *(undefined4 *)((int)pvVar2 + 0x10) = 0;
      *(undefined4 *)((int)pvVar2 + 0x14) = 0;
      *(int *)((int)pvVar2 + 0xc) = iVar4;
      *piVar3 = (int)pvVar2 + 0xc;
      FUN_00014ee0((int)pvVar2 + 0xc,param_2 + 0x428);
      *(uint *)((int)pvVar2 + 0x24) = *(uint *)((int)pvVar2 + 0x24) | 0x20;
      *(undefined4 *)((int)pvVar2 + 0x34) = 0x7201;
      *(undefined4 *)((int)pvVar2 + 0x38) = 0x7201;
    }
  }
  return pvVar2;
}


/* ==== FUN_00011bc4 @ 00011bc4 size=70 ==== */

void FUN_00011bc4(int param_1,void *param_2)

{
  int iVar1;
  
  if (param_1 != 0) {
    if ((*(void **)(param_1 + 0x28) != param_2) ||
       (iVar1 = *(int *)((int)*(void **)(param_1 + 0x28) + 0x10), iVar1 != param_1)) {
                    /* WARNING: Subroutine does not return */
      abort();
    }
    *(undefined4 *)(iVar1 + 0x28) = *(undefined4 *)((int)param_2 + 0x14);
    *(undefined4 *)((int)param_2 + 0x10) = 0;
  }
  *(byte *)((int)param_2 + 0x24) = *(byte *)((int)param_2 + 0x24) & 0xfe;
  if (*(int *)((int)param_2 + 0x28) != 0) {
    *(undefined4 *)(*(int *)((int)param_2 + 0x28) + 0x18) = 0;
  }
  free(param_2);
  *(int *)(DAT_00011c0c + 0x11cc0) = *(int *)(DAT_00011c0c + 0x11cc0) + 1;
  return;
}


/* ==== FUN_00011c10 @ 00011c10 size=30 ==== */

void FUN_00011c10(int param_1,int param_2,undefined4 param_3,undefined4 param_4)

{
  if ((*(int *)(param_1 + 0x450) == param_2) ||
     (-1 < (int)((uint)*(byte *)(*(int *)(param_2 + 4) + 0x14) << 0x1f))) {
                    /* WARNING: Subroutine does not return */
    abort();
  }
  FUN_00011a90(param_2,param_2,param_3,param_4);
  return;
}


/* ==== FUN_00011c2e @ 00011c2e size=70 ==== */

void FUN_00011c2e(int param_1)

{
  pthread_mutex_t *__mutex;
  
  __mutex = (pthread_mutex_t *)(DAT_00011c74 + 0x11c40);
  close(*(int *)(param_1 + -8));
  pthread_mutex_lock(__mutex);
  FUN_00011a90(param_1 + -0x10);
  pthread_mutex_unlock(__mutex);
  FUN_00011a90(param_1);
  *(int *)(DAT_00011c78 + 0x11d2a) = *(int *)(DAT_00011c78 + 0x11d2a) + 1;
  (*(code *)PTR_free_00018108)(param_1 + -0x10);
  return;
}


/* ==== FUN_00011c7c @ 00011c7c size=22 ==== */

void FUN_00011c7c(int param_1)

{
  while (*(int *)(param_1 + 0x40) != param_1 + 0x40) {
    FUN_00011c2e();
  }
  return;
}


/* ==== binder_unblock @ 00011c92 size=68 ==== */

undefined4 binder_unblock(undefined4 *param_1,undefined4 param_2,int param_3,undefined4 param_4)

{
  int iVar1;
  
  pthread_mutex_lock((pthread_mutex_t *)(DAT_00011cd8 + 0x11ca6));
  iVar1 = *(int *)(param_3 + 0x440);
  *(undefined4 **)(iVar1 + 0x3c) = param_1;
  iVar1 = FUN_00011b16(param_1,param_3,0,iVar1,param_4);
  if (iVar1 != 0) {
    *(undefined4 *)(iVar1 + 0x20) = *param_1;
    pthread_cond_broadcast((pthread_cond_t *)(iVar1 + 0x3c));
    pthread_cond_broadcast((pthread_cond_t *)(param_3 + 0x478));
  }
  pthread_mutex_unlock((pthread_mutex_t *)(DAT_00011cdc + 0x11cd4));
  return 0x80000000;
}


/* ==== FUN_00011ce0 @ 00011ce0 size=182 ==== */

void FUN_00011ce0(undefined4 *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  undefined4 *puVar2;
  int iVar3;
  undefined4 uVar4;
  
  if ((int)(param_1[0xc] << 0x1f) < 0) {
                    /* WARNING: Subroutine does not return */
    abort();
  }
  iVar3 = DAT_00011d94 + 0x11cfc;
  uVar4 = param_2;
  while (iVar1 = param_1[4], iVar1 == 0) {
    puVar2 = (undefined4 *)param_1[5];
    slog2f(0,0,5,iVar3,*param_1,uVar4,param_3,param_4);
    FUN_00011bc4(0,param_1);
    if (puVar2 == (undefined4 *)0x0) {
      return;
    }
    param_1 = puVar2;
  }
  if (*(int *)(iVar1 + 0x34) != 0x7201) {
    if (*(int *)(iVar1 + 0x38) == 0x7201) {
      *(int *)(iVar1 + 0x38) = *(int *)(iVar1 + 0x34);
      *(undefined4 *)(iVar1 + 0x34) = 0x7201;
    }
  }
  if (*(int *)(iVar1 + 0x34) == 0x7201) {
    slog2f(0,0,5,DAT_00011d98 + 0x11d36,*param_1,*(undefined4 *)(*(int *)(iVar1 + 8) + 0x438),
           *(undefined4 *)(iVar1 + 0x18),param_4);
    FUN_00011bc4(iVar1,param_1);
    *(undefined4 *)(iVar1 + 0x34) = param_2;
    (*(code *)PTR_pthread_cond_broadcast_00018020)(iVar1 + 0x3c);
    return;
  }
  slog2f(0,0,2,DAT_00011d9c + 0x11d6c,*(undefined4 *)(*(int *)(iVar1 + 8) + 0x438),
         *(undefined4 *)(iVar1 + 0x18),*(int *)(iVar1 + 0x34),param_4);
  return;
}


/* ==== FUN_00011da0 @ 00011da0 size=224 ==== */

void FUN_00011da0(undefined4 *param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  undefined4 *__ptr;
  void *__ptr_00;
  int iVar4;
  int iVar5;
  
  iVar1 = DAT_00011e90;
  iVar4 = DAT_00011e88 + 0x11db4;
  iVar5 = DAT_00011e8c + 0x11db6;
  puVar3 = param_1;
  while (__ptr = (undefined4 *)*param_1, __ptr != param_1) {
    FUN_00011aac(__ptr);
    puVar2 = (undefined4 *)__ptr[2];
    switch(puVar2) {
    case (undefined4 *)0x1:
      __ptr_00 = __ptr + -1;
      FUN_00011c7c(__ptr_00);
      if ((*(int *)(__ptr[9] + 0x1c) == 0) || ((int)(__ptr[0xb] << 0x1f) < 0)) {
        puVar3 = (undefined4 *)__ptr[-1];
        slog2f(0,0,5,DAT_00011e94 + 0x11e04,puVar3,param_2,param_3);
        *(undefined4 *)(__ptr[9] + 0x18) = 0;
        free(__ptr_00);
        *(int *)(DAT_00011e98 + 0x11ed8) = *(int *)(DAT_00011e98 + 0x11ed8) + 1;
      }
      else {
        FUN_00011ce0(__ptr_00,0x7205);
      }
      break;
    case (undefined4 *)0x2:
      slog2f(0,0,5,DAT_00011e9c + 0x11e2e,puVar3,param_2,param_3);
      free(__ptr);
      *(int *)(DAT_00011ea0 + 0x11f00) = *(int *)(DAT_00011ea0 + 0x11f00) + 1;
      break;
    default:
      slog2f(0,0,2,iVar4,puVar2,param_2,param_3);
      puVar3 = puVar2;
      break;
    case (undefined4 *)0x5:
    case (undefined4 *)0x6:
      puVar3 = (undefined4 *)__ptr[3];
      slog2f(0,0,5,iVar5,puVar3,param_2,param_3);
      free(__ptr);
      *(int *)(iVar1 + 0x11e74) = *(int *)(iVar1 + 0x11e74) + 1;
      break;
    case (undefined4 *)0x7:
      FUN_00011c2e(__ptr);
    }
  }
  return;
}


/* ==== FUN_00012054 @ 00012054 size=304 ==== */

undefined8 FUN_00012054(int param_1,uint param_2,undefined4 param_3)

{
  int *piVar1;
  int *piVar2;
  char *pcVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  
  piVar2 = (int *)(param_1 + 0x434);
  iVar5 = 0;
  while (iVar6 = *piVar2, iVar6 != 0) {
    piVar1 = (int *)(iVar6 + -0x10);
    if (param_2 < *(uint *)(iVar6 + 0x18)) {
      piVar2 = (int *)(iVar6 + 8);
    }
    else {
      if (param_2 == *(uint *)(iVar6 + 0x18)) goto LAB_0001217e;
      piVar2 = (int *)(iVar6 + 4);
    }
    iVar5 = iVar6;
  }
  iVar7 = param_1;
  piVar1 = calloc(0x3c,1);
  iVar6 = DAT_0001218c;
  if (piVar1 == (int *)0x0) {
    piVar2 = (int *)__get_errno_ptr();
    param_1 = *(int *)(param_1 + 0x438);
    pcVar3 = strerror(*piVar2);
    slog2f(0,0,2,DAT_00012184 + 0x120b6,param_1,pcVar3,param_3);
    if (*(int *)(FUN_00012190 + DAT_00012188 + 2) == 0) {
      piVar1 = (int *)0x0;
    }
    else {
      *(undefined4 *)(FUN_00012190 + DAT_00012188 + 2) = 2;
    }
  }
  else {
    piVar1[9] = param_1;
    piVar1[10] = param_2;
    *(int *)(iVar6 + 0x12172) = *(int *)(iVar6 + 0x12172) + 1;
    iVar4 = *(int *)(iVar6 + 0x121a6) + 1;
    *piVar1 = iVar4;
    piVar1[5] = 0;
    piVar1[6] = 0;
    *(int *)(iVar6 + 0x121a6) = iVar4;
    piVar1[4] = iVar5;
    *piVar2 = (int)(piVar1 + 4);
    FUN_00014ee0(piVar1 + 4,(int *)(param_1 + 0x434));
    piVar1[0xb] = (uint)(param_2 != *(uint *)(FUN_000121b2 + iVar6));
    iVar6 = FUN_00015182(param_1 + 0x430);
    while ((iVar6 != 0 && (*(uint *)(iVar6 + 0x28) <= (uint)piVar1[0xb]))) {
      piVar1[0xb] = *(uint *)(iVar6 + 0x28) + 1;
      iVar6 = FUN_000151a2();
    }
    piVar2 = (int *)(param_1 + 0x430);
    while (iVar6 = *piVar2, iVar6 != 0) {
      if ((uint)piVar1[0xb] < *(uint *)(iVar6 + 0x28)) {
        piVar2 = (int *)(iVar6 + 8);
      }
      else {
        if (piVar1[0xb] == *(uint *)(iVar6 + 0x28)) {
                    /* WARNING: Subroutine does not return */
          abort();
        }
        piVar2 = (int *)(iVar6 + 4);
      }
      iVar5 = iVar6;
    }
    piVar1[1] = iVar5;
    piVar1[2] = 0;
    piVar1[3] = 0;
    *piVar2 = (int)(piVar1 + 1);
    FUN_00014ee0(piVar1 + 1,param_1 + 0x430);
    param_1 = iVar7;
    if (param_2 != 0) {
      iVar5 = *(int *)(param_2 + 0x20);
      piVar1[7] = iVar5;
      if (iVar5 != 0) {
        *(int **)(iVar5 + 4) = piVar1 + 7;
      }
      *(int *)(param_2 + 0x20) = (int)(piVar1 + 7);
      piVar1[8] = (int)(param_2 + 0x20);
    }
  }
LAB_0001217e:
  return CONCAT44(param_1,piVar1);
}


/* ==== FUN_00012190 @ 00012190 size=34 ==== */

int FUN_00012190(int param_1,int *param_2)

{
  int iVar1;
  
  if (*param_2 == param_1 + 0x450) {
    iVar1 = (*(int *)(param_1 + 0x444) + *(int *)(param_1 + 0x468)) - (int)(param_2 + 10);
  }
  else {
    iVar1 = *param_2 - (int)(param_2 + 10);
  }
  return iVar1;
}


/* ==== FUN_000121b2 @ 000121b2 size=92 ==== */

void FUN_000121b2(int param_1,int param_2)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  int *piVar5;
  
  if ((int)((uint)*(byte *)(param_2 + 0x14) << 0x1f) < 0) {
    piVar5 = (int *)(param_1 + 0x458);
    uVar1 = FUN_00012190(param_1,param_2);
    iVar3 = 0;
    while( true ) {
      iVar4 = *piVar5;
      if (iVar4 == 0) {
        *(int *)(param_2 + 8) = iVar3;
        *(undefined4 *)(param_2 + 0xc) = 0;
        *(undefined4 *)(param_2 + 0x10) = 0;
        *piVar5 = param_2 + 8;
        FUN_00014ee0(param_2 + 8,param_1 + 0x458);
        return;
      }
      if (-1 < (int)((uint)*(byte *)(iVar4 + 0xc) << 0x1f)) break;
      uVar2 = FUN_00012190(param_1,iVar4 + -8);
      iVar3 = iVar4;
      if (uVar1 < uVar2) {
        piVar5 = (int *)(iVar4 + 8);
      }
      else {
        piVar5 = (int *)(iVar4 + 4);
      }
    }
  }
                    /* WARNING: Subroutine does not return */
  abort();
}


/* ==== FUN_0001220e @ 0001220e size=188 ==== */

void FUN_0001220e(int param_1,int *param_2)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  int *piVar4;
  
  uVar1 = FUN_00012190();
  if (((((int)((uint)*(byte *)(param_2 + 5) << 0x1f) < 0) ||
       (uVar2 = (param_2[9] + 3U & 0xfffffffc) + (param_2[8] + 3U & 0xfffffffc), uVar1 < uVar2)) ||
      (param_2[6] != 0)) ||
     ((param_2 < *(int **)(param_1 + 0x444) ||
      ((int *)((int)*(int **)(param_1 + 0x444) + *(int *)(param_1 + 0x468)) < param_2)))) {
                    /* WARNING: Subroutine does not return */
    abort();
  }
  if ((*(byte *)(param_2 + 5) & 4) != 0) {
    *(uint *)(param_1 + 0x460) = *(int *)(param_1 + 0x460) + 0x28 + uVar2;
  }
  FUN_00014f96(param_2 + 2,param_1 + 0x45c);
  iVar3 = *param_2;
  *(byte *)(param_2 + 5) = *(byte *)(param_2 + 5) | 1;
  if ((iVar3 != param_1 + 0x450) && ((int)((uint)*(byte *)(iVar3 + 0x14) << 0x1f) < 0)) {
    FUN_00014f96(iVar3 + 8,param_1 + 0x458);
    FUN_00011c10(param_1,iVar3);
  }
  if (*(int **)(param_1 + 0x450) != param_2) {
    piVar4 = (int *)param_2[1];
    if ((int)((uint)*(byte *)(piVar4 + 5) << 0x1f) < 0) {
      FUN_00011c10(param_1,param_2);
      FUN_00014f96(piVar4 + 2,param_1 + 0x458);
      param_2 = piVar4;
    }
  }
  FUN_000121b2(param_1,param_2);
  return;
}


/* ==== FUN_000122ca @ 000122ca size=102 ==== */

undefined4
FUN_000122ca(undefined4 param_1,undefined4 param_2,uint param_3,uint param_4,uint param_5)

{
  int iVar1;
  
  if (param_5 < param_3 || param_3 < param_4) {
    iVar1 = DAT_00012330 + 0x122f8;
  }
  else {
    if (param_3 + 4 <= param_5 && param_4 <= param_3 + 4) {
      return 0;
    }
    iVar1 = DAT_00012334 + 0x12320;
  }
  slog2f(0,0,2,iVar1,param_1,param_2,param_3,param_4,param_5);
  return 1;
}


/* ==== FUN_00012338 @ 00012338 size=188 ==== */

undefined4 FUN_00012338(undefined4 *param_1,int param_2,int param_3,int param_4)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  int iVar3;
  undefined4 *puVar4;
  
  if (param_2 == 0) {
    if (param_3 == 0) {
      param_1[10] = param_1[10] + 1;
    }
    if ((*(byte *)(param_1 + 0xe) & 4) == 0) {
      puVar4 = (undefined4 *)param_1[1];
      if (puVar4 != param_1 + 1) {
        return 0;
      }
      if (param_4 != 0) {
        puVar1 = *(undefined4 **)(param_4 + 4);
        *(undefined4 **)(param_4 + 4) = puVar4;
        param_1[1] = param_4;
        param_1[2] = puVar1;
        *puVar1 = puVar4;
        return 0;
      }
      uVar2 = *param_1;
      iVar3 = DAT_000123fc + 0x123dc;
LAB_000123da:
      slog2f(0,0,2,iVar3,uVar2,param_2);
      return 0xffffffea;
    }
  }
  else {
    if (param_3 == 0) {
      param_1[0xb] = param_1[0xb] + 1;
    }
    else {
      if (((param_4 == 0) && (param_1[9] == 0)) &&
         ((param_1 != *(undefined4 **)(DAT_000123f4 + 0x12428) ||
          (-1 < (int)((uint)*(byte *)(param_1 + 0xe) << 0x1f))))) {
        uVar2 = *param_1;
        iVar3 = DAT_000123f8 + 0x1236e;
        goto LAB_000123da;
      }
      param_1[9] = param_1[9] + 1;
    }
    if (param_4 == 0 || (*(byte *)(param_1 + 0xe) & 1) != 0) {
      return 0;
    }
    puVar1 = param_1 + 1;
    FUN_00011aac(puVar1);
    puVar4 = *(undefined4 **)(param_4 + 4);
    *(undefined4 **)(param_4 + 4) = puVar1;
    param_1[1] = param_4;
    param_1[2] = puVar4;
    *puVar4 = puVar1;
  }
  return 0;
}


/* ==== FUN_00012400 @ 00012400 size=58 ==== */

int FUN_00012400(int param_1,int param_2,undefined4 param_3)

{
  int iVar1;
  
  if (param_2 == 0) {
    if ((*(int *)(param_1 + 0x34) != 0) ||
       (iVar1 = FUN_00012338(*(undefined4 *)(param_1 + 0x28),0,1,param_3), iVar1 == 0)) {
      iVar1 = 0;
      *(int *)(param_1 + 0x34) = *(int *)(param_1 + 0x34) + 1;
    }
  }
  else if ((*(int *)(param_1 + 0x30) != 0) ||
          (iVar1 = FUN_00012338(*(undefined4 *)(param_1 + 0x28),1,1,param_3), iVar1 == 0)) {
    *(int *)(param_1 + 0x30) = *(int *)(param_1 + 0x30) + 1;
    return 0;
  }
  return iVar1;
}


/* ==== FUN_0001243a @ 0001243a size=172 ==== */

undefined4 FUN_0001243a(void *param_1,int param_2,int param_3)

{
  int *piVar1;
  int *piVar2;
  int iVar3;
  
  if (param_2 == 0) {
    if (param_3 == 0) {
      *(int *)((int)param_1 + 0x28) = *(int *)((int)param_1 + 0x28) + -1;
    }
    if (*(int *)((int)param_1 + 0x28) != 0) {
      return 0;
    }
    iVar3 = *(int *)((int)param_1 + 0x20);
  }
  else {
    if (param_3 == 0) {
      *(int *)((int)param_1 + 0x2c) = *(int *)((int)param_1 + 0x2c) + -1;
    }
    else {
      *(int *)((int)param_1 + 0x24) = *(int *)((int)param_1 + 0x24) + -1;
    }
    if (*(int *)((int)param_1 + 0x2c) != 0) {
      return 0;
    }
    iVar3 = *(int *)((int)param_1 + 0x24);
  }
  if (iVar3 == 0) {
    iVar3 = *(int *)((int)param_1 + 0x1c);
    if ((iVar3 == 0) || ((*(byte *)((int)param_1 + 0x38) & 5) == 0)) {
      if ((*(int *)((int)param_1 + 0x20) == 0) &&
         ((*(int *)((int)param_1 + 0x2c) == 0 && (*(int *)((int)param_1 + 0x28) == 0)))) {
        FUN_00011aac((int)param_1 + 4);
        if (*(int *)((int)param_1 + 0x1c) == 0) {
          FUN_00011aba((int)param_1 + 0x10);
        }
        else {
          FUN_00014f96((int)param_1 + 0x10,*(int *)((int)param_1 + 0x1c) + 0x42c);
        }
        free(param_1);
        *(int *)(DAT_000124e8 + 0x1258e) = *(int *)(DAT_000124e8 + 0x1258e) + 1;
      }
    }
    else {
      piVar2 = *(int **)((int)param_1 + 4);
      if (piVar2 == (int *)((int)param_1 + 4)) {
        piVar1 = *(int **)(iVar3 + 0x474);
        *(int **)(iVar3 + 0x474) = piVar2;
        *(int *)((int)param_1 + 4) = iVar3 + 0x470;
        *(int **)((int)param_1 + 8) = piVar1;
        *piVar1 = (int)piVar2;
        pthread_cond_signal((pthread_cond_t *)(*(int *)((int)param_1 + 0x1c) + 0x478));
      }
    }
  }
  return 0;
}


/* ==== FUN_000124ec @ 000124ec size=114 ==== */

void FUN_000124ec(void *param_1)

{
  FUN_00014f96((int)param_1 + 4,*(int *)((int)param_1 + 0x24) + 0x430);
  FUN_00014f96((int)param_1 + 0x10,*(int *)((int)param_1 + 0x24) + 0x434);
  if (*(int *)((int)param_1 + 0x30) != 0) {
    FUN_0001243a(*(undefined4 *)((int)param_1 + 0x28),1,1);
  }
  FUN_00011aba((int)param_1 + 0x1c);
  FUN_0001243a(*(undefined4 *)((int)param_1 + 0x28),0,1);
  if (*(int *)((int)param_1 + 0x38) != 0) {
    FUN_00011a90();
    free(*(void **)((int)param_1 + 0x38));
    *(int *)(DAT_00012560 + 0x125fc) = *(int *)(DAT_00012560 + 0x125fc) + 1;
  }
  free(param_1);
  *(int *)((int)&DAT_0001260c + DAT_00012564) = *(int *)((int)&DAT_0001260c + DAT_00012564) + 1;
  return;
}


/* ==== FUN_00012568 @ 00012568 size=160 ==== */

int FUN_00012568(undefined4 *param_1,int param_2)

{
  int iVar1;
  
  if (param_2 == 0) {
    if (param_1[0xd] != 0) {
      param_1[0xd] = param_1[0xd] + -1;
      goto LAB_000125ea;
    }
    slog2f(0,0,2,DAT_00012610 + 0x125d2,*(undefined4 *)(param_1[9] + 0x438),*param_1,param_1[0xb],
           param_1[0xc],0);
    iVar1 = DAT_00012614 + 0x125da;
  }
  else {
    if (param_1[0xc] != 0) {
      iVar1 = param_1[0xc] + -1;
      param_1[0xc] = iVar1;
      if ((iVar1 == 0) && (iVar1 = FUN_0001243a(param_1[10],param_2,1), iVar1 != 0)) {
        return iVar1;
      }
LAB_000125ea:
      if (param_1[0xc] != 0) {
        return 0;
      }
      if (param_1[0xd] == 0) {
        FUN_000124ec(param_1);
        return 0;
      }
      return 0;
    }
    slog2f(0,0,2,DAT_00012608 + 0x12594,*(undefined4 *)(param_1[9] + 0x438),*param_1,param_1[0xb],0,
           param_1[0xd]);
    iVar1 = DAT_0001260c + 0x1259c;
  }
  if (*(int *)(iVar1 + 0xd4) != 0) {
    *(undefined4 *)(iVar1 + 0xd4) = 2;
  }
  return -0x16;
}


/* ==== FUN_00012618 @ 00012618 size=274 ==== */

void FUN_00012618(undefined4 param_1,int param_2,uint *param_3)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  uint *puVar7;
  uint *puVar8;
  
  uVar6 = *(uint *)(param_2 + 0x14) >> 3;
  if (*(int *)(param_2 + 0x1c) != 0) {
    FUN_0001243a(*(int *)(param_2 + 0x1c),1,0);
  }
  uVar1 = DAT_0001272c;
  puVar7 = (uint *)(param_2 + (*(int *)(param_2 + 0x20) + 3U & 0xfffffffc) + 0x28);
  if (param_3 == (uint *)0x0) {
    param_3 = (uint *)((int)puVar7 + *(int *)(param_2 + 0x24));
  }
  iVar4 = DAT_0001273c + 0x1264e;
LAB_00012720:
  do {
    while( true ) {
      if (param_3 <= puVar7) {
        return;
      }
      uVar2 = *(uint *)(param_2 + 0x20);
      puVar8 = puVar7 + 1;
      uVar5 = *puVar7;
      puVar7 = puVar8;
      if (((uVar5 <= uVar2 - 0x10) && (0xf < uVar2)) && ((uVar5 & 3) == 0)) break;
      slog2f(0,0,2,iVar4,uVar6,uVar5,uVar2);
    }
    uVar2 = *(uint *)(param_2 + uVar5 + 0x28);
    iVar3 = param_2 + uVar5 + 0x28;
    if (uVar2 != uVar1) {
      if (uVar2 < uVar1) break;
      if (uVar2 != DAT_00012738) {
        if (uVar2 == DAT_00012738 + 0x60000) goto LAB_000126e0;
        goto LAB_0001270e;
      }
      goto LAB_000126ae;
    }
LAB_000126e0:
    uVar5 = *(uint *)(iVar3 + 8);
    iVar3 = FUN_00011af8(param_1,uVar5);
    if (iVar3 == 0) {
      iVar3 = DAT_00012744 + 0x126fc;
      goto LAB_0001271c;
    }
    FUN_00012568(iVar3,uVar2 == DAT_0001272c);
  } while( true );
  if (uVar2 != DAT_00012730) {
    if (uVar2 == DAT_00012734) {
LAB_000126ae:
      uVar5 = *(uint *)(iVar3 + 8);
      iVar3 = FUN_00011ad8(param_1,uVar5);
      if (iVar3 != 0) {
        FUN_0001243a(iVar3,uVar2 == DAT_00012734,0);
        goto LAB_00012720;
      }
      iVar3 = DAT_00012740 + 0x126ca;
    }
    else {
LAB_0001270e:
      iVar3 = DAT_00012748 + 0x1271e;
      uVar5 = uVar2;
    }
LAB_0001271c:
    slog2f(0,0,2,iVar3,uVar6,uVar5);
  }
  goto LAB_00012720;
}


/* ==== FUN_0001274c @ 0001274c size=6 ==== */

void FUN_0001274c(undefined4 param_1)

{
  HintPreloadData(param_1);
  return;
}


/* ==== FUN_00012752 @ 00012752 size=648 ==== */

void FUN_00012752(int param_1)

{
  int iVar1;
  int *piVar2;
  pthread_mutex_t *__mutex;
  undefined4 *puVar3;
  int iVar4;
  int iVar5;
  undefined4 *puVar6;
  void *__ptr;
  int iVar7;
  int iVar8;
  int iVar9;
  
  pthread_mutex_lock((pthread_mutex_t *)(DAT_000129dc + 0x12768));
  FUN_00011aba(param_1 + 0x420);
  if ((*(int *)(DAT_000129e0 + 0x1284a) != 0) &&
     (*(int *)(*(int *)(DAT_000129e0 + 0x1284a) + 0x1c) == param_1)) {
    *(undefined4 *)(DAT_000129e0 + 0x1284a) = 0;
  }
  iVar7 = DAT_000129ec;
  iVar8 = DAT_000129e4 + 0x12836;
  iVar9 = DAT_000129e8 + 0x12838;
  iVar5 = DAT_000129f0 + 0x1283c;
  do {
    iVar1 = FUN_00015182(param_1 + 0x428);
    iVar4 = DAT_000129fc;
    if (iVar1 == 0) {
      iVar7 = DAT_000129fc + 0x129d4;
      do {
        while( true ) {
          piVar2 = (int *)FUN_00015182(param_1 + 0x42c);
          if (piVar2 == (int *)0x0) {
            while (iVar5 = FUN_00015182(param_1 + 0x430), iVar7 = DAT_00012a00, iVar5 != 0) {
              FUN_000124ec(iVar5 + -4);
            }
            FUN_00011da0(param_1 + 0x470);
            FUN_00011da0(param_1 + 0x54c);
            while (iVar5 = FUN_00015182(param_1 + 0x45c), iVar5 != 0) {
              puVar6 = *(undefined4 **)(iVar5 + 0x10);
              if (puVar6 != (undefined4 *)0x0) {
                puVar6[10] = 0;
                *(undefined4 *)(iVar5 + 0x10) = 0;
                slog2f(0,0,2,iVar7 + 0x12940,*(undefined4 *)(param_1 + 0x438),*puVar6);
              }
              FUN_0001220e(param_1,iVar5 + -8);
            }
            __mutex = (pthread_mutex_t *)(DAT_00012a08 + 0x1298a);
            *(int *)(DAT_00012a04 + 0x12a28) = *(int *)(DAT_00012a04 + 0x12a28) + 1;
            pthread_mutex_unlock(__mutex);
            if (*(int *)(param_1 + 0x448) != 0) {
              munmap_peer(*(undefined4 *)(param_1 + 0x438),*(int *)(param_1 + 0x448),
                          *(undefined4 *)(param_1 + 0x468));
            }
            munmap(*(void **)(param_1 + 0x444),*(size_t *)(param_1 + 0x468));
            *(undefined4 *)(param_1 + 0x444) = 0;
            if (*(int *)(*(int *)(param_1 + 0x440) + 0x38) != 0) {
              iofunc_client_info_ext_free(*(int *)(param_1 + 0x440) + 0x38);
            }
            free(*(void **)(param_1 + 0x440));
            pthread_cond_destroy((pthread_cond_t *)(param_1 + 0x478));
            (*(code *)PTR_free_00018108)(param_1);
            return;
          }
          FUN_00014f96(piVar2,param_1 + 0x42c);
          FUN_00011aac(piVar2 + -3);
          FUN_00011da0(piVar2 + 0xb);
          if (piVar2[4] != 0) break;
          free(piVar2 + -4);
          *(int *)(DAT_000129f4 + 0x1292e) = *(int *)(DAT_000129f4 + 0x1292e) + 1;
        }
        piVar2[3] = 0;
        piVar2[7] = 0;
        piVar2[6] = 0;
        iVar5 = *(int *)(DAT_000129f8 + 0x1296e);
        *piVar2 = iVar5;
        if (iVar5 != 0) {
          *(int **)(iVar5 + 4) = piVar2;
        }
        *(int **)(iVar4 + 0x129d4) = piVar2;
        piVar2[1] = iVar7;
        for (puVar6 = (undefined4 *)piVar2[4]; puVar6 != (undefined4 *)0x0;
            puVar6 = (undefined4 *)*puVar6) {
          FUN_0001274c(*puVar6);
          piVar2 = (int *)puVar6[7];
          if (piVar2 != (int *)0x0) {
            if ((int *)*piVar2 != piVar2) goto LAB_000128d6;
            ((int *)*piVar2)[2] = 4;
            iVar5 = puVar6[2];
            piVar2 = (int *)puVar6[7];
            puVar3 = *(undefined4 **)(iVar5 + 0x474);
            *(int **)(iVar5 + 0x474) = piVar2;
            *piVar2 = iVar5 + 0x470;
            piVar2[1] = (int)puVar3;
            *puVar3 = piVar2;
            pthread_cond_signal((pthread_cond_t *)(puVar6[2] + 0x478));
          }
        }
      } while( true );
    }
    FUN_00014f96(iVar1,param_1 + 0x428);
    puVar3 = *(undefined4 **)(iVar1 + 0x1c);
    __ptr = (void *)(iVar1 + -0xc);
    puVar6 = puVar3;
    if ((puVar3 != (undefined4 *)0x0) && ((void *)puVar3[7] != __ptr)) {
      puVar6 = (undefined4 *)0x0;
    }
    while (puVar3 != (undefined4 *)0x0) {
      if ((void *)puVar3[7] == __ptr) {
        iVar4 = iVar9;
      }
      else {
        iVar4 = iVar8;
      }
      slog2f(0,0,5,iVar5,*(undefined4 *)(param_1 + 0x438),*(undefined4 *)(iVar1 + 0xc),*puVar3,iVar4
            );
      if ((void *)puVar3[7] == __ptr) {
        puVar3[6] = 0;
        puVar3[7] = 0;
        if (puVar3[10] != 0) {
          *(undefined4 *)(puVar3[10] + 0x18) = 0;
          puVar3[10] = 0;
        }
        puVar3 = (undefined4 *)puVar3[8];
      }
      else {
        if ((void *)puVar3[4] != __ptr) {
LAB_000128d6:
                    /* WARNING: Subroutine does not return */
          abort();
        }
        puVar3[4] = 0;
        puVar3 = (undefined4 *)puVar3[5];
      }
    }
    if (puVar6 != (undefined4 *)0x0) {
      FUN_00011ce0(puVar6,0x7205);
    }
    FUN_00011da0(iVar1 + 0x20);
    pthread_cond_destroy((pthread_cond_t *)(iVar1 + 0x30));
    free(__ptr);
    *(int *)(iVar7 + 0x128ea) = *(int *)(iVar7 + 0x128ea) + 1;
  } while( true );
}


/* ==== FUN_00012a0c @ 00012a0c size=5024 ==== */

void FUN_00012a0c(int param_1,int param_2,int param_3,int param_4,int *param_5)

{
  byte bVar1;
  int iVar2;
  uint *puVar3;
  undefined4 *puVar4;
  int iVar5;
  char *pcVar6;
  int *piVar7;
  void *pvVar8;
  undefined4 uVar9;
  uint *puVar10;
  uint uVar11;
  int *piVar12;
  byte bVar13;
  int *piVar14;
  int *piVar15;
  undefined4 *puVar16;
  int iVar17;
  int iVar18;
  int iVar19;
  uint *puVar20;
  int iVar21;
  uint uVar22;
  undefined *puVar23;
  int iVar24;
  int *piVar25;
  undefined4 uVar26;
  undefined4 *puVar27;
  pthread_mutex_t *__mutex;
  int *piVar28;
  int iVar29;
  uint uVar30;
  uint uVar31;
  int iVar32;
  int iVar33;
  int iVar34;
  int *piVar35;
  uint *__src;
  int iVar36;
  bool bVar37;
  uint local_c0;
  int local_b4;
  uint *local_b0;
  int *local_ac;
  uint *local_98;
  int *local_94;
  pthread_cond_t *local_90;
  int local_58 [2];
  int local_50;
  uint local_4c;
  uint local_40;
  uint local_3c;
  undefined4 local_38;
  undefined4 local_34;
  int local_2c;
  
  iVar24 = DAT_00012d88;
  iVar32 = DAT_00012d78 + 0x12a24;
  piVar14 = *(int **)(iVar32 + DAT_00012d7c);
  local_2c = *piVar14;
  puVar10 = (uint *)(param_3 + *param_5);
  puVar20 = (uint *)(param_3 + param_4);
  iVar33 = DAT_00012d80 + 0x12a42;
  iVar21 = DAT_00012d84 + 0x12a5a;
  iVar34 = DAT_00012d88 + 0x12b30;
  puVar3 = puVar10;
  do {
    if ((puVar20 <= puVar3) || (*(int *)(param_2 + 0x34) != 0x7201)) {
      uVar9 = 0;
LAB_00013f6a:
      if (local_2c != *piVar14) {
                    /* WARNING: Subroutine does not return */
        __stack_chk_fail(uVar9);
      }
      return;
    }
    iVar2 = FUN_000122ca(iVar21,1999,puVar3,puVar10,puVar20);
    if (iVar2 != 0) {
LAB_00013f62:
      uVar9 = 0xfffffff2;
      goto LAB_00013f6a;
    }
    uVar30 = *puVar3;
    __src = puVar3 + 1;
    uVar22 = uVar30 & 0xff;
    if (uVar22 < 0x11) {
      *(int *)(iVar33 + (uVar22 + 0x12) * 4) = *(int *)(iVar33 + (uVar22 + 0x12) * 4) + 1;
      iVar2 = param_2 + (uVar22 + 0x22) * 4;
      *(int *)(param_1 + (uVar22 + 0x132) * 4) = *(int *)(param_1 + (uVar22 + 0x132) * 4) + 1;
      *(int *)(iVar2 + 4) = *(int *)(iVar2 + 4) + 1;
    }
    uVar22 = DAT_00012d8c;
    if (uVar30 == DAT_00012d58) {
      iVar2 = FUN_000122ca(DAT_00013f90 + 0x13e96,0x90e,__src,puVar10,puVar20);
      if (iVar2 == 0) {
        uVar22 = *__src;
        __src = puVar3 + 2;
        for (piVar15 = *(int **)(param_1 + 0x54c); FUN_0001274c(*piVar15),
            piVar15 != (int *)(param_1 + 0x54c); piVar15 = (int *)*piVar15) {
          if (piVar15[3] == uVar22) {
            FUN_00011aac(piVar15);
            if (piVar15[2] != 5) goto LAB_00013f44;
            piVar15[2] = 6;
            if ((*(uint *)(param_2 + 0x24) & 3) != 0) {
              puVar16 = *(undefined4 **)(param_2 + 0x30);
              *(int **)(param_2 + 0x30) = piVar15;
              *piVar15 = param_2 + 0x2c;
              piVar15[1] = (int)puVar16;
              *puVar16 = piVar15;
              goto LAB_00013f44;
            }
            puVar16 = *(undefined4 **)(param_1 + 0x474);
            *(int **)(param_1 + 0x474) = piVar15;
            *piVar15 = param_1 + 0x470;
            piVar15[1] = (int)puVar16;
            *puVar16 = piVar15;
            goto LAB_00013f1a;
          }
        }
        slog2f(0,0,2,DAT_00013f94 + 0x13ede,*(undefined4 *)(param_1 + 0x438),
               *(undefined4 *)(param_2 + 0x18),uVar22);
        puVar23 = (undefined *)(DAT_00013f98 + 0x13ee6);
        goto LAB_00013ee4;
      }
      goto LAB_00013f62;
    }
    if (uVar30 < DAT_00012d58) {
      if (uVar30 != DAT_00012d58 - 0xe) {
        if (uVar30 < DAT_00012d58 - 0xe) {
          if (uVar30 == 0x630c) {
            if ((int)(*(uint *)(param_2 + 0x24) << 0x1f) < 0) {
              *(uint *)(param_2 + 0x24) = *(uint *)(param_2 + 0x24) | 8;
              slog2f(0,0,2,DAT_00013de8 + 0x13bf0,*(undefined4 *)(param_1 + 0x438),
                     *(undefined4 *)(param_2 + 0x18));
              if (*(int *)(DAT_00013dec + 0x13ccc) != 0) {
                *(undefined4 *)(DAT_00013dec + 0x13ccc) = 2;
              }
            }
            uVar22 = *(uint *)(param_2 + 0x24) | 2;
          }
          else if (uVar30 == 0x630d) {
            uVar22 = *(uint *)(param_2 + 0x24) | 4;
          }
          else {
            if (uVar30 != 0x630b) goto LAB_00013f24;
            uVar22 = *(uint *)(param_2 + 0x24);
            if ((int)(uVar22 << 0x1e) < 0) {
              *(uint *)(param_2 + 0x24) = uVar22 | 8;
              slog2f(0,0,2,DAT_00013dd4 + 0x13b6e,*(undefined4 *)(param_1 + 0x438),
                     *(undefined4 *)(param_2 + 0x18));
              iVar2 = DAT_00013dd8 + 0x13b76;
              if (*(int *)(DAT_00013dd8 + 0x13c4a) != 0) {
LAB_00013bb0:
                *(undefined4 *)(iVar2 + 0xd4) = 2;
              }
            }
            else if (*(int *)(param_1 + 0x558) == 0) {
              *(uint *)(param_2 + 0x24) = uVar22 | 8;
              slog2f(0,0,2,DAT_00013ddc + 0x13b9e,*(undefined4 *)(param_1 + 0x438),
                     *(undefined4 *)(param_2 + 0x18));
              if (*(int *)(DAT_00013de0 + 0x13c7a) != 0) {
                iVar2 = DAT_00013de4 + 0x13bb2;
                goto LAB_00013bb0;
              }
            }
            else {
              *(int *)(param_1 + 0x558) = *(int *)(param_1 + 0x558) + -1;
              *(int *)(param_1 + 0x55c) = *(int *)(param_1 + 0x55c) + 1;
            }
            uVar22 = *(uint *)(param_2 + 0x24) | 1;
          }
          *(uint *)(param_2 + 0x24) = uVar22;
          goto LAB_00013f44;
        }
        if (uVar30 == DAT_00012d5c) {
          iVar2 = FUN_000122ca(DAT_00013060 + 0x12e3a,0x859,__src,puVar10,puVar20);
          if (iVar2 == 0) {
            uVar22 = *__src;
            __src = puVar3 + 2;
            iVar2 = *(int *)(param_1 + 0x45c);
            uVar30 = uVar22 + (-0x28 - *(int *)(param_1 + 0x44c));
            while (iVar2 != 0) {
              bVar1 = *(byte *)(iVar2 + 0xc);
              uVar11 = bVar1 & 1;
              if ((bVar1 & 1) != 0) goto LAB_00013e6a;
              uVar31 = iVar2 - 8;
              if (uVar30 < uVar31) {
                iVar2 = *(int *)(iVar2 + 8);
              }
              else {
                if (uVar30 == uVar31) {
                  if (uVar31 != 0) {
                    uVar30 = bVar1 & 2;
                    if ((bVar1 & 2) == 0) {
                      slog2f(uVar30,uVar30,2,DAT_0001306c + 0x12eb4,*(undefined4 *)(param_1 + 0x438)
                             ,*(undefined4 *)(param_2 + 0x18),uVar22);
                      puVar23 = (undefined *)(DAT_00013070 + 0x12ebc);
                      goto LAB_00013ee4;
                    }
                    if (*(int *)(iVar2 + 0x10) != 0) {
                      *(uint *)(*(int *)(iVar2 + 0x10) + 0x28) = uVar11;
                      *(uint *)(iVar2 + 0x10) = uVar11;
                    }
                    if (((*(byte *)(iVar2 + 0xc) & 4) != 0) &&
                       (piVar15 = *(int **)(iVar2 + 0x14), piVar15 != (int *)0x0)) {
                      if ((*(byte *)(piVar15 + 0xe) & 0x10) == 0) goto LAB_00013e6a;
                      piVar12 = piVar15 + 0xf;
                      piVar25 = (int *)*piVar12;
                      bVar37 = piVar25 != piVar12;
                      if (bVar37) {
                        piVar12 = (int *)*piVar25;
                        piVar15 = (int *)piVar25[1];
                      }
                      else {
                        *(byte *)(piVar15 + 0xe) = *(byte *)(piVar15 + 0xe) & 0xef;
                      }
                      if (bVar37) {
                        piVar12[1] = (int)piVar15;
                        *piVar15 = (int)piVar12;
                        puVar16 = *(undefined4 **)(param_2 + 0x30);
                        *(int **)(param_2 + 0x30) = piVar25;
                        *piVar25 = param_2 + 0x2c;
                        piVar25[1] = (int)puVar16;
                        *puVar16 = piVar25;
                      }
                    }
                    FUN_00012618(param_1,uVar31,0);
                    FUN_0001220e(param_1,uVar31);
                    goto LAB_00013f44;
                  }
                  break;
                }
                iVar2 = *(int *)(iVar2 + 4);
              }
            }
            slog2f(0,0,2,DAT_00013064 + 0x12e8c,*(undefined4 *)(param_1 + 0x438),
                   *(undefined4 *)(param_2 + 0x18),uVar22);
            puVar23 = (undefined *)(DAT_00013068 + 0x12e94);
            goto LAB_00013ee4;
          }
        }
        else {
          if (DAT_00012d5c + 4 < uVar30) goto LAB_00013f24;
          iVar2 = FUN_000122ca(DAT_00012d90 + 0x12b44,0x7e0,__src,puVar10,puVar20);
          if (iVar2 == 0) {
            uVar22 = *__src;
            __src = puVar3 + 2;
            if (((uVar22 == 0) && (*(int *)(DAT_00012d94 + 0x12c30) != 0)) &&
               (uVar30 + DAT_00012d68 < 2)) {
              iVar2 = FUN_00012054(param_1);
              if (iVar2 != 0) {
                if ((*(int *)(iVar2 + 0x2c) != 0) &&
                   (slog2f(0,0,2,DAT_00012da0 + 0x12bae,*(undefined4 *)(param_1 + 0x438),
                           *(undefined4 *)(param_2 + 0x18),*(int *)(iVar2 + 0x2c)),
                   *(int *)(DAT_00012da4 + 0x12c8a) != 0)) {
                  *(undefined4 *)(DAT_00012da4 + 0x12c8a) = 2;
                }
                goto LAB_00012bf0;
              }
              slog2f(0,0,2,DAT_00012d98 + 0x12b88,*(undefined4 *)(param_1 + 0x438),
                     *(undefined4 *)(param_2 + 0x18),0,uVar30);
              puVar23 = (undefined *)(DAT_00012d9c + 0x12b90);
            }
            else {
              iVar2 = FUN_00011af8(param_1,uVar22);
              if (iVar2 != 0) {
LAB_00012bf0:
                if (uVar30 == DAT_00012d6c) {
                  uVar9 = 1;
LAB_00012c12:
                  FUN_00012400(iVar2,uVar9,0);
                }
                else {
                  if (uVar30 == DAT_00012d6c + 1) {
                    uVar9 = 1;
                  }
                  else {
                    uVar9 = 0;
                    if (uVar30 == DAT_00012d6c - 1) goto LAB_00012c12;
                  }
                  FUN_00012568(iVar2,uVar9);
                }
                goto LAB_00013f44;
              }
              slog2f(0,0,2,DAT_00012da8 + 0x12be6,*(undefined4 *)(param_1 + 0x438),
                     *(undefined4 *)(param_2 + 0x18),uVar22);
              puVar23 = (undefined *)(DAT_00012dac + 0x12bee);
            }
LAB_00013ee4:
            if (*(int *)(puVar23 + 0xd4) == 0) goto LAB_00013f44;
LAB_00013cd2:
            *(undefined4 *)(puVar23 + 0xd4) = 2;
            goto LAB_00013f44;
          }
        }
        goto LAB_00013f62;
      }
      iVar24 = DAT_0001305c + 0x12e16;
LAB_00012e14:
      slog2f(0,0,2,iVar24);
LAB_00013f3e:
      uVar9 = 0xffffffea;
      goto LAB_00013f6a;
    }
    if (uVar30 <= DAT_00012d60) {
      if (uVar30 < DAT_00012d8c) {
        uVar22 = DAT_00012d8c - 6;
        if (uVar22 <= uVar30) {
          if (uVar30 <= DAT_00012d60 - 6) {
            iVar36 = DAT_00012db0 + 0x12c46;
            iVar2 = FUN_000122ca(iVar36,0x819,__src,puVar10,puVar20);
            if (iVar2 == 0) {
              uVar11 = *__src;
              iVar2 = FUN_000122ca(iVar36,0x81c,puVar3 + 2,puVar10,puVar20);
              if (iVar2 == 0) {
                puVar16 = (undefined4 *)FUN_00011ad8(param_1,uVar11);
                __src = puVar3 + 3;
                if (puVar16 == (undefined4 *)0x0) {
                  if (uVar30 == uVar22) {
                    iVar2 = DAT_00012db4 + 0x12c8a;
                  }
                  else {
                    iVar2 = DAT_00012db8 + 0x12c90;
                  }
                  slog2f(0,0,2,DAT_00012dbc + 0x12ca4,*(undefined4 *)(param_1 + 0x438),
                         *(undefined4 *)(param_2 + 0x18),iVar2,uVar11);
                  puVar23 = (undefined *)(DAT_00012dc0 + 0x12cac);
                }
                else if (puVar3[2] == puVar16[0xd]) {
                  bVar1 = *(byte *)(puVar16 + 0xe);
                  if (uVar30 == DAT_00012d74) {
                    bVar13 = bVar1 & 0xfd;
                    if ((bVar1 & 2) != 0) goto LAB_00012de4;
                    slog2f(bVar1 & 2,bVar1 & 2,2,DAT_00012dd4 + 0x12d1e,
                           *(undefined4 *)(param_1 + 0x438),*(undefined4 *)(param_2 + 0x18),*puVar16
                          );
                    puVar23 = (undefined *)(DAT_00012dd8 + 0x12d26);
                  }
                  else {
                    bVar13 = bVar1 & 0xf7;
                    if ((bVar1 & 8) != 0) {
LAB_00012de4:
                      *(byte *)(puVar16 + 0xe) = bVar13;
                      FUN_0001243a(puVar16,uVar30 == DAT_00013050,0);
                      goto LAB_00013f44;
                    }
                    slog2f(bVar1 & 8,bVar1 & 8,2,DAT_00012ddc + 0x12d4e,
                           *(undefined4 *)(param_1 + 0x438),*(undefined4 *)(param_2 + 0x18),*puVar16
                          );
                    puVar23 = (undefined *)(DAT_00012de0 + 0x12d56);
                  }
                }
                else {
                  if (uVar30 == DAT_00012d70) {
                    iVar2 = DAT_00012dc4 + 0x12cc6;
                  }
                  else {
                    iVar2 = DAT_00012dc8 + 0x12ccc;
                  }
                  slog2f(0,0,2,DAT_00012dcc + 0x12ce4,*(undefined4 *)(param_1 + 0x438),
                         *(undefined4 *)(param_2 + 0x18),iVar2,uVar11,*puVar16,puVar3[2],
                         puVar16[0xd]);
                  puVar23 = (undefined *)(DAT_00012dd0 + 0x12cec);
                }
                goto LAB_00013ee4;
              }
            }
            goto LAB_00013f62;
          }
          if (uVar30 == DAT_00012d60 - 5) {
            iVar24 = DAT_00013058 + 0x12e0a;
            goto LAB_00012e14;
          }
        }
LAB_00013f24:
        slog2f(0,0,2,DAT_00013f9c + 0x13f3c,*(undefined4 *)(param_1 + 0x438),
               *(undefined4 *)(param_2 + 0x18),uVar30);
        goto LAB_00013f3e;
      }
      iVar36 = DAT_00013df0 + 0x13c36;
      iVar2 = FUN_000122ca(iVar36,0x8b5,__src,puVar10,puVar20);
      if (iVar2 == 0) {
        uVar11 = *__src;
        iVar2 = FUN_000122ca(iVar36,0x8b8,puVar3 + 2,puVar10,puVar20);
        if (iVar2 == 0) {
          uVar31 = puVar3[2];
          __src = puVar3 + 3;
          iVar2 = FUN_00011af8(param_1,uVar11);
          if (iVar2 == 0) {
            if (uVar30 == uVar22) {
              iVar2 = DAT_00013df4 + 0x13c7c;
            }
            else {
              iVar2 = DAT_00013df8 + 0x13c82;
            }
            slog2f(0,0,2,DAT_00013dfc + 0x13c94,*(undefined4 *)(param_1 + 0x438),
                   *(undefined4 *)(param_2 + 0x18),iVar2,uVar11);
            puVar23 = (undefined *)(DAT_00013e00 + 0x13c9e);
            goto LAB_00013ee4;
          }
          piVar15 = *(int **)(iVar2 + 0x38);
          if (uVar30 == uVar22) {
            if (piVar15 == (int *)0x0) {
              pvVar8 = calloc(0x10,1);
              iVar36 = DAT_00013e14;
              if (pvVar8 == (void *)0x0) {
                *(undefined4 *)(param_2 + 0x34) = DAT_00013db8;
                slog2f(0,0,5,DAT_00013e10 + 0x13cfa,*(undefined4 *)(param_1 + 0x438),
                       *(undefined4 *)(param_2 + 0x18));
              }
              else {
                *(void **)pvVar8 = pvVar8;
                *(void **)((int)pvVar8 + 4) = pvVar8;
                *(uint *)((int)pvVar8 + 0xc) = uVar31;
                iVar19 = *(int *)(iVar36 + 0x13da4);
                *(void **)(iVar2 + 0x38) = pvVar8;
                *(int *)(iVar36 + 0x13da4) = iVar19 + 1;
                if (*(int *)(*(int *)(iVar2 + 0x28) + 0x1c) == 0) {
                  *(undefined4 *)((int)pvVar8 + 8) = 4;
                  piVar15 = *(int **)(iVar2 + 0x38);
                  if ((*(uint *)(param_2 + 0x24) & 3) == 0) {
                    puVar16 = *(undefined4 **)(param_1 + 0x474);
                    *(int **)(param_1 + 0x474) = piVar15;
                    *piVar15 = param_1 + 0x470;
                    piVar15[1] = (int)puVar16;
                    *puVar16 = piVar15;
                    goto LAB_00013f1a;
                  }
                  puVar16 = *(undefined4 **)(param_2 + 0x30);
                  *(int **)(param_2 + 0x30) = piVar15;
                  *piVar15 = param_2 + 0x2c;
                  piVar15[1] = (int)puVar16;
                  *puVar16 = piVar15;
                }
              }
            }
            else {
              slog2f(0,0,2,DAT_00013e04 + 0x13cbc,*(undefined4 *)(param_1 + 0x438),
                     *(undefined4 *)(param_2 + 0x18));
              if (*(int *)(DAT_00013e08 + 0x13d98) != 0) {
                puVar23 = (undefined *)(DAT_00013e0c + 0x13cd4);
                goto LAB_00013cd2;
              }
            }
            goto LAB_00013f44;
          }
          if (piVar15 == (int *)0x0) {
            slog2f(0,0,2,DAT_00013e18 + 0x13d68,*(undefined4 *)(param_1 + 0x438),
                   *(undefined4 *)(param_2 + 0x18));
            if (*(int *)(DAT_00013e1c + 0x13e44) == 0) goto LAB_00013f44;
            puVar23 = (undefined *)(DAT_00013e20 + 0x13d80);
            goto LAB_00013cd2;
          }
          if (piVar15[3] != uVar31) {
            slog2f(0,0,2,DAT_00013e24 + 0x13da2,*(undefined4 *)(param_1 + 0x438),
                   *(undefined4 *)(param_2 + 0x18),piVar15[3],uVar31);
            puVar23 = &UNK_00013daa + DAT_00013e28;
            goto LAB_00013ee4;
          }
          *(undefined4 *)(iVar2 + 0x38) = 0;
          if ((int *)*piVar15 == piVar15) {
            piVar15[2] = 6;
            if ((*(uint *)(param_2 + 0x24) & 3) == 0) {
              piVar12 = *(int **)(param_1 + 0x474);
              *(int **)(param_1 + 0x474) = piVar15;
              *piVar15 = param_1 + 0x470;
              piVar15[1] = (int)piVar12;
              *piVar12 = (int)piVar15;
LAB_00013f1a:
              local_90 = (pthread_cond_t *)(param_1 + 0x478);
LAB_00013f1e:
              pthread_cond_signal(local_90);
            }
            else {
              piVar12 = *(int **)(param_2 + 0x30);
              *(int **)(param_2 + 0x30) = piVar15;
              *piVar15 = param_2 + 0x2c;
              piVar15[1] = (int)piVar12;
              *piVar12 = (int)piVar15;
            }
          }
          else {
            if (piVar15[2] != 4) goto LAB_00013e6a;
            piVar15[2] = 5;
          }
          goto LAB_00013f44;
        }
      }
      goto LAB_00013f62;
    }
    if (1 < uVar30 + DAT_00012d64) goto LAB_00013f24;
    iVar2 = FUN_000122ca(DAT_00013074 + 0x12f5e,0x58,__src,puVar10,puVar20);
    if (iVar2 != 0) goto LAB_00013f62;
    memcpy(local_58,__src,0x28);
    __src = puVar3 + 0xb;
    iVar2 = *(int *)(param_1 + 0x440);
    bVar37 = uVar30 == DAT_00013054;
    piVar12 = *(int **)(iVar32 + DAT_00013078);
    iVar19 = *piVar12;
    piVar15 = piVar12 + iVar19 * 10 + 2;
    memset(piVar15,0,0x28);
    uVar30 = local_3c;
    uVar22 = local_40;
    iVar36 = *piVar12;
    *piVar12 = iVar36 + 1;
    if (iVar36 + 1 == 0x20) {
      *(undefined8 *)piVar12 = DAT_00013048;
    }
    uVar11 = local_4c & 1;
    if (bVar37) {
      uVar11 = 2;
    }
    piVar15[1] = uVar11;
    piVar15[2] = *(int *)(param_1 + 0x438);
    iVar36 = *(int *)(param_2 + 0x18);
    piVar15[4] = local_58[0];
    piVar15[3] = iVar36;
    piVar15[8] = local_40;
    piVar15[9] = local_3c;
    if (bVar37) {
      puVar16 = *(undefined4 **)(param_2 + 0x28);
      if (puVar16 == (undefined4 *)0x0) {
        slog2f(0,0,2,DAT_0001307c + 0x12ff4,*(undefined4 *)(param_1 + 0x438),
               *(undefined4 *)(param_2 + 0x18));
        if (*(int *)(DAT_00013080 + 0x130d0) != 0) {
          *(undefined4 *)(DAT_00013080 + 0x130d0) = 2;
        }
      }
      else {
        iVar36 = puVar16[7];
        if (iVar36 != param_2) {
          uVar9 = 0;
          if (puVar16[6] != 0) {
            uVar9 = *(undefined4 *)(puVar16[6] + 0x438);
          }
          uVar26 = 0;
          if (iVar36 != 0) {
            uVar26 = *(undefined4 *)(iVar36 + 0x18);
          }
          slog2f(0,0,2,DAT_00013084 + 0x13040,*(undefined4 *)(param_1 + 0x438),
                 *(undefined4 *)(param_2 + 0x18),*puVar16,uVar9,uVar26);
          iVar2 = (int)&DAT_00013048 + DAT_00013088;
LAB_000130ce:
          if (*(int *)(iVar2 + 0xd4) == 0) {
LAB_00013aa6:
            puVar16 = (undefined4 *)0x0;
            uVar9 = 0x7211;
          }
          else {
            uVar9 = 0x7211;
            *(undefined4 *)(iVar2 + 0xd4) = 2;
            puVar16 = (undefined4 *)0x0;
          }
          goto LAB_00013ab2;
        }
        *(undefined4 *)(param_2 + 0x28) = puVar16[8];
        local_b4 = puVar16[4];
        if (local_b4 == 0) {
          uVar9 = 0x7205;
          goto LAB_00013ab2;
        }
        puVar27 = *(undefined4 **)(local_b4 + 0x28);
        if (puVar27 != puVar16) {
          uVar9 = 0;
          if (puVar27 != (undefined4 *)0x0) {
            uVar9 = *puVar27;
          }
          slog2f(0,0,2,DAT_0001384c + 0x130c6,*(undefined4 *)(param_1 + 0x438),
                 *(undefined4 *)(param_2 + 0x18),uVar9,*puVar16);
          iVar2 = DAT_00013850 + 0x130d0;
          goto LAB_000130ce;
        }
        local_ac = (int *)0x0;
        iVar36 = *(int *)(local_b4 + 8);
LAB_000131b6:
        local_90 = (pthread_cond_t *)(local_b4 + 0x3c);
        piVar15[6] = *(int *)(local_b4 + 0x18);
        local_94 = (int *)(local_b4 + 0x2c);
LAB_000131e0:
        piVar15[5] = *(int *)(iVar36 + 0x438);
        piVar15 = calloc(0x48,1);
        iVar18 = DAT_00013868;
        puVar16 = puVar27;
        if (piVar15 != (int *)0x0) {
          *(int *)(DAT_00013868 + 0x132a2) = *(int *)(DAT_00013868 + 0x132a2) + 1;
          piVar25 = calloc(0xc,1);
          if (piVar25 != (int *)0x0) {
            *(int *)(iVar18 + 0x132a6) = *(int *)(iVar18 + 0x132a6) + 1;
            iVar29 = *(int *)(iVar18 + 0x132ce) + 1;
            *(int *)(iVar18 + 0x132ce) = iVar29;
            *piVar15 = iVar29;
            piVar12[iVar19 * 10 + 2] = iVar29;
            iVar18 = 0;
            if ((!bVar37) && (iVar18 = param_2, (local_4c & 1) != 0)) {
              iVar18 = 0;
            }
            piVar15[4] = iVar18;
            iVar18 = *(int *)(*(int *)(*(int *)(param_1 + 0x440) + 0x38) + 0x14);
            piVar15[6] = iVar36;
            piVar15[7] = local_b4;
            piVar15[0xf] = iVar18;
            piVar15[0xb] = local_50;
            piVar15[0xc] = local_4c;
            uVar11 = (uint)(ushort)(*(short *)(iVar2 + 0x30) - 9);
            if (uVar11 < 0xb) {
              iVar2 = (int)*(char *)(DAT_0001386c + 0x13272 + uVar11);
            }
            else {
              iVar2 = 0;
            }
            piVar15[0xd] = iVar2;
            if (bVar37) {
              local_c0 = 0;
            }
            else {
              local_c0 = local_4c & 1;
            }
            uVar11 = (uVar30 + 3 & 0xfffffffc) + (uVar22 + 3 & 0xfffffffc);
            if (uVar11 < uVar30 || uVar11 < uVar22) {
              slog2f(0,0,2,DAT_00013870 + 0x132d4,*(undefined4 *)(iVar36 + 0x438),uVar22,uVar30);
              piVar35 = (int *)0x0;
              if (*(int *)(DAT_00013874 + 0x133b2) != 0) {
                piVar35 = (int *)0x0;
                *(undefined4 *)(DAT_00013874 + 0x133b2) = 2;
              }
            }
            else if ((local_c0 == 0) ||
                    (piVar35 = (int *)0x0, uVar11 + 0x28 <= *(uint *)(iVar36 + 0x460))) {
              iVar2 = 0;
              iVar18 = *(int *)(iVar36 + 0x458);
              while (iVar18 != 0) {
                if (-1 < (int)((uint)*(byte *)(iVar18 + 0xc) << 0x1f)) goto LAB_00013e6a;
                piVar35 = (int *)(iVar18 + -8);
                local_b0 = (uint *)FUN_00012190(iVar36,piVar35);
                if (uVar11 < local_b0) {
                  iVar29 = *(int *)(iVar18 + 8);
                  iVar2 = iVar18;
                }
                else {
                  if ((uint *)uVar11 == local_b0) goto LAB_000133aa;
                  iVar29 = *(int *)(iVar18 + 4);
                }
                iVar18 = iVar29;
              }
              if (iVar2 == 0) {
                slog2f(0,0,2,DAT_00013878 + 0x1337a,*(undefined4 *)(iVar36 + 0x438),uVar11);
                piVar35 = (int *)0x0;
              }
              else {
                piVar35 = (int *)(iVar2 + -8);
                uVar31 = FUN_00012190(iVar36,piVar35);
                iVar18 = iVar2;
                if (uVar11 + 0x2c < uVar31) {
                  local_b0 = (uint *)(uVar11 + 0x28);
                }
                else {
                  local_b0 = (uint *)uVar11;
                }
LAB_000133aa:
                FUN_00014f96(iVar18,iVar36 + 0x458);
                *(byte *)(piVar35 + 5) = *(byte *)(piVar35 + 5) & 0xfe;
                iVar2 = 0;
                piVar7 = (int *)(iVar36 + 0x45c);
                while (iVar18 = *piVar7, iVar18 != 0) {
                  if ((int)((uint)*(byte *)(iVar18 + 0xc) << 0x1f) < 0) goto LAB_00013e6a;
                  if (piVar35 < (int *)(iVar18 + -8)) {
                    piVar7 = (int *)(iVar18 + 8);
                  }
                  else {
                    if (piVar35 == (int *)(iVar18 + -8)) goto LAB_00013e6a;
                    piVar7 = (int *)(iVar18 + 4);
                  }
                  iVar2 = iVar18;
                }
                piVar35[2] = iVar2;
                piVar35[3] = 0;
                piVar35[4] = 0;
                *piVar7 = (int)(piVar35 + 2);
                FUN_00014ee0(piVar35 + 2,(int *)(iVar36 + 0x45c));
                if (local_b0 != (uint *)uVar11) {
                  iVar18 = *piVar35;
                  iVar2 = (int)piVar35 + uVar11 + 0x28;
                  *(int *)(iVar18 + 4) = iVar2;
                  *(int *)((int)piVar35 + uVar11 + 0x28) = iVar18;
                  *(int **)(iVar2 + 4) = piVar35;
                  *piVar35 = iVar2;
                  *(byte *)(iVar2 + 0x14) = *(byte *)(iVar2 + 0x14) | 1;
                  FUN_000121b2(iVar36);
                }
                piVar35[8] = uVar22;
                piVar35[9] = uVar30;
                *(byte *)(piVar35 + 5) = *(byte *)(piVar35 + 5) & 0xfb | (byte)(local_c0 << 2);
                if (local_c0 != 0) {
                  *(uint *)(iVar36 + 0x460) = (*(int *)(iVar36 + 0x460) + -0x28) - uVar11;
                }
              }
            }
            piVar15[10] = (int)piVar35;
            if (piVar35 != (int *)0x0) {
              *(byte *)(piVar35 + 5) = *(byte *)(piVar35 + 5) & 0xfd;
              *(uint *)(piVar15[10] + 0x14) = *(uint *)(piVar15[10] + 0x14) & 7 | *piVar15 << 3;
              *(int **)(piVar15[10] + 0x18) = piVar15;
              *(int **)(piVar15[10] + 0x1c) = local_ac;
              if (local_ac != (int *)0x0) {
                FUN_00012338(local_ac,1,0,0);
              }
              piVar35 = piVar15 + 0x10;
              piVar15[0x10] = (int)piVar35;
              piVar15[0x11] = (int)piVar35;
              local_b0 = (uint *)(piVar15[10] + (local_40 + 3 & 0xfffffffc) + 0x28);
              uVar22 = resmgr_msgread(*(undefined4 *)(*(int *)(param_1 + 0x440) + 0x3c),
                                      piVar15[10] + 0x28,local_40,local_38);
              local_98 = local_b0;
              if (uVar22 == local_40) {
                uVar22 = resmgr_msgread(*(undefined4 *)(*(int *)(param_1 + 0x440) + 0x3c),local_b0,
                                        local_3c,local_34);
                if (uVar22 == local_3c) {
                  if ((uVar22 & 3) == 0) {
                    puVar3 = (uint *)((int)local_b0 + uVar22);
                    __mutex = (pthread_mutex_t *)(DAT_00013894 + 0x1354a);
LAB_00013960:
                    local_98 = local_b0;
                    if (local_b0 < puVar3) {
                      iVar2 = piVar15[10];
                      uVar22 = *local_b0;
                      local_b0 = local_b0 + 1;
                      if (*(int *)(iVar2 + 0x20) - 0x10U < uVar22) {
                        slog2f(0,0,2,DAT_00013898 + 0x1358a,*(undefined4 *)(param_1 + 0x438),
                               *(undefined4 *)(param_2 + 0x18),uVar22);
                        iVar2 = DAT_0001389c + 0x13592;
                        goto LAB_00013950;
                      }
                      iVar18 = uVar22 + 0x28;
                      uVar22 = *(uint *)(iVar2 + iVar18);
                      iVar29 = iVar2 + iVar18;
                      if (uVar22 == DAT_00013838) {
LAB_0001368e:
                        uVar9 = *(undefined4 *)(iVar29 + 8);
                        iVar5 = FUN_00011af8(param_1,uVar9);
                        uVar30 = DAT_00013840;
                        if (iVar5 == 0) {
                          slog2f(0,0,2,DAT_000138a8 + 0x136be,*(undefined4 *)(param_1 + 0x438),
                                 *(undefined4 *)(param_2 + 0x18),uVar9);
                          iVar2 = DAT_000138ac + 0x136c6;
                          goto LAB_00013950;
                        }
                        if (*(int *)(*(int *)(iVar5 + 0x28) + 0x1c) != iVar36) {
                          iVar5 = FUN_00012054(iVar36);
                          if (iVar5 != 0) {
                            *(undefined4 *)(iVar29 + 8) = *(undefined4 *)(iVar5 + 0x2c);
                            iVar17 = *(int *)(iVar2 + iVar18) - DAT_00013838;
                            iVar2 = 0;
                            goto LAB_00013728;
                          }
                          goto LAB_00013a40;
                        }
                        uVar11 = DAT_00013844;
                        if (uVar22 == DAT_00013838) {
                          uVar11 = DAT_00013840;
                        }
                        *(uint *)(iVar2 + iVar18) = uVar11;
                        *(undefined4 *)(iVar29 + 8) = *(undefined4 *)(*(int *)(iVar5 + 0x28) + 0x30)
                        ;
                        *(undefined4 *)(iVar29 + 0xc) =
                             *(undefined4 *)(*(int *)(iVar5 + 0x28) + 0x34);
                        FUN_00012338(*(undefined4 *)(iVar5 + 0x28),uVar11 == uVar30,0,0);
                      }
                      else {
                        if (uVar22 < DAT_00013838) {
                          if (uVar22 == DAT_0001383c) {
                            if (bVar37) {
                              if ((puVar27[0xc] & 0x10) == 0) {
                                slog2f(0,0,2,DAT_000138b0 + 0x1375e,*(undefined4 *)(param_1 + 0x438)
                                       ,*(undefined4 *)(param_2 + 0x18),*(undefined4 *)(iVar29 + 8))
                                ;
                                iVar2 = DAT_000138b4 + 0x13766;
                                goto LAB_00013950;
                              }
                            }
                            else if ((*(byte *)(local_ac + 0xe) & 0x20) == 0) {
                              slog2f(0,bVar37,2,DAT_000138b8 + 0x1379a,
                                     *(undefined4 *)(param_1 + 0x438),
                                     *(undefined4 *)(param_2 + 0x18),*(undefined4 *)(iVar29 + 8));
                              iVar2 = DAT_000138bc + 0x137a2;
                              goto LAB_00013950;
                            }
                            iVar2 = FUN_00015364(*(undefined4 *)(param_1 + 0x438),
                                                 *(undefined4 *)(iVar29 + 8));
                            if (iVar2 < 0) {
                              piVar35 = (int *)__get_errno_ptr();
                              uVar26 = *(undefined4 *)(param_1 + 0x438);
                              uVar9 = *(undefined4 *)(iVar29 + 8);
                              pcVar6 = strerror(*piVar35);
                              slog2f(0,0,2,DAT_000138c0 + 0x137e2,uVar26,uVar9,pcVar6);
                              goto LAB_00013a40;
                            }
                            piVar7 = calloc(0x1c,1);
                            if (piVar7 == (int *)0x0) {
                              uVar9 = *(undefined4 *)(iVar29 + 8);
                              piVar35 = (int *)__get_errno_ptr();
                              pcVar6 = strerror(*piVar35);
                              slog2f(0,0,2,DAT_000138c4 + 0x13828,uVar9,pcVar6);
                              close(iVar2);
                              goto LAB_00013a40;
                            }
                            pthread_mutex_lock(__mutex);
                            piVar7[2] = iVar2;
                            piVar7[3] = *(int *)(iVar36 + 0x438);
                            piVar7[6] = 7;
                            puVar4 = *(undefined4 **)(iVar24 + 0x12b34);
                            *(int **)(iVar24 + 0x12b34) = piVar7;
                            *piVar7 = iVar34;
                            piVar7[1] = (int)puVar4;
                            *puVar4 = piVar7;
                            piVar28 = (int *)piVar15[0x11];
                            piVar7[4] = (int)piVar35;
                            piVar15[0x11] = (int)(piVar7 + 4);
                            piVar7[5] = (int)piVar28;
                            *piVar28 = (int)(piVar7 + 4);
                            *(int *)(iVar24 + 0x12af8) = *(int *)(iVar24 + 0x12af8) + 1;
                            pthread_mutex_unlock(__mutex);
                            *(int *)(iVar29 + 8) = -iVar2;
                            goto LAB_00013960;
                          }
                          if (uVar22 != DAT_00013840) {
LAB_00013922:
                            slog2f(0,0,2,DAT_00013dbc + 0x13948,*(undefined4 *)(param_1 + 0x438),
                                   *(undefined4 *)(param_2 + 0x18),uVar22);
                            iVar2 = DAT_00013dc0 + 0x13952;
                            goto LAB_00013950;
                          }
                        }
                        else if (uVar22 != DAT_00013844) {
                          if (uVar22 != DAT_00013844 + 0x60000) goto LAB_00013922;
                          goto LAB_0001368e;
                        }
                        uVar9 = *(undefined4 *)(iVar29 + 8);
                        puVar4 = (undefined4 *)FUN_00011ad8(param_1,uVar9);
                        if (puVar4 == (undefined4 *)0x0) {
                          puVar4 = (undefined4 *)_btext(param_1,uVar9,*(undefined4 *)(iVar29 + 0xc))
                          ;
                          if (puVar4 == (undefined4 *)0x0) goto LAB_00013a40;
                          *(ushort *)(puVar4 + 0xe) =
                               *(ushort *)(puVar4 + 0xe) & 0xc03f |
                               (ushort)((*(uint *)(iVar29 + 4) & 0xff) << 6);
                          *(byte *)(puVar4 + 0xe) =
                               *(byte *)(puVar4 + 0xe) & 0xdf |
                               (byte)(((*(uint *)(iVar29 + 4) & 0x1ff) >> 8) << 5);
                        }
                        if (*(int *)(iVar29 + 0xc) != puVar4[0xd]) {
                          slog2f(0,0,2,DAT_000138a0 + 0x13646,*(undefined4 *)(param_1 + 0x438),
                                 *(undefined4 *)(param_2 + 0x18),*(undefined4 *)(iVar29 + 8),*puVar4
                                 ,*(int *)(iVar29 + 0xc),puVar4[0xd]);
                          iVar2 = DAT_000138a4 + 0x1364e;
                          goto LAB_00013950;
                        }
                        iVar5 = FUN_00012054(iVar36);
                        if (iVar5 == 0) goto LAB_00013a40;
                        if (*(uint *)(iVar2 + iVar18) == DAT_00013840) {
                          uVar22 = DAT_00013838;
                        }
                        else {
                          uVar22 = DAT_00013848;
                        }
                        iVar17 = DAT_00013848 + 0xfc000000;
                        *(uint *)(iVar2 + iVar18) = uVar22;
                        iVar17 = uVar22 - iVar17;
                        *(undefined4 *)(iVar29 + 8) = *(undefined4 *)(iVar5 + 0x2c);
                        iVar2 = param_2 + 0x2c;
LAB_00013728:
                        FUN_00012400(iVar5,iVar17 == 0,iVar2);
                      }
                      goto LAB_00013960;
                    }
                    if (bVar37) {
                      if ((*(byte *)(piVar15[10] + 0x14) & 4) != 0) goto LAB_00013e6a;
                      FUN_00011bc4(local_b4,puVar27);
                    }
                    else if (piVar15[0xc] << 0x1f < 0) {
                      if ((local_ac == (int *)0x0) || ((*(byte *)(piVar15[10] + 0x14) & 4) == 0))
                      goto LAB_00013e6a;
                      if ((*(byte *)(local_ac + 0xe) & 0x10) == 0) {
                        *(byte *)(local_ac + 0xe) = *(byte *)(local_ac + 0xe) | 0x10;
                      }
                      else {
                        local_94 = local_ac + 0xf;
                        local_90 = (pthread_cond_t *)0x0;
                      }
                    }
                    else {
                      if ((*(byte *)(piVar15[10] + 0x14) & 4) != 0) goto LAB_00013e6a;
                      *(byte *)(piVar15 + 9) = *(byte *)(piVar15 + 9) | 1;
                      piVar15[5] = *(int *)(param_2 + 0x28);
                      *(int **)(param_2 + 0x28) = piVar15;
                    }
                    piVar15[3] = 1;
                    puVar16 = (undefined4 *)local_94[1];
                    local_94[1] = (int)(piVar15 + 1);
                    piVar15[1] = (int)local_94;
                    piVar15[2] = (int)puVar16;
                    *puVar16 = piVar15 + 1;
                    piVar25[2] = 2;
                    puVar16 = *(undefined4 **)(param_2 + 0x30);
                    *(int **)(param_2 + 0x30) = piVar25;
                    *piVar25 = param_2 + 0x2c;
                    piVar25[1] = (int)puVar16;
                    *puVar16 = piVar25;
                    if (local_90 != (pthread_cond_t *)0x0) {
                      if (local_b4 == 0) goto LAB_00013f1e;
                      pthread_cond_broadcast(local_90);
                    }
                    goto LAB_00013f44;
                  }
                  slog2f(0,0,2,DAT_0001388c + 0x13532,uVar22);
                  iVar2 = DAT_00013890 + 0x1353a;
                }
                else {
                  slog2f(0,0,2,DAT_00013884 + 0x13518,*(undefined4 *)(param_1 + 0x438),
                         *(undefined4 *)(param_2 + 0x18));
                  iVar2 = DAT_00013888 + 0x13520;
                }
              }
              else {
                slog2f(0,0,2,DAT_0001387c + 0x134e4,*(undefined4 *)(param_1 + 0x438),
                       *(undefined4 *)(param_2 + 0x18));
                iVar2 = DAT_00013880 + 0x134ec;
              }
LAB_00013950:
              if (*(int *)(iVar2 + 0xd4) != 0) {
                *(undefined4 *)(iVar2 + 0xd4) = 2;
              }
LAB_00013a40:
              FUN_00011c7c(piVar15);
              FUN_00012618(iVar36,piVar15[10],local_98);
              *(undefined4 *)(piVar15[10] + 0x18) = 0;
              FUN_0001220e(iVar36,piVar15[10]);
            }
            free(piVar25);
            *(int *)(DAT_00013dc4 + 0x13b2e) = *(int *)(DAT_00013dc4 + 0x13b2e) + 1;
          }
          free(piVar15);
          *(int *)(DAT_00013dc8 + 0x13b3e) = *(int *)(DAT_00013dc8 + 0x13b3e) + 1;
        }
      }
LAB_00013aae:
      uVar9 = 0x7211;
    }
    else {
      if (local_58[0] == 0) {
        local_ac = *(int **)(DAT_0001385c + 0x13218);
        if (local_ac != (int *)0x0) goto LAB_0001314a;
        uVar9 = 0x7205;
      }
      else {
        iVar36 = FUN_00011af8(param_1);
        if (iVar36 != 0) {
          local_ac = *(int **)(iVar36 + 0x28);
LAB_0001314a:
          piVar15[7] = *local_ac;
          iVar36 = local_ac[7];
          if (iVar36 != 0) {
            if (((local_4c & 1) == 0) &&
               (puVar16 = *(undefined4 **)(param_2 + 0x28), puVar16 != (undefined4 *)0x0)) {
              if (puVar16[7] != param_2) {
                slog2f(0,0,2,DAT_00013860 + 0x1317e,*puVar16);
                if (*(int *)(DAT_00013864 + 0x1325c) == 0) goto LAB_00013aa6;
                *(undefined4 *)(DAT_00013864 + 0x1325c) = 2;
                puVar16 = (undefined4 *)0x0;
                goto LAB_00013aae;
              }
              local_b4 = 0;
              do {
                iVar18 = puVar16[4];
                if ((iVar18 != 0) && (*(int *)(iVar18 + 8) == iVar36)) {
                  local_b4 = iVar18;
                }
                puVar16 = (undefined4 *)puVar16[5];
              } while (puVar16 != (undefined4 *)0x0);
              puVar27 = (undefined4 *)0x0;
              if (local_b4 != 0) goto LAB_000131b6;
            }
            local_94 = (int *)(iVar36 + 0x470);
            local_90 = (pthread_cond_t *)(iVar36 + 0x478);
            puVar27 = (undefined4 *)0x0;
            local_b4 = 0;
            goto LAB_000131e0;
          }
          uVar9 = 0x7205;
          puVar16 = (undefined4 *)0x0;
          goto LAB_00013ab2;
        }
        slog2f(0,bVar37,2,DAT_00013854 + 0x13116,*(undefined4 *)(param_1 + 0x438),
               *(undefined4 *)(param_2 + 0x18));
        if (*(int *)(DAT_00013858 + 0x131f4) != 0) {
          *(undefined4 *)(DAT_00013858 + 0x131f4) = 2;
        }
        uVar9 = 0x7211;
      }
      puVar16 = (undefined4 *)0x0;
    }
LAB_00013ab2:
    slog2f(0,0,5,DAT_00013dcc + 0x13ad6,*(undefined4 *)(param_1 + 0x438),
           *(undefined4 *)(param_2 + 0x18),uVar9,local_40,local_3c);
    piVar15 = *(int **)(iVar32 + DAT_00013dd0);
    iVar36 = *piVar15;
    memset(piVar15 + iVar36 * 10 + 2,0,0x28);
    iVar2 = *piVar15;
    *piVar15 = iVar2 + 1;
    if (iVar2 + 1 == 0x20) {
      *(undefined8 *)piVar15 = DAT_00013db0;
    }
    iVar2 = piVar12[iVar19 * 10 + 3];
    iVar18 = piVar12[iVar19 * 10 + 4];
    iVar29 = piVar12[iVar19 * 10 + 5];
    piVar15[iVar36 * 10 + 2] = piVar12[iVar19 * 10 + 2];
    piVar15[iVar36 * 10 + 3] = iVar2;
    piVar15[iVar36 * 10 + 4] = iVar18;
    piVar15[iVar36 * 10 + 5] = iVar29;
    iVar2 = piVar12[iVar19 * 10 + 7];
    iVar18 = piVar12[iVar19 * 10 + 8];
    iVar29 = piVar12[iVar19 * 10 + 9];
    piVar15[iVar36 * 10 + 6] = piVar12[iVar19 * 10 + 6];
    piVar15[iVar36 * 10 + 7] = iVar2;
    piVar15[iVar36 * 10 + 8] = iVar18;
    piVar15[iVar36 * 10 + 9] = iVar29;
    iVar2 = piVar12[iVar19 * 10 + 0xb];
    piVar15[iVar36 * 10 + 10] = piVar12[iVar19 * 10 + 10];
    piVar15[iVar36 * 10 + 0xb] = iVar2;
    if (*(int *)(param_2 + 0x34) != 0x7201) {
LAB_00013e6a:
                    /* WARNING: Subroutine does not return */
      abort();
    }
    if (puVar16 == (undefined4 *)0x0) {
      *(undefined4 *)(param_2 + 0x34) = uVar9;
    }
    else {
      *(undefined4 *)(param_2 + 0x34) = 0x7206;
      FUN_00011ce0(puVar16,uVar9);
    }
LAB_00013f44:
    *param_5 = (int)__src - param_3;
    puVar3 = __src;
  } while( true );
}


/* ==== FUN_00013fa0 @ 00013fa0 size=50 ==== */

void FUN_00013fa0(int param_1,int param_2,byte param_3)

{
  uint uVar1;
  
  uVar1 = (uint)param_3;
  if (uVar1 < 0x12) {
    *(int *)(DAT_00013fd4 + 0x13fae + uVar1 * 4) = *(int *)(DAT_00013fd4 + 0x13fae + uVar1 * 4) + 1;
    param_2 = param_2 + (uVar1 + 0x10) * 4;
    *(int *)(param_1 + (uVar1 + 0x120) * 4) = *(int *)(param_1 + (uVar1 + 0x120) * 4) + 1;
    *(int *)(param_2 + 4) = *(int *)(param_2 + 4) + 1;
  }
  return;
}


/* ==== FUN_00013fd8 @ 00013fd8 size=300 ==== */

void FUN_00013fd8(undefined4 *param_1,undefined2 *param_2,int param_3,int param_4)

{
  __pid_t _Var1;
  int *piVar2;
  char *pcVar3;
  int iVar4;
  int *piVar5;
  undefined4 *puVar6;
  undefined1 auStack_5c [16];
  undefined4 local_4c;
  undefined4 local_48;
  undefined2 *local_2c;
  undefined4 local_28;
  int local_24;
  
  iVar4 = DAT_00014110;
  piVar5 = *(int **)(DAT_00014104 + 0x13fee + DAT_00014108);
  local_24 = *piVar5;
  pthread_mutex_lock((pthread_mutex_t *)(DAT_0001410c + 0x13ff8));
  puVar6 = *(undefined4 **)(iVar4 + 0x140da);
  do {
    FUN_0001274c(*puVar6);
    if (puVar6 == (undefined4 *)(iVar4 + 0x140da)) {
      pthread_mutex_unlock((pthread_mutex_t *)(DAT_00014124 + 0x140ec));
      iVar4 = -0x16;
LAB_000140f2:
      if (local_24 != *piVar5) {
                    /* WARNING: Subroutine does not return */
        __stack_chk_fail(iVar4);
      }
      return;
    }
    if (puVar6[2] == param_4) {
      if (puVar6[3] != *(int *)(param_3 + 0x438)) {
        pthread_mutex_unlock((pthread_mutex_t *)(DAT_00014114 + 0x14020));
        slog2f(0,0,2,DAT_00014118 + 0x14040,puVar6[2],*(undefined4 *)(param_3 + 0x438),puVar6[3]);
        iVar4 = -0xd;
        goto LAB_000140f2;
      }
      pthread_mutex_unlock((pthread_mutex_t *)(DAT_0001411c + 0x1404e));
      _Var1 = getpid();
      iVar4 = ConnectServerInfo(_Var1,param_4,auStack_5c);
      if (iVar4 == param_4) {
        memset(param_2,0,0x3c);
        param_2[1] = 0x3c;
        *param_2 = 0x115;
        _Var1 = getpid();
        *(__pid_t *)(param_2 + 6) = _Var1;
        *(int *)(param_2 + 0xe) = param_4;
        *(undefined4 *)(param_2 + 10) = local_4c;
        *(undefined4 *)(param_2 + 0xc) = local_48;
        local_28 = 0x38;
        local_2c = param_2;
        iVar4 = MsgKeyData(*param_1,1,0,param_2 + 0x1c,&local_2c,1);
        if (iVar4 != -1) {
          iVar4 = 0;
          goto LAB_000140f2;
        }
        piVar2 = (int *)__get_errno_ptr(0);
        iVar4 = *piVar2;
      }
      else {
        piVar2 = (int *)__get_errno_ptr();
        pcVar3 = strerror(*piVar2);
        slog2f(0,0,2,DAT_00014120 + 0x1407e,param_4,pcVar3);
        iVar4 = *piVar2;
      }
      iVar4 = -iVar4;
      goto LAB_000140f2;
    }
    puVar6 = (undefined4 *)*puVar6;
  } while( true );
}


/* ==== binder_devctl @ 00014128 size=3132 ==== */

/* WARNING: Restarted to delay deadcode elimination for space: stack */

void binder_devctl(int param_1,int param_2,int param_3)

{
  byte bVar1;
  bool bVar2;
  bool bVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  undefined4 *puVar10;
  __uid_t _Var11;
  undefined4 *puVar12;
  void *pvVar13;
  int iVar14;
  int *piVar15;
  int *piVar16;
  int *piVar17;
  uint uVar18;
  int iVar19;
  undefined4 uVar20;
  undefined4 uVar21;
  int *piVar22;
  int *piVar23;
  int *piVar24;
  int iVar25;
  int *piVar26;
  uint uVar27;
  int *piVar28;
  pthread_mutex_t *ppVar29;
  int iVar30;
  __uid_t _Var31;
  pthread_mutex_t *ppVar32;
  int *piVar33;
  bool bVar34;
  longlong param2;
  int local_130;
  undefined1 auStack_100 [42];
  ushort local_d6;
  uint local_d0;
  int local_cc;
  uint local_c8;
  int local_c4;
  int local_c0;
  undefined4 *local_bc;
  undefined8 local_b8;
  int local_b0;
  int local_ac;
  undefined4 local_a8;
  int local_a4;
  undefined4 local_a0;
  undefined4 local_9c;
  int local_98;
  int local_94;
  char acStack_90 [100];
  int local_2c;
  
  uVar27 = *(uint *)(param_2 + 4);
  piVar24 = *(int **)(DAT_000144b8 + 0x14138 + DAT_000144bc);
  iVar25 = 0xd;
  local_2c = *piVar24;
  iVar7 = isAndroidClient();
  if (iVar7 != 1) goto LAB_00014dbc;
  iVar25 = iofunc_devctl_verify(param_1,param_2,param_3,0x13);
  iVar7 = DAT_000144cc;
  if (iVar25 != 0) {
    slog2f(0,0,2,DAT_000144c0 + 0x1416e,iVar25);
    goto LAB_00014dbc;
  }
  uVar18 = *(uint *)(param_2 + 4);
  if (((int)uVar18 < 0) && (*(int *)(param_1 + 0x50) - 4U < (uVar18 & 0x3fffffff) >> 0x10)) {
    iVar25 = DAT_000144c4 + 0x14194;
  }
  else {
    if ((-1 < (int)(uVar18 << 1)) ||
       ((uVar18 & 0x3fffffff) >> 0x10 <= *(int *)(param_1 + 0x50) - 4U)) {
      *(int *)(*(int *)(param_3 + 0x440) + 0x3c) = param_1;
      *(undefined4 *)(param_3 + 0x438) = *(undefined4 *)(param_1 + 0xc);
      **(undefined4 **)(param_3 + 0x440) = *(undefined4 *)(param_1 + 0xc);
      *(undefined4 *)(*(int *)(param_3 + 0x440) + 4) = *(undefined4 *)(param_1 + 0x10);
      pthread_mutex_lock((pthread_mutex_t *)(iVar7 + 0x141d4));
      iVar25 = FUN_00011b16(param_1,param_3,1);
      if (iVar25 == 0) {
        iVar19 = -0xc;
        iVar7 = 0;
      }
      else {
        iVar19 = *(int *)(param_2 + 4);
        if (iVar19 == DAT_0001449c) {
LAB_00014d66:
          iVar7 = 0;
LAB_00014d68:
          iVar19 = 0;
          *(undefined4 *)(param_2 + 4) = 0;
        }
        else if (iVar19 < DAT_0001449c) {
          if (iVar19 == DAT_000144a0) goto LAB_00014d66;
          if (iVar19 < DAT_000144a0) {
            if (iVar19 == DAT_000144a0 + -1) {
              *(undefined4 *)(param_3 + 0x554) = *(undefined4 *)(param_2 + 0x10);
              goto LAB_00014d66;
            }
          }
          else {
            if (iVar19 == DAT_000144a4) {
              slog2c(0,0,5,DAT_00014e1c + 0x14b06);
              if (*(int *)(DAT_00014e20 + 0x14be6) == 0) {
                _Var31 = *(__uid_t *)(iVar7 + 0x141dc);
                if (_Var31 == 0xffffffff) {
                  _Var31 = geteuid();
                  *(__uid_t *)(iVar7 + 0x141dc) = _Var31;
                }
                else {
                  _Var11 = geteuid();
                  if (_Var31 != _Var11) {
                    _Var31 = geteuid();
                    iVar19 = -1;
                    slog2f(0,0,2,DAT_00014e28 + 0x14b54,_Var31,*(undefined4 *)(iVar7 + 0x141dc));
                    iVar7 = 0;
                    goto LAB_00014e02;
                  }
                }
                iVar7 = _btext(param_3,0,0);
                *(int *)(DAT_00014e2c + 0x14c48) = iVar7;
                if (iVar7 != 0) {
                  *(int *)(iVar7 + 0x28) = *(int *)(iVar7 + 0x28) + 1;
                  *(int *)(iVar7 + 0x2c) = *(int *)(iVar7 + 0x2c) + 1;
                  *(byte *)(iVar7 + 0x38) = *(byte *)(iVar7 + 0x38) | 5;
                  goto LAB_00014d66;
                }
                iVar19 = -0xc;
                slog2f(0,0,2,DAT_00014e30 + 0x14b82);
                iVar7 = 0;
              }
              else {
                iVar7 = 0;
                iVar19 = -0x10;
                slog2f(0,0,2,DAT_00014e24 + 0x14b24);
              }
              goto LAB_00014e02;
            }
            if (iVar19 == DAT_000144a4 + 1) goto LAB_00014d66;
          }
LAB_00014d50:
          iVar14 = iofunc_devctl_default(param_1,param_2,param_3);
          iVar19 = 0;
          iVar7 = 0;
          if (iVar14 != 0) {
            iVar19 = -iVar14;
LAB_00014df8:
            iVar7 = 0;
          }
        }
        else {
          if (iVar19 != DAT_000144a8) {
            if (iVar19 < DAT_000144a8) {
              if (iVar19 != DAT_000144ac) goto LAB_00014d50;
              if ((uVar27 & 0xfffffff) >> 0x10 != 4) goto LAB_00014dfc;
              *(undefined4 *)(param_2 + 0x10) = 7;
              iVar7 = 4;
              goto LAB_00014d68;
            }
            if (iVar19 == DAT_000144b0) {
              iVar7 = 0x3c;
              iVar19 = FUN_00013fd8(param_1,param_2 + 0x10,*(undefined4 *)(iVar25 + 8),
                                    *(undefined4 *)(param_2 + 0x10));
              if (-1 < iVar19) goto LAB_00014d68;
            }
            else {
              if (iVar19 != DAT_000144b4) goto LAB_00014d50;
              ppVar32 = (pthread_mutex_t *)(iVar7 + 0x141e0);
              pthread_mutex_lock(ppVar32);
              if (*(int *)(param_3 + 0x444) == 0) {
                param2 = ClockCycles();
                sprintf(acStack_90,(char *)(DAT_00014e34 + 0x14be4),param2);
                iVar7 = shm_open(acStack_90,0x702,0x180);
                if (iVar7 == -1) {
                  puVar12 = (undefined4 *)__get_errno_ptr();
                  slog2f(0,0,2,DAT_00014e38 + 0x14c10,acStack_90,*puVar12);
                }
                else {
                  shm_unlink(acStack_90);
                  iVar19 = shm_ctl(iVar7,0x401,0,0,*(undefined4 *)(param_2 + 0x114),0);
                  if (iVar19 == -1) {
                    puVar12 = (undefined4 *)__get_errno_ptr();
                    slog2f(0,0,2,DAT_00014e3c + 0x14c4a,*puVar12);
                    close(iVar7);
                    iVar7 = DAT_00014e40 + 0x14c58;
                  }
                  else {
                    pvVar13 = mmap64((void *)0x0,*(size_t *)(param_2 + 0x114),0x300,1,iVar7,0);
                    *(void **)(param_3 + 0x444) = pvVar13;
                    if (pvVar13 != (void *)0xffffffff) {
                      pvVar13 = (void *)mmap_peer(*(undefined4 *)(param_1 + 0xc),0,
                                                  *(undefined4 *)(param_2 + 0x114),0x300,1,iVar7,0,0
                                                 );
                    }
                    *(void **)(param_2 + 0x110) = pvVar13;
                    *(undefined4 *)(param_3 + 0x448) = *(undefined4 *)(param_2 + 0x110);
                    close(iVar7);
                    piVar17 = *(int **)(param_3 + 0x444);
                    if ((piVar17 != (int *)0xffffffff) && (*(int *)(param_2 + 0x110) != -1)) {
                      iVar7 = 0x108;
                      *(undefined4 *)(param_3 + 0x468) = *(undefined4 *)(param_2 + 0x114);
                      iVar19 = *(int *)(param_2 + 0x110);
                      *(int **)(param_3 + 0x454) = piVar17;
                      *(int *)(param_3 + 0x44c) = iVar19 - (int)piVar17;
                      *piVar17 = param_3 + 0x450;
                      piVar17[1] = param_3 + 0x450;
                      *(int **)(param_3 + 0x450) = piVar17;
                      *(byte *)(piVar17 + 5) = *(byte *)(piVar17 + 5) | 1;
                      FUN_000121b2(param_3);
                      ppVar32 = (pthread_mutex_t *)(DAT_00014e4c + 0x14d5a);
                      *(uint *)(param_3 + 0x460) = *(uint *)(param_3 + 0x468) >> 1;
                      pthread_mutex_unlock(ppVar32);
                      goto LAB_00014d68;
                    }
                    puVar12 = (undefined4 *)__get_errno_ptr();
                    slog2f(0,0,2,DAT_00014e44 + 0x14cd0,*puVar12);
                    if (*(int *)(param_2 + 0x110) != -1) {
                      munmap_peer(*(undefined4 *)(param_1 + 0xc),*(int *)(param_2 + 0x110),
                                  *(undefined4 *)(param_2 + 0x114));
                    }
                    if (*(void **)(param_3 + 0x444) != (void *)0xffffffff) {
                      munmap(*(void **)(param_3 + 0x444),*(size_t *)(param_2 + 0x114));
                    }
                    iVar7 = DAT_00014e48 + 0x14cfc;
                  }
                  ppVar32 = (pthread_mutex_t *)(iVar7 + 0x14);
                }
                pthread_mutex_unlock(ppVar32);
                iVar19 = -0xc;
              }
              else {
                iVar19 = -0x10;
                pthread_mutex_unlock(ppVar32);
              }
            }
            goto LAB_00014df8;
          }
          local_d0 = *(uint *)(param_2 + 0x10);
          local_cc = *(int *)(param_2 + 0x14);
          local_c8 = *(uint *)(param_2 + 0x18);
          local_c4 = *(int *)(param_2 + 0x1c);
          local_c0 = *(int *)(param_2 + 0x20);
          local_bc = *(undefined4 **)(param_2 + 0x24);
          if (((((((int)local_d0 < 0) || (local_cc < 0)) || (local_c4 < 0)) || (local_c0 < 0)) ||
              ((local_d0 != 0 &&
               (((*(uint *)(param_1 + 0x50) < local_c8 || (CARRY4(local_d0,local_c8))) ||
                ((*(uint *)(param_1 + 0x50) < local_d0 + local_c8 || ((int)local_d0 < local_cc))))))
              )) || ((local_c4 != 0 && (local_c4 < local_c0)))) {
LAB_00014dfc:
            iVar7 = 0;
            iVar19 = -0x16;
            goto LAB_00014e02;
          }
          local_bc = (undefined4 *)(param_2 + 0x28);
          local_c8 = local_c8 + param_2;
          if (local_d0 == 0) {
            iVar7 = 0;
LAB_00014348:
            puVar12 = local_bc;
            if (0 < local_c4) {
              piVar33 = (int *)(local_c4 + (int)local_bc);
              iVar7 = *(int *)(param_3 + 0x440);
              piVar15 = (int *)(local_c0 + (int)local_bc);
              piVar17 = piVar15;
              if (local_c0 == 0) {
                iVar19 = FUN_000122ca(DAT_000144d4 + 0x143b2,0x95e,piVar15,piVar15,piVar33);
                if (iVar19 == 0) {
                  piVar17 = piVar15 + 1;
                  *puVar12 = 0x720c;
                  goto LAB_00014394;
                }
LAB_00014a1e:
                iVar19 = -0xe;
              }
              else {
LAB_00014394:
                ppVar32 = (pthread_mutex_t *)(DAT_000144d8 + 0x143aa);
                iVar14 = DAT_000144dc + 0x143e2;
LAB_000143ac:
                bVar34 = false;
                if (*(int *)(iVar25 + 0x28) == 0) {
                  bVar34 = *(int *)(iVar25 + 0x2c) == iVar25 + 0x2c;
                }
                if (piVar33 <= piVar17 || *(int *)(iVar25 + 0x34) == 0x7201) {
                  *(uint *)(iVar25 + 0x24) = *(uint *)(iVar25 + 0x24) | 0x10;
                  if (bVar34) {
                    *(int *)(param_3 + 0x560) = *(int *)(param_3 + 0x560) + 1;
                  }
                  iVar19 = DAT_000144e8;
                  iofunc_attr_unlock(DAT_000144e8 + 0x14548);
                  if (bVar34) {
                    if (((*(uint *)(iVar25 + 0x24) & 3) == 0) &&
                       (slog2f(0,0,2,DAT_000144ec + 0x1448a,*(undefined4 *)(param_3 + 0x438),
                               *(undefined4 *)(iVar25 + 0x18),*(uint *)(iVar25 + 0x24)),
                       *(int *)(iVar19 + 0x14534) != 0)) {
                      *(undefined4 *)(iVar19 + 0x14534) = 2;
                    }
                    ppVar29 = (pthread_mutex_t *)(DAT_00014a34 + 0x1452c);
                    do {
                      if ((*(int *)(param_3 + 0x470) != param_3 + 0x470) ||
                         ((*(uint *)(iVar25 + 0x24) & 0x20) != 0)) goto LAB_0001458e;
                      iVar19 = *(int *)(iVar25 + 0x20);
                      if (iVar19 != 0) {
                        if (iVar19 == *(int *)(iVar25 + 0x1c)) {
                          *(undefined4 *)(iVar25 + 0x20) = 0;
                          iVar19 = MsgInfo(iVar19,auStack_100);
                          if ((iVar19 != -1) && ((int)((uint)local_d6 << 0x17) < 0))
                          goto LAB_00014588;
                        }
                        *(undefined4 *)(iVar25 + 0x20) = 0;
                      }
                      iVar19 = pthread_cond_wait((pthread_cond_t *)(param_3 + 0x478),ppVar29);
                    } while (iVar19 == 0);
                  }
                  else {
                    do {
                      if (((*(int *)(iVar25 + 0x2c) != iVar25 + 0x2c) ||
                          (*(int *)(iVar25 + 0x34) != 0x7201)) ||
                         ((*(uint *)(iVar25 + 0x24) & 0x20) != 0)) goto LAB_0001458e;
                      iVar19 = *(int *)(iVar25 + 0x20);
                      if (iVar19 != 0) {
                        if (iVar19 == *(int *)(iVar25 + 0x1c)) {
                          *(undefined4 *)(iVar25 + 0x20) = 0;
                          iVar19 = MsgInfo(iVar19,auStack_100);
                          if ((iVar19 != -1) && ((int)((uint)local_d6 << 0x17) < 0))
                          goto LAB_00014588;
                        }
                        *(undefined4 *)(iVar25 + 0x20) = 0;
                      }
                      iVar19 = pthread_cond_wait((pthread_cond_t *)(iVar25 + 0x3c),ppVar32);
                    } while (iVar19 == 0);
                  }
                  iVar19 = -iVar19;
                  goto LAB_00014590;
                }
                if (*(int *)(iVar25 + 0x38) != 0x7201) {
                  iVar7 = FUN_000122ca(DAT_000144e0 + 83000,0x968,piVar17,piVar15,piVar33);
                  if (iVar7 != 0) goto LAB_00014a1e;
                  piVar28 = piVar17 + 1;
                  *piVar17 = *(int *)(iVar25 + 0x38);
                  if (piVar28 == piVar33) goto LAB_000149ba;
                  *(undefined4 *)(iVar25 + 0x38) = 0x7201;
                  piVar17 = piVar28;
                }
                iVar7 = FUN_000122ca(DAT_000144e4 + 0x14464,0x96f,piVar17,piVar15,piVar33);
                if (iVar7 != 0) goto LAB_00014a1e;
                piVar28 = piVar17 + 1;
                *piVar17 = *(int *)(iVar25 + 0x34);
                *(undefined4 *)(iVar25 + 0x34) = 0x7201;
LAB_000149ba:
                iVar7 = DAT_00014a70;
                local_c0 = (int)piVar28 - (int)puVar12;
                if (*(int *)(param_3 + 0x558) + *(int *)(param_3 + 0x560) == 0) {
                  iVar19 = 0;
                  if ((*(int *)(param_3 + 0x55c) < *(int *)(param_3 + 0x554)) &&
                     (iVar19 = 0, (*(uint *)(iVar25 + 0x24) & 3) != 0)) {
                    *(int *)(param_3 + 0x558) = *(int *)(param_3 + 0x558) + 1;
                    iVar7 = FUN_000122ca(iVar7 + 0x14a2a,0xab4,puVar12,piVar15,piVar33);
                    if (iVar7 != 0) goto LAB_00014a1e;
                    *puVar12 = 0x720d;
                    iVar19 = 0;
                  }
                }
                else {
                  iVar19 = 0;
                }
              }
LAB_00014a7c:
              if (*(int *)(param_3 + 0x470) != param_3 + 0x470) {
                pthread_cond_signal((pthread_cond_t *)(param_3 + 0x478));
              }
              iVar7 = local_c0 + 0x18;
              if (iVar19 < 0) {
                *(uint *)(param_2 + 0x10) = local_d0;
                *(int *)(param_2 + 0x14) = local_cc;
                *(uint *)(param_2 + 0x18) = local_c8;
                *(int *)(param_2 + 0x1c) = local_c4;
                *(int *)(param_2 + 0x20) = local_c0;
                *(undefined4 **)(param_2 + 0x24) = local_bc;
                uVar20 = *(undefined4 *)(param_3 + 0x438);
                uVar21 = *(undefined4 *)(iVar25 + 0x18);
                iVar7 = DAT_00014e18 + 0x14ad4;
                goto LAB_00014ad2;
              }
            }
            *(uint *)(param_2 + 0x10) = local_d0;
            *(int *)(param_2 + 0x14) = local_cc;
            *(uint *)(param_2 + 0x18) = local_c8;
            *(int *)(param_2 + 0x1c) = local_c4;
            *(int *)(param_2 + 0x20) = local_c0;
            *(undefined4 **)(param_2 + 0x24) = local_bc;
            goto LAB_00014d68;
          }
          iVar7 = 0x18;
          iVar19 = FUN_00012a0c(param_3,iVar25,local_c8,local_d0,&local_cc);
          if (-1 < iVar19) goto LAB_00014348;
          local_c0 = 0;
          *(uint *)(param_2 + 0x10) = local_d0;
          *(int *)(param_2 + 0x14) = local_cc;
          *(uint *)(param_2 + 0x18) = local_c8;
          *(int *)(param_2 + 0x1c) = local_c4;
          *(undefined4 *)(param_2 + 0x20) = 0;
          *(undefined4 **)(param_2 + 0x24) = local_bc;
          uVar20 = *(undefined4 *)(param_3 + 0x438);
          uVar21 = *(undefined4 *)(iVar25 + 0x18);
          iVar7 = DAT_000144d0 + 0x14346;
LAB_00014ad2:
          slog2f(0,0,2,iVar7,iVar19,uVar20,uVar21,local_d0,local_c8,local_c4,local_bc);
          iVar7 = 0x18;
        }
LAB_00014e02:
        *(uint *)(iVar25 + 0x24) = *(uint *)(iVar25 + 0x24) & 0xffffffdf;
      }
      pthread_mutex_unlock((pthread_mutex_t *)(DAT_00014e50 + 0x14d84));
      if (iVar19 == 0) {
        iVar25 = -1;
        *(int *)(param_1 + 0x54) = param_2;
        *(int *)(param_1 + 0x58) = iVar7 + 0x10;
      }
      else {
        iVar25 = -iVar19;
        slog2f(0,0,7,DAT_00014e54 + 0x14daa,*(undefined4 *)(param_3 + 0x438),
               *(undefined4 *)(param_1 + 0xc),*(undefined4 *)(param_2 + 4),
               *(undefined4 *)(param_2 + 0x10),iVar19);
      }
      goto LAB_00014dbc;
    }
    iVar25 = DAT_000144c8 + 0x141b2;
  }
  slog2f(0,0,2,iVar25);
  iVar25 = 0xc;
LAB_00014dbc:
  if (local_2c != *piVar24) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(iVar25);
  }
  return;
LAB_0001458e:
  iVar19 = 0;
  goto LAB_00014590;
LAB_00014588:
  iVar19 = -4;
LAB_00014590:
  ppVar29 = (pthread_mutex_t *)(DAT_00014a38 + 0x145a0);
  pthread_mutex_unlock(ppVar29);
  iofunc_attr_lock(DAT_00014a3c + 0x14690);
  pthread_mutex_lock(ppVar29);
  if (bVar34) {
    *(int *)(param_3 + 0x560) = *(int *)(param_3 + 0x560) + -1;
  }
  *(uint *)(iVar25 + 0x24) = *(uint *)(iVar25 + 0x24) & 0xffffffef;
  iVar5 = DAT_00014a48;
  iVar4 = DAT_00014a44;
  if (iVar19 == 0) {
    iVar19 = DAT_00014a40 + 0x1461c;
    piVar28 = piVar17;
    do {
      iVar30 = DAT_00014a5c;
      iVar6 = DAT_00014a58;
      iVar9 = DAT_00014a54;
      iVar8 = DAT_00014a50;
      piVar17 = *(int **)(iVar25 + 0x2c);
      if ((piVar17 == (int *)(iVar25 + 0x2c)) &&
         ((piVar17 = *(int **)(param_3 + 0x470), piVar17 == (int *)(param_3 + 0x470) || (!bVar34))))
      goto LAB_0001460c;
      if ((uint)((int)piVar33 - (int)piVar28) < 0x2c) goto LAB_000149ba;
      switch(piVar17[2]) {
      case 1:
        piVar22 = piVar17 + -1;
        if (piVar22 != (int *)0x0) {
          piVar23 = (int *)piVar17[0xf];
          piVar26 = piVar17 + 0xf;
          if (piVar23 != piVar26) {
            puVar10 = *(undefined4 **)(iVar25 + 0x30);
            piVar16 = (int *)piVar17[0x10];
            piVar23[1] = (int)puVar10;
            *puVar10 = piVar23;
            *piVar16 = iVar25 + 0x2c;
            *(int **)(iVar25 + 0x30) = piVar16;
            piVar17[0xf] = (int)piVar26;
            piVar17[0x10] = (int)piVar26;
          }
          if (piVar17[9] == 0) {
                    /* WARNING: Subroutine does not return */
            abort();
          }
          iVar19 = *(int *)(piVar17[9] + 0x1c);
          if (iVar19 == 0) {
            local_b8 = 0;
            local_130 = DAT_00014a30;
          }
          else {
            local_b8 = *(undefined8 *)(iVar19 + 0x30);
            uVar27 = (uint)(ushort)(*(short *)(iVar7 + 0x30) - 9);
            if (uVar27 < 0xb) {
              iVar7 = (int)*(char *)(DAT_00014a64 + 0x148a4 + uVar27);
            }
            else {
              iVar7 = 0;
            }
            piVar17[0xd] = iVar7;
            local_130 = DAT_00014a2c;
          }
          iVar7 = DAT_00014a68;
          local_b0 = piVar17[10];
          local_ac = piVar17[0xb];
          local_a4 = piVar17[0xe];
          local_a8 = 0;
          if (piVar17[3] != 0) {
            local_a8 = *(undefined4 *)(*(int *)(piVar17[3] + 8) + 0x438);
          }
          iVar19 = piVar17[9];
          local_a0 = *(undefined4 *)(iVar19 + 0x20);
          local_9c = *(undefined4 *)(iVar19 + 0x24);
          local_98 = iVar19 + 0x28 + *(int *)(param_3 + 0x44c);
          local_94 = (*(int *)(iVar19 + 0x20) + 3U & 0xfffffffc) + local_98;
          iVar19 = FUN_000122ca(DAT_00014a68 + 0x14928,0xa89,piVar28,piVar15,piVar33);
          if (iVar19 != 0) goto LAB_00014a1e;
          piVar23 = piVar28 + 1;
          *piVar28 = local_130;
          iVar7 = FUN_000122ca(iVar7 + 0x14940,0x5e,piVar23,piVar15,piVar33);
          if (iVar7 != 0) goto LAB_00014a1e;
          piVar28 = piVar28 + 0xb;
          memcpy(piVar23,&local_b8,0x28);
          FUN_00013fa0(param_3,iVar25,local_130);
          FUN_00011a90(piVar17);
          *(byte *)(piVar17[9] + 0x14) = *(byte *)(piVar17[9] + 0x14) | 2;
          if ((local_130 == DAT_00014a2c) && (-1 < piVar17[0xb] << 0x1f)) {
            iVar7 = *(int *)(iVar25 + 0x28);
            piVar17[6] = iVar25;
            piVar17[7] = iVar7;
            *(int **)(iVar25 + 0x28) = piVar22;
          }
          else {
            *(undefined4 *)(piVar17[9] + 0x18) = 0;
            free(piVar22);
            *(int *)((int)&DAT_00014a64 + DAT_00014a6c) =
                 *(int *)((int)&DAT_00014a64 + DAT_00014a6c) + 1;
          }
          goto LAB_000149ba;
        }
        break;
      case 2:
        iVar8 = FUN_000122ca(iVar19,0x9e7,piVar28,piVar15,piVar33);
        if (iVar8 != 0) goto LAB_00014a1e;
        *piVar28 = 0x7206;
        FUN_00013fa0(param_3,iVar25);
        FUN_00011a90(piVar17);
        free(piVar17);
        *(int *)(DAT_00014a4c + 0x14752) = *(int *)(DAT_00014a4c + 0x14752) + 1;
        piVar28 = piVar28 + 1;
        break;
      case 3:
        bVar3 = true;
        if ((piVar17[8] == 0) && (bVar3 = false, piVar17[10] != 0)) {
          bVar3 = true;
        }
        if ((piVar17[7] != 0) || (bVar2 = false, bVar3 || piVar17[9] != 0)) {
          bVar1 = *(byte *)(piVar17 + 0xd);
          if ((bVar1 & 4) != 0) {
            bVar2 = true;
            if (!bVar3) goto LAB_000146fc;
            if (-1 < (int)((uint)bVar1 << 0x1f)) {
              *(byte *)(piVar17 + 0xd) = bVar1 | 3;
              piVar17[10] = piVar17[10] + 1;
              iVar30 = iVar9;
              goto LAB_00014732;
            }
            bVar2 = true;
LAB_00014de6:
            FUN_00011aac(piVar17);
            if (!bVar2 && !bVar3) {
              FUN_00014f96(piVar17 + 3,param_3 + 0x42c);
              free(piVar17 + -1);
              *(int *)(iVar5 + 0x1469e) = *(int *)(iVar5 + 0x1469e) + 1;
            }
            break;
          }
          *(byte *)(piVar17 + 0xd) = bVar1 | 0xc;
          piVar17[9] = piVar17[9] + 1;
          iVar30 = iVar8;
        }
        else {
LAB_000146fc:
          bVar1 = *(byte *)(piVar17 + 0xd);
          if ((int)((uint)bVar1 << 0x1f) < 0) {
            *(byte *)(piVar17 + 0xd) = bVar1 & 0xfe;
            iVar30 = iVar6;
          }
          else {
            if ((bVar2) || ((bVar1 & 4) == 0)) goto LAB_00014de6;
            *(byte *)(piVar17 + 0xd) = bVar1 & 0xfb;
          }
        }
LAB_00014732:
        iVar9 = DAT_00014a60 + 0x1477c;
        iVar8 = FUN_000122ca(iVar9,0xa10,piVar28,piVar15,piVar33);
        if (iVar8 != 0) goto LAB_00014a1e;
        *piVar28 = iVar30;
        iVar8 = FUN_000122ca(iVar9,0xa13,piVar28 + 1,piVar15,piVar33);
        if (iVar8 != 0) goto LAB_00014a1e;
        piVar28[1] = piVar17[0xb];
        iVar8 = FUN_000122ca(iVar9,0xa16,piVar28 + 2,piVar15,piVar33);
        if (iVar8 != 0) goto LAB_00014a1e;
        piVar28[2] = piVar17[0xc];
        FUN_00013fa0(param_3,iVar25,iVar30);
        piVar28 = piVar28 + 3;
        break;
      case 4:
      case 5:
      case 6:
        if (piVar17[2] == 6) {
          iVar8 = DAT_00014a24;
        }
        else {
          iVar8 = DAT_00014a28;
        }
        iVar9 = FUN_000122ca(iVar14,0xa39,piVar28,piVar15,piVar33);
        if (iVar9 != 0) goto LAB_00014a1e;
        *piVar28 = iVar8;
        iVar9 = FUN_000122ca(iVar14,0xa3c,piVar28 + 1,piVar15,piVar33);
        if (iVar9 != 0) goto LAB_00014a1e;
        piVar28[1] = piVar17[3];
        piVar28 = piVar28 + 2;
        if (piVar17[2] == 6) {
          FUN_00011a90(piVar17);
          free(piVar17);
          *(int *)(iVar4 + 0x146a2) = *(int *)(iVar4 + 0x146a2) + 1;
        }
        else {
          iVar9 = *piVar17;
          piVar22 = (int *)piVar17[1];
          *(int **)(iVar9 + 4) = piVar22;
          *piVar22 = iVar9;
          iVar9 = *(int *)(param_3 + 0x54c);
          *(int **)(iVar9 + 4) = piVar17;
          *piVar17 = iVar9;
          piVar17[1] = param_3 + 0x54c;
          *(int **)(param_3 + 0x54c) = piVar17;
        }
        if (iVar8 == DAT_00014a28) goto LAB_000149ba;
        break;
      case 7:
        FUN_00011c2e(piVar17);
      }
    } while( true );
  }
  goto LAB_00014a7c;
LAB_0001460c:
  if (((int)piVar28 - (int)puVar12 != 4) || (piVar17 = piVar28, *(int *)(iVar25 + 0x24) << 0x1a < 0)
     ) goto LAB_000149ba;
  goto LAB_000143ac;
}


/* ==== FUN_00014e58 @ 00014e58 size=68 ==== */

void FUN_00014e58(uint *param_1,uint *param_2)

{
  uint uVar1;
  uint *puVar2;
  uint uVar3;
  
  puVar2 = (uint *)param_1[1];
  uVar1 = *param_1 & 0xfffffffc;
  uVar3 = puVar2[2];
  param_1[1] = uVar3;
  if (uVar3 != 0) {
    *(uint *)puVar2[2] = *(uint *)puVar2[2] & 3 | (uint)param_1;
  }
  puVar2[2] = (uint)param_1;
  *puVar2 = *puVar2 & 3 | uVar1;
  if (uVar1 == 0) {
    *param_2 = (uint)puVar2;
  }
  else if (param_1 == *(uint **)(uVar1 + 8)) {
    *(uint **)(uVar1 + 8) = puVar2;
  }
  else {
    *(uint **)(uVar1 + 4) = puVar2;
  }
  *param_1 = (uint)puVar2 | *param_1 & 3;
  return;
}


/* ==== FUN_00014e9c @ 00014e9c size=68 ==== */

void FUN_00014e9c(uint *param_1,uint *param_2)

{
  uint uVar1;
  uint *puVar2;
  uint uVar3;
  
  puVar2 = (uint *)param_1[2];
  uVar3 = puVar2[1];
  uVar1 = *param_1 & 0xfffffffc;
  param_1[2] = uVar3;
  if (uVar3 != 0) {
    *(uint *)puVar2[1] = *(uint *)puVar2[1] & 3 | (uint)param_1;
  }
  puVar2[1] = (uint)param_1;
  *puVar2 = *puVar2 & 3 | uVar1;
  if (uVar1 == 0) {
    *param_2 = (uint)puVar2;
  }
  else if (param_1 == *(uint **)(uVar1 + 4)) {
    *(uint **)(uVar1 + 4) = puVar2;
  }
  else {
    *(uint **)(uVar1 + 8) = puVar2;
  }
  *param_1 = (uint)puVar2 | *param_1 & 3;
  return;
}


/* ==== FUN_00014ee0 @ 00014ee0 size=182 ==== */

void FUN_00014ee0(uint *param_1,undefined4 *param_2)

{
  uint uVar1;
  uint *puVar2;
  uint *puVar3;
  uint *puVar4;
  uint *puVar5;
  
  do {
    while( true ) {
      puVar3 = (uint *)(*param_1 & 0xfffffffc);
      if ((puVar3 == (uint *)0x0) || ((int)(*puVar3 << 0x1f) < 0)) {
        *(uint *)*param_2 = *(uint *)*param_2 | 1;
        return;
      }
      puVar4 = (uint *)(*puVar3 & 0xfffffffc);
      puVar2 = (uint *)puVar4[2];
      if (puVar3 != puVar2) break;
      puVar2 = (uint *)puVar4[1];
      if ((puVar2 == (uint *)0x0) || (uVar1 = *puVar2, (int)(uVar1 << 0x1f) < 0)) {
        puVar5 = (uint *)puVar3[1];
        puVar2 = puVar3;
        if (puVar5 == param_1) {
          FUN_00014e58(puVar3,param_2);
          puVar2 = puVar5;
          param_1 = puVar3;
        }
        *puVar2 = *puVar2 | 1;
        *puVar4 = *puVar4 & 0xfffffffe;
        FUN_00014e9c(puVar4,param_2);
      }
      else {
LAB_00014f34:
        *puVar2 = uVar1 | 1;
        *puVar3 = *puVar3 | 1;
        *puVar4 = *puVar4 & 0xfffffffe;
        param_1 = puVar4;
      }
    }
    if ((puVar2 != (uint *)0x0) && (uVar1 = *puVar2, -1 < (int)(uVar1 << 0x1f))) goto LAB_00014f34;
    puVar5 = (uint *)puVar3[2];
    puVar2 = puVar3;
    if (puVar5 == param_1) {
      FUN_00014e9c(puVar3,param_2);
      puVar2 = puVar5;
      param_1 = puVar3;
    }
    *puVar2 = *puVar2 | 1;
    *puVar4 = *puVar4 & 0xfffffffe;
    FUN_00014e58(puVar4,param_2);
  } while( true );
}


/* ==== FUN_00014f96 @ 00014f96 size=492 ==== */

void FUN_00014f96(uint *param_1,uint *param_2,undefined4 param_3,undefined4 param_4)

{
  uint *puVar1;
  int iVar2;
  uint *puVar3;
  uint uVar4;
  int *piVar5;
  uint *puVar6;
  uint *puVar7;
  uint uVar8;
  
  puVar3 = (uint *)param_1[2];
  puVar1 = (uint *)param_1[1];
  if (puVar3 == (uint *)0x0) {
    puVar3 = puVar1;
  }
  else if (puVar1 != (uint *)0x0) {
    while ((uint *)puVar1[2] != (uint *)0x0) {
      puVar1 = (uint *)puVar1[2];
    }
    puVar3 = (uint *)puVar1[1];
    puVar6 = (uint *)(*puVar1 & 0xfffffffc);
    uVar8 = *puVar1 & 1;
    if (puVar3 != (uint *)0x0) {
      *puVar3 = *puVar3 & 3 | (uint)puVar6;
    }
    puVar7 = puVar6;
    if (puVar6 == param_1) {
      puVar6[1] = (uint)puVar3;
      puVar7 = puVar1;
    }
    if (puVar6 != param_1) {
      puVar7[2] = (uint)puVar3;
    }
    *puVar1 = *param_1;
    puVar1[1] = param_1[1];
    puVar1[2] = param_1[2];
    uVar4 = *param_1 & 0xfffffffc;
    if (uVar4 == 0) {
      *param_2 = (uint)puVar1;
    }
    else if (*(uint **)(uVar4 + 8) == param_1) {
      *(uint **)(uVar4 + 8) = puVar1;
    }
    else {
      *(uint **)(uVar4 + 4) = puVar1;
    }
    *(uint *)param_1[2] = *(uint *)param_1[2] & 3 | (uint)puVar1;
    puVar6 = (uint *)param_1[1];
    if (puVar6 != (uint *)0x0) {
      *puVar6 = (uint)puVar1 | *puVar6 & 3;
    }
    goto LAB_00015036;
  }
  puVar7 = (uint *)(*param_1 & 0xfffffffc);
  uVar8 = *param_1 & 1;
  if (puVar3 != (uint *)0x0) {
    *puVar3 = *puVar3 & 3 | (uint)puVar7;
  }
  if (puVar7 == (uint *)0x0) {
    *param_2 = (uint)puVar3;
  }
  else if ((uint *)puVar7[2] == param_1) {
    puVar7[2] = (uint)puVar3;
  }
  else {
    puVar7[1] = (uint)puVar3;
  }
LAB_00015036:
  if (uVar8 == 0) {
    return;
  }
  do {
    if ((puVar3 != (uint *)0x0) && (-1 < (int)(*puVar3 << 0x1f))) goto LAB_00015178;
    if (puVar3 == (uint *)*param_2) goto LAB_00015176;
    puVar1 = (uint *)puVar7[2];
    if (puVar1 == puVar3) {
      puVar1 = (uint *)puVar7[1];
      if (-1 < (int)(*puVar1 << 0x1f)) {
        *puVar1 = *puVar1 | 1;
        *puVar7 = *puVar7 & 0xfffffffe;
        FUN_00014e58(puVar7,param_2);
        puVar1 = (uint *)puVar7[1];
      }
      puVar3 = (uint *)puVar1[2];
      if (((puVar3 != (uint *)0x0) && (-1 < (int)(*puVar3 << 0x1f))) ||
         (((int *)puVar1[1] != (int *)0x0 && (-1 < *(int *)puVar1[1] << 0x1f)))) {
        uVar8 = 0;
        if (((uint *)puVar1[1] == (uint *)0x0) ||
           (uVar8 = *(uint *)puVar1[1], (int)(uVar8 << 0x1f) < 0)) {
          if (puVar3 != (uint *)0x0) {
            uVar8 = *puVar3 | 1;
            *puVar3 = uVar8;
          }
          uVar4 = *puVar1;
          *puVar1 = uVar4 & 0xfffffffe;
          FUN_00014e9c(puVar1,param_2,uVar8,uVar4 & 0xfffffffe,param_4);
          puVar1 = (uint *)puVar7[1];
        }
        *puVar1 = *puVar1 & 0xfffffffe | *puVar7 & 1;
        *puVar7 = *puVar7 | 1;
        puVar1 = (uint *)puVar1[1];
        if (puVar1 != (uint *)0x0) {
          *puVar1 = *puVar1 | 1;
        }
        FUN_00014e58(puVar7,param_2);
LAB_00015162:
        puVar3 = (uint *)*param_2;
LAB_00015176:
        if (puVar3 == (uint *)0x0) {
          return;
        }
LAB_00015178:
        *puVar3 = *puVar3 | 1;
        return;
      }
    }
    else {
      iVar2 = *puVar1 << 0x1f;
      if (-1 < iVar2) {
        *puVar1 = *puVar1 | 1;
        uVar8 = *puVar7;
        *puVar7 = uVar8 & 0xfffffffe;
        FUN_00014e9c(puVar7,param_2,iVar2,uVar8 & 0xfffffffe,param_4);
        puVar1 = (uint *)puVar7[2];
      }
      piVar5 = (int *)puVar1[2];
      if ((piVar5 != (int *)0x0) && (-1 < *piVar5 << 0x1f)) {
LAB_00015114:
        if (*piVar5 << 0x1f < 0) {
LAB_0001511a:
          puVar3 = (uint *)puVar1[1];
          if (puVar3 != (uint *)0x0) {
            *puVar3 = *puVar3 | 1;
          }
          *puVar1 = *puVar1 & 0xfffffffe;
          FUN_00014e58(puVar1,param_2);
          puVar1 = (uint *)puVar7[2];
        }
        uVar8 = *puVar7 & 1;
        *puVar1 = *puVar1 & 0xfffffffe | uVar8;
        *puVar7 = *puVar7 | 1;
        puVar1 = (uint *)puVar1[2];
        if (puVar1 != (uint *)0x0) {
          uVar8 = *puVar1 | 1;
          *puVar1 = uVar8;
        }
        FUN_00014e9c(puVar7,param_2,uVar8,puVar1,param_4);
        goto LAB_00015162;
      }
      if (((int *)puVar1[1] != (int *)0x0) && (-1 < *(int *)puVar1[1] << 0x1f)) {
        if (piVar5 != (int *)0x0) goto LAB_00015114;
        goto LAB_0001511a;
      }
    }
    *puVar1 = *puVar1 & 0xfffffffe;
    puVar3 = puVar7;
    puVar7 = (uint *)(*puVar7 & 0xfffffffc);
  } while( true );
}


/* ==== FUN_00015182 @ 00015182 size=16 ==== */

void FUN_00015182(int *param_1)

{
  int iVar1;
  
  iVar1 = *param_1;
  if (iVar1 == 0) {
    return;
  }
  do {
    iVar1 = *(int *)(iVar1 + 8);
  } while (iVar1 != 0);
  return;
}


/* ==== FUN_000151a2 @ 000151a2 size=52 ==== */

uint * FUN_000151a2(uint *param_1)

{
  uint *puVar1;
  uint *puVar2;
  
  if (param_1 == (uint *)(*param_1 & 0xfffffffc)) {
    puVar2 = (uint *)0x0;
  }
  else {
    puVar2 = (uint *)param_1[1];
    if (puVar2 == (uint *)0x0) {
      while (puVar1 = (uint *)(*param_1 & 0xfffffffc), puVar1 != (uint *)0x0) {
        if (param_1 != (uint *)puVar1[1]) {
          return puVar1;
        }
        param_1 = puVar1;
      }
    }
    else {
      while ((uint *)puVar2[2] != (uint *)0x0) {
        puVar2 = (uint *)puVar2[2];
      }
    }
  }
  return puVar2;
}


/* ==== FUN_00015318 @ 00015318 size=60 ==== */

void FUN_00015318(void)

{
  undefined4 uVar1;
  int iVar2;
  char *pcVar3;
  pthread_t *__newthread;
  
  uVar1 = ChannelCreate(0);
  iVar2 = DAT_00015358;
  __newthread = (pthread_t *)(DAT_00015354 + 0x1532e);
  *(undefined4 *)(DAT_00015354 + 0x1532a) = uVar1;
  iVar2 = pthread_create(__newthread,(pthread_attr_t *)0x0,(__start_routine *)(iVar2 + 0x15330),
                         (void *)0x0);
  if (iVar2 == 0) {
    return;
  }
  pcVar3 = strerror(iVar2);
  (*(code *)PTR___android_log_print_000180ac)
            (6,DAT_0001535c + 0x15348,DAT_00015360 + 0x1534a,pcVar3);
  return;
}


/* ==== FUN_00015364 @ 00015364 size=302 ==== */

void FUN_00015364(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  int *piVar2;
  char *pcVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int *piVar7;
  undefined2 local_6c;
  undefined2 local_6a;
  undefined4 local_68 [2];
  undefined4 local_60;
  undefined4 local_58;
  undefined1 auStack_30 [20];
  int local_1c;
  
  piVar7 = *(int **)(DAT_00015494 + 0x15372 + DAT_00015498);
  local_1c = *piVar7;
  memset(&local_6c,0,0x3c);
  local_6c = 0x115;
  local_6a = 0x3c;
  iVar1 = ConnectServerInfo(param_1,param_2,local_68);
  if (iVar1 < 0) {
    piVar2 = (int *)__get_errno_ptr();
    pcVar3 = strerror(*piVar2);
    __android_log_print(6,DAT_0001549c + 0x153b8,DAT_000154a0 + 0x153ba,pcVar3);
  }
  else {
    iVar1 = ConnectAttach(local_68[0],local_60,local_58,0,0);
    local_60 = param_1;
    iVar4 = ConnectAttach(0,0,*(undefined4 *)(DAT_000154a4 + 0x153de),0x40000000,0);
    if (iVar4 < 0) {
      piVar2 = (int *)__get_errno_ptr();
      pcVar3 = strerror(*piVar2);
      __android_log_print(6,DAT_000154a8 + 0x15402,DAT_000154ac + 0x15404,pcVar3);
    }
    else {
      iVar5 = MsgSend(iVar4,&local_6c,0x3c,&local_6c,0x3c);
      if (iVar5 < 0) {
        piVar2 = (int *)__get_errno_ptr();
        pcVar3 = strerror(*piVar2);
        iVar5 = DAT_000154b0 + 0x1542e;
        iVar6 = DAT_000154b4 + 0x15430;
      }
      else {
        iVar5 = MsgSend(iVar1,&local_6c,0x3c,auStack_30,0x14);
        if (-1 < iVar5) {
          ConnectDetach(iVar4);
          goto LAB_0001547c;
        }
        piVar2 = (int *)__get_errno_ptr();
        pcVar3 = strerror(*piVar2);
        iVar5 = DAT_000154b8 + 0x1545a;
        iVar6 = DAT_000154bc + 0x1545c;
      }
      __android_log_print(6,iVar5,iVar6,pcVar3);
      ConnectDetach(iVar4);
    }
    if (-1 < iVar1) {
      ConnectDetach(iVar1);
    }
  }
  iVar1 = -1;
LAB_0001547c:
  if (local_1c != *piVar7) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(iVar1);
  }
  return;
}


/* ==== _fini @ 000154c0 size=8 ==== */

void _fini(void)

{
  return;
}


