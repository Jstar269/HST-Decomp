/* HSTMATCH module=EBOOT.BIN start=0x002052b8 end=0x00205374 symbol=FUN_002052b8 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag s256a); corrected by an AI agent (Claude Code, claude-opus-5-6): CallWithArg reports whether it made the call, a plain loop over the slots; exact match verified; names and types await human review. */
typedef struct { char pad[0x58]; int handle; } Sub;
#pragma opt_strength_reduction off
typedef struct { Sub *sub; int unk4; int unk8; int *slots; } Obj;
enum { SLOT_COUNT = 6 };
extern void FUN_0005743c(int a, int b, int c, int d);

/* Calls the helper with arg when the caller asked for it. */
static inline int CallWithArg(Obj *obj, int handle, int slot, int use_arg, int arg)
{
  int done = 0;
  if (use_arg != 0) {
    FUN_0005743c(handle, slot, obj->slots[slot], arg);
    done = 1;
  }
  return done;
}

/* For each of the six slots calls the helper with the sub-object's handle, the slot value and arg (or 0). */
void FUN_002052b8(Obj *obj, int use_arg, int arg)
{
  int handle;
  int slot;

  handle = obj->sub->handle;
  if (handle != 0) {
    for (slot = 0; slot < SLOT_COUNT; slot++) {
      if (!CallWithArg(obj, handle, slot, use_arg, arg))
        FUN_0005743c(handle, slot, obj->slots[slot], 0);
    }
  }
}
