/* HSTMATCH module=hstp_trans_main.prx start=0x0002f978 end=0x0002f980 symbol=FUN_0002f978 lang=c99 */
/* Clone of src/sharing_main/call_inner_9924_0015738c.c (hstclone.py tag c085274): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
struct Obj { char pad[8]; void *inner; };
extern void FUN_0002d020(void *p);
void FUN_0002f978(struct Obj *self) { FUN_0002d020(self->inner); }
