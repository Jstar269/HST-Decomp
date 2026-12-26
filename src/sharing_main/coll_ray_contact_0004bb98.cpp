/* HSTMATCH module=hstp_trans_main.prx start=0x0004bb98 end=0x0004c078 symbol=FUN_0004bb98 lang=c++ */
/* Reconstruction by an AI agent: port of coll_ray_contact_0004b9a4.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* collision.cpp (per the Sharing twin's assert strings): contact callback for one triangle that a ray crosses, the
   sibling of coll_tri_contact_0004be54.cpp with the same types and shape notes. A contact farther than the one already
   kept is dropped; the triangle key and the attribute id go through the same two ignore lists. */

#pragma opt_strength_reduction off

struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(const Vec4 &v);
    bool operator==(const Vec4 &v) const { return x == v.x && y == v.y && z == v.z && w == v.w; }
} __attribute__((aligned(16)));

struct Mat4 { Vec4 r[4]; };

struct TriKey {
    Vec4 v[3];
    int type;
    int id;
    TriKey() {}
    TriKey(int t, int i, const Vec4 &a, const Vec4 &b, const Vec4 &c)
    {
        v[0] = a;
        v[1] = b;
        v[2] = c;
        type = t;
        id = i;
    }
    TriKey(const TriKey &k);
    bool operator==(const TriKey &k) const
    {
        return v[0] == k.v[0] && v[1] == k.v[1] && v[2] == k.v[2] && id == k.id && type == k.type;
    }
};

struct Hit {
    Vec4 pos;
    Vec4 normal;
    Vec4 c;
    float m30;
    float m34;
    int m38;
    int m3c;
    int m40;
    TriKey key;
};

struct TriKeyList {
    TriKey *data;
    unsigned size_;
    unsigned size() const { return size_; }
    bool Contains(const TriKey &k) const
    {
        unsigned i = 0;
        if (i < size()) {
            do {
                if (k == data[i])
                    return true;
            } while (++i < size());
        }
        return false;
    }
};

inline bool IdListContains(const int *p, int r)
{
    if (*p != 0) {
        do {
            if (*p++ == r)
                return true;
        } while (*p != 0);
    }
    return false;
}

struct Entry { char pad0[0x1c]; int m1c; char pad20[4]; };

struct State {
    int node;           /* 0x00 */
    Mat4 *nodeMtx;      /* 0x04 */
    char pad8[8];
    Mat4 mtx;           /* 0x10 */
    Vec4 m50;           /* 0x50 */
    Vec4 m60;           /* 0x60 */
    int m70;            /* 0x70 */
    int m74;            /* 0x74 */
    Mat4 *m78;          /* 0x78 */
    int m7c;            /* 0x7c */
    Hit *hit;           /* 0x80 */
    char pad84[4];
    unsigned char enable; /* 0x88 */
    char pad89[3];
    int m8c;            /* 0x8c */
    Entry *entries;     /* 0x90 */
    int *ids;           /* 0x94 */
    TriKeyList *keys;   /* 0x98 */
};

struct Info { char pad0[0x20]; int index; };

struct Coll {
    char pad0[4];
    Mat4 *nodes;            /* 0x04 */
    unsigned short *nodeMap; /* 0x08 */
    char padc[0x18 - 0xc];
    State *st;              /* 0x18 */
    Info *info;             /* 0x1c */
};

extern "C" {
int FUN_0004b438(Coll *, const unsigned short *, const Vec4 *, Vec4 *, Entry *);
}

#define I3C_INVALID_NODE 0xffff

extern "C" {
extern const char DAT_002cc1d4[]; /* "assertion \"%s\" failed: file \"%s\", line %d\n" */
extern const char DAT_002cc1a4[]; /* source file name */
extern const char DAT_002cc1b4[]; /* "nodeIndexR != I3C_INVALID_NODE" */
void FUN_0004ae24(const char *format, ...);
}
#define HST_ASSERT(cond, text, line) do { if (!(cond)) { FUN_0004ae24(DAT_002cc1d4, text, DAT_002cc1a4, line); for (;;) {} } } while (0)

extern "C" int FUN_0004bb98(Coll *self, int key, const unsigned short *tri, const Vec4 *verts, const Vec4 *pos, Vec4 *out)
{
    int index = self->info->index;
    if (index < 0)
        return 0;
    State *st = self->st;
    Entry *e = &st->entries[index];
    if (e->m1c == 0)
        return 0;
    if (!st->enable) {
        st->m70 = 0;
        return 0;
    }
    if (st->m50.w > out->w) {
        int node = key >> 16;
        if (st->node != node) {
            st->node = node;
            unsigned short nodeIndexR = self->nodeMap[node];
            HST_ASSERT(nodeIndexR != I3C_INVALID_NODE, DAT_002cc1b4, 514);
            st->nodeMtx = self->nodes + nodeIndexR;
        }
        TriKey k(st->m8c, st->node, verts[tri[2]], verts[tri[1]], verts[tri[0]]);
        TriKeyList *keys = st->keys;
        bool found = false;
        if (keys != 0 && keys->size() != 0)
            found = keys->Contains(k);
        if (!found) {
            int r = FUN_0004b438(self, tri, verts, out, e);
            if (r == 0)
                r = st->hit->m3c;
            if (r != 0) {
                int *ids = st->ids;
                bool known = false;
                if (ids != 0)
                    known = IdListContains(ids, r);
                if (!known) {
                    st->hit->m38 = r;
                    st->hit->key = k;
                    st->m50 = *out;
                    st->m60 = *pos;
                    st->m70 = key;
                    st->m74 = index;
                }
            }
        }
    }
    return 1;
}

inline TriKey::TriKey(const TriKey &k)
{
    v[0] = k.v[0];
    v[1] = k.v[1];
    v[2] = k.v[2];
    type = k.type;
    id = k.id;
}

inline Vec4::Vec4(const Vec4 &v) : x(v.x), y(v.y), z(v.z), w(v.w) {}
