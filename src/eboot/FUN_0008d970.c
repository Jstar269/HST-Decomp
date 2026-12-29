/* HSTMATCH module=EBOOT.BIN start=0x0008d970 end=0x0008d994 symbol=FUN_0008d970 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag probe1) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; exact match verified; names and types await human review. */

struct Unk_0008d970 {
    char pad0[0x3c];
    int unk3c;
};
int FUN_0008d970(struct Unk_0008d970 *param_1,int param_2)
{
  return param_1->unk3c + param_2 * 0x1b0 + 0x10;
}
