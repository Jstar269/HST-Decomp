/* HSTMATCH module=hstp_trans_main.prx start=0x00208700 end=0x002087cc symbol=FUN_00208700 lang=c99 */
/* Clone of src/eboot/entry_table_call_1bfdd0_001fa018.c (hstclone.py tag c17b07b): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (matching idiom: the call arguments read the entry kind through the inline getter Kind(); plain member reads are CSE'd with the compares); exact match verified; names and types await human review. */
typedef struct Obj {
  char pad[0x12e0];
  int kind;
  int val;
} Obj;
static inline int Kind(const Obj *o) { return o->kind; }

extern void FUN_001cdd24(int, int, int, int);

void FUN_00208700(Obj *param_1, int param_2)
{
  int i = 0;
  Obj *p = param_1;
  do {
    if (p->kind == 0xc) {
      if (p->val == 1) {
        FUN_001cdd24(param_2, Kind(p), 5, 0);
      } else if (p->val == 2) {
        FUN_001cdd24(param_2, Kind(p), 10, 0);
      } else {
        FUN_001cdd24(param_2, Kind(p), 1, 0);
      }
    } else {
      FUN_001cdd24(param_2, Kind(p), p->val, 4);
    }
    i++;
    p = (Obj *)((char *)p + 12);
  } while (i < 10);
}
