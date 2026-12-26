/* HSTMATCH module=EBOOT.BIN start=0x0019ab60 end=0x0019b460 symbol=FUN_0019ab60 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* Per-frame step of a three-item choice: the chosen item grows and pulses in brightness while the two others shrink;
   after the confirmation only the chosen one flashes, and at last all three disappear. */
enum { STATE_CHOOSE, STATE_FLASH, STATE_DONE };
enum { CHOICES = 3, SPRITE_HIDDEN = 3, READY_FRAMES = 3, FLASH_FRAMES = 20, SOUND_MOVE = 1, SOUND_CONFIRM = 10 };

struct Sprite {                 /* 0x2c bytes */
    unsigned int color;         /* 0xAABBGGRR */
    short x0;
    short y0;
    short x1;
    short y1;
    short z;
    unsigned short flags;
    int m10;
    int m14;
    int m18;
    int m1c;
    int m20;
    int m24;
    int m28;
    Sprite();

    bool IsHidden() const { return (flags & SPRITE_HIDDEN) != 0; }
};

/* The selector of src/eboot/select_item_0010bc70.cpp with what this menu adds. */
struct ChoiceMenu {
    char pad000[0x10];
    Sprite **sprites;           /* 0x010 */
    char pad014[0xdc - 0x14];
    int cursor;                 /* 0x0dc */
    char pad0e0[0xe8 - 0xe0];
    unsigned char confirmed;    /* 0x0e8 */
    unsigned char rejected;     /* 0x0e9 */
    unsigned char moved;        /* 0x0ea */
    char pad0eb[0x130 - 0xeb];
    int frame;                  /* 0x130 */
    int step;                   /* 0x134 */
    int state;                  /* 0x138 */
    Sprite normal[CHOICES];     /* 0x13c */
    int unk1c0;                 /* 0x1c0 */
    float scales[CHOICES];      /* 0x1c4 */

    Sprite *GetSprite(int i) { return sprites[i]; }
};

extern "C" {
extern int DAT_002e1a1c;
extern char DAT_0034179c[];
float FUN_0000bf34(float);      /* sinf */
void FUN_000ffb3c(Sprite *sprite, int hidden);
void FUN_0010bc70(ChoiceMenu *self);
void FUN_001b1c44(char *sound, int cue);
}

static inline int Min(const int &a, const int &b) { return b < a ? b : a; }

/* adds d to the R, G and B channels (each wrapping in 8 bits) */
static inline void AddColor(Sprite *s, short d)
{
    s->color = (s->color & 0xffffff00) | (unsigned char)((s->color & 0xff) + d);
    s->color = (s->color & 0xffff00ff) | ((unsigned char)(((s->color >> 8) & 0xff) + d) << 8);
    s->color = (s->color & 0xff00ffff) | ((unsigned char)(((s->color >> 16) & 0xff) + d) << 16);
}

/* scales the rectangle by k around its centre */
static inline void Inflate(Sprite *s, float k)
{
    short w = s->x1 - s->x0;
    short h = s->y1 - s->y0;
    short dw = (short)(w * k - w) / 2;
    s->x0 -= dw;
    s->x1 += dw;
    short dh = (short)(h * k - h) / 2;
    s->y0 -= dh;
    s->y1 += dh;
}

static inline float Half(float s) { return 0.5f * (1.0f + s); }

static inline float Rate() { return 0.6f; }
static inline void Approach(float *value, float target) { *value += (target - *value) * Rate(); }

extern "C" void FUN_0019ab60(ChoiceMenu *self)
{
    if (self->GetSprite(0)->IsHidden() && self->GetSprite(1)->IsHidden() && self->GetSprite(2)->IsHidden())
        return;
    if (self->state == STATE_CHOOSE) {
        FUN_0010bc70(self);
        if (self->frame >= READY_FRAMES && self->confirmed) {
            self->state = STATE_FLASH;
            self->step = 0;
            FUN_000ffb3c(self->GetSprite(3), 1);
            switch (self->cursor) {
            case 0:
                FUN_000ffb3c(self->GetSprite(1), 1);
                FUN_000ffb3c(self->GetSprite(2), 1);
                break;
            case 1:
                FUN_000ffb3c(self->GetSprite(0), 1);
                FUN_000ffb3c(self->GetSprite(2), 1);
                break;
            case 2:
                FUN_000ffb3c(self->GetSprite(0), 1);
                FUN_000ffb3c(self->GetSprite(1), 1);
                break;
            }
            FUN_001b1c44(DAT_0034179c, SOUND_CONFIRM);
        }
        if (self->moved) {
            self->frame = 0;
            self->step = 0;
            FUN_001b1c44(DAT_0034179c, SOUND_MOVE);
        }
    }
    Sprite *chosen = 0;
    Sprite *other1 = 0;
    Sprite *other2 = 0;
    float *chosenScale = 0;
    float *otherScale1 = 0;
    float *otherScale2 = 0;
    switch (self->cursor) {
    case 0:
        chosen = self->GetSprite(0);
        other1 = self->GetSprite(1);
        other2 = self->GetSprite(2);
        chosenScale = &self->scales[0];
        otherScale1 = &self->scales[1];
        otherScale2 = &self->scales[2];
        break;
    case 1:
        chosen = self->GetSprite(1);
        other1 = self->GetSprite(0);
        other2 = self->GetSprite(2);
        chosenScale = &self->scales[1];
        otherScale1 = &self->scales[0];
        otherScale2 = &self->scales[2];
        break;
    case 2:
        chosen = self->GetSprite(2);
        other1 = self->GetSprite(0);
        other2 = self->GetSprite(1);
        chosenScale = &self->scales[2];
        otherScale1 = &self->scales[0];
        otherScale2 = &self->scales[1];
        break;
    }
    if (self->state == STATE_CHOOSE) {
        *self->GetSprite(0) = self->normal[0];
        *self->GetSprite(1) = self->normal[1];
        *self->GetSprite(2) = self->normal[2];
        FUN_0000bf34(6.2831855f * (float)(self->step % 16) / 16.0f);
        Approach(chosenScale, 1.0f);
        Approach(otherScale1, 0.8f);
        Approach(otherScale2, 0.8f);
        Inflate(chosen, *chosenScale);
        Inflate(other1, *otherScale1);
        Inflate(other2, *otherScale2);
        self->step = Min(self->step + 1, DAT_002e1a1c);
        float t = Half(FUN_0000bf34(6.2831855f * (float)((self->frame + 18) % 21) / 21.0f));
        AddColor(chosen, (short)(32.0f * t));
    } else if (self->state == STATE_FLASH) {
        FUN_000ffb3c(self->GetSprite(3), 1);
        FUN_000ffb3c(self->GetSprite(4), 1);
        FUN_000ffb3c(self->GetSprite(5), 1);
        self->GetSprite(0)->color = self->normal[0].color;
        self->GetSprite(1)->color = self->normal[1].color;
        self->GetSprite(2)->color = self->normal[2].color;
        float t = Half(FUN_0000bf34(6.2831855f * (float)(self->step % 4) / 4.0f));
        AddColor(chosen, (short)(64.0f * t));
        self->step++;
        self->unk1c0 = 50;
        if (self->step >= FLASH_FRAMES) {
            self->state = STATE_DONE;
            FUN_000ffb3c(self->GetSprite(0), 1);
            FUN_000ffb3c(self->GetSprite(1), 1);
            FUN_000ffb3c(self->GetSprite(2), 1);
        }
    }
    self->frame++;
}
