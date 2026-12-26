/* HSTMATCH module=EBOOT.BIN start=0x00224a28 end=0x00225090 symbol=FUN_00224a28 lang=c++ bss=0x0034a2a4 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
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
extern const char DAT_002f1254[];       /* name of the sheet */
extern const float DAT_002eff88;
extern int DAT_002f1210[16];      /* the tiles that are used */
extern float DAT_002f1250;
void FUN_000f6400(ChipSheet *);
void FUN_000f6690(ChipSheet *, const char *);
void FUN_000f6730(ChipSheet *, int);
void FUN_000f6774(ChipSheet *, int);
void FUN_000f6850(ChipSheet *, int, const Chip *);
}

/* Builds the sheet of the small pictures that the speech balloons of the lobby show. */
extern "C" ChipSheet *FUN_00224a28(ChipSheet *self)
{
    FUN_000f6400(self);
    FUN_000f6690(self, DAT_002f1254);
    FUN_000f6730(self, (int)(DAT_002eff88 - 10.0f));
    FUN_000f6774(self, CHIP_COUNT);
    Chip chip[CHIP_COUNT];
    static Vec4 small(4.0f, 6.0f, 0.0f, 1.0f);
    static Vec4 large(24.0f, 16.0f, 0.0f, 1.0f);
    for (int i = 0; i <= SMALL_CHIP_COUNT - 1; i++)
        chip[DAT_002f1210[i]].size = small;
    chip[DAT_002f1210[5]].kind = 4;
    chip[DAT_002f1210[5]].shown = 1;
    chip[DAT_002f1210[10]].kind = 4;
    chip[DAT_002f1210[10]].shown = 1;
    chip[DAT_002f1210[11]].kind = 4;
    chip[DAT_002f1210[11]].shown = 1;
    chip[DAT_002f1210[11]].size = large;
    chip[DAT_002f1210[12]].kind = 4;
    chip[DAT_002f1210[12]].layer = 5;
    chip[DAT_002f1210[12]].shown = 1;
    chip[DAT_002f1210[12]].size = small;
    chip[DAT_002f1210[13]].kind = 4;
    chip[DAT_002f1210[13]].shown = 0;
    chip[DAT_002f1210[14]].kind = 4;
    chip[DAT_002f1210[14]].shown = 1;
    chip[DAT_002f1210[14]].size = large;
    chip[DAT_002f1210[15]].kind = 4;
    chip[DAT_002f1210[15]].shown = 1;
    for (int i = 0; i < CHIP_COUNT; i++) {
        Chip *c = &chip[i];
        c->size.z = DAT_002f1250;
        FUN_000f6850(self, i, c);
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
