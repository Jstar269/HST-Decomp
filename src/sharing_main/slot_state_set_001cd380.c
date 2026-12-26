/* HSTMATCH module=hstp_trans_main.prx start=0x001cd380 end=0x001cd610 symbol=FUN_001cd380 lang=c99 */
/* Reconstruction by an AI agent: port of slot_state_set_001bf62c.c from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
extern const char DAT_00391910[];
extern const char DAT_00391c24[];
extern const char DAT_00391964[];
extern void FUN_001c9440(const char *, ...);
#include "hst/types.h"
#include "hst/item_table.h"

extern int FUN_001c96a0();
extern void FUN_001c98a0();
extern void FUN_001cd708();
extern void FUN_001cd780();
extern void FUN_001cd7f8();

/* Set the state of slot `index`; when it becomes state A or B, give the linked items state A too. */
void FUN_001cd380(ItemTable *table,int index,int state)
{
  int link_a;
  int link_b;
  int link_c;
  int link_d;
  u32 diff;
  u8 *flag;
  ItemSlot *slot;

  if ((index >= 0) && (index < ITEM_SLOT_COUNT)) {
    slot = &table->slot[index];
  }
  else {
    slot = (ItemSlot *)0x0;
  }
  if (slot != (ItemSlot *)0x0) {
    if (!(state >= 0 && state < 7)) { FUN_001c9440(DAT_00391910, DAT_00391c24, DAT_00391964, 1861); for (;;) {} }
    slot->state = state;
    diff = (u32)slot->state - ITEM_STATE_A;
    if (diff < 2u) {
      link_a = FUN_001c96a0(1,index);
      link_b = FUN_001c96a0(1,index);
      link_c = FUN_001c96a0(3,index);
      link_d = FUN_001c96a0(4,index);
      if ((link_a >= 0) && (link_a < ITEM_FLAG_COUNT)) {
        flag = &table->flag_a[link_a];
      }
      else {
        flag = (u8 *)0x0;
      }
      diff = (u32)(*flag - ITEM_STATE_A);
      if (diff > 1u) {
        FUN_001cd708(table,link_a,ITEM_STATE_A);
      }
      if ((link_b >= 0) && (link_b < ITEM_FLAG_COUNT)) {
        flag = &table->flag_b[link_b];
      }
      else {
        flag = (u8 *)0x0;
      }
      diff = (u32)(*flag - ITEM_STATE_A);
      if (diff > 1u) {
        FUN_001cd780(table,link_b,ITEM_STATE_A);
      }
      if (link_c != 0) {
        if ((link_c >= 0) && (link_c < ITEM_FLAG_COUNT)) {
          flag = &table->flag_c[link_c];
        }
        else {
          flag = (u8 *)0x0;
        }
        diff = (u32)(*flag - ITEM_STATE_A);
      if (diff > 1u) {
          FUN_001cd7f8(table,link_c,ITEM_STATE_A);
        }
      }
      if (link_d != 0) {
        if ((link_d >= 0) && (link_d < ITEM_FLAG_COUNT)) {
          flag = &table->flag_c[link_d];
        }
        else {
          flag = (u8 *)0x0;
        }
        diff = (u32)(*flag - ITEM_STATE_A);
      if (diff > 1u) {
          FUN_001cd7f8(table,link_d,ITEM_STATE_A);
        }
      }
      if (index == 0xb) {
        diff = (u32)table->flag_b[3] - ITEM_STATE_A;
        if (diff > 1u) {
          FUN_001cd780(table,3,ITEM_STATE_A);
        }
      }
    }
    diff = (u32)slot->state - ITEM_STATE_A;
    if (diff < 2u) {
      FUN_001c98a0(slot);
    }
  }
}
