/* HSTMATCH module=hstp_trans_main.prx start=0x00299724 end=0x0029993c symbol=FUN_00299724 lang=c++ */
/* Clone of src/eboot/dispatch_request_00287ff0.cpp (hstclone.py tag c162207) corrected by an AI agent (Codex, gpt-6.3-astra): use the source flag and embedded request list; exact match verified; names and types await human review. */
typedef unsigned char u8;
typedef unsigned int uint;

struct Tag {};

struct Vec4 {
    float x, y, z, w;
} __attribute__((aligned(16)));

struct Node {
    Node *next;
    Node *prev;
};

/* 24-byte request record queued when the delay is positive. */
struct Key {
    int tag;
    int index;
    int value;
    int mode;
    int flag;
    int extra;
};

struct Obj {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4();
    virtual void m5();
    virtual const Vec4 &m6(); // offset 0x20
    virtual void m7();
    virtual void m8();
    virtual void m9();
    virtual void m10();
    virtual void m11();
    virtual void m12(Vec4 *data, int count, int flag); // offset 0x38
    char pad[0x54];
    u8 f58;
    char pad59[0x64 - 0x59];
    int count;
    Node sentinel;
};

extern "C" {
extern void *DAT_003f344c;
void FUN_00137e74(void *vec, const Vec4 *val, Tag);
void FUN_000ed9b8(void *vec, int flag);
void FUN_001d94ec(void *g, int p2, Vec4 *out, void *buf);
void FUN_001d993c(void *g, int p2, Vec4 *out, void *buf);
void FUN_0029ace0(void *out, void *vec, void *list, void *key);
void FUN_00299724(Obj *self, int index, int delay, int mode, Obj *source, uint flag);
}

enum { REQ_TYPE_42 = 0x42 }; /* request kind, named by its hex value */

/* Growable array of Vec4 (data, size, capacity). */
struct VectorVec4 {
    Vec4 *data;
    uint size;
    uint capacity;

    void push_back(const Vec4 &val) {
        if (size < capacity) {
            Vec4 *dst = &data[size];
            if (dst != 0) {
                *dst = val;
            }
            size++;
        } else {
            FUN_00137e74(this, &val, Tag());
        }
    }
};

/* With delay below 1 gather two positions into a temporary vector and pass them to the object; otherwise queue a request. */
void FUN_00299724(Obj *self, int index, int delay, int mode, Obj *source, uint flag)
{
    Vec4 v[2];
    VectorVec4 vec;

    if (delay < 1) {
        int useAlt = 0;
        if (mode == 0) {
            useAlt = source->f58;
        } else if (mode == 2) {
            useAlt = 1;
        }

        vec.data = 0;
        vec.size = 0;
        vec.capacity = 0;

        vec.push_back(self->m6());

        if (useAlt == 0) {
            FUN_001d94ec(DAT_003f344c, index, &v[1], &v[0]);
        } else {
            FUN_001d993c(DAT_003f344c, index, &v[1], &v[0]);
        }
        vec.push_back(v[1]);

        int onFlag = (bool)self->f58;
        if (onFlag) {
            onFlag = (flag != 0) ^ 1;
        }
        self->m12(vec.data, 2, onFlag);

        FUN_000ed9b8(&vec, 0);
    } else {
        Key k;
        Node *out;
        k.tag = REQ_TYPE_42;
        k.index = delay;
        k.value = index;
        k.mode = (self->f58 != 0) ? 2 : 1;
        k.flag = flag & 0xff;
        Node *sent = &self->sentinel;
        FUN_0029ace0(&out, &self->count, &sent, &k);
    }
}
