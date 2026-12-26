/* HSTMATCH module=hstp_trans_main.prx start=0x00232cb4 end=0x00232f60 symbol=FUN_00232cb4 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s15, Claude Opus 5.6, from the draft wip/near_00223740.c); exact match verified; names and types await human review. */
/* Draw a flip board: the panel turns by the cosine of its angle, its rows shrink with it, and the animated picture is
   drawn on the front side. */
struct Panel {
    int unk00;                /* 0x00 */
    short left;               /* 0x04 */
    short top;                /* 0x06 */
    short right;              /* 0x08 */
    short bottom;             /* 0x0a */
    int unk0c;                /* 0x0c */
    Panel **children;         /* 0x10 */
    int count;                /* 0x14 */
    int unk18[3];             /* 0x18 */
    int face;                 /* 0x24 */
    int firstFace;            /* 0x28 */
    Panel *Child(unsigned i) const { return children[i]; }
};

struct Texture {
    int unk00[2];
    int width;                /* 0x08 */
};

struct Place {
    char pad00[0x60];
    float x;                  /* 0x60 */
    float y;                  /* 0x64 */
    char pad68[0x78 - 0x68];
    float alpha;              /* 0x78 */
};

struct Board {
    char pad00[0x58];
    bool hidden;              /* 0x58 */
    char pad59[7];
    int time;                 /* 0x60 */
    int unk64;                /* 0x64 */
    Place *place;             /* 0x68 */
    int unk6c[2];             /* 0x6c */
    unsigned *color;          /* 0x74 */
    Panel *panel;             /* 0x78 */
    char pad7c[0x9c - 0x7c];
    Texture *texture;         /* 0x9c */
    int unka0;                /* 0xa0 */
    Panel *rows;              /* 0xa4 */
    int unka8;                /* 0xa8 */
    int frame;                /* 0xac */
    bool unkb0;               /* 0xb0 */
    bool hasRows;             /* 0xb1 */
    char padb2[0xbc - 0xb2];
    float left;               /* 0xbc */
    float right;              /* 0xc0 */
};

extern "C" {
extern int DAT_0039835c;
extern const float DAT_00399314;      /* 20 */
extern const float DAT_003993d4;      /* 0 */
extern const float DAT_003993d8;      /* 180 */
extern int *DAT_003f3598;
extern int *DAT_003f359c;
float FUN_0000bc4c(float);            /* cosf */
void FUN_00108aec(Board *);
void FUN_000f3588(Texture *, unsigned *, int, int, float, float, float, float, float);
void FUN_0023160c(int *);
void FUN_00231a6c(int *);
}

extern "C" float fabsf(float);

template <class T> static inline T Clamp(const T &v, const T &lo, const T &hi)
{
    return v < lo ? lo : (v > hi ? hi : v);
}

extern "C" void FUN_00232cb4(Board *self)
{
    if (self->hidden)
        return;
    float angle = 180.0f * (self->time - DAT_0039835c) / DAT_00399314;
    float turn = -FUN_0000bc4c(Clamp(angle, DAT_003993d4, DAT_003993d8) * 0.017453292f);
    float middle = (self->left + self->right) / 2.0f;
    float half = (self->right - self->left) / 2.0f;
    Panel *panel = self->panel;
    panel->left = (int)(middle - half * fabsf(turn));
    panel->right = (int)(middle + half * fabsf(turn));
    bool front = turn > 0.0f;
    panel->face = panel->firstFace + !front;
    if (self->hasRows) {
        for (int i = 0; i < self->rows->count; i++) {
            Panel *row = self->rows->Child(i);
            if (turn > 0.0f) {
                row->left = (int)(middle - (half - 20.0f) * fabsf(turn));
                row->right = (int)(middle + (half - 20.0f) * fabsf(turn));
            } else {
                row->left = middle;
                row->right = middle;
            }
        }
    }
    FUN_00108aec(self);
    if (self->texture && turn > 0.0f) {
        unsigned *color = self->color;
        Place *place = self->place;
        int columns = self->texture->width / 64;
        int frame = self->frame;
        *color = ((int)(128.0f * place->alpha) & 0xff) << 24 | 0x808080;
        FUN_000f3588(self->texture, color, frame % columns * 64, frame / columns * 85, place->x, place->y, 1.0f, turn, 1.0f);
    }
    FUN_0023160c(DAT_003f3598);
    FUN_00231a6c(DAT_003f359c);
}
