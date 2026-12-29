/* HSTMATCH module=EBOOT.BIN start=0x000ddce4 end=0x000ddd54 symbol=FUN_000ddce4 lang=c99 */
/* Clone of src/sharing_main/dispatch_mode_helpers_000e1ed0.c (hstclone.py tag u4r2e): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag sh128a) corrected by an AI agent: declared the helpers with their object argument and ordered the mode cases; exact match verified; names and types await human review. */

extern void FUN_000ddd54(int);
extern void FUN_000ddd5c(int);

struct Unk_000ddce4 {
    char pad0[0x3c];
    int unk3c;
};
void FUN_000ddce4(struct Unk_000ddce4 *param_1)
{
  int mode = param_1->unk3c;
  if (mode == 4) return;
  if (mode == 3) return;
  switch (mode) {
    case 0: break;
    case 1: FUN_000ddd54((int)param_1); break;
    case 2: FUN_000ddd5c((int)param_1); break;
    default: break;
  }
}
