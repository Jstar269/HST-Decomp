/* HSTMATCH module=EBOOT.BIN start=0x002ab5ac end=0x002ab724 symbol=FUN_002ab5ac lang=c++ */
/* Reconstruction by an AI agent, corrected by an AI agent (Claude Code, claude-opus-5-6): HistoryScreen and StrPair of hst/vshistory.h, the members cleared by name; exact match verified; names and types await human review. */
#include "hst/vshistory.h"

extern "C" {
void FUN_0001f06c(void *p);
void FUN_002abb70(void *p, int n);
void *FUN_00000bcc(unsigned int sz);
void FUN_00198df0(void *p);
void FUN_00198eb4(void *p);
void FUN_0001f21c(void *a, void *b);

extern void *DAT_00309efc;
extern void *DAT_00309194;
extern const char DAT_00300a90[];
extern const char DAT_002cc2b0[];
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
extern "C" HistoryScreen *FUN_002ab5ac(HistoryScreen *self)
{
    HistoryEntry *s1;

    FUN_0001f06c(self);
    self->vtbl = &DAT_00309efc;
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

    FUN_002abb70(self, 0);
    FUN_002abb70(self, 1);

    if ((s1 = (HistoryEntry *)FUN_00000bcc(136)) != 0) {
        FUN_0001f06c(s1);
        s1->vtable = &DAT_00309194;
        FUN_00198df0(&s1->f3c);
        FUN_00198eb4(s1);
    }
    self->entry = s1;

    self->label = StrPair(DAT_00300a90);

    self->entry->f70->f1c = &DAT_002cc2b0;
    self->entry->f70->f24 = 74;
    self->entry->f70->f28 = self->name;
    self->entry->f70->f30 = 24;

    FUN_0001f21c(self, self->entry);

    return self;
}
