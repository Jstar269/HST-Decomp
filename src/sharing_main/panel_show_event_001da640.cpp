/* HSTMATCH module=hstp_trans_main.prx start=0x001da640 end=0x001da890 symbol=FUN_001da640 lang=c++ */
/* Reconstruction by an AI agent from the disassembly, debug-build form of panel_show_event_001cbedc.cpp with the key builder out of line; exact match verified; names and types await human review. */
#define HST_TEXT_BANK_SHARING
#include "hst/panel_data.h"

struct Speaker;

struct Npc {
    char pad00[0x34];
    int text_id;                    /* 0x34 */
};

struct Manager {
    char pad00[0x4c];
    Npc **npcs;                     /* 0x4c */
    unsigned npcCount;              /* 0x50 */
    char pad54[0x64 - 0x54];
    const char **names;             /* 0x64 */
    unsigned nameCount;             /* 0x68 */
    const char *Name(int i) const { return names[i]; }
    char pad6c[0x15c - 0x6c];
    PanelData *panel;               /* 0x15c */
};

extern "C" {
void FUN_001d0468(const char *format, ...);
extern const char DAT_00391f58[];   /* "assertion \"%s\" failed: file \"%s\", line %d\n" */
extern const char DAT_00391fac[];   /* source file name */
extern const char DAT_00392974[];   /* "npcIndex < m_Npc.size()" */
extern const char DAT_00391ff0[];   /* "" */
void FUN_001d9d14(Manager *, char *out, Speaker *, int sub_index, const char *key);
int FUN_00014934(const char *, const char *);
u8 *FUN_00238a68(void *map, TextBank *bank, const char *key, int index);
void FUN_0019709c(u32, const char *);
void FUN_001dbf68(PanelData *, int, int);
int FUN_00238d4c(void *map, const char *key, int index);
TextBank *FUN_001991d4(int);
}

#define HST_ASSERT(cond, text, line) do { if (!(cond)) { FUN_001d0468(DAT_00391f58, text, DAT_00391fac, line); for (;;) {} } } while (0)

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

inline void ShowText(PanelData *panel, const char *key, const char *caption)
{
    u8 *found = FUN_00238a68(panel->map34, panel->bank, key, 0);
    if (found != 0) {
        panel->unk63 = 0;
        panel->unk64 = 0;
        panel->text = found;
        panel->unk6c = 0;
        panel->unk70 = 0;
        FUN_0019709c(panel->unk20, caption);
        FUN_001dbf68(panel, 2, 1);
    }
    panel->unk74 = -1;
    panel->unk78 = -1;
    FUN_00238d4c(panel->map34, key, 0);
}

/* Shows the text that belongs to a speaker's key; a key that names a character is shown with that character's name. */
extern "C" void FUN_001da640(Manager *self, Speaker *speaker, int sub_index, const char *key)
{
    if (speaker == 0)
        return;

    char buf[256];
    FUN_001d9d14(self, buf, speaker, sub_index, key);

    int npc = -1;
    for (unsigned i = 0; i < self->nameCount; i++) {
        if (self->Name(i) != 0 && FUN_00014934(key, self->Name(i)) == 0) {
            npc = i;
            break;
        }
    }
    if (npc < 0) {
        ShowText(self->panel, buf, DAT_00391ff0);
    } else {
        HST_ASSERT(npc < self->npcCount, DAT_00392974, 5484);
        Npc *found = self->npcs[npc];
        const char *text = Lookup(FUN_001991d4(7), found->text_id);
        ShowText(self->panel, buf, text);
        self->panel->unk5c = found;
    }
}
