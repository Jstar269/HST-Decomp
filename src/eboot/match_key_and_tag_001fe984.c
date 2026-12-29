/* HSTMATCH module=EBOOT.BIN start=0x001fe984 end=0x001fe9b4 symbol=FUN_001fe984 lang=c99 */
/* Clone of src/sharing_main/id_and_kind_match_0020d154.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
struct Obj { int id; char pad[3]; unsigned char kind; };
int FUN_001fe984(struct Obj *self, int id, unsigned char kind) { if (self->id == id && self->kind == kind) return 1; return 0; }
