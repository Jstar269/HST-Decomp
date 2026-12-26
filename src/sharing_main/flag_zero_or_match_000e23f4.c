/* HSTMATCH module=hstp_trans_main.prx start=0x000e23f4 end=0x000e2424 symbol=FUN_000e23f4 lang=c99 */
/* Clone of src/eboot/flag_zero_or_match_000de208.c (hstclone.py tag c064507): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */

struct S { char pad[134]; unsigned char flag; char pad2[156 - 134 - 1]; int value; };

int FUN_000e23f4(struct S *s, int a1)
{
    return s->flag != 0 && (a1 < 0 || s->value == a1);
}
