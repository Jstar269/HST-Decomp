/* HSTMATCH module=hstp_trans_main.prx start=0x002bad68 end=0x002baee0 symbol=FUN_002bad68 lang=c++ */
/* Clone of src/eboot/FUN_002ab5ac.cpp with the addresses of this module; corrected by an AI agent (Claude Code, claude-opus-5-6): HistoryScreen and StrPair of hst/vshistory.h, the members cleared by name; exact match verified; names and types await human review. */
#define HST_TEXT_BANK_SHARING
#include "hst/vshistory.h"

extern "C" {
void FUN_0001ec44(void *p);
void FUN_002bb32c(void *p, int n);
void *FUN_00000bcc(unsigned int sz);
void FUN_001a57f4(void *p);
void FUN_001a58b8(void *p);
void FUN_0001ef34(void *a, void *b);

extern void *DAT_003b31c8;
extern void *DAT_003b2460;
extern const char DAT_003a9b2c[];
extern const char DAT_002dc59c[];
}

struct EntryText {
    char pad[0x1c];
    const void *f1c;
    char pad2[0x24 - 0x20];
    int f24;
    unsigned short *f28;
    char pad3[0x30 - 0x2c];
    int f30;
};

struct HistoryEntry {
    void *vtable;
    char pad[0x38];
    int f3c;
    char pad40[0x70 - 0x40];
    EntryText *f70;
    char pad74[0x88 - 0x74];
};

/* Constructor of the VS-history screen: clears it, sets mode 0, then mode 1, and makes the entry, which gets the address of `name`. */
extern "C" HistoryScreen *FUN_002bad68(HistoryScreen *self)
{
    HistoryEntry *s1;

    FUN_0001ec44(self);
    self->vtbl = &DAT_003b31c8;
    self->common = 0;
    self->page1 = 0;
    self->page2 = 0;
    self->page3 = 0;
    self->mode = 5;
    self->sel = 0;
    self->text.s.cap = 0;
    self->text.s.size = 0;
    self->text.s.data = 0;
    self->text.r.v[0] = 0;
    self->text.r.v[1] = 0;
    self->text.r.v[2] = 0;
    self->label.s.cap = 0;
    self->label.s.size = 0;
    self->label.s.data = 0;
    self->label.r.v[0] = 0;
    self->label.r.v[1] = 0;
    self->label.r.v[2] = 0;
    self->entry = 0;

    FUN_002bb32c(self, 0);
    FUN_002bb32c(self, 1);

    if ((s1 = (HistoryEntry *)FUN_00000bcc(136)) != 0) {
        FUN_0001ec44(s1);
        s1->vtable = &DAT_003b2460;
        FUN_001a57f4(&s1->f3c);
        FUN_001a58b8(s1);
    }
    self->entry = s1;

    self->label = StrPair(DAT_003a9b2c);

    self->entry->f70->f1c = &DAT_002dc59c;
    self->entry->f70->f24 = 74;
    self->entry->f70->f28 = self->name;
    self->entry->f70->f30 = 24;

    FUN_0001ef34(self, self->entry);

    return self;
}
