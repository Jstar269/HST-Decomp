/* HSTMATCH module=hstp_trans_main.prx start=0x00233f9c end=0x00234604 symbol=FUN_00233f9c lang=c++ bss=0x003f35d4 */
/* Reconstruction by an AI agent: port of lobby_chip_ctor_00224a28.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
enum { CHIP_COUNT = 64, SMALL_CHIP_COUNT = 11 };

struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(float ax, float ay, float az, float aw) : x(ax), y(ay), z(az), w(aw) {}
} __attribute__((aligned(16)));

/* One tile of the sheet: its place and how it is drawn. */
struct Chip {
    float x, y, z;         /* 0x00 */
    int pad0c;
    Vec4 size;             /* 0x10 */
    int kind;              /* 0x20 */
    int layer;             /* 0x24 */
    unsigned char shown;   /* 0x28 */
    char pad29[7];
    Chip()
    {
        x = 0.0f;
        y = 0.0f;
        z = 0.0f;
        size.x = 0.0f;
        size.y = 0.0f;
        size.z = 0.0f;
        size.w = 1.0f;
        kind = 1;
        layer = 3;
        shown = 0;
    }
};

struct ChipSheet {
    char pad000[0x83c];
    float width;           /* 0x83c */
    float unk840;
    float unk844;
    float unk848;
    float unk84c;
    float unk850;
    char pad854[0x860 - 0x854];
    float unk860;
    float unk864;
    float unk868;
    float unk86c;
};

extern "C" {
extern const char DAT_00399620[];       /* name of the sheet */
extern const float DAT_00398354;
extern int DAT_003995dc[16];      /* the tiles that are used */
extern float DAT_0039961c;
void FUN_000fbaf4(ChipSheet *);
void FUN_000fbd84(ChipSheet *, const char *);
void FUN_000fbe24(ChipSheet *, int);
void FUN_000fbe68(ChipSheet *, int);
void FUN_000fbf44(ChipSheet *, int, const Chip *);
}

/* Builds the sheet of the small pictures that the speech balloons of the lobby show. */
extern "C" ChipSheet *FUN_00233f9c(ChipSheet *self)
{
    FUN_000fbaf4(self);
    FUN_000fbd84(self, DAT_00399620);
    FUN_000fbe24(self, (int)(DAT_00398354 - 10.0f));
    FUN_000fbe68(self, CHIP_COUNT);
    Chip chip[CHIP_COUNT];
    static Vec4 small(4.0f, 6.0f, 0.0f, 1.0f);
    static Vec4 large(24.0f, 16.0f, 0.0f, 1.0f);
    for (int i = 0; i <= SMALL_CHIP_COUNT - 1; i++)
        chip[DAT_003995dc[i]].size = small;
    chip[DAT_003995dc[5]].kind = 4;
    chip[DAT_003995dc[5]].shown = 1;
    chip[DAT_003995dc[10]].kind = 4;
    chip[DAT_003995dc[10]].shown = 1;
    chip[DAT_003995dc[11]].kind = 4;
    chip[DAT_003995dc[11]].shown = 1;
    chip[DAT_003995dc[11]].size = large;
    chip[DAT_003995dc[12]].kind = 4;
    chip[DAT_003995dc[12]].layer = 5;
    chip[DAT_003995dc[12]].shown = 1;
    chip[DAT_003995dc[12]].size = small;
    chip[DAT_003995dc[13]].kind = 4;
    chip[DAT_003995dc[13]].shown = 0;
    chip[DAT_003995dc[14]].kind = 4;
    chip[DAT_003995dc[14]].shown = 1;
    chip[DAT_003995dc[14]].size = large;
    chip[DAT_003995dc[15]].kind = 4;
    chip[DAT_003995dc[15]].shown = 1;
    for (int i = 0; i < CHIP_COUNT; i++) {
        Chip *c = &chip[i];
        c->size.z = DAT_0039961c;
        FUN_000fbf44(self, i, c);
    }
    self->width = 30.0f;
    self->unk840 = 0.0f;
    self->unk844 = 0.0f;
    self->unk848 = 0.6f;
    self->unk84c = 1.5f;
    self->unk850 = 0.75f;
    self->unk860 = 512.0f;
    self->unk864 = 512.0f;
    self->unk868 = 64.0f;
    self->unk86c = 64.0f;
    return self;
}
