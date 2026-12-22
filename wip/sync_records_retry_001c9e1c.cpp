/* HSTMATCH module=EBOOT.BIN start=0x001c9e1c end=0x001ca1bc symbol=FUN_001c9e1c lang=c++ */
struct Vec4 { float x, y, z, w; };
struct Actor {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual Vec4 *position();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual int kind();
    char unk04[0x2c];
    int f30, f34, f38;
    char unk3c[0x57 - 0x3c];
    unsigned char flag57;
};
struct HostBase { char unk00[0xe0]; };
struct Host : HostBase, Actor {};
struct HostData { char unk00[0x20]; Vec4 position; };
struct SyncEntry {
    int kind, value;
    short a, b, c;
    unsigned char flag;
    char pad0f;
    Vec4 position, extra;
};
struct Sync {
    char unk00[0xa210];
    SyncEntry entries[48];
    char unkab10[0x10];
    int a, b;
    unsigned count;
    int c, d, e;
    char unkab38[8];
    int selected, x, y;
    unsigned char enabled, disabled;
};
struct RefInfo { char unk00[0x30]; int a, b, c; };
template <class T> struct It {
    T *ptr;
    It(T *p) : ptr(p) {}
    T &operator*() const { return *ptr; }
    It &operator++() { ++ptr; return *this; }
};
template <class T> inline bool operator==(const It<T> &a, const It<T> &b) { return a.ptr == b.ptr; }
template <class T> inline bool operator!=(const It<T> &a, const It<T> &b) { return !(a == b); }
template <class T> struct Vec {
    T *data;
    unsigned size;
    unsigned cap;
    It<T> begin() const { return It<T>(data); }
    It<T> end() { return It<T>(data + size); }
};
struct Owner {
    char unk00[0x40];
    Vec<Actor *> items;
    char unk4c[0x94 - 0x4c];
    RefInfo *info;
    void *selection;
    char unk9c[0xc0 - 0x9c];
    unsigned selected;
    char unkc4[8];
    int a, b;
    char unkd4[0xfa - 0xd4];
    unsigned char reset;
};
struct SettingSub { char unk00[0x1034]; unsigned short value; };
struct Settings { char unk00[0x80]; SettingSub sub; };
extern "C" {
extern Vec4 DAT_002bc430;
extern int DAT_002ea2cc, DAT_002ea2d0;
extern Settings *DAT_003415a8;
extern unsigned char DAT_00341d7d, DAT_00341d7e;
Sync *FUN_0022a930();
unsigned short FUN_00288dec(Actor *);
HostData *FUN_00093818(Host *);
}
static inline int Clamp(int value, const int &low, const int &high)
{
    return value < low ? low : (high < value ? high : value);
}
extern "C" void FUN_001c9e1c(Owner *self)
{
    unsigned count = 0;
    for (It<Actor *> it = self->items.begin(); it != self->items.end(); ++it) {
        Actor *actor = *it;
        SyncEntry *entry = &FUN_0022a930()->entries[count];
        entry->kind = actor->kind();
        entry->value = actor->f30;
        entry->a = actor->f34;
        entry->b = actor->f38;
        entry->c = FUN_00288dec(actor);
        entry->flag = actor->flag57;
        entry->position = *actor->position();
        entry->extra = DAT_002bc430;
        Host *host = 0;
        if ((unsigned)(entry->kind - 2) < 2)
            host = static_cast<Host *>(actor);
        if (host)
            entry->extra = FUN_00093818(host)->position;
        ++count;
        if (count >= 48)
            break;
    }
    FUN_0022a930()->count = count;
    FUN_0022a930()->a = self->a;
    FUN_0022a930()->b = self->b;
    if (self->info && !self->reset) {
        FUN_0022a930()->c = self->info->a;
        FUN_0022a930()->d = self->info->b;
        FUN_0022a930()->e = self->info->c;
    } else {
        FUN_0022a930()->c = -1;
        FUN_0022a930()->d = -1;
        FUN_0022a930()->e = -1;
    }
    FUN_0022a930()->enabled = 1;
    FUN_0022a930()->disabled = 0;
    FUN_0022a930()->x = 0;
    FUN_0022a930()->y = 0;
    if (self->selection) {
        FUN_0022a930()->selected = DAT_003415a8->sub.value;
        unsigned value = self->selected;
        DAT_00341d7d = value;
        DAT_00341d7e = value;
        DAT_003415a8->sub.value = Clamp(value & 0xffff, DAT_002ea2cc, DAT_002ea2d0);
    } else {
        FUN_0022a930()->selected = -1;
        DAT_00341d7d = 0xff;
        DAT_00341d7e = 0xff;
    }
    self->reset = 0;
}
// NEAR 101/232. Iterator, virtual calls and record-copy body closely match;
// remaining differences include address operand order and calls/stores after
// the loop. The derived-base cast and structure names are provisional and
// shared definitions need reconciliation. A same-file getter probe was
// inlined and hstmatch reported UNPLACED_FUNCTION; auto_inline off after the
// getter did not keep it out of line. The 101-word candidate uses extern.
// near miss from lane terraflex-20261205 (unreviewed)
