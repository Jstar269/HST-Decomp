/* HSTMATCH module=hstp_trans_main.prx start=0x0026d1ac end=0x0026d4cc symbol=FUN_0026d1ac lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s2, Sonnet 5.6); exact match verified; names and types await human review. */
struct Menu;
struct Slot { char name[0xf4]; };
struct Room { char pad0[0x15d]; Slot slots[4]; char pad1[0x5f4 - 0x15d - 4 * 0xf4]; char title[128]; char pad2[0x2c02 - 0x674]; unsigned char dirty; };
struct Lobby { char pad[0x5c]; Room *room; int mode; int count; };
struct Group { const char **text; int count; int pad; };
struct Table {
    int id; void *data; struct Head { int a, b, groups; } *head; Group *groups;
    const char *Get(int g, int i) const;
};
struct Pane;
extern "C" {
Table *FUN_001991d4(int id);
void FUN_0011e940(Menu *m, int kind, const char *text, int a, int b);
void FUN_0011e950(Menu *m, int kind, const char *text, int a);
void FUN_0026db2c(Lobby *l);
void FUN_000bdd78(void *f, int a);
void FUN_001bfc3c(void *p, int a);
void FUN_00108f54(void *m, int a);
void FUN_0026d4cc(Lobby *l);
void FUN_000143b0(char *buf, const char *fmt, ...);
int FUN_00014934(const char *a, const char *b);
void FUN_000149a8(char *dst, const char *src);
extern Menu *DAT_003ea8ec;
extern void *DAT_003e1e04;
extern char DAT_003eaad8[];
extern const char DAT_002d10d4[], DAT_002d10d0[], DAT_002d10cc[], DAT_003a6660[];
}
inline const char *Table::Get(int g, int i) const
{
    if (!data)
        return DAT_002d10d4;
    if (head->groups < g + 1)
        return DAT_002d10d0;
    if (groups[g].count < i + 1)
        return DAT_002d10cc;
    return groups[g].text[i];
}
extern "C" void FUN_0026d1ac(Lobby *self, int mode)
{
    self->mode = mode;
    switch (mode) {
    case 0:
        FUN_0011e950(DAT_003ea8ec, 3, FUN_001991d4(17)->Get(16, 0), 8);
        FUN_0026db2c(self);
        break;
    case 1:
        FUN_00108f54(DAT_003ea8ec, 1);
        FUN_00108f54(self, 0);
        FUN_0026d4cc(self);
        break;
    case 2: {
        FUN_001bfc3c(DAT_003eaad8, 3);
        self->room->dirty = 1;
        FUN_0011e940(DAT_003ea8ec, 0, FUN_001991d4(17)->Get(16, 1), 0, 0);
        FUN_0026db2c(self);
        self->count = 0;
        int n = 1;
        char name[128];
        for (;;) {
            char num[16];
            FUN_000143b0(num, DAT_003a6660, n);
            FUN_000143b0(name, FUN_001991d4(18)->Get(12, 1), num);
            bool used = false;
            for (int i = 0; i < 4; i++) {
                if (!FUN_00014934(self->room->slots[i].name, name))
                    used = true;
            }
            if (!used)
                break;
            n++;
        }
        FUN_000149a8(self->room->title, name);
        break;
    }
    case 3:
        FUN_0011e940(DAT_003ea8ec, 2, FUN_001991d4(17)->Get(16, 6), 0, 0);
        FUN_0026db2c(self);
        FUN_000bdd78(DAT_003e1e04, 5);
        break;
    }
}
