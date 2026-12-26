/* HSTMATCH module=EBOOT.BIN start=0x00258294 end=0x002584d0 symbol=FUN_00258294 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
struct Profile {
    unsigned char a, b, c, d;
    signed char name[33];
    unsigned char flags[4];
    int id, index;
    float value;
    unsigned char level, state;
    int unk3c;
    void reset() {
        a = 0;
        d = 0;
        b = 0;
        for (int i = 0; i < 4; ++i)
            flags[i] = 0;
        id = -1;
        index = -1;
        value = 5.0f;
        level = 10;
        state = 0;
        unk3c = 0;
        name[0] = 0xe3;
        name[1] = 0x81;
        name[2] = 0xbf;
        name[3] = 0xe3;
        name[4] = 0x82;
        name[5] = 0x93;
        name[6] = 0xe3;
        name[7] = 0x83;
        name[8] = 0x86;
        name[9] = 0xe3;
        name[10] = 0x83;
        name[11] = 0x8b;
        name[12] = 0x50;
    }
};
struct Global { char pad[0xe0]; Profile profile; };
struct Player { Profile profile; char pad40[0x418]; };
struct Layout { char pad[96]; void *cameras[4]; char padd0[0x1a0]; };
struct Obj {
    char pad[96];
    Layout layout;
    char rects[0x644 - 0x270];
    unsigned char pair;
    char pad645[0x7f8 - 0x645];
    Player players[4];
    int count() const { return pair ? 2 : 4; }
};
extern "C" {
    extern Global DAT_003417b8[];
    void FUN_0025418c(Layout *, int);
    void *FUN_00258608(void *, int, int);
    void FUN_002584d0(void *, short *, short *, short *, short *);
    void FUN_0005bbd4(void *, float, float, float, float, float, float);
    void FUN_0005bc58(void *);
}
extern "C" void FUN_00258294(Obj *o)
{
    for (int i = 0; i < o->count(); ++i) {
        DAT_003417b8[i].profile.reset();
        o->players[i].profile.reset();
    }
    FUN_0025418c(&o->layout, o->count());
    for (int i = 0; i < o->count(); ++i) {
        short l, t, r, b;
        FUN_002584d0(FUN_00258608(o->rects, i, 9), &l, &t, &r, &b);
        float y = t, x = l;
        float w = float(r) - x, h = float(b) - y;
        FUN_0005bbd4(o->layout.cameras[i], x, y, w, h, x + w / 2.0f, y + h / 2.0f);
        FUN_0005bc58(o->layout.cameras[i]);
    }
}
