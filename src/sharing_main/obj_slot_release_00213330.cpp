/* HSTMATCH module=hstp_trans_main.prx start=0x00213330 end=0x002134e8 symbol=FUN_00213330 lang=c++ */
/* Clone of src/eboot/obj_slot_release_00204ac8.cpp (hstclone.py tag c071107): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; matching idiom: the member-destructor null test is written twice (two nested inlined destructor layers); names and types await human review. */
extern "C" {
extern void *DAT_003f468c[];
extern void FUN_00000a00(...);
extern void FUN_000938e0(...);
extern void FUN_00094e8c(...);
extern void FUN_000b75e8(...);
extern void FUN_00213c90(...);
}
struct VC_0 { virtual ~VC_0(); };
struct VC_1 { virtual ~VC_1(); };
struct VC_2 { virtual ~VC_2(); };
struct Slot { char pad0[4]; int idx; unsigned char b8; unsigned char b9; char pad[2]; int m0c[6]; };
struct Wnd { char pad[0x50]; int f50; };

extern "C" Slot *FUN_00213330(Slot *self, short flag)
{
  if (self != 0) {
    if (self->b8 != 0) {
      if (self->b9 != 0) {
        VC_2 *p = (VC_2 *)DAT_003f468c[self->idx];
        if (p != 0) {
          delete p;
          DAT_003f468c[self->idx] = 0;
        }
      } else {
        Wnd *w = (Wnd *)DAT_003f468c[self->idx];
        if (w != 0) {
          if (w->f50 != 0) {
            FUN_000938e0(w, 0);
            FUN_00094e8c(DAT_003f468c[self->idx]);
          } else {
            if (w != 0) {
              delete (VC_1 *)w;
              DAT_003f468c[self->idx] = 0;
            }
          }
        }
      }
    } else {
      VC_0 *p = (VC_0 *)DAT_003f468c[self->idx];
      if (p != 0) {
        delete p;
        DAT_003f468c[self->idx] = 0;
      }
    }
    FUN_00213c90(self);
    if (&self->m0c != 0 && &self->m0c != 0) {
      FUN_000b75e8(&self->m0c, 0);
    }
    if (flag > 0) FUN_00000a00(self);
  }
  return self;
}
