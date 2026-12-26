/* HSTMATCH module=EBOOT.BIN start=0x001cbedc end=0x001cc190 symbol=FUN_001cbedc lang=c++ */
/* Reconstruction by an AI agent from the disassembly, sibling of panel_pick_text_001cb980.cpp and print_object_name_001cb5ec.cpp; exact match verified; names and types await human review. */
#include "hst/panel_data.h"

struct Speaker {
    virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4();
    virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9();
    virtual void d10();
    virtual int Kind();
};

enum { SPEAKER_EVENT = 1 };

struct Npc {
    char pad00[0x34];
    int text_id;                    /* 0x34 */
};

struct Manager {
    char pad00[0x4c];
    Npc **npcs;                     /* 0x4c */
    char pad50[0x64 - 0x50];
    const char **names;             /* 0x64 */
    unsigned nameCount;             /* 0x68 */
    const char *Name(int i) const { return names[i]; }
    char pad6c[0x15c - 0x6c];
    PanelData *panel;               /* 0x15c */
};

extern "C" {
extern const char DAT_002ea308[];   /* "" */
extern const char DAT_002eaa88[];   /* "EVENT%02d_%02d_%s" */
const char *FUN_00287460(Speaker *);
int FUN_00014a40(const char *);
int FUN_0000d62c(const char *);
int FUN_000143b0(char *, const char *, ...);
char *FUN_000149a8(char *, const char *);
int FUN_00014934(const char *, const char *);
u8 *FUN_002294f4(void *map, TextBank *bank, const char *key, int index);
void FUN_0018a950(u32, const char *);
void FUN_001cd88c(PanelData *, int, int);
int FUN_002297d8(void *map, const char *key, int index);
TextBank *FUN_0018c9f4(int);
}

inline const char *Lookup(TextBank *bank, int idx)
{
    if (bank->loaded == 0)
        return TEXT_NOT_LOADED;
    if (bank->header->groupCount < 1)
        return TEXT_NO_GROUP;
    if (idx < 0 || idx >= bank->groups[0].count)
        return TEXT_NO_INDEX;
    return bank->groups[0].strings[idx];
}

inline int EventNumber(const char *name)
{
    int number = -1;
    if (name != 0) {
        const char *p = name + FUN_00014a40(name) - 1;
        while (*p >= '0' && *p <= '9')
            p--;
        if (p != 0)
            number = FUN_0000d62c(p + 1);
    }
    return number;
}

inline void ShowText(PanelData *panel, const char *key, const char *caption)
{
    u8 *found = FUN_002294f4(panel->map34, panel->bank, key, 0);
    if (found != 0) {
        panel->unk63 = 0;
        panel->unk64 = 0;
        panel->text = found;
        panel->unk6c = 0;
        panel->unk70 = 0;
        FUN_0018a950(panel->unk20, caption);
        FUN_001cd88c(panel, 2, 1);
    }
    panel->unk74 = -1;
    panel->unk78 = -1;
    FUN_002297d8(panel->map34, key, 0);
}

/* Shows the text that belongs to a speaker's key; a key that names a character is shown with that character's name. */
extern "C" void FUN_001cbedc(Manager *self, Speaker *speaker, int sub_index, const char *key)
{
    if (speaker == 0)
        return;

    char buf[256];
    if (speaker->Kind() == SPEAKER_EVENT)
        FUN_000143b0(buf, DAT_002eaa88, EventNumber(FUN_00287460(speaker)), sub_index, key);
    else
        FUN_000149a8(buf, key);

    int npc = -1;
    for (unsigned i = 0; i < self->nameCount; i++) {
        if (self->Name(i) != 0 && FUN_00014934(key, self->Name(i)) == 0) {
            npc = i;
            break;
        }
    }
    if (npc < 0) {
        ShowText(self->panel, buf, DAT_002ea308);
    } else {
        Npc *found = self->npcs[npc];
        const char *text = Lookup(FUN_0018c9f4(7), found->text_id);
        ShowText(self->panel, buf, text);
        self->panel->unk5c = found;
    }
}
