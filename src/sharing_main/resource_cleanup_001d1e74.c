/* HSTMATCH module=hstp_trans_main.prx start=0x001d1e74 end=0x001d1ef0 symbol=FUN_001d1e74 lang=c99 */
/* Clone of src/eboot/resource_cleanup_001c3ae8.c (hstclone.py tag u6cr1s): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a1) corrected by an AI agent: preserved the nested null check and field reset form that matches the cleanup tail; exact match verified; names and types await human review. */

extern void FUN_00000a00();
extern void FUN_000104e0();
extern void FUN_00238948();
extern void FUN_00238ce8();

struct OwnerView {
  char pad[0x24];
  unsigned char *child;
};

void FUN_001d1e74(int param_1)
{
  unsigned char *pcVar1;
  
  FUN_00238ce8(param_1 + 0x34);
  FUN_00238948(param_1 + 0x34);
  pcVar1 = (unsigned char *)*(char **)(param_1 + 0x24);
  if (pcVar1 == (unsigned char *)0x0)
    return;
  if (pcVar1 != (unsigned char *)0x0) {
    if ((*pcVar1 != 0) && (*(int *)(pcVar1 + 4) != 0)) {
      FUN_000104e0(*(int *)(pcVar1 + 4));
    }
    FUN_00000a00(pcVar1);
    ((struct OwnerView *)param_1)->child = 0;
  }
  else
    ((struct OwnerView *)param_1)->child = 0;
}
