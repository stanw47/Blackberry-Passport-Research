/* decompiled from power.default.so */
/* ==== _init @ 000104a8 size=8 ==== */

int _init(EVP_PKEY_CTX *ctx)

{
  return (int)ctx;
}


/* ==== entry @ 000104e8 size=56 ==== */

void processEntry entry(void)

{
  int iVar1;
  
  iVar1 = DAT_00010524 + 0x104f6;
  if (*(char *)(DAT_00010520 + 0x104f4) == '\0') {
    if (*(int *)(iVar1 + DAT_00010528) != 0) {
      __cxa_finalize(*(undefined4 *)(DAT_0001052c + 0x10504));
    }
    if (*(int *)(iVar1 + DAT_00010530) != 0) {
      __deregister_frame_info(DAT_00010534 + 0x10514);
    }
    *(undefined1 *)(DAT_00010538 + 0x1051e) = 1;
  }
  return;
}


/* ==== _INIT_0 @ 0001053c size=44 ==== */

void _INIT_0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  code *pcVar2;
  int iVar3;
  
  iVar3 = DAT_00010568 + 0x10548;
  iVar1 = *(int *)(iVar3 + DAT_0001056c);
  if (iVar1 != 0) {
    __register_frame_info(DAT_00010570 + 0x10552,DAT_00010574 + 0x10554,param_3,iVar1,param_4);
  }
  if ((*(int *)(DAT_00010578 + 0x1055c) != 0) &&
     (pcVar2 = *(code **)(iVar3 + DAT_0001057c), pcVar2 != (code *)0x0)) {
    (*pcVar2)();
  }
  return;
}


/* ==== _fini @ 00010588 size=8 ==== */

void _fini(void)

{
  return;
}


