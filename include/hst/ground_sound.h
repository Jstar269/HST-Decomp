/* Sound effects and sound emitters of a ground (ClassGround.cpp), with the string, CSV file and vector templates
   their loaders use. C++ only. */
#ifndef HST_GROUND_SOUND_H
#define HST_GROUND_SOUND_H

inline void *operator new(unsigned, void *p) { return p; }

struct Tag {};
struct CsvFile;
struct String;

/* The sources of hstp_trans_main.prx define HST_SHARING_MAIN: the helpers have other addresses there. */
#ifdef HST_SHARING_MAIN
#define StringDestroy FUN_00004138
#define StringCopy FUN_000041ec
#define CsvInit FUN_00065884
#define CsvDestroy FUN_000658cc
#define EffectsGrow FUN_001526c0
#define EffectsErase FUN_001527c8
#define EffectsInsert FUN_0015284c
#define EmittersGrow FUN_00152b5c
#define EmittersErase FUN_00152ba0
#else
#define StringDestroy FUN_00004138
#define StringCopy FUN_000041ec
#define CsvInit FUN_000649c0
#define CsvDestroy FUN_00064a08
#define EffectsGrow FUN_00146dd8
#define EffectsErase FUN_00146ee0
#define EffectsInsert FUN_00146f64
#define EmittersGrow FUN_00147274
#define EmittersErase FUN_001472b8
#endif

extern "C" {
void StringDestroy(String *, int);
void StringCopy(String *, const String *);
void CsvInit(CsvFile *);
void CsvDestroy(CsvFile *, int);
}

struct String {
    int data[3];
    String()
    {
        for (int i = 0; i < 3; i++)
            data[i] = 0;
    }
    String(const String &o) { StringCopy(this, &o); }
    ~String() { StringDestroy(this, -1); }
};

struct CsvFile {
    int pad[4];
    CsvFile() { CsvInit(this); }
    ~CsvFile() { CsvDestroy(this, -1); }
};

struct SoundEffect {
    String name;            /* 0x00 */
    int delayMin;           /* 0x0c */
    int delayMax;           /* 0x10 */
    int repeats;            /* 0x14 */
    bool continuous;        /* 0x18 */
    int request;            /* 0x1c */
    float unk20;
    float unk24;
};

struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(const Vec4 &v) : x(v.x), y(v.y), z(v.z), w(v.w) {}
} __attribute__((aligned(16)));

struct Emitter {
    Vec4 pos;               /* 0x00 */
    float radius;           /* 0x10 */
    int effect;             /* 0x14 */
    int timer;              /* 0x18 */
    int delay;              /* 0x1c */
    int playCount;          /* 0x20 */
    bool waiting;           /* 0x24 */
    int handle;             /* 0x28 */
};

template <class T> struct Iter {
    T *p;
    Iter() {}
    Iter(T *q) : p(q) {}
    T &operator*() const { return *p; }
    T *operator->() const { return p; }
    Iter &operator++() { ++p; return *this; }
    Iter operator+(int n) const
    {
        Iter r = *this;
        r.p += n;
        return r;
    }
};
template <class T> inline bool operator==(const Iter<T> &a, const Iter<T> &b) { return a.p == b.p; }
template <class T> inline bool operator!=(const Iter<T> &a, const Iter<T> &b) { return !(a == b); }

struct EffectVector;
struct EmitterVector;
extern "C" {
void EffectsGrow(EffectVector *, const SoundEffect *, Tag);
void EffectsErase(EffectVector *, int, Tag);
SoundEffect *EffectsInsert(EffectVector *, SoundEffect *, const SoundEffect *, Tag);
void EmittersGrow(EmitterVector *, const Emitter *, Tag);
void EmittersErase(EmitterVector *, int, Tag);
}

struct EffectVector {
    SoundEffect *data;
    unsigned size;
    unsigned capacity;

    Iter<SoundEffect> begin() { return Iter<SoundEffect>(data); }
    Iter<SoundEffect> end() { return Iter<SoundEffect>(data + size); }
    void destroyAll() { EffectsErase(this, size, Tag()); }
    void clear() { destroyAll(); }
    void grow(const SoundEffect &x) { EffectsGrow(this, &x, Tag()); }
    void push_back(const SoundEffect &x)
    {
        if (size < capacity) {
            new (data + size) SoundEffect(x);
            ++size;
        } else {
            grow(x);
        }
    }
    bool empty() const { return size == 0; }
    void insert(Iter<SoundEffect> at, const SoundEffect &x) { EffectsInsert(this, at.p, &x, Tag()); }
};

struct EmitterVector {
    Emitter *data;
    unsigned size;
    unsigned capacity;

    void destroyAll() { EmittersErase(this, size, Tag()); }
    void clear() { destroyAll(); }
    void grow(const Emitter &x) { EmittersGrow(this, &x, Tag()); }
    void push_back(const Emitter &x)
    {
        if (size < capacity) {
            new (data + size) Emitter(x);
            ++size;
        } else {
            grow(x);
        }
    }
};

struct Ground {
    char pad000[0x8c8];
    EffectVector effects;   /* 0x8c8 */
    EmitterVector emitters; /* 0x8d4 */
    char pad8e0[0xd24 - 0x8e0];
    int course;             /* 0xd24 */
    char dir[0x40];         /* 0xd28 */
    char base[0x88];        /* 0xd68 */
};

struct EmitterRecord {
    int effect;
    float x, y, z;
    float radius;
};

#endif
