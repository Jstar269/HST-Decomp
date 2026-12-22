/* HSTMATCH module=EBOOT.BIN start=0x00205df4 end=0x002060f8 symbol=FUN_00205df4 lang=c++ rodata=0x002c93b0 */
typedef unsigned char undefined1;
typedef unsigned int undefined4;
typedef unsigned int uint;
typedef int code();

struct PlayerTarget { virtual void slot0(); virtual void refresh(); };
extern "C" {
extern undefined4 DAT_002c93b0;
extern char DAT_002ef6d4[];
extern char DAT_002ef700[];
extern char DAT_002ef724[];
extern char DAT_002ef734[];

extern int FUN_00049094(...);
extern void FUN_002059ec(...);
extern void FUN_00092c38(...);
extern void FUN_00055e48(...);
extern void FUN_00011090(...);
extern int FUN_00193474(...);
extern void FUN_00204c88(...);
extern void FUN_0020507c(...);
extern void FUN_002052b8(...);
extern void FUN_0005743c(...);
extern void FUN_00094424(...);
extern void FUN_00092630(...);
}

static inline void shrink(int *object, int count)
{
  object[4] -= count;
}

extern "C" void FUN_00205df4(int *param_1, undefined1 param_2, undefined4 *param_3, undefined4 param_4,
                  undefined4 param_5, undefined4 param_6, undefined1 param_7)
{
  unsigned int uVar1;
  unsigned int uVar2;
  uint uVar10;
  int iVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  undefined4 uVar7;
  int iVar8;
  undefined4 *puVar9;
  unsigned char local_1;
  unsigned char local_2;
  unsigned char local_3;
  unsigned char mode;

  *(undefined1 *)(param_1 + 0x1d) = param_2;
  iVar3 = FUN_00049094(0);
  if (iVar3 == 0) {
    FUN_002059ec(DAT_002ef6d4);
    FUN_002059ec(DAT_002ef700, DAT_002ef724, 0x3f0);
    FUN_002059ec(DAT_002ef734);
  }
  FUN_00049094(1);
  if (*(unsigned char *)(param_1 + 0x1d) == 0) {
    iVar3 = 0;
    puVar9 = &DAT_002c93b0;
    do {
      if (iVar3 < 0) {
        uVar7 = 0;
      }
      else if (iVar3 < 6) {
        uVar7 = *puVar9;
      }
      else {
        uVar7 = 0;
      }
      FUN_00092c38(*param_1, uVar7);
      iVar3 = iVar3 + 1;
      puVar9 = puVar9 + 1;
    } while (iVar3 < 6);
  }
  iVar3 = param_1[4];
  uVar10 = 0;
  if (iVar3 != 0) {
    iVar3 = 0;
    do {
      if (*(int *)(param_1[3] + iVar3) != 0) {
        FUN_00055e48(*(int *)(param_1[3] + iVar3), 1);
        *(undefined4 *)(param_1[3] + iVar3) = 0;
      }
      uVar4 = param_1[4];
      uVar10 = uVar10 + 1;
      iVar3 = iVar3 + 4;
    } while (uVar10 < uVar4);
  }
  shrink(param_1, param_1[4]);
  *(undefined1 *)(param_1 + 0x1b) = 0;
  FUN_00011090(param_1 + 0x15, param_3, 0x18);
  local_1 = '\0';
  local_2 = '\0';
  local_3 = '\0';
  iVar3 = FUN_00193474(*param_3);
  uVar1 = *(undefined1 *)(iVar3 + 0xd);
  uVar2 = *(undefined1 *)(iVar3 + 0xc);
  *(undefined1 *)(param_1 + 0x1e) = param_7;
  mode = param_7;
  if (*(unsigned char *)(param_1 + 0x1d) == 0) {
    FUN_00204c88(*param_1, &local_2, &local_1, &local_3, param_3, param_5, param_6, mode, uVar1,
                 uVar2, 0);
  }
  else {
    FUN_00204c88(*param_1, &local_2, &local_1, &local_3, param_3, param_5, param_6, mode, uVar1,
                 uVar2, 0);
    local_2 = '\x01';
    local_1 = '\x01';
    local_3 = '\x01';
  }
  if (local_2 != '\0') {
    FUN_0020507c(param_1, param_1[0x15]);
  }
  if (local_1 != '\0') {
    FUN_002052b8(param_1, 1, mode);
  }
  if (local_3 != '\0') {
    iVar6 = *(int *)(*param_1 + 100);
    if (iVar6 != 0) {
      for (iVar8 = 0; iVar8 < 6; iVar8++) {
        iVar5 = param_1[3];
        FUN_0005743c(iVar6, iVar8, *(undefined4 *)(iVar5 + iVar8 * 4), mode);
      }
    }
  }
  iVar6 = *param_1;
  FUN_00094424(iVar6);
  param_1[0x1c] = (uint)*(unsigned char *)(iVar3 + 0x24);
  FUN_00092630(*param_1, param_4);
  ((PlayerTarget *)*param_1)->refresh();
  if (param_1[0x13] == 3) {
    if (param_1[0x14] != 0) {
      param_1[0x14] = 0;
    }
  }
  else {
    param_1[0x14] = 3;
  }
  param_1[0x12] = 1;
  return;
}
// near miss from lane fm10 (unreviewed)
// 2026-12-05: 192/193 words, 108 differ, first +0x3c. Address-named
// strings resolve the original missing symbols; byte flags, shared cleanup,
// a shrink operation and an indexed six-item loop improve the baseline.
// Still needs genuine shared types and virtual slots, typed member access,
// correct helper boundaries, register colouring and branch layout. The
// PlayerTarget vtable is provisional and must not be installed as-is.
// near miss from lane terraflex-20261205 (unreviewed)
