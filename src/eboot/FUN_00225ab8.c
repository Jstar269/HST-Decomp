/* HSTMATCH module=EBOOT.BIN start=0x00225ab8 end=0x00225ac0 symbol=FUN_00225ab8 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag u1ge) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; exact match verified; names and types await human review. */

extern void FUN_002256b8();

struct Unk_00225ab8 {
    char pad0[0x3c];
    int *unk3c;
};
void FUN_00225ab8(struct Unk_00225ab8 *param_1)
{
  FUN_002256b8(param_1->unk3c);
}
