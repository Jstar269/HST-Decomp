/* HSTMATCH module=EBOOT.BIN start=0x000931ec end=0x00093434 symbol=FUN_000931ec lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s5, Claude Opus 5.6; started from the near-miss wip of lane fm8); exact match verified; names and types await human review. */
/* Places the six items of a character: mirrors the two accessories when asked, looks up where an accessory sits on
   the body, the head or the face, and hangs every item on the body. */
#pragma inline_depth(8)
struct Item {
    char pad000[0x171];
    unsigned char mirrored; /* 0x171 the bone names are swapped */
    char pad172[0x1b0 - 0x172];
    int state;              /* 0x1b0 */
    int id;                 /* 0x1b4 */
};
struct Chara {
    char pad00[0x50];
    Item *item[6]; /* 0x50 face, head, body, two accessories, racket */
};

struct Offset {
    float x, y, z, w;
    Offset() {}
    Offset(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
} __attribute__((aligned(16)));
struct String;
struct EtcOffsetTable;
extern "C" {
void FUN_000031f0(String *self, const char *text); /* string constructor */
void FUN_00004138(String *self, int flag);         /* string destructor */
}
struct String {
    int word[3];
    String(const char *text) { FUN_000031f0(this, text); }
    ~String() { FUN_00004138(this, -1); }
};
extern "C" {
extern float DAT_002d283c;
extern const char DAT_002d2a70[]; /* "body%02d" */
extern const char DAT_002d2a7c[]; /* "head%02d" */
extern const char DAT_002d2a88[]; /* "face%02d" */
int FUN_000143b0(char *text, const char *format, ...); /* sprintf */
void FUN_00057edc(Item *self, const Offset &offset, float scale, void (*on_bone)(char *), void (*rename)(char *), bool attach);
void FUN_00057f30(Item *self, Item *body);
void FUN_00093104(char *name);
void FUN_0009312c(char *name); /* swaps "Bip01R" and "Bip01L" */
void FUN_00093194(char *name);
void FUN_00093484(Chara *self, float scale);
bool FUN_000d9b1c(Offset *offset, short id, const String &name); /* offset of an accessory on a part */
}
struct Sides {
    unsigned char left, right;
};

static inline void FindOffset(Chara *self, Offset *offset, unsigned slot, char *text)
{
    if (slot != 3 && slot != 4)
        return;
    int id = self->item[slot]->id;
    if (self->item[2]) {
        FUN_000143b0(text, DAT_002d2a70, self->item[2]->id);
        bool found;
        {
            String name(text);
            found = FUN_000d9b1c(offset, id, name);
        }
        if (found)
            return;
    }
    if (self->item[1]) {
        FUN_000143b0(text, DAT_002d2a7c, self->item[1]->id);
        bool found;
        {
            String name(text);
            found = FUN_000d9b1c(offset, id, name);
        }
        if (found)
            return;
    }
    if (self->item[0]) {
        FUN_000143b0(text, DAT_002d2a88, self->item[0]->id);
        String name(text);
        FUN_000d9b1c(offset, id, name);
    }
}

extern "C" void FUN_000931ec(Chara *self, int unused, const Sides *mirrored, bool swap)
{
    char text[64];
    FUN_00093484(self, DAT_002d283c);
    if (mirrored) {
        if (self->item[3])
            self->item[3]->mirrored = mirrored->left;
        if (self->item[4])
            self->item[4]->mirrored = mirrored->right;
    }
    for (unsigned i = 0; i < 6; i++) {
        if (self->item[i] && i != 2) {
            Offset offset(0.0f, 0.0f, 0.0f);
            FindOffset(self, &offset, i, text);
            void (*rename)(char *) = 0;
            if (self->item[i]->mirrored) {
                rename = FUN_0009312c;
                offset.x = -offset.x;
            } else if (i == 5) {
                if (swap)
                    rename = FUN_00093194;
            }
            FUN_00057edc(self->item[i], offset, 1.0f, FUN_00093104, rename, self->item[i]->state != 5);
            FUN_00057f30(self->item[i], self->item[2]);
        }
    }
}
