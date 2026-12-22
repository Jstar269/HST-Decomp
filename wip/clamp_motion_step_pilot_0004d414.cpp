/* HSTMATCH module=EBOOT.BIN start=0x0004d414 end=0x0004d6a0 symbol=FUN_0004d414 lang=c++ */
struct Vec4 {
    float x, y, z, w;
    float &operator[](int i) { return (&x)[i]; }
    const float &operator[](int i) const { return (&x)[i]; }
} __attribute__((aligned(16)));

extern "C" {
    void FUN_00022418(Vec4 *out, const Vec4 *a, const Vec4 *b);
    void FUN_00022498(float s, Vec4 *out, const Vec4 *v);
    void FUN_00022434(Vec4 *out, const Vec4 *a, const Vec4 *b);
    float FUN_000224d8(const Vec4 *a, const Vec4 *b);
    float FUN_00022e44(float x);
}

inline Vec4 operator+(const Vec4 &a, const Vec4 &b) {
    Vec4 r;
    FUN_00022418(&r, &a, &b);
    return r;
}

inline Vec4 operator*(const Vec4 &v, float s) {
    Vec4 r;
    FUN_00022498(s, &r, &v);
    return r;
}

inline Vec4 operator-(const Vec4 &a, const Vec4 &b) {
    Vec4 r;
    FUN_00022434(&r, &a, &b);
    return r;
}

inline float ScaleStep(float step, float weight)
{
    return step * weight;
}
struct Params {
    char pad[0x20];
    Vec4 dir;
    float limit;
    float push;
};

struct Body {
    Vec4 pos;
    Vec4 vel;
};

extern "C" void FUN_0004d414(Vec4 *out, Params *p, Body *b)
{
    Vec4 r;
    if (p->limit != 3.4028235e+38f) {
        if (p->push < 0.0f) {
            r = b->pos - p->dir * (p->push * b->pos.w);
        } else {
            float d = FUN_00022e44(FUN_000224d8(&b->vel, &b->vel));
            float f = p->limit;
            if (f == 0.0f || d == 0.0f) {
                r = b->pos;
            } else {
                float t = ScaleStep(b->pos.w, 0.005f);
                float s = f - t / d;
                float m = 0.95f * f;
                s = s > m ? s : m;
                if (s <= 0.0f) {
                    r = b->pos;
                } else {
                    r = b->pos + b->vel * f;
                    for (int i = 0; i < 3; i++) {
                        if (b->vel[i] == 0.0f)
                            r[i] = b->pos[i];
                    }
                }
            }
        }
    } else {
        r = b->pos + b->vel;
    }
    r.w = 1.0f;
    out->x = r.x;
    out->y = r.y;
    out->z = r.z;
    out->w = r.w;
}


// The negative push uses vector subtraction; the multiply operand order also agrees.
// Remaining differences exchange the two scaled-vector scratch slots and the two float input registers.
// Ruled out: separate layered add/subtract helpers, const-reference factor and explicit vector-result copies.
// near miss from lane sol62-med-20261208 (unreviewed)
