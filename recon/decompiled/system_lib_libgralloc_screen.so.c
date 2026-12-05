/* decompiled from libgralloc_screen.so */
/* ==== _init @ 00010c30 size=8 ==== */

int _init(EVP_PKEY_CTX *ctx)

{
  return (int)ctx;
}


/* ==== entry @ 00010e48 size=56 ==== */

void processEntry entry(void)

{
  int iVar1;
  
  iVar1 = DAT_00010e84 + 0x10e56;
  if (*(char *)(DAT_00010e80 + 0x10e54) == '\0') {
    if (*(int *)(iVar1 + DAT_00010e88) != 0) {
      __cxa_finalize(*(undefined4 *)(DAT_00010e8c + 0x10e64));
    }
    if (*(int *)(iVar1 + DAT_00010e90) != 0) {
      __deregister_frame_info(DAT_00010e94 + 0x10e74);
    }
    *(undefined1 *)(DAT_00010e98 + 0x10e7e) = 1;
  }
  return;
}


/* ==== _INIT_0 @ 00010e9c size=44 ==== */

void _INIT_0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  code *pcVar2;
  int iVar3;
  
  iVar3 = DAT_00010ec8 + 0x10ea8;
  iVar1 = *(int *)(iVar3 + DAT_00010ecc);
  if (iVar1 != 0) {
    __register_frame_info(DAT_00010ed0 + 0x10eb2,DAT_00010ed4 + 0x10eb4,param_3,iVar1,param_4);
  }
  if ((*(int *)(DAT_00010ed8 + 0x10ebc) != 0) &&
     (pcVar2 = *(code **)(iVar3 + DAT_00010edc), pcVar2 != (code *)0x0)) {
    (*pcVar2)();
  }
  return;
}


/* ==== FUN_00010ee0 @ 00010ee0 size=34 ==== */

undefined4 FUN_00010ee0(int param_1)

{
  int iVar1;
  
  iVar1 = 0;
  while( true ) {
    if (*(int *)(param_1 + 4) <= iVar1) {
      return 0;
    }
    DataMemoryBarrier(0x1f);
    if (0 < *(int *)(*(int *)(param_1 + 0xc) + iVar1 * 4)) break;
    iVar1 = iVar1 + 1;
  }
  return 1;
}


/* ==== FUN_00010f02 @ 00010f02 size=104 ==== */

undefined4 FUN_00010f02(int *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  undefined4 *puVar2;
  int iVar3;
  
  if (param_1 == (int *)0x0) {
    __android_log_print(5,DAT_00010f70 + 0x10f62,DAT_00010f74 + 0x10f64,param_4,param_4);
  }
  else {
    if ((void *)param_1[3] != (void *)0x0) {
      munmap((void *)param_1[3],param_1[1] << 2);
      param_1[3] = 0;
    }
    if ((void *)param_1[2] != (void *)0x0) {
      free((void *)param_1[2]);
      param_1[2] = 0;
    }
    if (*param_1 != 0) {
      screen_destroy_window();
      *param_1 = 0;
    }
    iVar1 = *(int *)(DAT_00010f6c + 0x10f36);
    puVar2 = *(undefined4 **)(DAT_00010f6c + 0x10f3a);
    for (iVar3 = 0; iVar3 < iVar1; iVar3 = iVar3 + 1) {
      if (param_1 == (int *)*puVar2) {
        *puVar2 = 0;
      }
      puVar2 = puVar2 + 1;
    }
    free(param_1);
  }
  return 0;
}


/* ==== FUN_00010f78 @ 00010f78 size=108 ==== */

undefined8 FUN_00010f78(int *param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  int *piVar2;
  int *piVar3;
  
  piVar3 = param_1;
  if ((*(int *)(DAT_00010fe4 + 0x10f8a) == 0) &&
     (iVar1 = screen_create_context(DAT_00010fe4 + 0x10f8a), iVar1 != 0)) {
    piVar2 = (int *)__get_errno_ptr();
    iVar1 = *piVar2;
    piVar3 = (int *)strerror(iVar1);
    __android_log_print(6,DAT_00010fe8 + 0x10fa8,DAT_00010fec + 0x10faa,iVar1,piVar3,param_2,param_3
                       );
    iVar1 = -*piVar2;
  }
  else if (*(int *)(DAT_00010ff0 + 0x10fc0) == 0) {
    piVar3 = (int *)__get_errno_ptr();
    iVar1 = *piVar3;
    piVar3 = (int *)strerror(iVar1);
    __android_log_print(6,DAT_00010ff4 + 0x10fd4,DAT_00010ff8 + 0x10fd6,iVar1,piVar3,param_2,param_3
                       );
    iVar1 = -0x16;
  }
  else {
    iVar1 = 0;
    *param_1 = *(int *)(DAT_00010ff0 + 0x10fc0);
  }
  return CONCAT44(piVar3,iVar1);
}


/* ==== gralloc_garbage_collect @ 00010ffc size=162 ==== */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* gralloc_garbage_collect() */

longlong gralloc_garbage_collect(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  uint in_r0;
  int *piVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  uint local_28;
  
  iVar3 = DAT_000110ac;
  iVar2 = DAT_000110a8;
  iVar1 = DAT_000110a4;
  pthread_mutex_lock((pthread_mutex_t *)(DAT_000110a0 + 0x1100c));
  local_28 = in_r0;
  for (iVar7 = 0; iVar7 < *(int *)(iVar1 + 0x11016); iVar7 = iVar7 + 1) {
    iVar6 = iVar7 * 4;
    iVar5 = *(int *)(*(int *)(iVar1 + 0x1101a) + iVar7 * 4);
    if (((iVar5 != 0) && (iVar5 = kill(*(__pid_t *)(iVar5 + 0x18),0), iVar5 != 0)) &&
       ((piVar4 = (int *)__get_errno_ptr(), *piVar4 == 3 ||
        (iVar5 = killpg(*(__pid_t *)(*(int *)(*(int *)(iVar1 + 0x1101a) + iVar6) + 0x18),0),
        iVar5 != 0)))) {
      iVar5 = *(int *)(*(int *)(iVar2 + 0x1101c) + iVar6);
      local_28 = *(uint *)(iVar5 + 0x18);
      __android_log_print(3,iVar3 + 0x1101a,DAT_000110b0 + 0x1105c,*(undefined4 *)(iVar5 + 0x14));
      iVar8 = *(int *)(iVar2 + 0x1101c);
      *(undefined4 *)(*(int *)(iVar8 + iVar6) + 0x14) = 0xffffffff;
      iVar5 = FUN_00010ee0(*(undefined4 *)(iVar8 + iVar6));
      if ((iVar5 == 0) || (*(int *)(*(int *)(iVar8 + iVar6) + 0x10) < 1)) {
        FUN_00010f02(*(undefined4 *)(iVar8 + iVar6));
      }
    }
  }
  pthread_mutex_unlock((pthread_mutex_t *)(DAT_000110b4 + 0x11096));
  return (ulonglong)local_28 << 0x20;
}


/* ==== gralloc_alloc_screen_buffer @ 000110b8 size=3502 ==== */

/* gralloc_alloc_screen_buffer(int, int, int, int, int, void*, int, unsigned int,
   gralloc_screen_buffer*) */

void gralloc_alloc_screen_buffer
               (int param_1,int param_2,int param_3,int param_4,int param_5,void *param_6,
               int param_7,uint param_8,gralloc_screen_buffer *param_9)

{
  uchar param5;
  bool bVar1;
  bool bVar2;
  double dVar3;
  double dVar4;
  int iVar5;
  int iVar6;
  void *pvVar7;
  char *pcVar8;
  undefined4 *puVar9;
  __pid_t _Var10;
  int *piVar11;
  undefined4 uVar12;
  time_t tVar13;
  int iVar14;
  int iVar15;
  int iVar16;
  int iVar17;
  int iVar18;
  int iVar19;
  char *__fd;
  undefined4 *puVar20;
  int iVar21;
  int *piVar22;
  char *pcVar23;
  int iVar24;
  int iVar25;
  undefined4 *puVar26;
  undefined4 uVar27;
  int *piVar28;
  char *__errnum;
  char *pcVar29;
  uint uVar30;
  char *pcVar31;
  code *pcVar32;
  int iVar33;
  uint in_fpscr;
  double dVar34;
  double dVar35;
  double dVar36;
  double dVar37;
  double dVar38;
  double dVar39;
  double dVar40;
  ulonglong uVar41;
  int local_f0;
  undefined4 uStack_ec;
  char *local_e8;
  int local_b0;
  undefined4 uStack_ac;
  int local_a8;
  undefined4 uStack_a4;
  int *local_a0 [2];
  char *local_98 [2];
  undefined4 local_90;
  int local_8c;
  int local_88;
  int local_84;
  int local_80;
  char acStack_7c [64];
  int local_3c;
  
  piVar22 = *(int **)(DAT_00011654 + 0x110d4 + DAT_00011658);
  local_3c = *piVar22;
  local_a0[0] = (int *)0x0;
  local_98[0] = (char *)0x0;
  local_90 = 0;
  if (param_8 != 0 && param_6 != (void *)0x0) {
    iVar21 = FUN_00010f78(&local_90);
    if (iVar21 == 0) {
      pthread_mutex_lock((pthread_mutex_t *)(DAT_00011664 + 0x11140));
      local_b0 = param_1;
      local_a8 = param_2;
      local_8c = iVar21;
      iVar5 = FUN_00010f78(&local_8c);
      iVar21 = DAT_00011670;
      if (iVar5 == 0) {
        iVar33 = -1;
        iVar24 = DAT_00011668 + 70000;
        iVar6 = DAT_0001166c + 0x11172;
        piVar28 = (int *)(DAT_00011670 + 0x11176);
        for (iVar5 = 0; iVar25 = *piVar28, iVar5 < iVar25; iVar5 = iVar5 + 1) {
          iVar25 = iVar5 * 4;
          puVar9 = *(undefined4 **)(*(int *)(iVar21 + 0x1117a) + iVar5 * 4);
          if (((((puVar9 != (undefined4 *)0x0) && ((void *)puVar9[5] == param_6)) &&
               (puVar9[7] == param_4)) && ((puVar9[8] == param_5 && (puVar9[9] == local_a8)))) &&
             (puVar9[10] == local_b0)) {
            if (puVar9[1] == param_8) goto LAB_00011516;
            _Var10 = getpid();
            __android_log_print(3,iVar24,iVar6,_Var10,
                                *(undefined4 *)(*(int *)(*(int *)(iVar21 + 0x1117a) + iVar25) + 4),
                                param_8);
            FUN_00010f02(*(undefined4 *)(*(int *)(iVar21 + 0x1117a) + iVar25));
            *(undefined4 *)(*(int *)(iVar21 + 0x1117a) + iVar25) = 0;
          }
          if (*(int *)(*(int *)(DAT_00011674 + 0x111e8) + iVar25) == 0 && iVar33 == -1) {
            iVar33 = iVar5;
          }
        }
        if (iVar33 == -1) {
          pvVar7 = realloc(*(void **)(iVar21 + 0x1117a),(iVar25 + 5) * 4);
          if (pvVar7 != (void *)0x0) {
            memset((void *)((int)pvVar7 + iVar25 * 4),0,0x14);
            *piVar28 = iVar25 + 5;
            *(void **)(iVar21 + 0x1117a) = pvVar7;
            iVar33 = iVar25;
            goto LAB_00011260;
          }
          piVar28 = (int *)__get_errno_ptr();
          iVar21 = *piVar28;
          pcVar8 = strerror(iVar21);
          __android_log_print(6,DAT_00011678 + 0x11240,DAT_0001167c + 0x11242,iVar21,pcVar8);
          iVar21 = -*piVar28;
          puVar9 = (undefined4 *)0x0;
LAB_000114f0:
          if (iVar21 != 0) goto LAB_000114f2;
        }
        else {
LAB_00011260:
          iVar21 = *(int *)(DAT_00011680 + 0x11270);
          puVar9 = calloc(1,0x2c);
          *(undefined4 **)(iVar21 + iVar33 * 4) = puVar9;
          if (puVar9 == (undefined4 *)0x0) {
            piVar28 = (int *)__get_errno_ptr();
            iVar21 = *piVar28;
            pcVar8 = strerror(iVar21);
            __android_log_print(6,DAT_00011684 + 0x11294,DAT_00011688 + 0x11296,iVar21,pcVar8);
            iVar21 = -*piVar28;
            goto LAB_000114f0;
          }
          iVar21 = screen_create_window(puVar9,local_8c);
          if (iVar21 != 0) {
            piVar28 = (int *)__get_errno_ptr();
            iVar5 = *piVar28;
            iVar21 = -iVar5;
            pcVar8 = strerror(iVar5);
            __android_log_print(6,DAT_0001168c + 0x112c2,DAT_00011690 + 0x112c4,iVar5,pcVar8);
            goto LAB_000114f0;
          }
          iVar21 = screen_set_window_property_iv(*puVar9,0xe,&local_a8);
          if (iVar21 != 0) {
            piVar28 = (int *)__get_errno_ptr();
            iVar6 = *piVar28;
            iVar21 = -iVar6;
            pcVar8 = strerror(iVar6);
            iVar5 = DAT_00011694 + 0x112ee;
            iVar33 = DAT_00011698 + 0x112f0;
LAB_0001136e:
            __android_log_print(6,iVar5,iVar33,iVar6,pcVar8);
LAB_000113d2:
            FUN_00010f02(puVar9);
            goto LAB_000114f0;
          }
          iVar21 = screen_set_window_property_iv(*puVar9,0x30,&local_b0);
          if (iVar21 != 0) {
            piVar28 = (int *)__get_errno_ptr();
            iVar6 = *piVar28;
            iVar21 = -iVar6;
            pcVar8 = strerror(iVar6);
            iVar5 = DAT_0001169c + 0x11316;
            iVar33 = DAT_000116a0 + 0x11318;
            goto LAB_0001136e;
          }
          local_80 = param_5;
          local_84 = param_4;
          iVar21 = screen_set_window_property_iv(*puVar9,5,&local_84);
          if (iVar21 != 0) {
            piVar28 = (int *)__get_errno_ptr();
            iVar6 = *piVar28;
            iVar21 = -iVar6;
            pcVar8 = strerror(iVar6);
            iVar5 = DAT_000116a4 + 0x11346;
            iVar33 = DAT_000116a8 + 0x11348;
            goto LAB_0001136e;
          }
          iVar21 = screen_set_window_property_iv(*puVar9,0x2a,&local_84);
          if (iVar21 != 0) {
            piVar28 = (int *)__get_errno_ptr();
            iVar6 = *piVar28;
            iVar21 = -iVar6;
            pcVar8 = strerror(iVar6);
            iVar5 = DAT_000116ac + 0x1136e;
            iVar33 = DAT_000116b0 + 0x11370;
            goto LAB_0001136e;
          }
          iVar21 = screen_create_window_buffers(*puVar9,param_8);
          if (iVar21 != 0) {
            piVar28 = (int *)__get_errno_ptr();
            iVar6 = *piVar28;
            pcVar8 = strerror(iVar6);
            iVar5 = DAT_000116b4 + 0x1139c;
            iVar33 = DAT_000116b8 + 0x1139e;
LAB_000113cc:
            iVar21 = -iVar6;
            __android_log_print(6,iVar5,iVar33,iVar6,pcVar8,param_8,param_4,param_5);
            goto LAB_000113d2;
          }
          local_88 = iVar21;
          iVar21 = screen_set_window_property_iv(*puVar9,0x33,&local_88);
          if (iVar21 != 0) {
            piVar28 = (int *)__get_errno_ptr();
            iVar6 = *piVar28;
            pcVar8 = strerror(iVar6);
            iVar5 = DAT_000116bc + 0x113cc;
            iVar33 = DAT_000116c0 + 0x113ce;
            goto LAB_000113cc;
          }
          puVar9[1] = param_8;
          puVar20 = mmap64((void *)0x0,param_8 << 2,0x300,DAT_00011650,-1,0);
          if (puVar20 == (undefined4 *)0xffffffff) {
            piVar28 = (int *)__get_errno_ptr();
            iVar21 = *piVar28;
            pcVar8 = strerror(iVar21);
            __android_log_print(6,DAT_000116c4 + 0x11420,DAT_000116c8 + 0x11422,iVar21,pcVar8);
            if (iVar21 == 0) goto LAB_00011450;
            iVar33 = *piVar28;
            pcVar8 = strerror(iVar33);
            iVar21 = DAT_000116cc + 0x1144e;
            iVar5 = DAT_000116d0 + 0x11450;
LAB_0001149a:
            __android_log_print(6,iVar21,iVar5,iVar33,pcVar8);
            FUN_00010f02(puVar9);
            goto LAB_000114f2;
          }
          puVar26 = puVar20;
          for (iVar21 = 0; iVar21 < (int)param_8; iVar21 = iVar21 + 1) {
            *puVar26 = 0;
            puVar26 = puVar26 + 1;
          }
          DataMemoryBarrier(0x1f);
          puVar9[3] = puVar20;
LAB_00011450:
          pvVar7 = calloc(param_8,4);
          puVar9[2] = pvVar7;
          if (pvVar7 == (void *)0x0) {
            piVar28 = (int *)__get_errno_ptr();
            iVar33 = *piVar28;
            pcVar8 = strerror(iVar33);
            iVar21 = DAT_000116d4 + 0x11476;
            iVar5 = DAT_000116d8 + 0x11478;
            goto LAB_0001149a;
          }
          iVar21 = screen_get_window_property_pv(*puVar9,0x25,pvVar7);
          if (iVar21 != 0) {
            piVar28 = (int *)__get_errno_ptr();
            iVar33 = *piVar28;
            pcVar8 = strerror(iVar33);
            iVar21 = DAT_000116dc + 0x1149a;
            iVar5 = DAT_000116e0 + 0x1149c;
            goto LAB_0001149a;
          }
          puVar9[7] = param_4;
          puVar9[10] = local_b0;
          puVar9[8] = param_5;
          puVar9[6] = param_7;
          puVar9[9] = local_a8;
          puVar9[5] = param_6;
          _Var10 = getpid();
          __android_log_print(3,DAT_000116e4 + 0x114e2,DAT_000116e8 + 0x114ec,_Var10,puVar9,*puVar9,
                              param_4,param_5,local_a8,local_b0,param_6);
        }
LAB_00011516:
        pthread_mutex_unlock((pthread_mutex_t *)(DAT_000116f8 + 0x1151c));
        for (iVar21 = 0; iVar21 < (int)puVar9[1]; iVar21 = iVar21 + 1) {
          iVar5 = iVar21 * 4;
          piVar28 = (int *)(puVar9[3] + iVar5);
          do {
            ExclusiveAccess(piVar28);
            iVar33 = *piVar28;
            bVar2 = false;
            if (iVar33 == 0) {
              bVar1 = (bool)hasExclusiveAccess(piVar28);
              bVar2 = true;
              if (bVar1) {
                bVar2 = false;
                *piVar28 = 1;
              }
            }
          } while (bVar2);
          if (iVar33 == 0) {
LAB_00011560:
            if (*(int *)(puVar9[2] + iVar5) != 0) {
              iVar33 = screen_get_buffer_property_pv(*(int *)(puVar9[2] + iVar5),0x71,local_a0);
              piVar11 = local_a0[0];
              iVar21 = DAT_00011978;
              if (iVar33 != 0) {
                piVar11 = (int *)__get_errno_ptr();
                iVar21 = *piVar11;
                DataMemoryBarrier(0x1f);
                do {
                  ExclusiveAccess(piVar28);
                  bVar2 = (bool)hasExclusiveAccess(piVar28);
                } while (!bVar2);
                *piVar28 = *piVar28 + -1;
                pthread_mutex_lock((pthread_mutex_t *)(DAT_00011704 + 0x115b2));
                iVar5 = FUN_00010ee0(puVar9);
                if (iVar5 == 0) {
                  FUN_00010f02(puVar9);
                }
                pthread_mutex_unlock((pthread_mutex_t *)(DAT_00011708 + 0x115c8));
                __android_log_print(6,DAT_0001170c + 0x115d6,DAT_00011710 + 0x115d8,iVar21);
                iVar21 = -iVar21;
                goto LAB_00011f74;
              }
              if (((*local_a0[0] < param_4) || (local_a0[0][1] < param_5)) ||
                 (local_a0[0][2] != param_2)) {
                DataMemoryBarrier(0x1f);
                do {
                  ExclusiveAccess(piVar28);
                  bVar2 = (bool)hasExclusiveAccess(piVar28);
                } while (!bVar2);
                *piVar28 = *piVar28 + -1;
                pthread_mutex_lock((pthread_mutex_t *)(DAT_00011714 + 0x11612));
                iVar21 = FUN_00010ee0(puVar9);
                if (iVar21 == 0) {
                  FUN_00010f02(puVar9);
                }
                pthread_mutex_unlock((pthread_mutex_t *)(DAT_00011718 + 0x11628));
                __android_log_print(6,DAT_0001171c + 0x11636,DAT_00011720 + 0x11648,*local_a0[0],
                                    local_a0[0][1],param_4,param_5,local_a0[0][2],param_2);
                goto LAB_00011f54;
              }
              memcpy(param_9,local_a0[0],0x58);
              dVar4 = DAT_00011970;
              dVar3 = DAT_00011968;
              uVar12 = __aeabi_idiv(piVar11[0xc] << 3,param_3);
              pcVar8 = *(char **)(param_9 + 0x70);
              *(undefined4 *)(param_9 + 0x5c) = uVar12;
              pcVar32 = *(code **)(param_9 + 0x6c);
              iVar33 = 6;
              tVar13 = time((time_t *)0x0);
              _Var10 = getpid();
              srand(_Var10 + tVar13);
              goto LAB_00011764;
            }
            break;
          }
          do {
            ExclusiveAccess(piVar28);
            iVar33 = *piVar28;
            bVar2 = false;
            if (iVar33 == 1) {
              bVar1 = (bool)hasExclusiveAccess(piVar28);
              bVar2 = true;
              if (bVar1) {
                bVar2 = false;
                *piVar28 = 2;
              }
            }
          } while (bVar2);
          if (iVar33 == 1) goto LAB_00011560;
        }
        __android_log_print(6,DAT_000116fc + 0x1157e,DAT_00011700 + 0x11580,puVar9[1]);
      }
      else {
LAB_000114f2:
        _Var10 = getpid();
        __android_log_print(6,DAT_000116ec + 0x11502,DAT_000116f0 + 0x11504,_Var10);
        pthread_mutex_unlock((pthread_mutex_t *)(DAT_000116f4 + 0x1150c));
      }
    }
    iVar21 = -0xc;
    goto LAB_00011f74;
  }
  __android_log_print(6,DAT_0001165c + 0x1111e,DAT_00011660 + 0x11124,param_6,param_8);
  goto LAB_00011f54;
LAB_00011b16:
  if (pcVar31 + *(int *)(param_9 + 0x38) <= local_e8) goto code_r0x00011b22;
  pcVar8 = (char *)mem_offset64(local_e8,0xffffffff,1,&local_b0,0);
  if (pcVar8 != (char *)0x0) {
    puVar20 = (undefined4 *)__get_errno_ptr();
    local_f0 = local_b0;
    pcVar29 = (char *)*puVar20;
    __errnum = (char *)(*(int *)(param_9 + 0x20) + *(int *)(param_9 + 0x24));
    pcVar31 = strerror((int)pcVar29);
    _Var10 = getpid();
    iVar33 = DAT_00011c3c + 0x11b04;
    iVar21 = DAT_00011c40 + 0x11b0e;
    pcVar8 = pcVar23;
    uStack_ec = uStack_ac;
    goto LAB_00011bd4;
  }
  if ((__errnum == (char *)0x0) ||
     (uVar41 = VectorAdd(CONCAT44(uStack_ec,local_f0),DAT_00011c30,8),
     uVar41 = CONCAT44(uStack_ac,local_b0) ^ uVar41, (int)uVar41 == 0 && (int)(uVar41 >> 0x20) == 0)
     ) {
    __errnum = __errnum + 0x1000;
  }
  else {
    pcVar23 = pcVar8;
    iVar24 = shm_ctl_special(__fd,0x402,local_f0,uStack_ec,__errnum,0,9);
    uVar12 = uStack_ac;
    iVar6 = local_b0;
    if (iVar24 != 0) {
      iVar24 = *(int *)(param_9 + 0x20);
      iVar25 = *(int *)(param_9 + 0x24);
      piVar11 = (int *)__get_errno_ptr();
      iVar14 = *piVar11;
      pcVar29 = strerror(iVar14);
      _Var10 = getpid();
      __android_log_print(6,iVar21,iVar33,__fd,iVar24 + iVar25,pcVar23,iVar6,uVar12,iVar14,pcVar29,
                          _Var10);
      iVar24 = shm_ctl(__fd,0x82,local_f0,uStack_ec,__errnum,0);
      iVar6 = local_b0;
      pcVar23 = pcVar8;
      if (iVar24 != 0) {
        pcVar29 = (char *)*piVar11;
        __errnum = (char *)(*(int *)(param_9 + 0x20) + *(int *)(param_9 + 0x24));
        pcVar23 = strerror((int)pcVar29);
        _Var10 = getpid();
        __android_log_print(6,iVar21,DAT_00011c38 + 0x11a90,__fd,__errnum,pcVar8,iVar6,uStack_ac,
                            pcVar29,pcVar23,_Var10);
        shm_unlink(acStack_7c);
        close((int)__fd);
        goto LAB_00011e70;
      }
    }
    __errnum = (char *)0x1000;
    lseek64((int)__fd,(ulonglong)(uint)((int)local_e8 - *(int *)(param_9 + 0x38)),0);
    local_f0 = local_b0;
    uStack_ec = uStack_ac;
  }
  local_e8 = local_e8 + 0x1000;
  goto LAB_00011b16;
code_r0x00011b22:
  if (__errnum == (char *)0x0) {
LAB_00011d30:
    pcVar8 = pcVar23;
    local_98[0] = pcVar31;
LAB_00011d34:
    if (puVar9[3] != 0) {
      iVar33 = puVar9[1];
      lseek64((int)__fd,(longlong)(int)local_98[0],0);
      iVar21 = mem_offset64(puVar9[3],0xffffffff,1,&local_a8,0);
      if (iVar21 != 0) {
        puVar20 = (undefined4 *)__get_errno_ptr();
        pcVar29 = (char *)*puVar20;
        __errnum = strerror((int)pcVar29);
        pcVar8 = (char *)getpid();
        __android_log_print(6,DAT_00011fa4 + 0x11d82,DAT_00011fa8 + 0x11d88,pcVar29,__errnum,pcVar8)
        ;
        shm_unlink(acStack_7c);
        close((int)__fd);
        goto LAB_00011e70;
      }
      uVar30 = iVar33 * 4 + 0xfff;
      __errnum = (char *)(uVar30 & 0xfffff000);
      pcVar8 = (char *)((int)uVar30 >> 0x1f);
      pcVar23 = pcVar8;
      iVar33 = shm_ctl_special(__fd,2,local_a8,uStack_a4,__errnum,pcVar8,9);
      uVar12 = uStack_a4;
      iVar21 = local_a8;
      if (iVar33 != 0) {
        piVar11 = (int *)__get_errno_ptr();
        iVar33 = *piVar11;
        pcVar31 = strerror(iVar33);
        _Var10 = getpid();
        iVar6 = DAT_00011fac + 0x11df6;
        __android_log_print(6,iVar6,DAT_00011fb0 + 0x11e10,__fd,__errnum,pcVar23,iVar21,uVar12,
                            iVar33,pcVar31,_Var10);
        iVar33 = shm_ctl(__fd,2,local_a8,uStack_a4,__errnum,pcVar8);
        iVar21 = local_a8;
        pcVar23 = pcVar8;
        if (iVar33 != 0) {
          pcVar29 = (char *)*piVar11;
          pcVar23 = strerror((int)pcVar29);
          _Var10 = getpid();
          __android_log_print(6,iVar6,DAT_00011fb4 + 0x11e5c,__fd,__errnum,pcVar8,iVar21,uStack_a4,
                              pcVar29,pcVar23,_Var10);
          shm_unlink(acStack_7c);
          close((int)__fd);
          goto LAB_00011e70;
        }
      }
      pcVar8 = pcVar23;
      *(char **)(param_9 + 100) = local_98[0] + iVar5;
    }
    pcVar31 = (char *)(*(int *)(param_9 + 0x20) + *(int *)(param_9 + 0x24));
    pcVar23 = mmap64((void *)0x0,(size_t)pcVar31,0x300,1,(int)__fd,
                     (longlong)*(int *)(param_9 + 0x60));
    if (pcVar23 == (char *)0xffffffff) {
      piVar11 = (int *)__get_errno_ptr();
      iVar21 = *piVar11;
      pcVar29 = (char *)-iVar21;
      __errnum = strerror(iVar21);
      __android_log_print(6,DAT_00011fc0 + 0x11f04,DAT_00011fc4 + 0x11f06,iVar21,__errnum);
      shm_unlink(acStack_7c);
      goto LAB_00011f0e;
    }
    shm_unlink(acStack_7c);
    iVar21 = mlock(pcVar23,(size_t)pcVar31);
    if (iVar21 == -1) {
      piVar11 = (int *)__get_errno_ptr();
      pcVar29 = (char *)-*piVar11;
      pcVar8 = strerror(*piVar11);
      __errnum = pcVar31;
      __android_log_print(6,DAT_00011fb8 + 0x11ece,DAT_00011fbc + 0x11ed2,pcVar23,pcVar31,pcVar8);
      munmap(pcVar23,(size_t)pcVar31);
      close((int)__fd);
      goto LAB_00011f0e;
    }
  }
  else {
    pcVar23 = (char *)0x0;
    iVar21 = shm_ctl_special(__fd,0x402,local_f0,uStack_ec,__errnum,0,9);
    if (iVar21 == 0) {
LAB_00011bea:
      if (__errnum != pcVar31) {
        *(uint *)(param_9 + 0x10) = *(uint *)(param_9 + 0x10) & 0xfffffffd;
      }
      goto LAB_00011d30;
    }
    piVar11 = (int *)__get_errno_ptr();
    iVar21 = *piVar11;
    pcVar8 = strerror(iVar21);
    _Var10 = getpid();
    iVar33 = DAT_00011c44 + 0x11b72;
    __android_log_print(6,iVar33,DAT_00011c48 + 0x11b8e,__fd,__errnum,pcVar23,local_f0,uStack_ec,
                        iVar21,pcVar8,_Var10);
    pcVar23 = (char *)0x0;
    iVar21 = shm_ctl(__fd,0x482,local_b0,uStack_ac,__errnum,0);
    if (iVar21 == 0) goto LAB_00011bea;
    pcVar29 = (char *)*piVar11;
    pcVar31 = strerror((int)pcVar29);
    _Var10 = getpid();
    iVar21 = DAT_00011c4c + 0x11bd2;
    pcVar8 = pcVar23;
LAB_00011bd4:
    __android_log_print(6,iVar33,iVar21,__fd,__errnum,pcVar8,local_f0,uStack_ec,pcVar29,pcVar31,
                        _Var10);
    shm_unlink(acStack_7c);
    close((int)__fd);
LAB_00011e70:
    pcVar31 = (char *)0x0;
    pcVar23 = pcVar31;
LAB_00011f0e:
    __fd = pcVar29;
    if ((int)pcVar29 < 0) goto LAB_00011f12;
  }
  iVar21 = 0;
  *(char **)(param_9 + 0x38) = pcVar23;
  *(char **)(param_9 + 0x20) = pcVar31;
  *(undefined4 *)(param_9 + 0x24) = 0;
  *(undefined4 **)(param_9 + 0x68) = puVar9;
  *(char **)(param_9 + 0x58) = __fd;
  puVar9[4] = puVar9[4] + 1;
  goto LAB_00011f74;
  while( true ) {
    puVar20 = (undefined4 *)__get_errno_ptr();
    __errnum = (char *)*puVar20;
    if ((__errnum != (char *)0x2 && __errnum != (char *)0x11) || (iVar33 = iVar33 + -1, iVar33 == 0)
       ) break;
LAB_00011764:
    _Var10 = getpid();
    iVar6 = gettid();
    iVar24 = rand();
    iVar25 = rand();
    iVar14 = rand();
    iVar15 = rand();
    iVar16 = rand();
    iVar17 = rand();
    iVar18 = rand();
    iVar19 = rand();
    dVar34 = (double)VectorSignedToFloat(iVar24,(byte)(in_fpscr >> 0x16) & 3);
    iVar24 = DAT_0001197c + 0x117ae;
    dVar35 = (double)VectorSignedToFloat(iVar25,(byte)(in_fpscr >> 0x16) & 3);
    dVar36 = (double)VectorSignedToFloat(iVar14,(byte)(in_fpscr >> 0x16) & 3);
    param5 = *(uchar *)(iVar24 + (int)(longlong)(dVar35 * dVar3 * dVar4));
    pcVar23 = (char *)(int)(char)param5;
    dVar35 = (double)VectorSignedToFloat(iVar15,(byte)(in_fpscr >> 0x16) & 3);
    dVar37 = (double)VectorSignedToFloat(iVar16,(byte)(in_fpscr >> 0x16) & 3);
    dVar38 = (double)VectorSignedToFloat(iVar17,(byte)(in_fpscr >> 0x16) & 3);
    dVar39 = (double)VectorSignedToFloat(iVar18,(byte)(in_fpscr >> 0x16) & 3);
    dVar40 = (double)VectorSignedToFloat(iVar19,(byte)(in_fpscr >> 0x16) & 3);
    snprintf(acStack_7c,0x40,(char *)(iVar21 + 0x1173a),iVar6 + _Var10,
             *(uchar *)(iVar24 + (int)(longlong)(dVar34 * dVar3 * dVar4)),param5,
             *(uchar *)(iVar24 + (int)(longlong)(dVar36 * dVar3 * dVar4)),
             *(uchar *)(iVar24 + (int)(longlong)(dVar35 * dVar3 * dVar4)),
             *(uchar *)(iVar24 + (int)(longlong)(dVar37 * dVar3 * dVar4)),
             *(uchar *)(iVar24 + (int)(longlong)(dVar38 * dVar3 * dVar4)),
             *(uchar *)(iVar24 + (int)(longlong)(dVar39 * dVar3 * dVar4)),
             *(uchar *)(iVar24 + (int)(longlong)(dVar40 * dVar3 * dVar4)));
    __fd = (char *)shm_open(acStack_7c,0x502,0x180);
    if (-1 < (int)__fd) {
      pcVar31 = (char *)(*(int *)(param_9 + 0x20) + *(int *)(param_9 + 0x24) + 0xfffU & 0xfffff000);
      if ((pcVar8 == (char *)0x0) && (*(int *)(param_9 + 0x10) << 0x1e < 0)) {
        pcVar23 = pcVar8;
        iVar21 = shm_ctl_special(__fd,0x402,*(undefined4 *)(param_9 + 0x28),
                                 *(undefined4 *)(param_9 + 0x2c),pcVar31,0,9);
        if (iVar21 == 0) goto LAB_00011d30;
        iVar21 = *(int *)(param_9 + 0x20);
        iVar33 = *(int *)(param_9 + 0x24);
        uVar12 = *(undefined4 *)(param_9 + 0x28);
        uVar27 = *(undefined4 *)(param_9 + 0x2c);
        piVar11 = (int *)__get_errno_ptr();
        iVar24 = *piVar11;
        pcVar29 = strerror(iVar24);
        _Var10 = getpid();
        iVar6 = DAT_00011f98 + 0x11ca8;
        __android_log_print(6,iVar6,DAT_00011f9c + 0x11cc2,__fd,iVar21 + iVar33,pcVar23,uVar12,
                            uVar27,iVar24,pcVar29,_Var10);
        iVar21 = shm_ctl(__fd,0x482,*(undefined4 *)(param_9 + 0x28),*(undefined4 *)(param_9 + 0x2c),
                         pcVar31,0);
        pcVar23 = pcVar8;
        if (iVar21 == 0) goto LAB_00011d30;
        pcVar29 = (char *)*piVar11;
        __errnum = (char *)(*(int *)(param_9 + 0x20) + *(int *)(param_9 + 0x24));
        uVar12 = *(undefined4 *)(param_9 + 0x28);
        uVar27 = *(undefined4 *)(param_9 + 0x2c);
        pcVar23 = strerror((int)pcVar29);
        _Var10 = getpid();
        __android_log_print(6,iVar6,DAT_00011fa0 + 0x11d1c,__fd,__errnum,pcVar8,uVar12,uVar27,
                            pcVar29,pcVar23,_Var10);
        shm_unlink(acStack_7c);
        close((int)__fd);
        goto LAB_00011e70;
      }
      if (pcVar32 != (code *)0x0) {
        pcVar23 = __fd;
        pcVar29 = (char *)(*pcVar32)(*(undefined4 *)(param_9 + 0x28),*(undefined4 *)(param_9 + 0x2c)
                                     ,param_9 + 0x60,*(undefined4 *)(param_9 + 0x38),local_98,__fd,
                                     pcVar31,*(undefined4 *)param_9,*(undefined4 *)(param_9 + 4),
                                     param_9 + 0x44);
        if (pcVar29 != (char *)0xffffffd0) {
          pcVar8 = pcVar23;
          if (pcVar29 == (char *)0x0) goto LAB_00011d34;
          pcVar8 = strerror((int)pcVar29);
          _Var10 = getpid();
          __errnum = pcVar29;
          __android_log_print(6,DAT_00011c50 + 0x11c12,DAT_00011c54 + 0x11c18,__fd,pcVar29,pcVar8,
                              _Var10);
          shm_unlink(acStack_7c);
          close((int)__fd);
          goto LAB_00011e70;
        }
      }
      local_f0 = *(int *)(param_9 + 0x28);
      uStack_ec = *(undefined4 *)(param_9 + 0x2c);
      __errnum = (char *)0x0;
      local_e8 = *(char **)(param_9 + 0x38);
      iVar21 = DAT_00011988 + 0x11954;
      iVar33 = DAT_0001198c + 0x11956;
      goto LAB_00011b16;
    }
  }
  pcVar8 = strerror((int)__errnum);
  pcVar29 = (char *)0xffffffea;
  __android_log_print(6,DAT_00011980 + 0x118d4,DAT_00011984 + 0x118d8,acStack_7c,__errnum,pcVar8);
LAB_00011f12:
  __android_log_print(6,DAT_00011fc8 + 0x11f1e,DAT_00011fcc + 0x11f20,pcVar29,__errnum,pcVar8);
  DataMemoryBarrier(0x1f);
  do {
    ExclusiveAccess(piVar28);
    bVar2 = (bool)hasExclusiveAccess(piVar28);
  } while (!bVar2);
  *piVar28 = *piVar28 + -1;
  pthread_mutex_lock((pthread_mutex_t *)(DAT_00011fd0 + 0x11f3c));
  iVar21 = FUN_00010ee0(puVar9);
  if (iVar21 == 0) {
    FUN_00010f02(puVar9);
  }
  pthread_mutex_unlock((pthread_mutex_t *)(DAT_00011fd4 + 0x11f52));
LAB_00011f54:
  iVar21 = -0x16;
LAB_00011f74:
  if (local_3c != *piVar22) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(iVar21);
  }
  return;
}


/* ==== gralloc_free_screen_buffer @ 00011fd8 size=346 ==== */

/* gralloc_free_screen_buffer(int, long long) */

void gralloc_free_screen_buffer(int param_1,longlong param_2)

{
  bool bVar1;
  undefined4 uVar2;
  int iVar3;
  int *piVar4;
  __pid_t _Var5;
  int iVar6;
  int *piVar7;
  int iVar8;
  int iVar9;
  ulonglong uVar10;
  ulonglong uVar11;
  undefined4 local_38;
  undefined4 uStack_34;
  int local_2c;
  
  uVar10 = (param_2 & 0xffffffff00000000U) + (param_2 & 0xffffffffU);
  piVar7 = *(int **)(DAT_00012134 + 0x11ff2 + DAT_00012138);
  local_2c = *piVar7;
  pthread_mutex_lock((pthread_mutex_t *)(DAT_0001213c + 0x11ff6));
  piVar4 = *(int **)(DAT_00012140 + 0x12008);
  for (iVar6 = 0; iVar6 < *(int *)(DAT_00012140 + 0x12004); iVar6 = iVar6 + 1) {
    if ((*piVar4 != 0) && (*piVar4 == param_1)) goto LAB_000120d0;
    piVar4 = piVar4 + 1;
  }
  if (iVar6 == *(int *)(DAT_00012140 + 0x12004)) {
    __android_log_print(6,DAT_00012144 + 0x1202c,DAT_00012148 + 0x1202e,param_1,uVar10);
    pthread_mutex_unlock((pthread_mutex_t *)(DAT_0001214c + 0x12036));
    uVar2 = 0xffffffea;
LAB_0001211a:
    if (local_2c != *piVar7) {
                    /* WARNING: Subroutine does not return */
      __stack_chk_fail(uVar2);
    }
    return;
  }
LAB_000120d0:
  iVar6 = 0;
  iVar8 = DAT_00012158 + 0x120dc;
  iVar9 = DAT_0001215c + 0x120de;
  do {
    if (*(int *)(param_1 + 4) <= iVar6) goto LAB_000120e2;
    iVar3 = screen_get_buffer_property_llv
                      (*(undefined4 *)(*(int *)(param_1 + 8) + iVar6 * 4),0x37,&local_38);
    if (iVar3 == 0) {
      uVar11 = CONCAT44(uStack_34,local_38) ^ uVar10;
      if ((int)uVar11 == 0 && (int)(uVar11 >> 0x20) == 0) {
        piVar4 = (int *)(*(int *)(param_1 + 0xc) + iVar6 * 4);
        DataMemoryBarrier(0x1f);
        do {
          ExclusiveAccess(piVar4);
          iVar8 = *piVar4;
          bVar1 = (bool)hasExclusiveAccess(piVar4);
        } while (!bVar1);
        *piVar4 = iVar8 + -1;
        iVar8 = iVar8 + -1;
        if (iVar8 < 0) {
          __android_log_print(6,DAT_00012150 + 0x120ba,DAT_00012154 + 0x120c0,
                              *(undefined4 *)(param_1 + 0x10),local_38,uStack_34,param_1,
                              *(undefined4 *)param_1,*(undefined4 *)(param_1 + 0x14),iVar6,iVar8,
                              *(undefined4 *)(param_1 + 0x10));
        }
        *(int *)(param_1 + 0x10) = *(int *)(param_1 + 0x10) + -1;
LAB_000120e2:
        iVar6 = FUN_00010ee0(param_1);
        if ((iVar6 == 0) && (*(int *)(param_1 + 0x10) < 1)) {
          _Var5 = getpid();
          __android_log_print(3,DAT_00012160 + 0x12102,DAT_00012164 + 0x12104,param_1,_Var5);
          FUN_00010f02(param_1);
        }
        pthread_mutex_unlock((pthread_mutex_t *)(DAT_00012168 + 0x12112));
        gralloc_garbage_collect();
        uVar2 = 0;
        goto LAB_0001211a;
      }
    }
    else {
      piVar4 = (int *)__get_errno_ptr();
      iVar3 = *piVar4;
      strerror(iVar3);
      __android_log_print(6,iVar8,iVar9,iVar6,iVar3);
    }
    iVar6 = iVar6 + 1;
  } while( true );
}


/* ==== gralloc_register_screen_buffer @ 0001216c size=116 ==== */

/* gralloc_register_screen_buffer(int, long long, int) */

int gralloc_register_screen_buffer(int param_1,longlong param_2,int param_3)

{
  bool bVar1;
  int *piVar2;
  char *pcVar3;
  
  if (param_3 != 0 && param_2 != 0) {
    piVar2 = mmap64((void *)0x0,4,0x300,1,param_1,(longlong)param_3);
    if (piVar2 == (int *)0xffffffff) {
      piVar2 = (int *)__get_errno_ptr();
      pcVar3 = strerror(*piVar2);
      __android_log_print(6,DAT_000121e0 + 0x121b6,DAT_000121e4 + 0x121b8,pcVar3);
      return -*piVar2;
    }
    DataMemoryBarrier(0x1f);
    do {
      ExclusiveAccess(piVar2);
      bVar1 = (bool)hasExclusiveAccess(piVar2);
    } while (!bVar1);
    *piVar2 = *piVar2 + 1;
    munmap(piVar2,4);
  }
  return 0;
}


/* ==== gralloc_unregister_screen_buffer @ 000121e8 size=164 ==== */

/* gralloc_unregister_screen_buffer(int, long long, int) */

int gralloc_unregister_screen_buffer(int param_1,longlong param_2,int param_3)

{
  bool bVar1;
  int *piVar2;
  char *pcVar3;
  int iVar4;
  
  if (param_3 == 0 || param_2 == 0) {
    iVar4 = 0;
  }
  else {
    piVar2 = mmap64((void *)0x0,4,0x300,1,param_1,(longlong)param_3);
    if (piVar2 == (int *)0xffffffff) {
      piVar2 = (int *)__get_errno_ptr();
      pcVar3 = strerror(*piVar2);
      __android_log_print(6,DAT_0001228c + 0x1223e,DAT_00012290 + 0x12240,pcVar3);
      iVar4 = -*piVar2;
    }
    else {
      DataMemoryBarrier(0x1f);
      do {
        ExclusiveAccess(piVar2);
        iVar4 = *piVar2;
        bVar1 = (bool)hasExclusiveAccess(piVar2);
      } while (!bVar1);
      *piVar2 = iVar4 + -1;
      if (iVar4 + -1 < 0) {
        getpid();
        __android_log_print(6,DAT_00012294 + 0x12270,DAT_00012298 + 0x12274);
      }
      munmap(piVar2,4);
      iVar4 = 0;
    }
  }
  return iVar4;
}


/* ==== gralloc_free_buffers_with_context @ 0001229c size=190 ==== */

/* gralloc_free_buffers_with_context(void*) */

undefined4 gralloc_free_buffers_with_context(void *param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  undefined4 *puVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  
  iVar3 = DAT_00012368;
  iVar2 = DAT_00012364;
  iVar1 = DAT_00012360;
  pthread_mutex_lock((pthread_mutex_t *)(DAT_0001235c + 0x122b2));
  for (iVar7 = 0; iVar7 < *(int *)(iVar1 + 0x122bc); iVar7 = iVar7 + 1) {
    iVar5 = *(int *)(iVar1 + 0x122c0);
    iVar9 = iVar7 * 4;
    iVar4 = *(int *)(iVar5 + iVar7 * 4);
    if ((iVar4 != 0) && (*(void **)(iVar4 + 0x14) == param_1)) {
      iVar8 = *(int *)(iVar4 + 0x10);
      iVar4 = FUN_00010ee0();
      puVar6 = *(undefined4 **)(iVar5 + iVar9);
      __android_log_print(3,iVar2 + 0x122be,iVar3 + 0x122c0,puVar6[5],*puVar6,iVar8);
      if ((iVar4 != 0) || (0 < iVar8)) {
        puVar6 = *(undefined4 **)(*(int *)(DAT_0001236c + 0x12318) + iVar9);
        if (iVar4 != 0) {
          iVar4 = DAT_00012370 + 0x12326;
        }
        else {
          iVar4 = DAT_00012374 + 0x1232c;
        }
        __android_log_print(5,DAT_00012378 + 0x1233a,DAT_0001237c + 0x1233c,puVar6[5],*puVar6,iVar8,
                            iVar4);
      }
      else {
        FUN_00010f02(*(undefined4 *)(*(int *)(iVar1 + 0x122c0) + iVar9));
      }
    }
  }
  pthread_mutex_unlock((pthread_mutex_t *)(DAT_00012380 + 0x1234c));
  gralloc_garbage_collect();
  return 0;
}


/* ==== gralloc_from_native_usage @ 00012384 size=50 ==== */

/* gralloc_from_native_usage(int) */

uint gralloc_from_native_usage(int param_1)

{
  uint uVar1;
  
  uVar1 = param_1 & 2;
  if (param_1 << 0x1d < 0) {
    uVar1 = uVar1 | 0x20;
  }
  if ((param_1 & 0x38U) != 0) {
    uVar1 = uVar1 | 0x100;
  }
  if (param_1 << 0x18 < 0) {
    uVar1 = uVar1 | 0x100;
  }
  if (param_1 << 0x17 < 0) {
    uVar1 = uVar1 | 0x60000;
  }
  if (param_1 << 0x15 < 0) {
    uVar1 = uVar1 | 0x20000000;
  }
  return uVar1;
}


/* ==== _fini @ 000123b8 size=8 ==== */

void _fini(void)

{
  return;
}


