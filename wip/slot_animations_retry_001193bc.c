/* HSTMATCH module=EBOOT.BIN start=0x001193bc end=0x001196f0 symbol=FUN_001193bc lang=c99 */
typedef unsigned int undefined4;
typedef unsigned char undefined1;
typedef unsigned char bool;

extern undefined4 DAT_00338b44;
extern undefined4 DAT_00338c20;
extern float DAT_002bc410[16];
extern float DAT_002d9c64;
extern float DAT_002d9c68;
extern float DAT_002d9c6c;
extern float DAT_002d9c70;
extern float DAT_002d9c74;
extern float DAT_002d9c78;
extern float DAT_002d9c7c;

extern void FUN_000fb0cc();
extern void FUN_00055044();
extern void FUN_00059174();
extern void FUN_0005f0d8();

void FUN_001193bc(int param_1)
{
  bool bVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar8;
  int iVar7;
  float fVar9;
  float matrix[16];

  if (DAT_00338b44 != 0) {
    iVar8 = 0;
    iVar7 = param_1;
    do {
      iVar5 = param_1 + iVar8;
      if (*(unsigned char *)(iVar5 + 0xb4) != '\0') {
        iVar3 = *(int *)(iVar7 + 0x48);
        iVar6 = *(int *)(iVar3 + 0x158);
        bVar1 = 1;
        if (iVar6 <= *(int *)(iVar3 + 0x15c)) {
          iVar4 = iVar3 + iVar6 * 0x34;
          do {
            if (*(int **)(iVar4 + 0xf4) == (int *)0x0) {
              fVar9 = 0.0f;
            }
            else {
              fVar9 = *(float *)(**(int **)(iVar4 + 0xf4) + 8);
            }
            if (*(float *)(iVar4 + 0x104) < fVar9) {
              bVar1 = 0;
              break;
            }
            iVar6 = iVar6 + 1;
            iVar4 = iVar4 + 0x34;
          } while (iVar6 <= *(int *)(iVar3 + 0x15c));
        }
        if ((bVar1) && (*(unsigned char *)(iVar5 + 0xcf) != '\0')) {
          *(undefined1 *)(iVar5 + 0xb4) = 0;
          if (iVar8 == 0x1a) {
            FUN_000fb0cc(DAT_00338c20);
          }
        }
        else {
          matrix[1] = DAT_002bc410[1];
          matrix[2] = DAT_002bc410[2];
          matrix[3] = DAT_002bc410[3];
          matrix[4] = DAT_002bc410[4];
          matrix[6] = DAT_002bc410[6];
          matrix[7] = DAT_002bc410[7];
          matrix[8] = DAT_002bc410[8];
          matrix[9] = DAT_002bc410[9];
          matrix[11] = DAT_002bc410[11];
          matrix[12] = DAT_002bc410[12];
          matrix[13] = DAT_002bc410[13];
          matrix[14] = DAT_002bc410[14];
          matrix[15] = DAT_002bc410[15];
          matrix[0] = DAT_002bc410[0] * 8.5f;
          matrix[5] = DAT_002bc410[5] * 8.5f;
          matrix[10] = DAT_002bc410[10] * 8.5f;
          if (iVar8 == 9) {
            matrix[13] = DAT_002d9c64;
            matrix[0] = matrix[0] * DAT_002d9c68;
            matrix[5] = matrix[5] * DAT_002d9c68;
            matrix[10] = matrix[10] * DAT_002d9c68;
LAB_00119698:
            uVar2 = *(undefined4 *)(iVar7 + 0x48);
          }
          else {
            if ((iVar8 == 0xd) && (*(unsigned char *)(param_1 + 0xf2) != '\0')) {
              matrix[13] = DAT_002d9c6c;
              matrix[0] = matrix[0] * DAT_002d9c70;
              matrix[5] = matrix[5] * DAT_002d9c70;
              matrix[10] = matrix[10] * DAT_002d9c70;
              goto LAB_00119698;
            }
            if ((((iVar8 == 8) || (iVar8 == 7)) || (iVar8 == 6)) || (iVar8 - 0x12U < 2)) {
              matrix[13] = DAT_002d9c74;
              goto LAB_00119698;
            }
            if (iVar8 - 0x15U < 5) {
              matrix[13] = DAT_002d9c78;
              matrix[0] = matrix[0] * DAT_002d9c7c;
              matrix[5] = matrix[5] * DAT_002d9c7c;
              matrix[10] = matrix[10] * DAT_002d9c7c;
              goto LAB_00119698;
            }
            uVar2 = *(undefined4 *)(iVar7 + 0x48);
          }
          FUN_00055044(uVar2, matrix);
          *(undefined4 *)(*(int *)(iVar7 + 0x48) + 0x80) = *(undefined4 *)(*(int *)(iVar7 + 0x48) + 0x104);
          uVar2 = *(undefined4 *)(iVar7 + 0x48);
          FUN_00059174(uVar2);
          FUN_0005f0d8(uVar2);
        }
      }
      iVar8 = iVar8 + 1;
      iVar7 = iVar7 + 4;
    } while (iVar8 < 0x1b);
  }
  return;
}
// near miss from lane fm10 (unreviewed)
// 2026-12-05: 142/205 differ, 200 emitted. A real 16-float matrix local
// and float-typed globals recover the 96-byte frame and matrix initialization;
// unsigned flags, declaration order, and a loop break improve the structure.
// Conditional pointer-test polarity and a separate state pointer worsened it.
// Offset casts, remaining gotos, and incomplete shared types are draft only.
// near miss from lane terraflex-20261205 (unreviewed)
