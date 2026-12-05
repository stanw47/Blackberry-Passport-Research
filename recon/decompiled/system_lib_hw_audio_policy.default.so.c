/* decompiled from audio_policy.default.so */
/* ==== _init @ 00010a7c size=8 ==== */

int _init(EVP_PKEY_CTX *ctx)

{
  return (int)ctx;
}


/* ==== entry @ 00010c20 size=56 ==== */

void processEntry entry(void)

{
  int iVar1;
  
  iVar1 = DAT_00010c5c + 0x10c2e;
  if (*(char *)(DAT_00010c58 + 0x10c2c) == '\0') {
    if (*(int *)(iVar1 + DAT_00010c60) != 0) {
      __cxa_finalize(*(undefined4 *)(DAT_00010c64 + 0x10c3c));
    }
    if (*(int *)(iVar1 + DAT_00010c68) != 0) {
      __deregister_frame_info(DAT_00010c6c + 0x10c4c);
    }
    *(undefined1 *)(DAT_00010c70 + 0x10c56) = 1;
  }
  return;
}


/* ==== _INIT_0 @ 00010c74 size=44 ==== */

void _INIT_0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  code *pcVar2;
  int iVar3;
  
  iVar3 = DAT_00010ca0 + 0x10c80;
  iVar1 = *(int *)(iVar3 + DAT_00010ca4);
  if (iVar1 != 0) {
    __register_frame_info(DAT_00010ca8 + 0x10c8a,DAT_00010cac + 0x10c8c,param_3,iVar1,param_4);
  }
  if ((*(int *)(DAT_00010cb0 + 0x10c94) != 0) &&
     (pcVar2 = *(code **)(iVar3 + DAT_00010cb4), pcVar2 != (code *)0x0)) {
    (*pcVar2)();
  }
  return;
}


/* ==== FUN_00010cb8 @ 00010cb8 size=146 ==== */

undefined4 FUN_00010cb8(uint param_1)

{
  if (param_1 == 0x80) {
    return 3;
  }
  if (param_1 < 0x81) {
    if (param_1 == 4) {
      return 1;
    }
    if (param_1 < 5) {
      if (param_1 == 1) {
        return 4;
      }
      if (param_1 == 0) {
        return 0xff;
      }
      if (param_1 == 2) {
        return 0;
      }
    }
    else {
      if (param_1 == 0x10) {
        return 6;
      }
      if (param_1 < 0x11) {
        if (param_1 == 8) {
          return 2;
        }
      }
      else {
        if (param_1 == 0x20) {
          return 6;
        }
        if (param_1 == 0x40) {
          return 6;
        }
      }
    }
  }
  else {
    if (param_1 == 0x4000) {
      return 0xb;
    }
    if (param_1 < 0x4001) {
      if (param_1 != 0x200) {
        if (param_1 == 0x400) {
          return 7;
        }
        if (param_1 != 0x100) {
          return 0x11;
        }
      }
      return 3;
    }
    if (param_1 == DAT_00010d4c) {
      return 6;
    }
    if (param_1 < DAT_00010d4c) {
      if (param_1 == DAT_00010d4c - 4) {
        return 4;
      }
    }
    else {
      if (param_1 == DAT_00010d50) {
        return 1;
      }
      if (param_1 == DAT_00010d50 + 0xff0) {
        return 0xb;
      }
    }
  }
  return 0x11;
}


/* ==== FUN_00010daa @ 00010daa size=40 ==== */

undefined4 FUN_00010daa(int param_1,int param_2,undefined4 *param_3,undefined4 param_4)

{
  int iVar1;
  
  iVar1 = FUN_00010cb8(param_4);
  if (iVar1 == 0xff) {
    iVar1 = *(int *)(param_1 + 0x8c);
  }
  *param_3 = *(undefined4 *)(param_1 + (param_2 * 0x12 + iVar1 + 0x48) * 4);
  return 0;
}


/* ==== FUN_00010e04 @ 00010e04 size=74 ==== */

undefined4 FUN_00010e04(undefined4 param_1,char *param_2,undefined4 *param_3)

{
  undefined4 uVar1;
  int iVar2;
  undefined4 *puVar3;
  
  iVar2 = strcmp(param_2,(char *)(DAT_00010e54 + 0x10e12));
  if (iVar2 != 0) {
    return 0xffffffea;
  }
  puVar3 = calloc(1,0x48);
  uVar1 = DAT_00010e50;
  if (puVar3 == (undefined4 *)0x0) {
    return 0xfffffff4;
  }
  puVar3[2] = param_1;
  *puVar3 = uVar1;
  puVar3[1] = 0;
  puVar3[0xf] = DAT_00010e58 + 0x10e30;
  puVar3[0x10] = DAT_00010e5c + 0x10e36;
  puVar3[0x11] = DAT_00010e60 + 0x10e3c;
  *param_3 = puVar3;
  return 0;
}


/* ==== FUN_00010e64 @ 00010e64 size=56 ==== */

undefined4 FUN_00010e64(undefined4 param_1,void *param_2)

{
  if (param_2 != (void *)0x0) {
    pthread_cancel(*(pthread_t *)((int)param_2 + 0x98));
    pthread_join(*(pthread_t *)((int)param_2 + 0x98),(void **)0x0);
    (**(code **)(*(int *)((int)param_2 + 0x80) + 8))
              (*(undefined4 *)((int)param_2 + 0x7c),*(undefined4 *)((int)param_2 + 0x11c));
    pthread_mutex_destroy((pthread_mutex_t *)((int)param_2 + 0x90));
    free(param_2);
  }
  return 0;
}


/* ==== FUN_00010e9c @ 00010e9c size=12 ==== */

undefined4 FUN_00010e9c(void *param_1)

{
  if (param_1 != (void *)0x0) {
    free(param_1);
  }
  return 0;
}


/* ==== ap_is_stream_active_remotely @ 00010ef0 size=100 ==== */

void ap_is_stream_active_remotely(uint param_1,int param_2,undefined4 param_3)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  int *piVar5;
  uint local_28;
  int local_24;
  undefined4 uStack_20;
  
  iVar4 = 0;
  piVar5 = *(int **)(DAT_00010f54 + 0x10f00 + DAT_00010f58);
  local_24 = *piVar5;
  local_28 = param_1;
  uStack_20 = param_3;
  do {
    for (iVar3 = *(int *)(param_1 + iVar4 + 0x104); iVar3 != 0; iVar3 = *(int *)(iVar3 + 0x14)) {
      if (((*(int *)(iVar3 + 8) == param_2) &&
          (iVar1 = audio_manager_get_default_device(&local_28), iVar1 == 0)) &&
         ((10 < local_28 || ((1 << (local_28 & 0xff) & 0x67fU) == 0)))) {
        uVar2 = 1;
        goto LAB_00010f44;
      }
    }
    iVar4 = iVar4 + 4;
    if (iVar4 == 0x18) {
      uVar2 = 0;
LAB_00010f44:
      if (local_24 != *piVar5) {
                    /* WARNING: Subroutine does not return */
        __stack_chk_fail(uVar2);
      }
      return;
    }
  } while( true );
}


/* ==== FUN_00010f5c @ 00010f5c size=446 ==== */

void FUN_00010f5c(undefined4 param_1,uint param_2,int param_3,undefined4 *param_4)

{
  undefined4 uVar1;
  int *__arg;
  int iVar2;
  int *piVar3;
  uint uVar4;
  int iVar5;
  undefined4 local_40 [2];
  undefined4 local_38 [2];
  undefined4 local_30 [2];
  undefined4 local_28;
  int local_24;
  
  uVar1 = 0xffffffea;
  iVar5 = DAT_00011120 + 0x10f76;
  piVar3 = *(int **)(iVar5 + DAT_00011124);
  local_24 = *piVar3;
  local_40[0] = 0;
  uVar4 = 1 - param_2;
  local_38[0] = 0;
  if (1 < param_2) {
    uVar4 = 0;
  }
  local_30[0] = 0;
  if (param_3 == 0) {
    uVar4 = uVar4 | 1;
  }
  local_28 = DAT_0001111c;
  if (uVar4 == 0) {
    __arg = calloc(1,0x3f8);
    iVar2 = DAT_0001112c;
    uVar1 = 0xfffffff4;
    if (__arg != (int *)0x0) {
      *__arg = DAT_00011128 + 0x10fc2;
      __arg[1] = DAT_00011130 + 0x10fca;
      __arg[2] = DAT_00011134 + 0x10fd0;
      __arg[3] = DAT_00011138 + 0x10fd6;
      __arg[4] = DAT_0001113c + 0x10fdc;
      __arg[5] = DAT_00011140 + 0x10fe2;
      __arg[6] = DAT_00011144 + 0x10fe8;
      __arg[7] = DAT_00011148 + 0x10fee;
      __arg[8] = DAT_0001114c + 0x10ff4;
      __arg[9] = DAT_00011150 + 0x10ffa;
      __arg[10] = DAT_00011154 + 0x11000;
      __arg[0xb] = DAT_00011158 + 0x11006;
      __arg[0xc] = DAT_0001115c + 0x1100c;
      __arg[0xd] = DAT_00011160 + 0x11012;
      __arg[0xe] = DAT_00011164 + 0x11018;
      __arg[0xf] = DAT_00011168 + 0x1101e;
      __arg[0x10] = DAT_0001116c + 0x11024;
      __arg[0x11] = DAT_00011170 + 0x1102a;
      __arg[0x12] = DAT_00011174 + 0x11030;
      __arg[0x13] = DAT_00011178 + 0x11036;
      __arg[0x14] = DAT_0001117c + 0x1103c;
      __arg[0x15] = DAT_00011180 + 0x11042;
      __arg[0x16] = DAT_00011184 + 0x11048;
      __arg[0x17] = DAT_00011188 + 0x1104e;
      __arg[0x18] = DAT_0001118c + 0x11054;
      __arg[0x19] = DAT_00011190 + 0x1105a;
      __arg[0x1a] = DAT_00011194 + 0x11060;
      __arg[0x1b] = DAT_00011198 + 0x11066;
      __arg[0x1c] = *(int *)(iVar5 + DAT_0001119c);
      __arg[0x1d] = *(int *)(iVar5 + DAT_000111a0);
      __arg[0x1e] = DAT_000111a4 + 0x1107c;
      *(undefined1 *)(__arg + 0x22) = 1;
      __arg[0x20] = param_2;
      __arg[0x1f] = param_3;
      iVar5 = (**(code **)(param_2 + 0x3c))(param_3,iVar2 + 0x10fc6);
      __arg[0x21] = iVar5;
      __arg[0xfd] = 0;
      iVar5 = (**(code **)(param_2 + 0x40))
                        (param_3,iVar5,&local_28,local_40,local_30,local_38,0,0,2);
      if (iVar5 == 0) {
        free(__arg);
        *param_4 = 0;
      }
      else {
        audio_manager_wait_for_initialization();
        iVar2 = audio_manager_get_default_device(__arg + 0x23);
        if (iVar2 != 0) {
          __arg[0x23] = 0;
        }
        iVar2 = pthread_create((pthread_t *)(__arg + 0x26),(pthread_attr_t *)0x0,
                               (__start_routine *)(DAT_000111a8 + 0x110e0),__arg);
        if (iVar2 == 0) {
          __arg[0x47] = iVar5;
          *param_4 = __arg;
          uVar1 = 0;
          goto LAB_00011106;
        }
        (**(code **)(__arg[0x20] + 8))(__arg[0x1f],__arg[0x47]);
        free(__arg);
        *param_4 = 0;
      }
      uVar1 = 0x16;
    }
  }
LAB_00011106:
  if (local_24 != *piVar3) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar1);
  }
  return;
}


/* ==== FUN_000111ac @ 000111ac size=250 ==== */

void FUN_000111ac(int param_1,uint param_2,int param_3)

{
  undefined4 uVar1;
  int iVar2;
  undefined4 extraout_r0;
  int iVar3;
  undefined4 extraout_r1;
  uint uVar4;
  uint uVar5;
  int iVar6;
  undefined4 *puVar7;
  int iVar8;
  code *pcVar9;
  uint in_fpscr;
  undefined4 extraout_s0;
  undefined4 extraout_s1;
  float fVar10;
  double dVar11;
  double dVar12;
  
  uVar5 = 1;
  if (param_2 < 10) {
    uVar5 = (uint)*(byte *)(DAT_000112b8 + param_2 + 0x111da);
  }
  puVar7 = *(undefined4 **)(param_1 + uVar5 * 4 + 0x104);
  iVar2 = param_1;
  uVar5 = param_2;
  for (; puVar7 != (undefined4 *)0x0; puVar7 = (undefined4 *)puVar7[5]) {
    if (puVar7[2] == param_2) {
      iVar3 = *(int *)(param_1 + (param_2 + 0x26) * 4 + 4);
      iVar8 = *(int *)(param_1 + (param_2 + 0x30) * 4 + 4);
      iVar6 = *(int *)(param_1 + (param_2 * 0x12 + *(int *)(param_1 + 0x8c) + 0x48) * 4);
      if (param_2 == 3) {
        if (param_3 != 0) {
          dVar12 = (double)VectorSignedToFloat(iVar6,(byte)(in_fpscr >> 0x16) & 3);
          dVar11 = (double)VectorSignedToFloat(iVar8,(byte)(in_fpscr >> 0x16) & 3);
          dVar11 = (double)(float)((dVar12 * DAT_000112a8) / dVar11);
          audio_manager_set_output_level
                    (*(int *)(param_1 + 0x8c),iVar3,SUB84(dVar11,0),(int)((ulonglong)dVar11 >> 0x20)
                     ,iVar2,uVar5);
        }
        fVar10 = (float)VectorSignedToFloat(iVar8,(byte)(in_fpscr >> 0x16) & 3);
        pcVar9 = *(code **)(*(int *)(param_1 + 0x80) + 0x1c);
        uVar1 = *(undefined4 *)(param_1 + 0x7c);
        uVar4 = 3;
      }
      else {
        iVar2 = __aeabi_idiv((iVar6 - iVar3) * 100,iVar8 - iVar3);
        if (iVar2 == 0) {
          fVar10 = DAT_000112b4;
        }
        else {
          VectorSignedToFloat(100 - iVar2,(byte)(in_fpscr >> 0x16) & 3);
          exp((double)CONCAT44(extraout_s1,extraout_s0));
          fVar10 = (float)(double)CONCAT44(extraout_r1,extraout_r0);
        }
        uVar1 = *(undefined4 *)(param_1 + 0x7c);
        pcVar9 = *(code **)(*(int *)(param_1 + 0x80) + 0x1c);
        uVar4 = param_2;
      }
      iVar2 = 0;
      (*pcVar9)(uVar1,uVar4,fVar10,*puVar7);
    }
  }
  return;
}


/* ==== FUN_00011320 @ 00011320 size=48 ==== */

undefined4 FUN_00011320(int param_1,int param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  
  iVar1 = FUN_00010cb8(param_4);
  if (iVar1 == 0xff) {
    iVar1 = *(int *)(param_1 + 0x8c);
  }
  *(undefined4 *)(param_1 + (param_2 * 0x12 + iVar1 + 0x48) * 4) = param_3;
  FUN_000111ac(param_1,param_2,1);
  return 0;
}


/* ==== FUN_00011350 @ 00011350 size=32 ==== */

undefined4 FUN_00011350(int param_1,int param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  int iVar2;
  
  iVar1 = 0;
  do {
    iVar2 = param_2 * 0x48 + param_1 + iVar1;
    iVar1 = iVar1 + 4;
    *(undefined4 *)(iVar2 + 0x120) = param_3;
  } while (iVar1 != 0x44);
  FUN_000111ac(param_1,param_2,1,0x44,param_4);
  return 0;
}


/* ==== FUN_0001157e @ 0001157e size=312 ==== */

void FUN_0001157e(int param_1,uint param_2,int param_3,int param_4,int param_5,undefined4 param_6)

{
  int *__ptr;
  __pid_t _Var1;
  uint uVar2;
  pthread_mutex_t *__mutex;
  int *piVar3;
  int iVar4;
  int local_34;
  int local_30;
  int local_2c [3];
  
  local_34 = param_5;
  piVar3 = *(int **)(DAT_000116bc + 0x1159e + DAT_000116b8);
  local_2c[2] = *piVar3;
  local_2c[1] = 0x147f;
  local_30 = param_4;
  local_2c[0] = param_3;
  __ptr = calloc(1,0x18);
  iVar4 = 0;
  if (__ptr != (int *)0x0) {
    uVar2 = 8;
    __ptr[2] = param_2;
    if (param_2 < 10) {
      uVar2 = (uint)*(byte *)(DAT_000116c0 + param_2 + 0x115ec);
    }
    __ptr[3] = uVar2;
    if (param_2 < 10) {
      uVar2 = (uint)*(byte *)(DAT_000116c4 + param_2 + 0x115f2);
    }
    else {
      uVar2 = 1;
    }
    __mutex = (pthread_mutex_t *)(param_1 + 0x90);
    pthread_mutex_lock(__mutex);
    iVar4 = __ptr[3];
    _Var1 = getpid();
    iVar4 = audio_manager_get_handle_for_runtime(1,iVar4,_Var1,1,__ptr + 1);
    if (iVar4 == 0) {
      if (local_2c[0] == 0) {
        local_2c[0] = 48000;
      }
      if (0xfffffffc < local_30 - 1U && local_30 != -2) {
        local_30 = 1;
      }
      if (local_34 == 0) {
        local_34 = 3;
      }
      iVar4 = (**(code **)(*(int *)(param_1 + 0x80) + 0x40))
                        (*(undefined4 *)(param_1 + 0x7c),*(undefined4 *)(param_1 + 0x84),
                         local_2c + 1,local_2c,&local_30,&local_34,0,__ptr[1],param_6);
      *__ptr = iVar4;
      if (iVar4 == 0) {
        __android_log_print(6,DAT_000116d0 + 0x11672,DAT_000116d4 + 0x11674);
        pthread_mutex_unlock(__mutex);
        audio_manager_free_handle(__ptr[1]);
        free(__ptr);
        iVar4 = 0;
      }
      else {
        param_1 = param_1 + (uVar2 + 0x40) * 4;
        __ptr[5] = *(int *)(param_1 + 4);
        *(int **)(param_1 + 4) = __ptr;
        pthread_mutex_unlock(__mutex);
        iVar4 = *__ptr;
      }
    }
    else {
      __android_log_print(6,DAT_000116c8 + 0x1160c,DAT_000116cc + 0x1160e);
      pthread_mutex_unlock(__mutex);
      free(__ptr);
      iVar4 = 0;
    }
  }
  if (local_2c[2] != *piVar3) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(iVar4);
  }
  return;
}


/* ==== FUN_00011718 @ 00011718 size=34 ==== */

undefined4 FUN_00011718(uint param_1)

{
  uint uVar1;
  
  if (param_1 < 10) {
    uVar1 = 1 << (param_1 & 0xff);
    if ((uVar1 & 0x272) != 0) {
      return 5;
    }
    if ((int)(uVar1 << 0x18) < 0) {
      return 4;
    }
  }
  return 0;
}


/* ==== FUN_0001173a @ 0001173a size=88 ==== */

undefined4 FUN_0001173a(int param_1,int param_2,uint param_3,undefined4 param_4)

{
  int *piVar1;
  
  pthread_mutex_lock((pthread_mutex_t *)(param_1 + 0x90));
  for (piVar1 = *(int **)(param_1 + 0x3f0); (piVar1 != (int *)0x0 && (*piVar1 != param_2));
      piVar1 = (int *)piVar1[0x30]) {
  }
  pthread_mutex_unlock((pthread_mutex_t *)(param_1 + 0x90));
  if (piVar1 == (int *)0x0) {
    __android_log_print(5,DAT_00011794 + 0x11772,DAT_00011798 + 0x11774,param_2,param_4);
    return 0xffffffff;
  }
  if (*(byte *)(piVar1 + 0x2f) == param_3) {
    return 0xffffffff;
  }
  *(char *)(piVar1 + 0x2f) = (char)param_3;
  return 0;
}


/* ==== FUN_0001179c @ 0001179c size=32 ==== */

void FUN_0001179c(int param_1,int param_2)

{
  undefined1 uVar1;
  
  uVar1 = 0xff;
  if (param_2 - 1U < 9) {
    uVar1 = *(undefined1 *)(DAT_000117bc + (param_2 - 1U) + 0x117e4);
  }
  (*(code *)PTR_audio_manager_set_handle_type_0001306c)
            (*(undefined4 *)(param_1 + 4),*(undefined4 *)(param_1 + 0xc),uVar1,0xff);
  return;
}


/* ==== FUN_000117c0 @ 000117c0 size=302 ==== */

void FUN_000117c0(int param_1,uint param_2,int param_3,int param_4,int param_5)

{
  bool bVar1;
  int *__ptr;
  __pid_t _Var2;
  uint uVar3;
  pthread_mutex_t *__mutex;
  int *piVar4;
  int iVar5;
  int local_34;
  int local_30;
  int local_2c;
  undefined4 local_28;
  int local_24;
  
  local_34 = param_5;
  piVar4 = *(int **)(DAT_000118f8 + 0x117de + DAT_000118f4);
  local_24 = *piVar4;
  local_28 = DAT_000118f0;
  local_30 = param_4;
  local_2c = param_3;
  __ptr = calloc(1,0x18);
  iVar5 = 0;
  if (__ptr != (int *)0x0) {
    if (param_2 - 2 < 6) {
      uVar3 = (uint)*(byte *)(DAT_000118fc + (param_2 - 2) + 0x11846);
    }
    else {
      uVar3 = 8;
    }
    __ptr[3] = uVar3;
    if ((param_2 < 8) && ((1 << (param_2 & 0xff) & 0x9cU) != 0)) {
      bVar1 = false;
    }
    else {
      bVar1 = true;
    }
    __mutex = (pthread_mutex_t *)(param_1 + 0x90);
    pthread_mutex_lock(__mutex);
    iVar5 = __ptr[3];
    _Var2 = getpid();
    iVar5 = audio_manager_get_handle_for_runtime(1,iVar5,_Var2,1,__ptr + 1);
    if (iVar5 == 0) {
      if (bVar1) {
        iVar5 = 0xf0;
      }
      else {
        iVar5 = 0xe8;
      }
      if (*(int *)(param_1 + iVar5 + 4) != 0) {
        FUN_0001179c(__ptr);
      }
      if (local_2c == 0) {
        local_2c = 48000;
      }
      if (0xfffffffc < local_30 - 1U && local_30 != -2) {
        local_30 = 1;
      }
      if (local_34 == 0) {
        local_34 = 0xc;
      }
      iVar5 = (**(code **)(*(int *)(param_1 + 0x80) + 0x44))
                        (*(undefined4 *)(param_1 + 0x7c),*(undefined4 *)(param_1 + 0x84),&local_28,
                         &local_2c,&local_30,&local_34,__ptr[1]);
      *__ptr = iVar5;
      if (iVar5 == 0) {
        pthread_mutex_unlock(__mutex);
        free(__ptr);
        iVar5 = 0;
      }
      else {
        if (bVar1) {
          iVar5 = 0x108;
        }
        else {
          iVar5 = 0x100;
        }
        __ptr[5] = *(int *)(param_1 + iVar5 + 4);
        *(int **)(param_1 + iVar5 + 4) = __ptr;
        pthread_mutex_unlock(__mutex);
        iVar5 = *__ptr;
      }
    }
    else {
      pthread_mutex_unlock(__mutex);
      free(__ptr);
      iVar5 = 0;
    }
  }
  if (local_24 != *piVar4) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(iVar5);
  }
  return;
}


/* ==== FUN_0001193c @ 0001193c size=186 ==== */

void FUN_0001193c(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  
  pthread_mutex_lock((pthread_mutex_t *)(param_1 + 0x90));
  iVar2 = DAT_000119f8;
  iVar1 = DAT_000119f4;
  if (*(int *)(param_1 + 0x3f4) != param_2) {
    iVar8 = 0;
    *(int *)(param_1 + 0x3f4) = param_2;
    iVar9 = param_1;
    do {
      iVar7 = *(int *)(iVar9 + 0x104);
      if ((iVar7 != 0) && (uVar3 = *(uint *)(iVar7 + 8), uVar3 == 3 || uVar3 == 0xffffffff)) {
        if (uVar3 < 10) {
          uVar5 = (uint)*(byte *)(iVar2 + uVar3 + 0x11988);
        }
        else {
          uVar5 = 1;
        }
        iVar6 = *(int *)(param_1 + uVar5 * 4 + 0xec);
        if (*(int *)(param_1 + 0x3f4) - 2U < 2) {
          uVar3 = FUN_00011718();
        }
        else if (uVar3 < 10) {
          uVar3 = (uint)*(byte *)(uVar3 + iVar1 + 0x11986);
        }
        else {
          uVar3 = 1;
        }
        iVar4 = *(int *)(param_1 + uVar3 * 4 + 0xec);
        if (iVar4 == 0) {
          if (iVar6 != 0) {
            iVar8 = iVar6;
          }
        }
        else {
          iVar8 = iVar4;
        }
        do {
          FUN_0001179c(iVar7,iVar8);
          iVar7 = *(int *)(iVar7 + 0x14);
        } while (iVar7 != 0);
      }
      iVar9 = iVar9 + 4;
    } while (iVar9 != param_1 + 0x18);
  }
  (*(code *)PTR_pthread_mutex_unlock_00013060)((pthread_mutex_t *)(param_1 + 0x90));
  return;
}


/* ==== ap_is_source_active @ 00011a78 size=128 ==== */

void ap_is_source_active(int param_1,uint param_2)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  int *piVar4;
  bool bVar5;
  int local_18;
  int local_14;
  
  piVar4 = *(int **)(DAT_00011af8 + 0x11a86 + DAT_00011afc);
  local_14 = *piVar4;
  local_18 = param_1;
  if (param_2 < 9) {
    uVar3 = 1 << (param_2 & 0xff);
    if ((uVar3 & 0x163) == 0) {
      iVar2 = 0;
      if ((uVar3 & 0x80) == 0) {
        if ((uVar3 & 0x1c) != 0) {
          iVar2 = audio_manager_get_voice_service_status(0,&local_18);
          if (iVar2 == 0) {
            bVar5 = local_18 != 0;
          }
          else {
            bVar5 = false;
          }
          goto LAB_00011aea;
        }
        goto LAB_00011ad6;
      }
      do {
        iVar1 = audio_manager_get_voice_service_status(iVar2,&local_18);
        if ((iVar1 == 0) && (local_18 != 0)) {
          bVar5 = true;
          goto LAB_00011aea;
        }
        iVar2 = iVar2 + 1;
      } while (iVar2 != 3);
    }
  }
  else {
LAB_00011ad6:
    __android_log_print(6,DAT_00011b00 + 0x11ae0,DAT_00011b04 + 0x11ae2);
  }
  bVar5 = false;
LAB_00011aea:
  if (local_14 != *piVar4) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(bVar5);
  }
  return;
}


/* ==== _fini @ 00011b08 size=8 ==== */

void _fini(void)

{
  return;
}


