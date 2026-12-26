/* HSTMATCH module=hstp_trans_main.prx start=0x0004b438 end=0x0004bb98 symbol=FUN_0004b438 lang=c++ */
/* Reconstruction by an AI agent: port of coll_hit_detail_0004b25c.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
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
void FUN_0002cf0c(Vec4 *out, const Vec4 *a, const Vec4 *b);  /* a - b */
void FUN_0002c7d4(Vec4 *out, const Vec4 *a, const Vec4 *b);  /* cross product */
float FUN_0002c7e8(const Vec4 *a, const Vec4 *b);            /* dot product */
void FUN_0002c6dc(Vec4 *out, const Vec4 *a, float s);        /* a * s */
int FUN_0004ae50(float s, float t, const AttrMap *map); /* the attribute at (s, t) */
}

extern "C" {
extern const char DAT_00376028[]; /* "assertion \"%s\" failed: file \"%s\", line %d\n" */
extern const char DAT_00376060[]; /* source file name */
extern const char DAT_0037618c[]; /* "bSt" */
extern const char DAT_00376190[]; /* "bNorm" */
void FUN_0004ae24(const char *format, ...);
}
#define HST_ASSERT(cond, text, line) do { if (!(cond)) { FUN_0004ae24(DAT_00376028, text, DAT_00376060, line); for (;;) {} } } while (0)

static inline float Length(const Vec4 &v)
{
    return sqrtf(FUN_0002c7e8(&v, &v));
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

extern "C" int FUN_0004b438(Coll *self, const unsigned short *tri, const Vec4 *verts, const Vec4 *hit, const AttrMap *map)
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
        FUN_0002cf0c(&d0, pos[0], hit);
        FUN_0002cf0c(&d1, pos[1], hit);
        FUN_0002cf0c(&d2, pos[2], hit);
        FUN_0002c7d4(&c0, &d1, &d2);
        FUN_0002c7d4(&c1, &d2, &d0);
        FUN_0002c7d4(&c2, &d0, &d1);
        Vec4 area;
        area.x = Length(c0);
        area.y = Length(c1);
        area.z = Length(c2);
        FUN_0002c6dc(&weight, &area, 1.0f / (area.x + area.y + area.z));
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
            attr = FUN_0004ae50(at.st.s, at.st.t, map);
        }
        if (detail != 0) {
            for (int i = 0; i < 3; i++) {
                const Vec4 &pos = verts[tri[i]];
                detail->pos[i] = pos;
                detail->pos[i].w = 1.0f;
                detail->corner[i].attr = *(const int *)&pos.w;
                HST_ASSERT(bSt, DAT_0037618c, 738);
                if (!bSt) {
                    detail->corner[i].data.st.s = 0.0f;
                    detail->corner[i].data.st.t = 0.0f;
                }
                HST_ASSERT(bNorm, DAT_00376190, 744);
                if (!bNorm) {
                    detail->corner[i].data.norm.x = 0.0f;
                    detail->corner[i].data.norm.y = 0.0f;
                    detail->corner[i].data.norm.z = 0.0f;
                }
            }
            HST_ASSERT(bSt, DAT_0037618c, 753);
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
