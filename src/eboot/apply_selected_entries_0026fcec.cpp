/* HSTMATCH module=EBOOT.BIN start=0x0026fcec end=0x0027028c symbol=FUN_0026fcec lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
struct Elem {
    unsigned char f0, selected, applied, flags;
    int unk4, id, unkc, unk10, kind, group, rest[5];
};
struct Vec {
    Elem **data;
    unsigned n, capacity;
    unsigned size() const { return n; }
    Elem *operator[](unsigned i) { return data[i]; }
};
struct Node;
struct List {
    int unk0, count;
    Node *head;
};
struct Progress {
    char pad0[0x170];
    int *score;
};
struct Catalog {
    char pad0[0x80];
    unsigned char flags[1];
};
struct Record {
    char pad0[0x5e];
    short value;
};
struct Panel {
    char pad0[0xd8];
    Vec entries;
    List list;
    char padf0[0x360];
    int cost;
    char pad454[0x1c];
    int score;
    char pad474[0x510];
    unsigned char changed;
    char pad985[0x8f];
    unsigned char update;
    char pada15[0x13];
    float total;
    char pada2c[0xc];
    int timer;
    Progress *progress;
};

extern "C" {
extern int *DAT_00341ccc;
extern Catalog *DAT_003415a8;
extern void *DAT_00338b08;
extern int DAT_002fe130, DAT_002fe134;
void FUN_0021dd14(Progress *);
void FUN_0021dbfc(Progress *);
void FUN_001bf884(void *, int, int);
void FUN_001bf948(void *, int, int);
void FUN_001bf980(void *, int, int);
void FUN_001bf9b8(void *, int, int);
Record *FUN_000d8c24(void *, int, int);
void FUN_001bfdd0(int *, int, int, int = 4);
int FUN_0027a394(Node **, List *, Node **, const Elem *);
void FUN_00278f7c(Panel *, int, int);
void FUN_002ad8cc();
}
inline int Clamp(const int &x, const int &lo, const int &hi) { return x < lo ? lo : hi < x ? hi : x; }
extern "C" void FUN_0026fcec(Panel *p)
{
    p->total = 0.0f;
    p->progress->score = DAT_00341ccc;
    FUN_0021dd14(p->progress);
    Vec &entries = p->entries;
    int i;
    for (i = 0; i < entries.size(); ++i) {
        if (!entries[i]->selected)
            continue;
        int kind = entries[i]->kind;
        if (kind == 0) {
            FUN_001bf884(DAT_003415a8->flags, entries[i]->id, 4);
            entries[i]->applied = 1;
        } else if (kind == 1) {
            FUN_001bf948(DAT_003415a8->flags, entries[i]->id, 4);
            entries[i]->applied = 1;
            Record *r = FUN_000d8c24(DAT_00338b08, 1, entries[i]->id);
            if (r)
                p->total += r->value;
            p->update = 1;
        } else if (kind == 2) {
            FUN_001bf980(DAT_003415a8->flags, entries[i]->id, 4);
            entries[i]->applied = 1;
            Record *r = FUN_000d8c24(DAT_00338b08, 2, entries[i]->id);
            if (r)
                p->total += r->value;
            p->update = 1;
        } else if (kind == 3) {
            FUN_001bf9b8(DAT_003415a8->flags, entries[i]->id, 4);
            entries[i]->applied = 1;
            Record *r = FUN_000d8c24(DAT_00338b08, 3, entries[i]->id);
            if (r)
                p->total += r->value;
            p->update = 1;
        } else if (kind == 4) {
            int group = entries[i]->group;
            if (group == 0) {
                FUN_001bfdd0(DAT_00341ccc, 7, entries[i]->id);
                entries[i]->applied = 1;
            } else if (group == 1) {
                FUN_001bfdd0(DAT_00341ccc, 8, entries[i]->id);
                entries[i]->applied = 1;
            } else if (group == 2) {
                FUN_001bfdd0(DAT_00341ccc, 9, entries[i]->id);
                entries[i]->applied = 1;
            } else if (group == 3) {
                FUN_001bfdd0(DAT_00341ccc, 10, entries[i]->id);
                entries[i]->applied = 1;
            } else if (group == 4) {
                FUN_001bfdd0(DAT_00341ccc, 11, entries[i]->id);
                entries[i]->applied = 1;
            } else if (group == 5) {
                int id = entries[i]->id;
                if (id == 0)
                    FUN_001bfdd0(DAT_00341ccc, 12, 1);
                else if (id == 1)
                    FUN_001bfdd0(DAT_00341ccc, 12, 5);
                else if (id == 2)
                    FUN_001bfdd0(DAT_00341ccc, 12, 10);
                entries[i]->applied = 1;
            } else if (group == 7) {
                FUN_001bfdd0(DAT_00341ccc, 5, entries[i]->id);
                entries[i]->applied = 1;
            } else if (group == 6) {
                FUN_001bfdd0(DAT_00341ccc, 6, entries[i]->id);
                entries[i]->applied = 1;
            }
        }
    }
    for (int j = entries.size() - 1; j >= 0; --j) {
        if (entries[j]->selected) {
            Elem copy = *entries[j];
            copy.selected = 0;
            Node *out;
            Node *head = p->list.head;
            FUN_0027a394(&out, &p->list, &head, &copy);
        }
    }
    p->score -= p->cost;
    int *score = DAT_00341ccc;
    *score = p->score;
    *score = Clamp(*score, DAT_002fe130, DAT_002fe134);
    FUN_00278f7c(p, p->score, 1);
    p->cost = 0;
    p->changed = 1;
    p->timer = 0;
    if (p->total > 0.0f)
        FUN_0021dbfc(p->progress);
    FUN_002ad8cc();
}
