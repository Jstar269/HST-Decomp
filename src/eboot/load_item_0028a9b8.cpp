/* HSTMATCH module=EBOOT.BIN start=0x0028a9b8 end=0x0028ac5c symbol=FUN_0028a9b8 lang=c++ */
/* Clone of src/sharing_main/load_item_0029c1ac.cpp (hstclone.py tag a1225hEh): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s15, Claude Opus 5.6, from the draft wip/load_item_data_0028a9b8.cpp); exact match verified; names and types await human review. */
/* Load an item: copy its description, react to its state when it belongs to the current stage, and collect the
   placements of that stage and item kind with their ground code. */
struct Vec3 {
    float x, y, z;
};

struct ItemInfo {
    int unk00;                /* 0x00 */
    int unk04;                /* 0x04 */
    int id;                   /* 0x08 */
    int kind;                 /* 0x0c */
    int state;                /* 0x10 */
    int unk14;                /* 0x14 */
    int unk18;                /* 0x18 */
    float unk1c;              /* 0x1c */
    int unk20;                /* 0x20 */
    int unk24;                /* 0x24 */
    int unk28;                /* 0x28 */
    unsigned char unk2c;      /* 0x2c */
    signed char unk2d;        /* 0x2d */
    char name[50];            /* 0x2e */
};

struct Placement {
    short stage;              /* 0x00 */
    short kind;               /* 0x02 */
    int unk04;                /* 0x04 */
    short ground;             /* 0x08 */
    short unk0a;              /* 0x0a */
    int unk0c;                /* 0x0c */
    Vec3 pos;                 /* 0x10 */
};

struct Tag {};
struct Vector;

extern "C" {
void FUN_0028c860(Vector *, unsigned, Tag);
void FUN_0028c81c(Vector *, const Placement &, Tag);
}

inline void *operator new(unsigned, void *p) { return p; }

struct Vector {
    Placement *data;
    unsigned size;
    unsigned capacity;
    const Placement *begin() const { return data; }
    const Placement *end() const { return data + size; }
    void clear() { FUN_0028c860(this, size, Tag()); }
    void push_back(const Placement &v)
    {
        if (size < capacity) {
            new (data + size) Placement(v);
            size++;
        } else {
            FUN_0028c81c(this, v, Tag());
        }
    }
};

struct Terrain {
    char pad00[8];
    int mesh;                 /* 0x08 */
};

struct Game {
    char pad00[0xcc];
    int stage;                /* 0xcc */
    int course;               /* 0xd0 */
};

struct Item {
    char pad00[0x54];
    bool active;              /* 0x54 */
    char pad55[0x70 - 0x55];
    Terrain *terrain;         /* 0x70 */
    char pad74[0x80 - 0x74];
    ItemInfo info;            /* 0x80 */
    Vector placements;        /* 0xe0 */
};

extern "C" {
extern Game *DAT_0034a114;
int FUN_0022cad0(int stage, int course, int id);
void FUN_0028ad5c(Item *);
int FUN_0002fe80(int mesh, const Vec3 *pos);
}

struct Iter {
    const Placement *p;
    Iter(const Placement *q) : p(q) {}
    const Placement &operator*() const { return *p; }
    const Placement *operator->() const { return p; }
    Iter &operator++() { ++p; return *this; }
};
inline bool operator==(const Iter &a, const Iter &b) { return a.p == b.p; }
inline bool operator!=(const Iter &a, const Iter &b) { return !(a == b); }

static inline int NextStage() { return DAT_0034a114->stage + 1; }
static inline int Ground(Terrain *t, const Vec3 *pos) { return t->mesh ? FUN_0002fe80(t->mesh, pos) : -1; }

extern "C" void FUN_0028a9b8(Item *self, const ItemInfo *info, const Vector *all)
{
    self->info = *info;
    if (FUN_0022cad0(DAT_0034a114->stage, DAT_0034a114->course, self->info.id)) {
        switch (self->info.state) {
        case 0:
            self->active = false;
            break;
        case 1:
            break;
        case 2:
            FUN_0028ad5c(self);
            break;
        }
    }
    self->placements.clear();
    for (Iter it = all->begin(); it != all->end(); ++it) {
        if (it->stage == NextStage() && info->kind == it->kind) {
            Placement place = *it;
            place.ground = Ground(self->terrain, &place.pos);
            self->placements.push_back(place);
        }
    }
}
