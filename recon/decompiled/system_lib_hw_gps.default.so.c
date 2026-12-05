/* decompiled from gps.default.so */
/* ==== _init @ 00010ea0 size=8 ==== */

int _init(EVP_PKEY_CTX *ctx)

{
  return (int)ctx;
}


/* ==== entry @ 00011140 size=56 ==== */

void processEntry entry(void)

{
  int iVar1;
  
  iVar1 = DAT_0001117c + 0x1114e;
  if (*(char *)(DAT_00011178 + 0x1114c) == '\0') {
    if (*(int *)(iVar1 + DAT_00011180) != 0) {
      __cxa_finalize(*(undefined4 *)(DAT_00011184 + 0x1115c));
    }
    if (*(int *)(iVar1 + DAT_00011188) != 0) {
      __deregister_frame_info(DAT_0001118c + 0x1116c);
    }
    *(undefined1 *)(DAT_00011190 + 0x11176) = 1;
  }
  return;
}


/* ==== _INIT_0 @ 00011194 size=44 ==== */

void _INIT_0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  code *pcVar2;
  int iVar3;
  
  iVar3 = DAT_000111c0 + 0x111a0;
  iVar1 = *(int *)(iVar3 + DAT_000111c4);
  if (iVar1 != 0) {
    __register_frame_info(DAT_000111c8 + 0x111aa,DAT_000111cc + 0x111ac,param_3,iVar1,param_4);
  }
  if ((*(int *)(DAT_000111d0 + 0x111b4) != 0) &&
     (pcVar2 = *(code **)(iVar3 + DAT_000111d4), pcVar2 != (code *)0x0)) {
    (*pcVar2)();
  }
  return;
}


/* ==== FUN_000111e8 @ 000111e8 size=44 ==== */

undefined4 FUN_000111e8(undefined4 param_1,undefined4 param_2,undefined4 *param_3)

{
  int iVar1;
  undefined4 *__s;
  undefined4 uVar2;
  
  __s = malloc(0x44);
  iVar1 = DAT_00011218;
  memset(__s,0,0x44);
  uVar2 = DAT_00011214;
  __s[2] = param_1;
  *__s = uVar2;
  uVar2 = *(undefined4 *)(iVar1 + 0x11208 + DAT_0001121c);
  *param_3 = __s;
  __s[0x10] = uVar2;
  return 0;
}


/* ==== FUN_00011220 @ 00011220 size=302 ==== */

void FUN_00011220(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  int *piVar5;
  uint in_fpscr;
  undefined8 uVar6;
  undefined8 uVar7;
  undefined4 uStack_18;
  int local_14;
  undefined4 uStack_10;
  
  iVar3 = DAT_00011358;
  piVar5 = *(int **)(DAT_00011350 + 0x1122c + DAT_00011354);
  local_14 = *piVar5;
  uStack_18 = param_1;
  uStack_10 = param_3;
  if (*(char *)(DAT_00011358 + 0x11252) == '\0') {
    iVar3 = lm_req_alloc(&uStack_18,1);
    if (iVar3 == 0) {
      iVar1 = lm_req_set_id(&uStack_18,DAT_00011398 + 0x11308);
      if (iVar1 == 0) {
LAB_0001131a:
        iVar1 = lm_send_request(DAT_000113a4 + 0x11336,&uStack_18);
        if (iVar1 == 0) {
          lm_req_free(&uStack_18);
          uVar2 = 0;
          goto LAB_00011340;
        }
        iVar3 = DAT_000113a8 + 0x11336;
        iVar4 = DAT_000113ac + 0x11338;
      }
      else {
        iVar3 = DAT_0001139c + 0x11318;
        iVar4 = DAT_000113a0 + 0x1131a;
      }
      goto LAB_00011268;
    }
    iVar3 = DAT_00011390 + 0x112fa;
    iVar1 = DAT_00011394 + 0x112fc;
LAB_000112fa:
    __android_log_print(6,iVar3,iVar1);
  }
  else {
    iVar1 = lm_req_alloc(&uStack_18,0);
    if (iVar1 != 0) {
      iVar3 = DAT_0001135c + 0x1124e;
      iVar1 = DAT_00011360 + 0x11250;
      goto LAB_000112fa;
    }
    uVar7 = lm_req_set_id(&uStack_18,DAT_00011364 + 0x11258);
    iVar1 = (int)uVar7;
    if (iVar1 == 0) {
      uVar6 = VectorUnsignedToFloat(*(undefined4 *)(iVar3 + 0x1124e),(byte)(in_fpscr >> 0x16) & 3);
      iVar1 = lm_loc_req_set_period
                        (&uStack_18,(int)((ulonglong)uVar7 >> 0x20),(int)uVar6,
                         (int)((ulonglong)uVar6 >> 0x20));
      if (iVar1 == 0) {
        iVar1 = lm_loc_req_set_flag(&uStack_18,3,1,0);
        if (iVar1 == 0) {
          iVar1 = lm_loc_req_set_provider_type(&uStack_18,1);
          if (iVar1 == 0) {
            iVar1 = lm_loc_req_set_flag(&uStack_18,0,*(undefined1 *)(iVar3 + 0x11253));
            if (iVar1 == 0) goto LAB_0001131a;
            iVar3 = DAT_00011388 + 0x112e6;
            iVar4 = DAT_0001138c + 0x112e8;
          }
          else {
            iVar3 = DAT_00011380 + 0x112ca;
            iVar4 = DAT_00011384 + 0x112cc;
          }
        }
        else {
          iVar3 = DAT_00011378 + 0x112b2;
          iVar4 = DAT_0001137c + 0x112b4;
        }
      }
      else {
        iVar3 = DAT_00011370 + 0x11298;
        iVar4 = DAT_00011374 + 0x1129a;
      }
    }
    else {
      iVar3 = DAT_00011368 + 0x11268;
      iVar4 = DAT_0001136c + 0x1126a;
    }
LAB_00011268:
    __android_log_print(6,iVar3,iVar4,iVar1);
    lm_req_free(&uStack_18);
  }
  uVar2 = 0xffffffff;
LAB_00011340:
  if (local_14 != *piVar5) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar2);
  }
  return;
}


/* ==== FUN_000113b0 @ 000113b0 size=234 ==== */

void FUN_000113b0(int param_1)

{
  ssize_t sVar1;
  int *piVar2;
  undefined4 uVar3;
  char *pcVar4;
  int iVar5;
  int *piVar6;
  int iVar7;
  undefined1 local_5f1;
  undefined1 auStack_5f0 [980];
  undefined1 auStack_21c [512];
  int local_1c;
  
  piVar6 = *(int **)(DAT_0001149c + 0x113c2 + DAT_000114a0);
  local_1c = *piVar6;
  pps_decoder_initialize(auStack_5f0,0);
  do {
    sVar1 = read(param_1,auStack_21c,0x1ff);
    if (sVar1 != -1) {
      auStack_21c[sVar1] = 0;
      iVar7 = pps_decoder_parse_pps_str(auStack_5f0,auStack_21c);
      if (iVar7 == 0) {
        iVar7 = pps_decoder_push(auStack_5f0,0);
        if (iVar7 != 0) {
          iVar7 = DAT_000114ac + 0x11422;
          iVar5 = DAT_000114b0 + 0x11424;
          goto LAB_00011422;
        }
        iVar5 = pps_decoder_get_bool(auStack_5f0,DAT_000114b4 + 0x11434,&local_5f1);
        iVar7 = DAT_000114b8;
        if (iVar5 != 0) {
LAB_00011450:
          pps_decoder_cleanup(auStack_5f0);
          uVar3 = 0;
          goto LAB_0001145e;
        }
        *(undefined1 *)(DAT_000114b8 + 0x11463) = local_5f1;
        if ((*(char *)(iVar7 + 0x11462) == '\0') || (iVar7 = FUN_00011220(), iVar7 == 0))
        goto LAB_00011450;
      }
      else {
        iVar7 = DAT_000114a4 + 0x1140e;
        iVar5 = DAT_000114a8 + 0x11410;
LAB_00011422:
        __android_log_print(6,iVar7,iVar5);
      }
      uVar3 = 0xffffffff;
      goto LAB_0001145e;
    }
    piVar2 = (int *)__get_errno_ptr();
    iVar7 = *piVar2;
  } while (iVar7 == 4);
  pcVar4 = strerror(iVar7);
  __android_log_print(6,DAT_000114bc + 0x1147c,DAT_000114c0 + 0x11480,DAT_000114c4 + 0x11482,iVar7,
                      pcVar4);
  uVar3 = 0xffffffff;
LAB_0001145e:
  if (local_1c != *piVar6) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar3);
  }
  return;
}


/* ==== control_thread @ 000114c8 size=1612 ==== */

/* WARNING: Removing unreachable block (ram,0x000116d2) */

void control_thread(void)

{
  ushort uVar1;
  int iVar2;
  int iVar3;
  uint *__ptr;
  uint *puVar4;
  int iVar5;
  int *piVar6;
  char *pcVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  uint uVar11;
  uint uVar12;
  uint uVar13;
  uint uVar14;
  uint uVar15;
  code *pcVar16;
  ssize_t __errnum;
  undefined4 *puVar17;
  float *pfVar18;
  int *piVar19;
  uint uVar20;
  int iVar21;
  void *__s;
  bool bVar22;
  undefined4 local_108;
  undefined2 local_104;
  undefined4 local_100;
  undefined4 uStack_fc;
  undefined4 local_f8;
  undefined4 uStack_f4;
  undefined4 local_f0;
  undefined4 uStack_ec;
  undefined4 local_e8;
  undefined4 uStack_e4;
  undefined4 local_e0;
  undefined4 uStack_dc;
  uint local_d8 [2];
  int local_d0 [2];
  uint local_c8 [2];
  undefined4 local_c0;
  size_t local_bc;
  ushort local_b8 [4];
  char local_af;
  char local_ae;
  char local_ad;
  fd_set fStack_ac;
  int local_2c;
  
  iVar10 = DAT_0001184c;
  piVar19 = *(int **)(DAT_00011844 + 0x114d6 + DAT_00011848);
  iVar21 = DAT_0001184c + 0x114f2;
  local_2c = *piVar19;
  local_c0 = 0;
  iVar3 = lm_get_num_fds(iVar21,&local_bc);
  if (iVar3 == 0) {
    __ptr = calloc(4,local_bc);
    if (__ptr == (uint *)0x0) {
      iVar10 = DAT_00011858 + 0x1151a;
      iVar21 = DAT_0001185c + 0x1151c;
      iVar3 = 0;
      goto LAB_0001151a;
    }
    iVar3 = lm_get_fds(iVar21,__ptr,local_bc,local_d8);
    if (iVar3 != 0) {
      iVar10 = DAT_00011860 + 0x1153a;
      iVar21 = DAT_00011864 + 0x1153c;
LAB_00011550:
      __android_log_print(6,iVar10,iVar21,iVar3);
      if (local_2c == *piVar19) {
        (*(code *)PTR_free_000140ac)(__ptr);
        return;
      }
      goto LAB_00011bbe;
    }
    iVar3 = lm_rep_alloc(&local_c0);
    iVar21 = DAT_00011874;
    if (iVar3 != 0) {
      iVar10 = DAT_00011868 + 0x11550;
      iVar21 = DAT_0001186c + 0x11552;
      goto LAB_00011550;
    }
    iVar3 = DAT_00011870 + 0x1158e;
    __s = (void *)(DAT_00011874 + 0x115b6);
    uVar20 = 0;
LAB_00011588:
    do {
      do {
        memset(&fStack_ac,0,0x80);
        puVar4 = __ptr;
        for (uVar11 = 0; uVar11 != local_d8[0]; uVar11 = uVar11 + 1) {
          uVar13 = *puVar4;
          uVar15 = uVar13 + 0x1f & (int)uVar13 >> 0x20;
          if (uVar11 < local_d8[0]) {
            uVar15 = uVar13;
          }
          uVar14 = DAT_00011840 & uVar13;
          if ((int)uVar14 < 0) {
            uVar14 = (uVar14 - 1 | 0xffffffe0) + 1;
          }
          if ((int)uVar20 < (int)uVar13) {
            uVar20 = uVar13;
          }
          fStack_ac.fds_bits[(int)uVar15 >> 5] =
               1 << (uVar14 & 0xff) | fStack_ac.fds_bits[(int)uVar15 >> 5];
          puVar4 = puVar4 + 1;
        }
        uVar13 = *(uint *)(iVar10 + 0x114ee);
        uVar14 = DAT_00011840 & uVar13;
        uVar15 = uVar13 + 0x1f & (int)uVar13 >> 0x20;
        if (uVar11 < local_d8[0]) {
          uVar15 = uVar13;
        }
        bVar22 = true;
        if ((int)uVar14 < 0) {
          uVar14 = uVar14 - 1 | 0xffffffe0;
          bVar22 = 0xfffffffe < uVar14;
          uVar14 = uVar14 + 1;
        }
        uVar12 = *(uint *)(iVar10 + 0x114f6);
        fStack_ac.fds_bits[(int)uVar15 >> 5] =
             1 << (uVar14 & 0xff) | fStack_ac.fds_bits[(int)uVar15 >> 5];
        uVar11 = uVar12 + 0x1f & (int)uVar12 >> 0x20;
        if (!bVar22) {
          uVar11 = uVar12;
        }
        uVar15 = DAT_00011840 & uVar12;
        if ((int)uVar15 < 0) {
          uVar15 = (uVar15 - 1 | 0xffffffe0) + 1;
        }
        if ((int)uVar13 <= (int)uVar12) {
          uVar13 = uVar12;
        }
        if ((int)uVar20 < (int)uVar13) {
          uVar20 = uVar13;
        }
        fStack_ac.fds_bits[(int)uVar11 >> 5] =
             1 << (uVar15 & 0xff) | fStack_ac.fds_bits[(int)uVar11 >> 5];
        iVar5 = select(uVar20 + 1,&fStack_ac,(fd_set *)0x0,(fd_set *)0x0,(timeval *)0x0);
        if (iVar5 == -1) {
          piVar6 = (int *)__get_errno_ptr();
          __errnum = *piVar6;
          pcVar7 = strerror(__errnum);
          iVar3 = DAT_0001187c + 0x116b2;
          iVar10 = DAT_00011880 + 0x116b4;
          iVar21 = DAT_00011878 + 0x116ba;
LAB_0001174e:
          __android_log_print(6,iVar3,iVar10,iVar21,__errnum,pcVar7);
          goto LAB_00011830;
        }
      } while (iVar5 == 0);
      uVar15 = *(uint *)(DAT_00011884 + 0x116d6);
      uVar11 = DAT_00011840 & uVar15;
      if ((int)uVar11 < 0) {
        uVar11 = (uVar11 - 1 | 0xffffffe0) + 1;
      }
      uVar11 = fStack_ac.fds_bits[(int)(uVar15 + 0x1f & (int)uVar15 >> 0x20) >> 5] >>
               (uVar11 & 0xff);
      if ((int)(uVar11 << 0x1f) < 0) {
        local_108 = 8;
        local_104 = 0;
        while (__errnum = read(uVar15,local_b8,2), iVar8 = DAT_000118ac, iVar5 = DAT_000118a4,
              __errnum == -1) {
          piVar6 = (int *)__get_errno_ptr();
          __errnum = *piVar6;
          if (__errnum != 4) {
            pcVar7 = strerror(__errnum);
            iVar3 = DAT_00011888 + 0x1172a;
            iVar10 = DAT_0001188c + 0x11730;
            iVar21 = DAT_00011890 + 0x11732;
            goto LAB_0001174c;
          }
        }
        if (__errnum != 2) {
          pcVar7 = (char *)0x2;
          iVar3 = DAT_00011894 + 0x11746;
          iVar10 = DAT_00011898 + 0x1174c;
          iVar21 = DAT_0001189c + 0x1174e;
LAB_0001174c:
          iVar21 = iVar21 + 0x20;
          goto LAB_0001174e;
        }
        if (local_b8[0] == 1) {
          *(undefined1 *)(DAT_000118ac + 0x117d4) = 0;
          iVar5 = FUN_00011220();
          if (iVar5 != 0) break;
          local_104 = 4;
          pcVar16 = *(code **)(*(int *)(iVar8 + 0x117b8) + 8);
          if (pcVar16 != (code *)0x0) {
            (*pcVar16)(&local_108);
          }
          local_104 = 2;
          iVar5 = DAT_000118b0 + 0x117da;
        }
        else {
          if (local_b8[0] != 0) {
            if (((local_b8[0] == 2) && (*(char *)(DAT_000118a0 + 0x1178a) != '\0')) &&
               (iVar5 = FUN_00011220(), iVar5 != 0)) break;
            goto LAB_00011588;
          }
          *(undefined1 *)(DAT_000118a4 + 0x117a6) = 1;
          iVar8 = FUN_00011220();
          if (iVar8 != 0) break;
          local_104 = 3;
          pcVar16 = *(code **)(*(int *)(iVar5 + 0x1178a) + 8);
          if (pcVar16 != (code *)0x0) {
            (*pcVar16)(&local_108);
          }
          local_104 = 1;
          iVar5 = DAT_000118a8 + 0x117ac;
        }
        puVar17 = &local_108;
        pcVar16 = *(code **)(*(int *)(iVar5 + 4) + 8);
        if (pcVar16 != (code *)0x0) {
LAB_00011b66:
          (*pcVar16)(puVar17);
        }
        goto LAB_00011588;
      }
      uVar13 = *(uint *)(DAT_000118b4 + 0x11806);
      uVar15 = uVar13 + 0x1f & (int)uVar13 >> 0x20;
      if ((uVar11 & 2) == 0) {
        uVar15 = uVar13;
      }
      uVar13 = DAT_00011840 & uVar13;
      if ((int)uVar13 < 0) {
        uVar13 = (uVar13 - 1 | 0xffffffe0) + 1;
      }
      if ((fStack_ac.fds_bits[(int)uVar15 >> 5] >> (uVar13 & 0xff) & 1U) == 0) {
        uVar11 = 0;
        puVar4 = __ptr;
LAB_00011b6c:
        if (uVar11 != local_d8[0]) {
          uVar13 = *puVar4;
          uVar15 = uVar13 + 0x1f & (int)uVar13 >> 0x20;
          if (uVar11 < local_d8[0]) {
            uVar15 = uVar13;
          }
          uVar13 = DAT_00011b74 & uVar13;
          if ((int)uVar13 < 0) {
            uVar13 = (uVar13 - 1 | 0xffffffe0) + 1;
          }
          if (-1 < (fStack_ac.fds_bits[(int)uVar15 >> 5] >> (uVar13 & 0xff)) << 0x1f)
          goto LAB_00011b6a;
          iVar5 = lm_get_reply(iVar3,&fStack_ac,&local_c0);
          if (((iVar5 == 0) &&
              (iVar8 = lm_rep_get_type(&local_c0,local_d0), iVar5 = DAT_00011b78, iVar8 == 0)) &&
             (local_d0[0] == 1)) {
            puVar17 = (undefined4 *)(DAT_00011b78 + 0x11920);
            memset(puVar17,0,0x38);
            *puVar17 = 0x38;
            iVar8 = lm_loc_rep_get_utc(&local_c0,&local_100);
            if (iVar8 == 0) {
              *(undefined4 *)(iVar5 + 0x11950) = local_100;
              *(undefined4 *)(iVar5 + 0x11954) = uStack_fc;
            }
            iVar8 = lm_loc_rep_get_latitude(&local_c0,&local_f8);
            iVar5 = DAT_00011b7c;
            if (iVar8 == 0) {
              uVar1 = *(ushort *)(DAT_00011b7c + 0x11950);
              *(undefined4 *)(DAT_00011b7c + 0x11954) = local_f8;
              *(undefined4 *)(iVar5 + 0x11958) = uStack_f4;
              *(ushort *)(iVar5 + 0x11950) = uVar1 | 1;
            }
            iVar8 = lm_loc_rep_get_longitude(&local_c0,&local_f8);
            iVar5 = DAT_00011b80;
            if (iVar8 == 0) {
              uVar1 = *(ushort *)(DAT_00011b80 + 0x1196e);
              *(undefined4 *)(DAT_00011b80 + 0x1197a) = local_f8;
              *(undefined4 *)(iVar5 + 0x1197e) = uStack_f4;
              *(ushort *)(iVar5 + 0x1196e) = uVar1 | 1;
            }
            iVar8 = lm_loc_rep_get_altitude(&local_c0,&local_f8);
            iVar5 = DAT_00011b84;
            if (iVar8 == 0) {
              uVar1 = *(ushort *)(DAT_00011b84 + 0x1198c);
              *(undefined4 *)(DAT_00011b84 + 0x119a0) = local_f8;
              *(undefined4 *)(iVar5 + 0x119a4) = uStack_f4;
              *(ushort *)(iVar5 + 0x1198c) = uVar1 | 2;
            }
            iVar8 = lm_loc_rep_get_accuracy(&local_c0,&local_f8);
            iVar5 = DAT_00011b88;
            if (iVar8 == 0) {
              *(ushort *)(DAT_00011b88 + 0x119aa) = *(ushort *)(DAT_00011b88 + 0x119aa) | 0x10;
              *(float *)(iVar5 + 0x119ce) = (float)(double)CONCAT44(uStack_f4,local_f8);
            }
            iVar8 = lm_loc_rep_get_heading(&local_c0,&local_f8);
            iVar5 = DAT_00011b8c;
            if (iVar8 == 0) {
              *(ushort *)(DAT_00011b8c + 0x119cc) = *(ushort *)(DAT_00011b8c + 0x119cc) | 8;
              *(float *)(iVar5 + 0x119ec) = (float)(double)CONCAT44(uStack_f4,local_f8);
            }
            iVar8 = lm_loc_rep_get_speed(&local_c0,&local_f8);
            iVar5 = DAT_00011b90;
            if (iVar8 == 0) {
              *(ushort *)(DAT_00011b90 + 0x119ee) = *(ushort *)(DAT_00011b90 + 0x119ee) | 4;
              *(float *)(iVar5 + 0x11a0a) = (float)(double)CONCAT44(uStack_f4,local_f8);
            }
            iVar5 = lm_loc_rep_get_num_satellites(&local_c0,local_c8);
            if (iVar5 == 0) {
              memset(__s,0,0x294);
              iVar2 = DAT_00011b9c;
              iVar8 = DAT_00011b98;
              iVar5 = DAT_00011b94;
              *(undefined4 *)(iVar21 + 0x115b6) = 0x294;
              pfVar18 = (float *)(iVar21 + 0x115ce);
              *(uint *)(iVar21 + 0x115ba) = local_c8[0];
              for (uVar11 = 0; uVar11 < local_c8[0]; uVar11 = uVar11 + 1) {
                local_af = '\0';
                local_ae = '\0';
                local_ad = '\0';
                local_b8[0] = 0;
                local_f0 = 0;
                uStack_ec = 0;
                local_e8 = 0;
                uStack_e4 = 0;
                local_e0 = 0;
                uStack_dc = 0;
                pfVar18[-4] = 2.8026e-44;
                iVar9 = lm_loc_rep_get_satellite_prn(&local_c0,uVar11,local_b8);
                if (iVar9 == 0) {
                  pfVar18[-3] = (float)(uint)local_b8[0];
                }
                iVar9 = lm_loc_rep_get_satellite_cno(&local_c0,uVar11,&local_e0);
                if (iVar9 == 0) {
                  pfVar18[-2] = (float)(double)CONCAT44(uStack_dc,local_e0);
                }
                iVar9 = lm_loc_rep_get_satellite_elevation(&local_c0,uVar11,&local_e8);
                if (iVar9 == 0) {
                  pfVar18[-1] = (float)(double)CONCAT44(uStack_e4,local_e8);
                }
                iVar9 = lm_loc_rep_get_satellite_azimuth(&local_c0,uVar11,&local_f0);
                if (iVar9 == 0) {
                  *pfVar18 = (float)(double)CONCAT44(uStack_ec,local_f0);
                }
                iVar9 = lm_loc_rep_get_satellite_flag(&local_c0,uVar11,2,&local_ad);
                if ((iVar9 == 0) && (local_ad != '\0')) {
                  *(uint *)((int)&DAT_00011cf0 + iVar5) =
                       *(uint *)((int)&DAT_00011cf0 + iVar5) | 1 << (uVar11 & 0xff);
                }
                iVar9 = lm_loc_rep_get_satellite_flag(&local_c0,uVar11,0,&local_ae);
                if ((iVar9 == 0) && (local_ae != '\0')) {
                  *(uint *)(iVar8 + 0x11cf6) = *(uint *)(iVar8 + 0x11cf6) | 1 << (uVar11 & 0xff);
                }
                iVar9 = lm_loc_rep_get_satellite_flag(&local_c0,uVar11,3,&local_af);
                if ((iVar9 == 0) && (local_af != '\0')) {
                  *(uint *)(iVar2 + 0x11cfc) = *(uint *)(iVar2 + 0x11cfc) | 1 << (uVar11 & 0xff);
                }
                pfVar18 = pfVar18 + 5;
              }
              pcVar16 = *(code **)(*(int *)(DAT_00011ba0 + 0x11b44) + 0xc);
              if (pcVar16 != (code *)0x0) {
                (*pcVar16)(DAT_00011ba4 + 0x11b82);
              }
            }
            pcVar16 = *(code **)(*(int *)(DAT_00011ba8 + 0x11b56) + 4);
            if ((pcVar16 != (code *)0x0) &&
               (puVar17 = (undefined4 *)(DAT_00011bac + 0x11b60),
               *(short *)(DAT_00011bac + 0x11b64) != 0)) goto LAB_00011b66;
          }
        }
        goto LAB_00011588;
      }
      iVar5 = FUN_000113b0();
    } while (iVar5 != -1);
LAB_00011830:
    free(__ptr);
    lm_rep_free(&local_c0);
  }
  else {
    iVar10 = DAT_00011850 + 0x114fe;
    iVar21 = DAT_00011854 + 0x11500;
LAB_0001151a:
    __android_log_print(6,iVar10,iVar21,iVar3);
  }
  if (local_2c == *piVar19) {
    return;
  }
LAB_00011bbe:
                    /* WARNING: Subroutine does not return */
  __stack_chk_fail();
LAB_00011b6a:
  uVar11 = uVar11 + 1;
  puVar4 = puVar4 + 1;
  goto LAB_00011b6c;
}


/* ==== FUN_00011bc8 @ 00011bc8 size=246 ==== */

undefined8 FUN_00011bc8(char *param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  undefined4 *puVar4;
  void *__dest;
  char *pcVar5;
  undefined1 *puVar6;
  undefined4 uVar7;
  char *__errnum;
  int iVar8;
  
  iVar2 = DAT_00011cc0;
  iVar8 = DAT_00011cc4 + 0x11bd8;
  __errnum = param_1;
  if (*(char *)(DAT_00011cc0 + 0x11bd4) == '\0') {
    (**(code **)(param_1 + 0x14))(3);
    iVar2 = lm_open(iVar2 + 0x11be8);
    if (iVar2 != 0) {
      uVar7 = 0xffffffff;
      __android_log_print(6,DAT_00011cc8 + 0x11bfa,DAT_00011ccc + 0x11bfc,iVar2,__errnum,param_2,
                          param_3);
      goto LAB_00011cba;
    }
    pcVar5 = (char *)(DAT_00011cd0 + 0x11c06);
    do {
      iVar2 = open64(pcVar5,0);
      if (iVar2 != -1) break;
      piVar3 = (int *)__get_errno_ptr();
    } while (*piVar3 == 4);
    iVar1 = DAT_00011cd4;
    puVar6 = (undefined1 *)(DAT_00011cd4 + 0x11c24);
    *(int *)(DAT_00011cd4 + 0x11c3c) = iVar2;
    if (iVar2 == -1) {
      puVar4 = (undefined4 *)__get_errno_ptr();
      __errnum = (char *)*puVar4;
      pcVar5 = strerror((int)__errnum);
      __android_log_print(6,DAT_00011cd8 + 0x11c3e,DAT_00011cdc + 0x11c42,DAT_00011ce0 + 0x11c44,
                          __errnum,pcVar5);
      lm_close(iVar1 + 0x11c38);
      uVar7 = 0xffffffff;
      goto LAB_00011cba;
    }
    iVar2 = socketpair(1,1,0,(int *)(iVar1 + 0x11c30));
    if (iVar2 == -1) {
      piVar3 = (int *)__get_errno_ptr();
      iVar2 = *piVar3;
      __errnum = strerror(iVar2);
      __android_log_print(6,DAT_00011ce4 + 0x11c80,DAT_00011ce8 + 0x11c82,iVar2);
      lm_close(iVar1 + 0x11c38);
      close(*(int *)(iVar1 + 0x11c3c));
      uVar7 = 0xffffffff;
      goto LAB_00011cba;
    }
    __dest = malloc(0x28);
    *(void **)(iVar1 + 0x11c28) = __dest;
    memcpy(__dest,param_1,0x28);
    uVar7 = (**(code **)(param_1 + 0x20))
                      (DAT_00011cf0 + 0x11cb0,*(undefined4 *)(iVar8 + DAT_00011cec),0);
    *(undefined4 *)(iVar1 + 0x11c2c) = uVar7;
    *puVar6 = 1;
  }
  uVar7 = 0;
LAB_00011cba:
  return CONCAT44(__errnum,uVar7);
}


/* ==== gps_get_hardware_interface @ 00011de4 size=6 ==== */

undefined * gps_get_hardware_interface(void)

{
  return &UNK_00011dea + DAT_00011dec;
}


/* ==== _fini @ 00011df4 size=8 ==== */

void _fini(void)

{
  return;
}


