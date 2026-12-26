/* HSTMATCH module=hstp_trans_main.prx start=0x00280d2c end=0x002812cc symbol=FUN_00280d2c lang=c++ */
/* Clone of src/eboot/apply_selected_entries_0026fcec.cpp (hstclone.py tag c1222k0): addresses substituted; exact match verified; names and types await human review. */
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
extern int *DAT_003eb004;
extern Catalog *DAT_003ea8e8;
extern void *DAT_003e1e48;
extern int DAT_003a6e14, DAT_003a6e18;
void FUN_0022d288(Progress *);
void FUN_0022d170(Progress *);
void FUN_001cd610(void *, int, int);
void FUN_001cd708(void *, int, int);
void FUN_001cd780(void *, int, int);
void FUN_001cd7f8(void *, int, int);
Record *FUN_000dca74(void *, int, int);
void FUN_001cdd24(int *, int, int, int = 4);
int FUN_0028b678(Node **, List *, Node **, const Elem *);
void FUN_0028a260(Panel *, int, int);
void FUN_002bd088();
}
inline int Clamp(const int &x, const int &lo, const int &hi) { return x < lo ? lo : hi < x ? hi : x; }
extern "C" void FUN_00280d2c(Panel *p)
{
    p->total = 0.0f;
    p->progress->score = DAT_003eb004;
    FUN_0022d288(p->progress);
    Vec &entries = p->entries;
    int i;
    for (i = 0; i < entries.size(); ++i) {
        if (!entries[i]->selected)
            continue;
        int kind = entries[i]->kind;
        if (kind == 0) {
            FUN_001cd610(DAT_003ea8e8->flags, entries[i]->id, 4);
            entries[i]->applied = 1;
        } else if (kind == 1) {
            FUN_001cd708(DAT_003ea8e8->flags, entries[i]->id, 4);
            entries[i]->applied = 1;
            Record *r = FUN_000dca74(DAT_003e1e48, 1, entries[i]->id);
            if (r)
                p->total += r->value;
            p->update = 1;
        } else if (kind == 2) {
            FUN_001cd780(DAT_003ea8e8->flags, entries[i]->id, 4);
            entries[i]->applied = 1;
            Record *r = FUN_000dca74(DAT_003e1e48, 2, entries[i]->id);
            if (r)
                p->total += r->value;
            p->update = 1;
        } else if (kind == 3) {
            FUN_001cd7f8(DAT_003ea8e8->flags, entries[i]->id, 4);
            entries[i]->applied = 1;
            Record *r = FUN_000dca74(DAT_003e1e48, 3, entries[i]->id);
            if (r)
                p->total += r->value;
            p->update = 1;
        } else if (kind == 4) {
            int group = entries[i]->group;
            if (group == 0) {
                FUN_001cdd24(DAT_003eb004, 7, entries[i]->id);
                entries[i]->applied = 1;
            } else if (group == 1) {
                FUN_001cdd24(DAT_003eb004, 8, entries[i]->id);
                entries[i]->applied = 1;
            } else if (group == 2) {
                FUN_001cdd24(DAT_003eb004, 9, entries[i]->id);
                entries[i]->applied = 1;
            } else if (group == 3) {
                FUN_001cdd24(DAT_003eb004, 10, entries[i]->id);
                entries[i]->applied = 1;
            } else if (group == 4) {
                FUN_001cdd24(DAT_003eb004, 11, entries[i]->id);
                entries[i]->applied = 1;
            } else if (group == 5) {
                int id = entries[i]->id;
                if (id == 0)
                    FUN_001cdd24(DAT_003eb004, 12, 1);
                else if (id == 1)
                    FUN_001cdd24(DAT_003eb004, 12, 5);
                else if (id == 2)
                    FUN_001cdd24(DAT_003eb004, 12, 10);
                entries[i]->applied = 1;
            } else if (group == 7) {
                FUN_001cdd24(DAT_003eb004, 5, entries[i]->id);
                entries[i]->applied = 1;
            } else if (group == 6) {
                FUN_001cdd24(DAT_003eb004, 6, entries[i]->id);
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
            FUN_0028b678(&out, &p->list, &head, &copy);
        }
    }
    p->score -= p->cost;
    int *score = DAT_003eb004;
    *score = p->score;
    *score = Clamp(*score, DAT_003a6e14, DAT_003a6e18);
    FUN_0028a260(p, p->score, 1);
    p->cost = 0;
    p->changed = 1;
    p->timer = 0;
    if (p->total > 0.0f)
        FUN_0022d170(p->progress);
    FUN_002bd088();
}
