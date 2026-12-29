/* HSTMATCH module=hstp_trans_main.prx start=0x0017cdfc end=0x0017cef0 symbol=FUN_0017cdfc lang=c++ */
/* Clone of src/eboot/release_or_create_slot_00170b30.cpp (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a6, variant v17) corrected by an AI agent: flag byte typed unsigned char (lbu) and the new-then-construct store shared (p = alloc; if (p) p = ctor(p); *slot = p); readability pass (names, structs, constants); exact match verified; names and types await human review. */

struct SlotObj { virtual ~SlotObj(); };  /* object kept per slot in DAT_003f468c */

struct NameList { char pad0[4]; int cur; char **names; };  /* names[cur] is the current entry */

struct MenuObj {
  char pad0[0x4d];
  unsigned char useSlotObj;
  char pad4e[0x178 - 0x4e];
  NameList *nameList;
};

extern SlotObj *DAT_003f468c[];
extern "C" {
extern void *FUN_00000bcc(int);
extern SlotObj *FUN_000934c8(void *);
extern void FUN_000935b4(SlotObj *, char *);
extern void FUN_000938e0(SlotObj *, int);
extern void FUN_00094e8c(SlotObj *);
extern bool FUN_00188a38(NameList *);
}

/* Drops the slot's object when the name list has nothing for it, otherwise creates it if absent and binds the current name. */
extern "C" void FUN_0017cdfc(MenuObj *menu,int slot)
{
  SlotObj *obj;
  SlotObj **entry;
  NameList *list;
  
  if (menu->useSlotObj != 0) {
    if (FUN_00188a38(menu->nameList) == 0) {
      entry = &DAT_003f468c[slot];
      obj = *entry;
      if (obj != 0) {
        delete obj;
        *entry = 0;
      }
    }
    else {
      entry = &DAT_003f468c[slot];
      if (*entry == 0) {
        obj = (SlotObj *)FUN_00000bcc(0xe0);
        if (obj != 0) {
          obj = FUN_000934c8(obj);
        }
        *entry = obj;
      }
      list = menu->nameList;
      FUN_000935b4(*entry,list->names[list->cur] + 0x10);
      FUN_000938e0(*entry,0);
      FUN_00094e8c(*entry);
    }
  }
}
