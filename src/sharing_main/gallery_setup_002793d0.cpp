/* HSTMATCH module=hstp_trans_main.prx start=0x002793d0 end=0x00279c1c symbol=FUN_002793d0 lang=c++ data=0x003a6b9c */
/* Reconstruction by an AI agent: port of gallery_setup_00268454.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */

#include "hst/gallery.h"

enum { SPECTATOR_KINDS = 7 };

/* Tells the range functions which kind of iterator they get. */
struct InputTag {};
struct Tag : InputTag {};
struct False {};

struct Iter {
    int *p;
    Iter(int *q) : p(q) {}
    int &operator*() const { return *p; }
    Iter &operator++() { ++p; return *this; }
    Iter &operator--() { --p; return *this; }
    Iter operator+(int n) const { return Iter(p + n); }
};

inline int operator-(const Iter &a, const Iter &b) { return a.p - b.p; }
inline bool operator<(const Iter &a, const Iter &b) { return a.p < b.p; }

struct IntVec;

struct Seat {
    int key;               /* 0x00 */
    char pad04[0xc];
    BillboardVector pos;   /* 0x10 middle of the stand */
    float width;           /* 0x20 */
    float unk24;
    float depth;           /* 0x28 */
    float unk2c;
};

struct Random {
    int seed;
    int Next(int n)
    {
        int next = seed * 0x343fd + 0x269ec3;
        seed = next;
        return ((next >> 16) & 0x7fff) % n;
    }
    unsigned operator()(int n) { seed = seed * 0x343fd + 0x269ec3; return ((seed >> 16) & 0x7fff) % (unsigned)n; }
};

struct Game {
    char pad0000[0x40];
    char seats[0xd68 - 0x40]; /* 0x0040 */
    char court[0x1360 - 0xd68]; /* 0x0d68 name of the folder of the court */
    Random random;         /* 0x1360 */
};

extern "C" {
extern PtrVec<Model> DAT_003f3b04;      /* one model for each kind of spectator */
extern Game *DAT_003e95e0;
void *FUN_00000bcc(unsigned);
int FUN_000143b0(char *, const char *, ...); /* sprintf */
char *FUN_000149a8(char *, const char *); /* strcpy */
Model *FUN_00054098(Model *);
void FUN_0005427c(Model *, const char *, const char *, int, int, int, int);
void FUN_000550a0(IntVec *, int);
void FUN_00055be8(GalleryBody *, const BillboardVector &);
GalleryBody *FUN_000577ec(GalleryBody *);
Textures *FUN_0005e454(Textures *, const char *, Rig *, const char *, int, const char *, const char *, const char *);
void FUN_0005fa04(GalleryBody *, int, const char *, const char *, int, const char *, const char *, const char *);
void FUN_00147d14(IntVec *, const int *, const int *, Tag);
Seat *FUN_001516e4(char *, int);
void FUN_00151f80(PtrVec<Model> *, Model *const *, False);
void FUN_0027a248(PtrVec<Spectator> *, Spectator *const *, False);
}

inline void *operator new(unsigned size) { return FUN_00000bcc(size); }

struct IntVec {
    int *data;
    int size;
    unsigned cap;
    IntVec(const int *first, const int *last) : data(0), size(0), cap(0) { FUN_00147d14(this, first, last, Tag()); }
    ~IntVec() { FUN_000550a0(this, 0); }
    int &operator[](unsigned i) { return data[i]; }
    Iter begin() { return Iter(data); }
    Iter end() { return Iter(data + size); }
};

inline void IterSwap(Iter a, Iter b)
{
    int t = *a;
    *a = *b;
    *b = t;
}

inline void RandomShuffle(Iter first, Iter last, Random &random)
{
    int n = last - first;
    if (n > 1) {
        for (--last; first < last; ++first, --n) {
            int k = random(n);
            IterSwap(first, Iter(first.p + k));
        }
    }
}

inline void Grow(PtrVec<Model> &v, Model *const &x) { FUN_00151f80(&v, &x, False()); }
inline void Grow(PtrVec<Spectator> &v, Spectator *const &x) { FUN_0027a248(&v, &x, False()); }

inline void Push(PtrVec<Model> &v, Model *const &x)
{
    if (v.size < v.cap) {
        v.size++;
        *(v.data + v.size - 1) = x;
    } else
        Grow(v, x);
}

inline void Push(PtrVec<Spectator> &v, Spectator *const &x)
{
    if (v.size < v.cap) {
        v.size++;
        *(v.data + v.size - 1) = x;
    } else
        Grow(v, x);
}

/* Fills the stand of a court with spectators: loads the models when asked to, makes `count` of them with the kinds in a
   random order, and seats them in rows. */
extern "C" void FUN_002793d0(Gallery *self, int stand, int count, int load)
{
    if (load) {
        for (int i = 0; i < SPECTATOR_KINDS; i++) {
            char path[256];
            char folder[256];
            char court[64];
            FUN_000149a8(court, DAT_003e95e0->court);
            FUN_000143b0(path, "data/court/%s/gallery/gall%02d.i3r", court, i);
            FUN_000143b0(folder, "data/court/%s/gallery/%s", court, "sourceimages/");
            Model *made = (Model *)FUN_00000bcc(48);
            if (made)
                made = FUN_00054098(made);
            Model *model = made;
            FUN_0005427c(model, path, folder, 0, 0, 0, 0);
            Push(DAT_003f3b04, model);
        }
    }
    int kinds[SPECTATOR_KINDS] = {0, 1, 2, 3, 4, 5, 6};
    IntVec order(kinds, &kinds[SPECTATOR_KINDS - 1]);
    RandomShuffle(order.begin(), order.end(), DAT_003e95e0->random);
    for (int i = 0; i < count; i++) {
        int kind = order[i % SPECTATOR_KINDS];
        Spectator *item = (Spectator *)FUN_00000bcc(sizeof(Spectator));
        GalleryBody *body = (GalleryBody *)FUN_00000bcc(sizeof(GalleryBody));
        if (body)
            body = FUN_000577ec(body);
        item->anim = body;
        item->anim->SetModel(DAT_003f3b04[kind]);
        char path[256];
        char folder[256];
        char court[64];
        char from[64];
        char to[64];
        FUN_000149a8(court, DAT_003e95e0->court);
        FUN_000143b0(path, "data/court/%s/gallery/gallery.tat", court);
        FUN_000143b0(folder, "data/court/%s/gallery/%s", court, "sourceimages/");
        FUN_000143b0(from, "gall00_");
        FUN_000143b0(to, "gall%02d_", kind);
        Textures *textures = (Textures *)FUN_00000bcc(20);
        if (textures)
            textures = FUN_0005e454(textures, path, item->anim->rig, folder, 0, from, to, to);
        item->textures = textures;
        FUN_000143b0(path, "data/court/%s/gallery/gall%02d_front.tat", court, 0);
        FUN_000143b0(folder, "data/court/%s/gallery/%s", court, "sourceimages/");
        FUN_0005fa04(item->anim, GALLERY_FRONT, path, folder, 0, from, to, to);
        FUN_000143b0(path, "data/court/%s/gallery/gall%02d_back.tat", court, 0);
        FUN_000143b0(folder, "data/court/%s/gallery/%s", court, "sourceimages/");
        FUN_0005fa04(item->anim, GALLERY_BACK, path, folder, 0, from, to, to);
        FUN_000143b0(path, "data/court/%s/gallery/gall%02d_down.tat", court, 0);
        FUN_000143b0(folder, "data/court/%s/gallery/%s", court, "sourceimages/");
        FUN_0005fa04(item->anim, GALLERY_DOWN, path, folder, 0, from, to, to);
        FUN_000143b0(path, "data/court/%s/gallery/gall%02d_clap.tat", court, 0);
        FUN_000143b0(folder, "data/court/%s/gallery/%s", court, "sourceimages/");
        FUN_0005fa04(item->anim, GALLERY_CLAP, path, folder, 0, from, to, to);
        FUN_00055be8(item->anim, BillboardVector(0.0f, 0.0f, 0.0f, 1.0f));
        item->tick = 0;
        Push(self->items, item);
    }
    Seat *seat = FUN_001516e4(DAT_003e95e0->seats, stand);
    BillboardVector middle = seat->pos;
    BillboardVector corner;
    corner.x = seat->pos.x - seat->width / 2.0f;
    corner.y = seat->pos.y;
    corner.z = seat->pos.z;
    corner.w = seat->pos.w;
    corner.z -= seat->pos.z > 0.0f ? seat->depth / 2.0f : -seat->depth / 2.0f;
    bool behind = seat->pos.z > 0.0f;
    int columns = (int)seat->width;
    if (columns <= 0)
        columns = 1;
    int rows = count / columns + 1;
    for (int row = 0; row < rows; row++) {
        int column;
        for (column = 0; column < columns; column++) {
            unsigned at = column + row * columns;
            if (at >= self->items.size)
                break;
            float x = (float)(column + (0.1 + corner.x + 0.8 * (float)DAT_003e95e0->random.Next(10) / 10.0));
            float z = corner.z + (float)(behind ? row : -row);
            Spectator *item = self->items[at];
            item->origin.x = x;
            item->origin.y = corner.y;
            item->origin.z = z;
            item->origin.w = corner.w;
            item = self->items[at];
            item->pos.x = item->origin.x;
            item->pos.y = item->origin.y;
            item->pos.z = item->origin.z;
            item->pos.w = item->origin.w;
        }
        if (self->items.size <= (unsigned)(column + row * columns))
            break;
    }
}
