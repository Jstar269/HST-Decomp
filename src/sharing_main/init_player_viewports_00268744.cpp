/* HSTMATCH module=hstp_trans_main.prx start=0x00268744 end=0x00268980 symbol=FUN_00268744 lang=c++ */
/* Clone of src/eboot/init_player_viewports_00258294.cpp (hstclone.py tag c1222e0): addresses substituted; exact match verified; names and types await human review. */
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
    extern Global DAT_003eaaf0[];
    void FUN_00264630(Layout *, int);
    void *FUN_00268ab8(void *, int, int);
    void FUN_00268980(void *, short *, short *, short *, short *);
    void FUN_0005c85c(void *, float, float, float, float, float, float);
    void FUN_0005c8e0(void *);
}
extern "C" void FUN_00268744(Obj *o)
{
    for (int i = 0; i < o->count(); ++i) {
        DAT_003eaaf0[i].profile.reset();
        o->players[i].profile.reset();
    }
    FUN_00264630(&o->layout, o->count());
    for (int i = 0; i < o->count(); ++i) {
        short l, t, r, b;
        FUN_00268980(FUN_00268ab8(o->rects, i, 9), &l, &t, &r, &b);
        float y = t, x = l;
        float w = float(r) - x, h = float(b) - y;
        FUN_0005c85c(o->layout.cameras[i], x, y, w, h, x + w / 2.0f, y + h / 2.0f);
        FUN_0005c8e0(o->layout.cameras[i]);
    }
}
