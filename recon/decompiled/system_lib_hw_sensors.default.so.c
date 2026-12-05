/* decompiled from sensors.default.so */
/* ==== _init @ 00010b50 size=8 ==== */

int _init(EVP_PKEY_CTX *ctx)

{
  return (int)ctx;
}


/* ==== entry @ 00010d14 size=56 ==== */

void processEntry entry(void)

{
  int iVar1;
  
  iVar1 = DAT_00010d50 + 0x10d22;
  if (*(char *)(DAT_00010d4c + 0x10d20) == '\0') {
    if (*(int *)(iVar1 + DAT_00010d54) != 0) {
      __cxa_finalize(*(undefined4 *)(DAT_00010d58 + 0x10d30));
    }
    if (*(int *)(iVar1 + DAT_00010d5c) != 0) {
      __deregister_frame_info(DAT_00010d60 + 0x10d40);
    }
    *(undefined1 *)(DAT_00010d64 + 0x10d4a) = 1;
  }
  return;
}


/* ==== _INIT_0 @ 00010d68 size=44 ==== */

void _INIT_0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  code *pcVar2;
  int iVar3;
  
  iVar3 = DAT_00010d94 + 0x10d74;
  iVar1 = *(int *)(iVar3 + DAT_00010d98);
  if (iVar1 != 0) {
    __register_frame_info(DAT_00010d9c + 0x10d7e,DAT_00010da0 + 0x10d80,param_3,iVar1,param_4);
  }
  if ((*(int *)(DAT_00010da4 + 69000) != 0) &&
     (pcVar2 = *(code **)(iVar3 + DAT_00010da8), pcVar2 != (code *)0x0)) {
    (*pcVar2)();
  }
  return;
}


/* ==== _fini @ 000117d8 size=8 ==== */

void _fini(void)

{
  return;
}


