/* HSTMATCH module=hstp_trans_main.prx start=0x00135b04 end=0x00135e88 symbol=FUN_00135b04 lang=c++ */
/* Clone of src/eboot/FUN_0012a698_0012a698.cpp: addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (lane w4f1 and Claude Code, claude-opus-5-6); exact match verified; names and types await human review. */
/* In mode 4 or 5 (in mode 12 the area id chooses the side), when the area covers one of the two positions of that side: starts a named effect, or, without the flag at 0x254, starts another one and attaches it to the object. */
#define V(n) virtual void v##n();
struct VObj {
    V(0) V(1) V(2) V(3) V(4) V(5) V(6) V(7) V(8) V(9)
    V(10) V(11) V(12) V(13) V(14) V(15) V(16) V(17) V(18) V(19)
    V(20) V(21) V(22) V(23) V(24) V(25) V(26) V(27) V(28) V(29)
    V(30) V(31) V(32) V(33) V(34) V(35) V(36)
    virtual int Get9c();
};

struct Area {
    char pad00[0xf0];
    int id;
    char padf4[0x100 - 0xf4];
    float width;
    float pos;
    char pad108[0x110 - 0x108];
    int f110;
};

struct Walker : VObj {
    char pad04[0x58 - 4];
    Area *area;
    char pad5c[0x190 - 0x5c];
    int mode;
    char pad194[0x254 - 0x194];
    unsigned char unk254;
};

extern "C" {
extern int DAT_003eaad8;
extern void *DAT_003f344c;
extern VObj *DAT_003f3450;
extern int DAT_003e4878;
extern int DAT_003e487c;
extern int DAT_003e4880;
extern int DAT_003e4884;
extern int DAT_003e4888;
extern int DAT_003e488c;
extern float DAT_00381a28;
extern float DAT_00381a2c;
extern float DAT_00381a30;
extern float DAT_00381a34;
extern char DAT_00381a38[];
extern char DAT_00381a4c[];
extern char DAT_00381a5c[];
int FUN_001c0984(int *, const char *);
int FUN_001db984(void *);
void FUN_001c02d4(float, float, float, float, int *, int *, int, int, int, int);
}

static inline float Width(Area *a)
{
    return a ? a->width : 1.0f;
}

static inline float Pos(Area *a)
{
    return a ? a->pos : 0.0f;
}

extern "C" void FUN_00135b04(Walker *self)
{
    Area *area = self->area;
    if (area == 0)
        return;
    float w = Width(area);
    float p = Pos(area);
    int mode = self->mode;
    bool left = mode == 4;
    bool right = mode == 5;
    if (mode == 12) {
        int id = area->f110 < 0 ? area->id : -1;
        left = id == DAT_003e4878 || id == DAT_003e4880 || id == DAT_003e487c;
        right = id == DAT_003e488c || id == DAT_003e4888 || id == DAT_003e4884;
    }
    if (left) {
        if ((DAT_00381a28 <= p && p < DAT_00381a28 + w) || (DAT_00381a2c <= p && p < DAT_00381a2c + w))
        {
            if (self->unk254 != 0) {
                FUN_001c0984(&DAT_003eaad8, DAT_00381a38);
            } else {
                int h = FUN_001c0984(&DAT_003eaad8, DAT_00381a4c);
                int x = 0;
                float a = 6.0f;
                float b = 40.0f;
                if (FUN_001db984(DAT_003f344c) == 0) {
                    x = DAT_003f3450->Get9c();
                    a = 2.0f;
                    b = 10.0f;
                }
                FUN_001c02d4(0.0f, 1.0f, a, b, &DAT_003eaad8, &h, self->Get9c(), 0, 0, x);
            }
        }
    } else if (right) {
        if ((DAT_00381a30 <= p && p < DAT_00381a30 + w) || (DAT_00381a34 <= p && p < DAT_00381a34 + w))
        {
            if (self->unk254 != 0) {
                FUN_001c0984(&DAT_003eaad8, DAT_00381a5c);
            } else {
                int h = FUN_001c0984(&DAT_003eaad8, DAT_00381a4c);
                float a = 6.0f;
                float b = 40.0f;
                int x = 0;
                if (FUN_001db984(DAT_003f344c) == 0) {
                    x = DAT_003f3450->Get9c();
                    a = 2.0f;
                    b = 10.0f;
                }
                FUN_001c02d4(0.0f, 1.0f, a, b, &DAT_003eaad8, &h, self->Get9c(), 0, 0, x);
            }
        }
    }
}
