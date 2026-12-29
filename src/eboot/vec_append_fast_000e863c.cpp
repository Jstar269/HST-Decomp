/* HSTMATCH module=EBOOT.BIN start=0x000e863c end=0x000e8744 symbol=FUN_000e863c lang=c++ */
/* Reconstruction by an AI agent from the disassembly (starting from a near-miss draft of lane dsn4), restructured by an AI agent; corrected by an AI agent (Claude Code, claude-opus-5-6): append() is an inline member of the vector whose fast path returns; exact match verified; names and types await human review. */
inline void *operator new(unsigned, void *p) { return p; }

extern "C" void FUN_0005b9d0(void *dst, const void *src);

/* One sample of a ribbon (ribbon_ctor_000e5b9c.cpp). */
struct RibbonSample {
    int frame;              /* 0x00 */
    char pad04[12];
    float x, y, z, w;       /* 0x10 position */
    float endTime;          /* 0x20 */
    char pad24[12];
    char camera[704];       /* 0x30 */
    RibbonSample(const RibbonSample &o) : frame(o.frame)
    {
        x = o.x; y = o.y; z = o.z; w = o.w;
        endTime = o.endTime;
        FUN_0005b9d0(camera, o.camera);
    }
};

struct RibbonSampleVector;

/* Selects the version for elements that are copied one by one. */
struct FalseType {};
extern "C" {
void FUN_000e8f90(RibbonSampleVector *, unsigned need);                         /* makes room for `need` more */
void FUN_000e8cc4(RibbonSampleVector *, unsigned n, const RibbonSample &x);            /* adds n copies at the end */
}

struct RibbonSampleVector {
    RibbonSample *data;
    unsigned size;
    unsigned capacity;

    void append(unsigned n, const RibbonSample &x, FalseType)
    {
        if (n > capacity || size > capacity - n) {
            FUN_000e8f90(this, size + n - capacity);
        } else {
            for (RibbonSample *p = data + size; n != 0; --n) {
                new (p) RibbonSample(x);
                ++p;
                ++size;
            }
            return;
        }
        FUN_000e8cc4(this, n, x);
    }
};

/* Appends n copies of x: in place when there is room, else after growing. */
extern "C" void FUN_000e863c(RibbonSampleVector *v, unsigned n, const RibbonSample &x, FalseType)
{
    v->append(n, x, FalseType());
}
