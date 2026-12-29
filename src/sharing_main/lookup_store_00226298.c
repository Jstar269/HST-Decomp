/* HSTMATCH module=hstp_trans_main.prx start=0x00226298 end=0x002262f8 symbol=FUN_00226298 lang=c99 */
/* Clone of src/eboot/lookup_value_00217188.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
struct Node { char pad[0x20]; int value; };
extern struct Node *FUN_00108124(void *table, const unsigned char *key);
void FUN_00226298(int *out, void **tables, const unsigned char *key)
{
  int found = 1;
  struct Node *n = FUN_00108124(tables[key[0]], key + 1);
  if (n == 0) found = 0;
  if (found) *out = n->value;
}
