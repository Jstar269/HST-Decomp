/* HSTMATCH module=EBOOT.BIN start=0x0004b25c end=0x0004b9a4 symbol=FUN_0004b25c lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* collision.cpp (per the Sharing twin's assert strings): details of the point where a triangle was hit. The texture
   coordinates and the normal at the point come from the three corners, weighted by the areas of the triangles that
   the point makes with the edges; the texture coordinates then give the attribute (1 without a map). The corner
   data also goes into the caller's record when there is one. */
struct Vec4 {
    float x, y, z, w;
} __attribute__((aligned(16)));

struct St {
    float s, t;
};

struct Norm {
    float x, y, z;
};

struct StNorm {
    St st;
    Norm norm;
};

enum { WRAP_REPEAT, WRAP_CLAMP };
enum { CORNER_ST = 1, CORNER_NORM, CORNER_ST_NORM };

struct Poly {
    unsigned short corner[3];   /* corner data of the three vertices */
    unsigned char wrapS : 2;
    unsigned char wrapT : 2;
    unsigned char type : 4;     /* which corner data there is */
};

struct Mesh {
    char pad0[0x11];
    unsigned char cornerSize;   /* 0x11 bytes per corner */
    char pad12[0x20 - 0x12];
    char corners[1];            /* 0x20 */
};

struct AttrMap {
    int width;                  /* 0x00 */
    int height;                 /* 0x04 */
    int stride;                 /* 0x08 */
    unsigned char alut[16];     /* 0x0c */
    unsigned char *data;        /* 0x1c */
};

struct Detail {
    Vec4 pos[3];                /* 0x00 */
    struct {
        StNorm data;
        int attr;
    } corner[3];                /* 0x30 */
    unsigned char wrapS;        /* 0x78 */
    unsigned char wrapT;        /* 0x79 */
};

struct State {
    char pad0[0x84];
    Detail *detail;             /* 0x84 */
};

struct Info {
    char pad0[0x24];
    const Poly *polys;          /* 0x24 */
};

struct Coll {
    const Mesh *mesh;           /* 0x00 */
    char pad4[0x18 - 4];
    State *st;                  /* 0x18 */
    Info *info;                 /* 0x1c */
};

extern "C" {
float sqrtf(float);
void FUN_0002cee4(Vec4 *out, const Vec4 *a, const Vec4 *b);  /* a - b */
void FUN_0002c7ac(Vec4 *out, const Vec4 *a, const Vec4 *b);  /* cross product */
float FUN_0002c7c0(const Vec4 *a, const Vec4 *b);            /* dot product */
void FUN_0002c6b4(Vec4 *out, const Vec4 *a, float s);        /* a * s */
}

/* Release build: assertions compile to nothing (the Sharing build keeps them, see the twin). */
#define HST_ASSERT(cond, text, line) ((void)0)

static inline float Length(const Vec4 &v)
{
    return sqrtf(FUN_0002c7c0(&v, &v));
}

static inline float Wrap(float v, int mode)
{
    switch (mode) {
    case WRAP_REPEAT:
        v -= (int)v;
        if (v < 0.0f)
            v += 1.0f;
        break;
    case WRAP_CLAMP:
        if (v < 0.0f)
            v = 0.0f;
        else if (v > 1.0f)
            v = 1.0f;
        break;
    }
    return v;
}

static inline unsigned char GetAttr(float s, float t, const AttrMap *map)
{
    int u = (int)(s * map->width);
    int v = (int)(t * map->height);
    if (u >= map->width) u = map->width - 1;
    if (v >= map->height) v = map->height - 1;
    int index = map->data[(u >> 1) + v * map->stride];
    if (u & 1) index >>= 4;
    index &= 0xf;
    return map->alut[index];
}

extern "C" int FUN_0004b25c(Coll *self, const unsigned short *tri, const Vec4 *verts, const Vec4 *hit, const AttrMap *map)
{
    const Poly *polys = self->info->polys;
    State *st = self->st;
    int attr = 1;
    if (polys != 0 && map != 0) {
        const Poly &poly = polys[tri[3]];
        const char *corners = self->mesh->corners;
        bool bSt = false;
        bool bNorm = false;
        unsigned char size = self->mesh->cornerSize;
        const char *corner[3] = { corners + poly.corner[0] * size, corners + poly.corner[1] * size,
                                  corners + poly.corner[2] * size };
        Detail *detail = st->detail;
        StNorm at = { 0 };
        const Vec4 *pos[3] = { &verts[tri[0]], &verts[tri[1]], &verts[tri[2]] };
        Vec4 weight;
        Vec4 d0, d1, d2;
        Vec4 c0, c1, c2;
        FUN_0002cee4(&d0, pos[0], hit);
        FUN_0002cee4(&d1, pos[1], hit);
        FUN_0002cee4(&d2, pos[2], hit);
        FUN_0002c7ac(&c0, &d1, &d2);
        FUN_0002c7ac(&c1, &d2, &d0);
        FUN_0002c7ac(&c2, &d0, &d1);
        Vec4 area;
        area.x = Length(c0);
        area.y = Length(c1);
        area.z = Length(c2);
        FUN_0002c6b4(&weight, &area, 1.0f / (area.x + area.y + area.z));
        switch (poly.type) {
        case CORNER_ST: {
            const St *a = (const St *)corner[0];
            const St *b = (const St *)corner[1];
            const St *c = (const St *)corner[2];
            at.st.s = a->s * weight.x + b->s * weight.y + c->s * weight.z;
            at.st.t = a->t * weight.x + b->t * weight.y + c->t * weight.z;
            if (detail != 0) {
                detail->corner[0].data.st = *a;
                detail->corner[1].data.st = *b;
                detail->corner[2].data.st = *c;
            }
            bSt = true;
            break;
        }
        case CORNER_NORM: {
            const Norm *a = (const Norm *)corner[0];
            const Norm *b = (const Norm *)corner[1];
            const Norm *c = (const Norm *)corner[2];
            at.norm.x = a->x * weight.x + b->x * weight.y + c->x * weight.z;
            at.norm.y = a->y * weight.x + b->y * weight.y + c->y * weight.z;
            at.norm.z = a->z * weight.x + b->z * weight.y + c->z * weight.z;
            if (detail != 0) {
                detail->corner[0].data.norm = *a;
                detail->corner[1].data.norm = *b;
                detail->corner[2].data.norm = *c;
            }
            bNorm = true;
            break;
        }
        case CORNER_ST_NORM: {
            const StNorm **corners = (const StNorm **)corner;
            const StNorm *a = corners[0];
            const StNorm *b = corners[1];
            const StNorm *c = corners[2];
            at.st.s = a->st.s * weight.x + b->st.s * weight.y + c->st.s * weight.z;
            at.st.t = a->st.t * weight.x + b->st.t * weight.y + c->st.t * weight.z;
            at.norm.x = a->norm.x * weight.x + b->norm.x * weight.y + c->norm.x * weight.z;
            at.norm.y = a->norm.y * weight.x + b->norm.y * weight.y + c->norm.y * weight.z;
            at.norm.z = a->norm.z * weight.x + b->norm.z * weight.y + c->norm.z * weight.z;
            if (detail != 0) {
                for (int i = 0; i < 3; i++) {
                    const StNorm *data = corners[i];
                    detail->corner[i].data.st.s = data->st.s;
                    detail->corner[i].data.st.t = data->st.t;
                    detail->corner[i].data.norm.x = data->norm.x;
                    detail->corner[i].data.norm.y = data->norm.y;
                    detail->corner[i].data.norm.z = data->norm.z;
                }
            }
            bNorm = bSt = true;
            break;
        }
        }
        if (bSt) {
            at.st.s = Wrap(at.st.s, poly.wrapS);
            at.st.t = Wrap(at.st.t, poly.wrapT);
            attr = GetAttr(at.st.s, at.st.t, map);
        }
        if (detail != 0) {
            for (int i = 0; i < 3; i++) {
                const Vec4 &pos = verts[tri[i]];
                detail->pos[i] = pos;
                detail->pos[i].w = 1.0f;
                detail->corner[i].attr = *(const int *)&pos.w;
                HST_ASSERT(bSt, "bSt", 738);
                if (!bSt) {
                    detail->corner[i].data.st.s = 0.0f;
                    detail->corner[i].data.st.t = 0.0f;
                }
                HST_ASSERT(bNorm, "bNorm", 744);
                if (!bNorm) {
                    detail->corner[i].data.norm.x = 0.0f;
                    detail->corner[i].data.norm.y = 0.0f;
                    detail->corner[i].data.norm.z = 0.0f;
                }
            }
            HST_ASSERT(bSt, "bSt", 753);
            if (bSt) {
                detail->wrapS = poly.wrapS;
                detail->wrapT = poly.wrapT;
            } else {
                detail->wrapS = WRAP_REPEAT;
                detail->wrapT = WRAP_REPEAT;
            }
        }
    }
    return attr;
}
