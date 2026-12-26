/* HSTMATCH module=hstp_trans_main.prx start=0x001d66b0 end=0x001d6a3c symbol=FUN_001d66b0 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s15, Claude Opus 5.6, from the draft wip/zone_check_001c821c.cpp); exact match verified; names and types await human review. */
/* Test the player's position against the zones of the map: a door zone opens the map menu or asks for the move, an
   area zone starts the script "areain". */
#pragma inline_depth(8)
struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(const Vec4 &o) : x(o.x), y(o.y), z(o.z), w(o.w) {}
} __attribute__((aligned(16)));

struct Zone {
    int id;                   /* 0x00 */
    int unk04[3];
    Vec4 position;            /* 0x10 */
    float width;              /* 0x20 */
    float height;             /* 0x24 */
    float depth;              /* 0x28 */
    int unk2c;
};

struct ZoneIt {
    Zone *p;
    ZoneIt(Zone *q) : p(q) {}
    Zone *operator->() const { return p; }
    Zone &operator*() const { return *p; }
    ZoneIt &operator++() { ++p; return *this; }
};

struct ZoneList {
    Zone *data;               /* 0x00 */
    int count;                /* 0x04 */
    ZoneIt begin() { return data; }
    ZoneIt end() { return data + count; }
    bool empty() const { return count == 0; }
};

struct Script {
    int unk00;
    void *thread;             /* 0x04 */
};

struct Game {
    char pad0000[0x8e0];
    ZoneList zones;           /* 0x08e0 */
    char pad08e8[0x1320 - 0x8e8];
    Script script;            /* 0x1320 */
};

struct Player {
    virtual void unk00();
    virtual void unk04();
    virtual void unk08();
    virtual void unk0c();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1c();
    virtual void unk20();
    virtual void unk24();
    virtual void unk28();
    virtual void unk2c();
    virtual void unk30();
    virtual void unk34();
    virtual void unk38();
    virtual void unk3c();
    virtual void unk40();
    virtual void unk44();
    virtual void unk48();
    virtual void unk4c();
    virtual void unk50();
    virtual void unk54();
    virtual void unk58();
    virtual void unk5c();
    virtual void unk60();
    virtual void unk64();
    virtual void unk68();
    virtual void unk6c();
    virtual void unk70();
    virtual void unk74();
    virtual void unk78();
    virtual void unk7c();
    virtual void unk80();
    virtual void unk84();
    virtual void unk88();
    virtual void unk8c();
    virtual void unk90();
    virtual const Vec4 *Position();   /* vtable + 0x9c with the two leading words */
};

struct MessageRow { const char *text; };

struct MessageTable {
    int unk00[2];
    int count;                /* 0x08 */
};

struct MessageText {
    char pad00[0x60];
    MessageRow *rows;         /* 0x60 */
    int rowCount;             /* 0x64 */
};

struct Messages {
    int unk00;
    int loaded;               /* 0x04 */
    MessageTable *table;      /* 0x08 */
    MessageText *text;        /* 0x0c */
};

struct Cursor;

struct MenuList { Cursor *cursor; };

struct Menu {
    char pad00[0x58];
    MenuList *list;           /* 0x58 */
};

struct Flow;

struct Move {
    int from;                 /* 0x00 */
    int to;                   /* 0x04 */
    int unk08;                /* 0x08 */
    void Set(int a, int b, int c) { from = a; to = b; unk08 = c; }
};

struct Map {
    char pad000[0xc4];
    int step;                 /* 0x0c4 */
    int unk0c8;               /* 0x0c8 */
    int place;                /* 0x0cc */
    int unk0d0;
    Move move;                /* 0x0d4 */
    bool isEvent;             /* 0x0e0 */
    char unk0e1;
    bool unk0e2;              /* 0x0e2 */
    char pad0e3[0xec - 0xe3];
    int area;                 /* 0x0ec */
    char pad0f0[0xf7 - 0xf0];
    bool locked;              /* 0x0f7 */
    bool menuOpen;            /* 0x0f8 */
    char pad0f9[0x114 - 0xf9];
    signed char unk114;       /* 0x114 */
    char pad115[0x15c - 0x115];
    Flow *flow;               /* 0x15c */
};

extern "C" {
extern Game *DAT_003e48b4;
extern Player *DAT_003f3450;
extern bool DAT_003f3454;
extern Menu *DAT_003ea8ec;
extern const char DAT_00392770[];     /* "event" */
extern const char DAT_00392778[];     /* "areain" */
extern const char DAT_002d10d4[];
extern const char DAT_002d10d0[];
extern const char DAT_002d10cc[];
extern char DAT_003eaad8[];
void FUN_0002245c(Vec4 *, const Vec4 *, const Vec4 *);
int FUN_00157eec(void *, int);          /* temporary value 0xf0 + index */
Messages *FUN_001991d4(int);
void FUN_0011e940(Menu *, int, const char *, int, int);
void FUN_00111aa4(Cursor *, int, int);
void FUN_001dbf68(Flow *, int, int);
void FUN_001d06dc(Flow *);
int FUN_00298b14(Script *);
const char *FUN_00298b5c(Script *);
char *FUN_00014d64(const char *, const char *);
void FUN_001c28a4(void *, float);
void FUN_001c1984(void *, float);
void FUN_00158b90(bool);
void FUN_002980f8(Script *, const char *, int);
void FUN_001daf64(Map *);
float fabsf(float);
}

template <class T> inline bool Equal(T *a, T *b) { return a == b; }
template <class T> inline bool Differ(T *a, T *b) { return !Equal(a, b); }
inline bool operator!=(const ZoneIt &a, const ZoneIt &b) { return Differ(a.p, b.p); }
static inline Vec4 Subtract(const Vec4 &a, const Vec4 &b)
{
    Vec4 r;
    FUN_0002245c(&r, &a, &b);
    return r;
}

static inline const char *Message()
{
    Messages *m = FUN_001991d4(17);
    const char *text;
    if (!m->loaded)
        text = DAT_002d10d4;
    else if (m->table->count < 9)
        text = DAT_002d10d0;
    else if (m->text->rowCount < 1)
        text = DAT_002d10cc;
    else
        text = m->text->rows[0].text;
    return text;
}

static inline void OpenMenu(Flow *flow)
{
    FUN_0011e940(DAT_003ea8ec, 1, Message(), 0, 0);
    FUN_00111aa4(DAT_003ea8ec->list->cursor, 1, 0);
    FUN_001dbf68(flow, 9, 1);
    FUN_001d06dc(flow);
}

extern "C" int FUN_001d66b0(Map *self)
{
    if (!self->locked) {
        ZoneList &zones = DAT_003e48b4->zones;
        if (zones.count) {
            bool inside = false;
            bool entered = false;
            for (ZoneIt zone = zones.begin(); Differ(zone.p, zones.end().p); ++zone) {
                Vec4 d = Subtract(*DAT_003f3450->Position(), zone->position);
                d.y -= 0.4f;
                if (fabsf(d.x) < 0.5f * zone->width && fabsf(d.y) < 0.5f * zone->height && fabsf(d.z) < 0.5f * zone->depth) {
                    int id = zone->id;
                    if (id >= 0 && id < 10) {
                        if (!FUN_00157eec(DAT_003e48b4->script.thread, id)) {
                            if (!self->menuOpen) {
                                if (zone->id == 0) {
                                    OpenMenu(self->flow);
                                    self->menuOpen = true;
                                } else {
                                    self->move.Set(self->place, zone->id - 1, -1);
                                    self->unk0e2 = false;
                                    if (DAT_003e48b4 && FUN_00298b14(&DAT_003e48b4->script)) {
                                        const char *name = FUN_00298b5c(&DAT_003e48b4->script);
                                        if (name)
                                            self->isEvent = FUN_00014d64(name, DAT_00392770) != 0;
                                    } else {
                                        self->isEvent = false;
                                    }
                                    FUN_001c28a4(DAT_003eaad8, 0.2f);
                                    FUN_001c1984(DAT_003eaad8, 0.2f);
                                    self->step = 3;
                                    self->unk0c8 = 0;
                                }
                                return 1;
                            }
                            inside = true;
                        }
                    } else if (id >= 10) {
                        FUN_00158b90(!DAT_003f3454);
                        self->area = zone->id;
                        FUN_002980f8(&DAT_003e48b4->script, DAT_00392778, 1);
                        FUN_00158b90(1);
                        entered = true;
                    }
                }
            }
            if (self->menuOpen && !inside)
                self->menuOpen = false;
            DAT_003f3454 = entered;
        }
    }
    if (self->unk114)
        FUN_001daf64(self);
    return 0;
}
