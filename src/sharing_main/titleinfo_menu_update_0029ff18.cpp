/* HSTMATCH module=hstp_trans_main.prx start=0x0029ff18 end=0x002a0bc4 symbol=FUN_0029ff18 lang=c++ */
/* Clone of src/eboot/titleinfo_menu_update_0028e750.cpp (hstclone.py tag clean-pilot-20261227): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the cells of a table are untyped, and every text lookup goes through GetText; exact match verified; MATCH-PENDING matching idiom: the cells of a column are untyped and cast in GetText only for the order of an addition; with the typed `const char **` of hst/text_bank_lookup.h 3 words differ; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified (table lookups via a static inline GetText with early returns, inline_depth(8)); names and types await human review. */

enum { RING_FRAMES = 32, EXIT_DELAY = 60 };

struct Rect {
    char pad0[4];
    short x0;
    short pad6;
    short x1;
    short padA;
    short padC;
    unsigned short flags;
    char pad10[0x24 - 0x10];
    int f24;
    int f28;

    void SetFrame(int k) { f24 = f28 + k; }
    void SetX(short x)
    {
        short d = x - x0;
        x0 = x;
        x1 += d;
    }
};

struct Visible {
    virtual void m0();
    virtual void m1(bool);
};

struct Widget : Visible {
    char pad[0xe8 - 4];
    unsigned char unke8;
};

struct Panel : Visible {
    char pad[0xf8 - 4];
    const char *text;
    char pad1[0x138 - 0xfc];
    int dirty;
};

struct ItemList : Visible {
    char pad[0x10 - 4];
    void **items;
    int count;
    void *At(unsigned i) { return items[i]; }
};

struct Game {
    char pad0[4];
    int unk4;
    char pad8[0x18 - 8];
    char name[0x345 - 0x18];
    char unk345[0x36d - 0x345];
    unsigned char unk36d;
    char pad36e[0x493 - 0x36e];
    signed char slot;
    char pad494[0x617 - 0x494];
    unsigned char unk617;
    char pad618[0x2c08 - 0x618];
    int selected;
    int count;
};

struct Mgr {
    char pad[0x28];
    int state;
};

struct Cfg {
    char pad[0x8b];
    signed char a : 2;
    signed char b : 2;
    signed char c : 2;
};

struct Hdr {
    char pad[8];
    int ncols;
};

/* One column of a table. Its cells are untyped: a text table keeps strings there. */
struct Col {
    void *data;
    int size;
    int cap;
};

struct Ent {
    int f0;
    int loaded;
    Hdr *hdr;
    Col *cols;
};

struct Sink {
    virtual void s0();
    virtual void s1();
    virtual void s2();
};

struct Cam {
    virtual void c0();
    virtual void c1();
    virtual void c2();
    virtual void c3();
    virtual void c4();
    virtual void c5(int);
    virtual void c6(float);
    virtual void c7();
    virtual void c8();
    virtual void c9();
    virtual void c10();
    virtual void c11();
};

struct Menu {
    virtual void d0();
    virtual void d1();
    virtual void d2();
    virtual void d3();
    virtual void d4();
    virtual void d5();
    virtual void d6();
    virtual void d7();
    virtual int d8();
    char pad4[0x58 - 4];
    Widget *list;
    char pad5c[0x164 - 0x5c];
    int unk164;
    int unk168;
    char pad16c[0x51c - 0x16c];
    unsigned char unk51c;
    char pad51d[0x640 - 0x51d];
    Game *game;
    char pad644[0x64c - 0x644];
    int frame;
    char pad650[0x65c - 0x650];
    Visible *unk65c;
    char pad660[0x6a8 - 0x660];
    void *unk6a8;
    char pad6ac[0x1850 - 0x6ac];
    int mode;
    int exit_timer;
    char pad1858[0x185c - 0x1858];
    Rect *ring;
    int ring_frame;
    void *arrow_prev;
    void *arrow_next;
    char unk186c[0x10];
    char unk187c[0x10];
    Panel *panel_a;
    Panel *panel_b;
    char message[0x1a14 - 0x1894];
    char info_text[0x1b94 - 0x1a14];
    ItemList *slot_items;
    void *unk1b98;
    Rect *cur_tens;
    Rect *cur_ones;
    Rect *total_tens;
    Rect *total_ones;
    char pad1bac[2];
    short unk1bae;
    char pad1bb0[2];
    short unk1bb2;
    void *unk1bb4;
};

extern "C" {
extern char DAT_003f39a8[];
extern char DAT_003eaad8[];
extern char DAT_002d10cc[];
extern char DAT_002d10d0[];
extern char DAT_002d10d4[];
extern char DAT_003a7f20[];
extern char DAT_003a7f30[];
extern char DAT_003a7f40[];
extern int DAT_002db1e0[];
extern char DAT_003eade8;
extern char DAT_003eaf08;
extern int DAT_003a7f1c;
extern Mgr *DAT_003e1e04;
extern Cfg *DAT_003751d4;
extern Cam *DAT_003e1a00;
extern void *DAT_003e1a08;
extern void *DAT_003ea8ec;

void FUN_0029513c(Game *);
void FUN_00105470(void *, bool);
void FUN_00108a2c(Menu *);
void FUN_00244258(char *, int);
void FUN_0029f83c(Menu *, int);
void FUN_0029fdb0(Menu *);
void FUN_00048e38(int);
void FUN_002b40c8(void);
void FUN_00292408(Game *);
int FUN_00120568(void *);
int FUN_001204dc(void *);
void FUN_001bfc3c(char *, int);
int FUN_00111bf8(Widget *, int *, int, int);
void FUN_00268ae0(Menu *, int);
void FUN_00268f18(Menu *);
void FUN_00291364(void *, float);
void *FUN_00108124(void *, const char *);
Ent *FUN_001991d4(int);
void FUN_00113a50(Panel *);
void FUN_000143b0(char *, const char *, ...);
void FUN_00269b2c(Menu *);
Sink *FUN_0008f170(void *);
void FUN_0011988c(Sink *, const char *, int);
}

#pragma inline_depth(8)
static inline const char *GetText(Ent *e, int col, int row)
{
    if (e->loaded == 0)
        return DAT_002d10d4;
    if (e->hdr->ncols <= col)
        return DAT_002d10d0;
    if (row < 0 || row >= e->cols[col].size)
        return DAT_002d10cc;
    return ((const char **)e->cols[col].data)[row];
}

static inline void SetText(Panel *p, const char *s)
{
    p->text = s;
    p->dirty = 1;
    FUN_00113a50(p);
}

static inline void Center(Rect *r)
{
    short w = r->x1 - r->x0;
    short d = -w / 2;
    r->x0 += d;
    r->x1 += d;
}

static inline int Rank(int v)
{
    if (v <= 4)
        return 0;
    if (v <= 9)
        return 1;
    if (v <= 14)
        return 2;
    return 3;
}

static inline int Clamp(int v, const int &lo, const int &hi)
{
    return v < lo ? lo : (hi < v ? hi : v);
}

/* Per-frame update of the selection menu: advance the ring animation, handle input and state changes,
   refresh the arrows, titles, counter digits and slot highlights. */
extern "C" void FUN_0029ff18(Menu *self)
{
    if (self->d8() == 0)
        return;

    FUN_0029513c(self->game);
    int flag = self->game->unk617;
    bool hide = !flag;
    self->list->m1(hide);
    FUN_00105470(self->unk6a8, hide);
    FUN_00108a2c(self);

    int ring_frame = (self->ring_frame + 1) % RING_FRAMES;
    self->ring_frame = ring_frame;
    self->ring->f24 = self->ring->f28 + ring_frame;

    int mode = self->mode;
    if (mode == 4) {
        if (self->game->unk4 == 0)
            FUN_00244258(DAT_003f39a8, 0x39);
        else
            FUN_00244258(DAT_003f39a8, 0x37);
        return;
    }

    int mgr_state = 12;
    if (DAT_003e1e04 != 0)
        mgr_state = DAT_003e1e04->state;

    if (self->game->count == 0 && mode == 1) {
        FUN_0029f83c(self, 0);
        return;
    }
    if (mode == 5) {
        if (self->exit_timer >= EXIT_DELAY) {
            FUN_00048e38(1);
            FUN_002b40c8();
            FUN_00292408(self->game);
            FUN_00244258(DAT_003f39a8, 0x1e);
        }
        DAT_003e1a00->c6(10.0f);
        DAT_003e1a00->c5(5);
        DAT_003e1a00->c11();
        self->exit_timer++;
        return;
    }
    if (mgr_state == 8) {
        FUN_0029f83c(self, 4);
        return;
    }
    if (mgr_state == 6) {
        if (FUN_00120568(DAT_003ea8ec) != 0)
            FUN_0029f83c(self, 5);
        return;
    }
    if (mgr_state == 7) {
        FUN_0029f83c(self, 3);
        return;
    }

    if ((self->ring->flags & 3) == 0 && self->list->unke8 != 0 && self->game->count > 0) {
        if (mgr_state == 5)
            FUN_0029f83c(self, 2);
        self->list->unke8 = 0;
    } else if (mode == 1 && DAT_003751d4->a == 0) {
        FUN_001bfc3c(DAT_003eaad8, 6);
        self->unk51c = !self->unk51c;
    } else {
        int sel = self->game->selected;
        if (FUN_00111bf8(self->list, &sel, self->game->count, 0) != 0) {
            FUN_001bfc3c(DAT_003eaad8, 1);
            self->game->unk617 = 0;
        }
        self->game->selected = sel;
    }

    FUN_00268ae0(self, 0);
    FUN_00268f18(self);
    if (flag == 0) {
        FUN_00105470(self->arrow_prev, 1);
        FUN_00105470(self->arrow_next, 1);
    } else {
        FUN_00105470(self->arrow_prev, self->game->selected == 0);
        int total = self->game->count;
        bool on = true;
        if (total != 0 && self->game->selected != total - 1)
            on = false;
        FUN_00105470(self->arrow_next, on);
    }
    FUN_00291364(self->unk186c, 0.5f);
    FUN_00291364(self->unk187c, 0.5f);

    bool single = self->game->unk4 == 1;
    int slot = self->game->slot;
    void *w = FUN_00108124(self->unk1b98, DAT_003a7f20);
    FUN_00105470(w, !single);
    w = FUN_00108124(self->unk1b98, DAT_003a7f30);
    FUN_00105470(w, single);
    if (single) {
        SetText(self->panel_b, GetText(FUN_001991d4(6), 0, slot + 1));
        self->panel_b->m1(0);
        self->panel_a->m1(1);
    } else {
        if (self->game->unk36d != 0) {
            SetText(self->panel_a, GetText(FUN_001991d4(19), 0, 2));
        } else {
            int r0 = Rank(self->unk164);
            int r1 = Rank(self->unk168);
            DAT_003eade8 = DAT_002db1e0[r0];
            DAT_003eaf08 = DAT_002db1e0[r1];
            FUN_000143b0(self->info_text, GetText(FUN_001991d4(19), 14, r0), self->game->unk345);
            SetText(self->panel_a, self->info_text);
        }
        self->panel_a->m1(0);
        self->panel_b->m1(1);
    }
    FUN_00269b2c(self);
    self->unk65c->m1(1);

    int v = self->game->selected + 1;
    int total = self->game->count;
    int n = Clamp(v, DAT_003a7f1c, total);
    self->cur_tens->SetFrame(n / 10);
    FUN_00105470(self->cur_tens, n / 10 == 0);
    self->cur_ones->SetFrame(n % 10);
    self->total_tens->SetFrame(total / 10);
    FUN_00105470(self->total_tens, total / 10 == 0);
    self->total_ones->SetFrame(total % 10);
    self->frame++;

    switch (self->mode) {
    case 0:
        FUN_0011988c(FUN_0008f170(DAT_003e1a08), DAT_003a7f40, 0);
        if (self->game->count > 0) {
            FUN_0029f83c(self, 1);
        } else {
            FUN_0029fdb0(self);
            if (FUN_00120568(DAT_003ea8ec) != 0) {
                self->d7();
                FUN_00244258(DAT_003f39a8, 0x1e);
                return;
            }
        }
        break;
    case 1:
        Ent *e = FUN_001991d4(18);
        char *name = self->game->name;
        FUN_000143b0(self->message, GetText(e, 11, 0), name);
        FUN_0011988c(FUN_0008f170(DAT_003e1a08), self->message, 0);
        if ((DAT_003751d4->c != 0) ^ 1) {
            self->d7();
            FUN_00244258(DAT_003f39a8, 0x1e);
            return;
        }
        break;
    case 2:
        if (FUN_00120568(DAT_003ea8ec) != 0)
            FUN_0029f83c(self, 0);
        break;
    case 3:
        if (FUN_001204dc(DAT_003ea8ec) != 0) {
            FUN_00048e38(1);
            FUN_002b40c8();
            FUN_00292408(self->game);
            FUN_00244258(DAT_003f39a8, 0x1e);
            return;
        }
        break;
    }

    if (single) {
        ItemList *items = self->slot_items;
        for (int i = 0; i < items->count; i++)
            FUN_00105470(items->At(i), i != slot);
    } else {
        self->slot_items->m1(1);
    }

    Ent *e = FUN_001991d4(18);
    char *name = self->game->name;
    FUN_000143b0(self->message, GetText(e, 11, 0), name);
    FUN_0011988c(FUN_0008f170(DAT_003e1a08), self->message, 0);
    FUN_0008f170(DAT_003e1a08)->s2();
    DAT_003e1a00->c6(10.0f);
    DAT_003e1a00->c5(5);
    DAT_003e1a00->c11();
    FUN_00105470(self->unk1bb4, 0);
    if ((self->cur_tens->flags & 3) != 0) {
        self->cur_ones->SetX(self->unk1bae);
        Center(self->cur_ones);
    }
    if ((self->total_tens->flags & 3) != 0) {
        self->total_ones->SetX(self->unk1bb2);
        Center(self->total_ones);
    }
}
