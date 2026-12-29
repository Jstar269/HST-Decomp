/* HSTMATCH module=EBOOT.BIN start=0x002889cc end=0x00288a84 symbol=FUN_002889cc lang=c99 */
/* Reconstruction by an AI agent from the disassembly, corrected by an AI agent (Codex, gpt-6.3-astra): used one typed pointer for allocation, construction and insertion; exact match verified; names and types await human review. */
#define OBJECT_SIZE 0x90 /* bytes allocated for the new object */

extern void *DAT_0034a114;
extern int DAT_002feae4[];
extern int DAT_002feb08[];
extern int FUN_001c70c0(void *, int);
extern void FUN_00286acc(int *, int, int);
struct Object;
extern struct Object *FUN_00000bcc(int);
extern struct Object *FUN_0029343c(struct Object *);
extern void FUN_00293564(struct Object *, int);
extern void FUN_001c6b38(void *, int, struct Object *);

/* If the global container already has `key`, configure from the first table; otherwise use the second,
   create a new object, initialise it and store it under `key`. */
void FUN_002889cc(int key, int arg)
{
  struct Object *obj;

  if (FUN_001c70c0(DAT_0034a114, key) != 0) {
    FUN_00286acc(DAT_002feae4, key, arg);
  }
  else {
    FUN_00286acc(DAT_002feb08, key, arg);
    obj = FUN_00000bcc(OBJECT_SIZE);
    if (obj != 0) obj = FUN_0029343c(obj);
    FUN_00293564(obj, arg);
    FUN_001c6b38(DAT_0034a114, key, obj);
  }
}
