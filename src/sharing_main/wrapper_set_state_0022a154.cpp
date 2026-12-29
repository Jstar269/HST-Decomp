/* HSTMATCH module=hstp_trans_main.prx start=0x0022a154 end=0x0022a228 symbol=FUN_0022a154 lang=c++ rodata=0x002d9ec8 */
/* Clone of src/eboot/wrapper_set_state_0021abe0.cpp (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag v0c) corrected by an AI agent: the slot-3 call is a C++ virtual method (dispatch at vtable +0x0c, so the class declares two virtuals) and the switch lists all 19 states, which is what makes MWCC emit retail's jump table; readability pass; exact match verified; names and types await human review. */
#include "hst/selection_menu.h"

/* Record reached from the global at DAT_003ea8ec; the word its pointer at 0x58 leads to is passed to FUN_00111aa4. */
struct Hud {
  char pad00[0x58];
  int *unk58;   /* 0x58 */
};

extern "C" Hud *DAT_003ea8ec;
extern "C" void FUN_00111aa4(int a, int b, int c);
extern "C" void FUN_0011e940(void *a, int b, void *c, int d, int e);
extern "C" void *FUN_0020d1e0(int a, int b, int c);

/* Virtual interface of the selection menu. */
struct MenuVirtuals {
  virtual void Release();
  virtual void Activate();
};

/* Stores the new state; state 0 activates the menu, and the states that pick a text id (0 or 1) trigger FUN_0011e940. */
extern "C" void FUN_0022a154(SelectionState *self, int state)
{
  int text_id = -1;

  self->state = state;
  switch (state) {
  case 0:
    ((MenuVirtuals *)self->menu)->Activate();
    break;
  case 1: case 2: case 3: case 4: case 5:
    break;
  case 7: case 13: text_id = 0; break;
  case 8: case 9: case 10: case 11: case 12:
    break;
  case 14: case 15: case 16: case 17:
    break;
  case 18: text_id = 1; break;
  case 6: text_id = 1; break;
  }
  if (text_id < 0)
    return;
  FUN_0011e940(DAT_003ea8ec, 1, FUN_0020d1e0(17, 8, text_id), 0, 0);
  if (text_id == 1)
    FUN_00111aa4(*DAT_003ea8ec->unk58, 0, 0);
}
