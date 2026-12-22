/* HSTMATCH module=EBOOT.BIN start=0x001a5808 end=0x001a5a1c symbol=FUN_001a5808 lang=c99 */
typedef unsigned char undefined;
typedef unsigned char byte;
typedef unsigned short ushort;
typedef unsigned int uint;
typedef unsigned long long ulonglong;
typedef long long longlong;
typedef unsigned char uchar;
typedef unsigned char bool;
typedef unsigned long long undefined8;
typedef int code();
#define true 1
#define false 0
#define ABS(x) ((x) < 0 ? -(x) : (x))
typedef unsigned char undefined1;
typedef unsigned short undefined2;
typedef unsigned int undefined4;
typedef struct Row { int *values; int count; int capacity; } Row;
typedef struct RowList { Row *data; } RowList;


void FUN_001a5808(int *param_1,int *param_2,int param_3,int param_4,int param_5,RowList *param_6, int param_7)
{
  bool bVar1;
  int iVar3;
  int iVar2;
  int iVar4;
  Row *iVar5;
  Row *piVar6;
  int *rowValues;
  
  bVar1 = false;
  if (param_3 < 0) {
    iVar3 = 1;
    if (1 < param_4) {
      iVar2 = *param_2;
      do {
        iVar2 = iVar2 - iVar3;
        if (iVar2 < 0) {
          if (param_5 != 0) {
            iVar2 = iVar2 + param_4;
          }
          else {
            bVar1 = true;
          }
        }
        if (!bVar1) {
          piVar6 = &param_6->data[iVar2];
          if (piVar6->count > 0) {
            iVar4 = piVar6->count + -1;
            if (iVar4 < *param_1) {
              if (-1 < iVar4) {
                iVar5 = param_6->data;
                while( true ) {
                  if (param_7 < iVar5[iVar2].values[iVar4]) {
                    *param_2 = iVar2;
                    *param_1 = iVar4;
                    bVar1 = true;
                  }
                  if ((bVar1) || (iVar4 = iVar4 + -1, iVar4 < 0)) break;
                  iVar5 = param_6->data;
                }
              }
              goto LAB_001a58f4;
            }
          }
          rowValues = piVar6->values;
          if (param_7 < rowValues[*param_1]) {
            *param_2 = iVar2;
            bVar1 = true;
          }
        }
LAB_001a58f4:
        if (bVar1) {
          return;
        }
        iVar3 = iVar3 + 1;
        iVar2 = *param_2;
      } while (iVar3 < param_4);
    }
  }
  else {
    iVar3 = 1;
    if (1 < param_4) {
      iVar2 = *param_2;
      do {
        iVar2 = iVar2 + iVar3;
        if (param_4 <= iVar2) {
          if (param_5 != 0) {
            iVar2 = iVar2 - param_4;
          }
          else {
            bVar1 = true;
          }
        }
        if (!bVar1) {
          piVar6 = &param_6->data[iVar2];
          if (piVar6->count > 0) {
            iVar4 = piVar6->count + -1;
            if (iVar4 < *param_1) {
              if (-1 < iVar4) {
                iVar5 = param_6->data;
                while( true ) {
                  if (param_7 < iVar5[iVar2].values[iVar4]) {
                    *param_2 = iVar2;
                    *param_1 = iVar4;
                    bVar1 = true;
                  }
                  if ((bVar1) || (iVar4 = iVar4 + -1, iVar4 < 0)) break;
                  iVar5 = param_6->data;
                }
              }
              goto LAB_001a59fc;
            }
          }
          rowValues = piVar6->values;
          if (param_7 < rowValues[*param_1]) {
            *param_2 = iVar2;
            bVar1 = true;
          }
        }
LAB_001a59fc:
        if (bVar1) {
          return;
        }
        iVar3 = iVar3 + 1;
        iVar2 = *param_2;
      } while (iVar3 < param_4);
    }
  }
  return;
}
// near miss from lane fm9 (unreviewed)
// 2026-12-05: 133/133 words, 52 differ. The outer scan is a bottom-tested
// loop; positive wrap and row-count tests reproduce retail branch polarity.
// Typed row pointers recover the 12-byte element stride. Inner reverse scan
// branch/loop shape, table-load scheduling, and register allocation still
// differ. The goto exits are provisional and require structural recovery.
// >= 0 guard and a do-while inner scan did not improve this candidate.
// near miss from lane terraflex-20261205 (unreviewed)
