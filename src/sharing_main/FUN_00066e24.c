/* HSTMATCH module=hstp_trans_main.prx start=0x00066e24 end=0x00066e30 symbol=FUN_00066e24 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag u1gs) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; exact match verified; names and types await human review. */

struct Unk_00066e24 {
    char pad0[0x4];
    int unk4;
};
float FUN_00066e24(struct Unk_00066e24 *param_1)
{
  return (float)param_1->unk4;
}
