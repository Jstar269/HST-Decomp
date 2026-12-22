/* HSTMATCH module=EBOOT.BIN start=0x001c85a8 end=0x001c8b04 symbol=FUN_001c85a8 lang=c++ */
struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(const Vec4 &o) : x(o.x), y(o.y), z(o.z), w(o.w) {}
} __attribute__((aligned(16)));

struct Mat4 {
    Vec4 r0, r1, r2, r3;
    Mat4() {}
    Mat4(const Mat4 &o) : r0(o.r0), r1(o.r1), r2(o.r2), r3(o.r3) {}
};

struct ViewRecord {
    Mat4 matrix;
    float threshold;
    ViewRecord(const Mat4 &value, float limit) : matrix(value), threshold(limit) {}
} __attribute__((aligned(16)));

struct Predicate {
    float words[20];
} __attribute__((aligned(16)));

struct TargetPart {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual const Vec4 *GetPos();
    virtual void v7();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual int Type();
    char pad[0x4c];
    float radius;
};

struct Component {
    char pad[0xf0];
    int code;
};

struct Parent {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4();
    virtual void m5();
    virtual void m6();
    virtual void m7();
    virtual void m8();
    virtual void m9();
    virtual void m10();
    virtual void m11();
    virtual void m12();
    virtual void m13();
    virtual void m14();
    virtual void m15();
    virtual void m16();
    virtual void m17();
    virtual void m18();
    virtual void m19();
    virtual void m20();
    virtual void m21();
    virtual void m22();
    virtual void m23();
    virtual void m24();
    virtual void m25();
    virtual void m26();
    virtual void m27();
    virtual void m28();
    virtual void m29();
    virtual void m30(Vec4 *out);
    virtual void m31();
    virtual void m32();
    virtual void m33();
    virtual int m34();
    virtual void m35();
    virtual void m36();
    virtual Vec4 *m37();
    char pad[0x54];
    Component *component;
    char tail[0xe0 - 0x5c];
};

struct Outer : Parent, TargetPart {};

struct Iter {
    TargetPart **p;
    Iter() {}
    Iter(TargetPart **q) : p(q) {}
};

inline bool operator==(const Iter &a, const Iter &b) { return a.p == b.p; }
inline bool operator!=(const Iter &a, const Iter &b) { return !(a == b); }

struct RangeTag {};
struct False {};

struct ObjectList {
    TargetPart **data;
    int size;
    unsigned capacity;
    Iter begin() { return Iter(data); }
    Iter end() { return Iter(data + size); }
};

struct Self {
    char pad00[0x40];
    TargetPart **data;
    int count;
    char pad48[0x4c];
    TargetPart *selected;
    char pad98[0xf7 - 0x98];
    unsigned char skip;
    char padf8[0x114 - 0xf8];
    char finish;
    char pad115[0x17c - 0x115];
    int target_id;
};

struct GameState {
    char pad00[0x1320];
    void *sub;
    void *field1324;
};

struct Settings {
    char pad00[0x8b];
    char mode;
};

struct World;

extern GameState *DAT_0033b574;
extern Settings *DAT_002cfc8c;
extern Parent *DAT_0034a118;
extern float DAT_002eaa24;
extern char DAT_002eaa28[];

extern "C" {
int FUN_0012d76c(GameState *);
Mat4 *FUN_00093818(Parent *);
void FUN_001ce354(ObjectList *, TargetPart **, TargetPart **, RangeTag);
float *FUN_001c8c3c(float *, const float *);
Iter FUN_001cd9c0(Iter, Iter, Predicate);
int FUN_001cd8dc(ObjectList *, TargetPart **, TargetPart **, False);
void FUN_001ce748(ObjectList *, int);
Iter FUN_001c8c2c(const Iter &);
int FUN_001c8c14(const Iter *, const Iter *);
Iter *FUN_001c8c00(Iter *);
TargetPart *const &FUN_001c8bf8(Iter *);
Iter *FUN_001c8b04(Iter *, const Iter *);
int FUN_001c8b14(const Vec4 *, TargetPart *, TargetPart *);
Vec4 *FUN_00022434(Vec4 *, const Vec4 *, const Vec4 *);
float FUN_000224d8(const Vec4 *, const Vec4 *);
void FUN_0001dfe8(Settings *, int);
void FUN_0001e23c(Settings *, int, int);
int FUN_00127870(int);
void FUN_0012b2b0(float, Parent *, int, int);
void *FUN_0014c384(void *, int);
void FUN_002869cc(TargetPart *, char *, int);
void FUN_0028ac5c(TargetPart *);
void FUN_0028be78(int, TargetPart *);
void FUN_001cc830(Self *);

int FUN_001c85a8(Self *self)
{
    char finish;

    if (self->skip == 0) {
        if (DAT_0033b574 == 0 || FUN_0012d76c(DAT_0033b574) == 0) {
            if ((((int)DAT_002cfc8c->mode << 28) >> 30) == 0) {
            Mat4 camera = *FUN_00093818(DAT_0034a118);
            Vec4 distance_vector;
            ObjectList objects;
            objects.data = 0;
            objects.size = 0;
            objects.capacity = 0;
            RangeTag tag;
            FUN_001ce354(&objects, self->data, self->data + self->count, tag);

            Predicate predicate;
            ViewRecord view(camera, DAT_002eaa24);
            FUN_001c8c3c(predicate.words, &view.matrix.r0.x);

            Iter new_end = FUN_001cd9c0(objects.begin(), objects.end(), predicate);
            FUN_001cd8dc(&objects, new_end.p, objects.end().p, False());

            if (objects.size != 0) {
                Vec4 camera_position = *DAT_0034a118->m37();
                Vec4 compare_position = camera_position;
                Vec4 displacement;
                Iter current(objects.data);
                Iter end(objects.data + objects.size);
                Iter nearest = FUN_001c8c2c(current);
                if (FUN_001c8c14(&current, &end) != 0) {
                    FUN_001c8c00(&current);
                    while (FUN_001c8c14(&current, &end) != 0) {
                        TargetPart *const &candidate = FUN_001c8bf8(&current);
                        TargetPart *const &best = FUN_001c8bf8(&nearest);
                        if (FUN_001c8b14(&compare_position, candidate, best) != 0)
                            FUN_001c8b04(&nearest, &current);
                        FUN_001c8c00(&current);
                    }
                }

                Iter selected = FUN_001c8c2c(nearest);
                if (selected != end) {
                    TargetPart *target = *selected.p;
                    Vec4 *world_position = DAT_0034a118->m37();
                    FUN_00022434(&displacement, target->GetPos(), world_position);
                    distance_vector = displacement;
                    float radius = target->radius;
                    float distance_squared = FUN_000224d8(&distance_vector, &distance_vector);
                    if (distance_squared < radius * radius) {
                        FUN_0001dfe8(DAT_002cfc8c, 0x2000);
                        FUN_0001e23c(DAT_002cfc8c, 0x2000, 1);
                        if (target->Type() == 3) {
                            self->selected = target;
                            Outer *outer = static_cast<Outer *>(target);
                            int code = outer->component != 0 ? outer->component->code : -1;
                            if (FUN_00127870(code) == 0) {
                                outer->m34();
                            } else {
                                outer->m34();
                                outer->m30(&camera.r3);
                                FUN_0012b2b0(-1.0f, outer, 1, 1);
                            }
                            void **slot = (void **)FUN_0014c384(DAT_0033b574->field1324, 0xb);
                            *slot = 0;
                            FUN_002869cc(target, DAT_002eaa28, 1);
                        } else if (target->Type() == 5) {
                            FUN_0028ac5c(target);
                        } else if (target->Type() == 4) {
                            FUN_0028be78(self->target_id, target);
                        }
                    }
                }
            }
            FUN_001ce748(&objects, 0);
            }
        }
    }

    finish = self->finish;
    if (finish != 0)
        FUN_001cc830(self);
    return 0;
}
}

// MISMATCH: 298 of 343 words differ; the compiled function is 321 words, with the first divergence in the frame size (-368 vs -400).
// The iterator/control-flow sequence and several local-copy offsets still diverge from retail.
// Ruled out: swapping camera and distance_vector declaration order, two-pointer FUN_001c8c2c copy assignment, and by-value Vec4 subtraction return (all 298 differ); default-constructing then assigning Mat4 worsened the result to 314 differing words.
// Earlier iterator-end/accessor and saved-end variants also stayed at 298 differing words; no verified compiler lesson was added.
// near miss from lane luna-pilot2-20261208 (unreviewed)
