/* HSTMATCH module=hstp_trans_main.prx start=0x001a7684 end=0x001a8658 symbol=FUN_001a7684 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* Per-frame step of a three-item choice: the chosen item grows and pulses in brightness while the two others shrink;
   after the confirmation only the chosen one flashes, and at last all three disappear. Debug-build twin of
   src/eboot/menu_choice_pulse_0019ab60.cpp: the sprite.h assertion is kept here, and the logo of the trial version
   (sprite 6) shrinks to its place first. */
#define SinF FUN_0000bf4c
#define SpriteSetHidden FUN_00105470
#define SelectorUpdate FUN_00111f00
#define SoundPlay FUN_001bfc3c
#define SOUNDS DAT_003eaad8
#define LAST_STEP DAT_00389250
#define LOGO_LAST_TIME DAT_00389254
#define SpriteAt FUN_0011fc88
#define SpriteShow FUN_0011fc80
#define SpriteResetSize FUN_001055d8
#define SpriteSetScale FUN_001a8688
#define SpriteMoveTo FUN_0011be94
#define MinRef FUN_001a86fc
#define DebugPrint FUN_001a7658
#define ASSERT_FORMAT DAT_002d1384
#define SPRITE_INDEX_TEXT DAT_002d1350
#define SPRITE_H DAT_002d1344
enum { STATE_CHOOSE, STATE_FLASH, STATE_DONE };
enum { CHOICES = 3, SPRITE_HIDDEN = 3, READY_FRAMES = 3, FLASH_FRAMES = 20, SOUND_MOVE = 1, SOUND_CONFIRM = 10 };
enum { SPRITE_LOGO = 6, LOGO_SOUND_TIME = 33, SOUND_LOGO = 13 };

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

extern "C" {
void DebugPrint(const char *format, ...);
extern const char ASSERT_FORMAT[], SPRITE_INDEX_TEXT[], SPRITE_H[];
}

/* The selector of src/eboot/select_item_0010bc70.cpp with what this menu adds. */
struct ChoiceMenu {
    char pad000[0x10];
    Sprite **sprites;           /* 0x010 */
    int count;                  /* 0x014 */
    char pad018[0x60 - 0x18];
    float x;                    /* 0x060 */
    float y;                    /* 0x064 */
    char pad068[0xdc - 0x68];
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
    int logoTime;               /* 0x1c0 */
    float scales[CHOICES];      /* 0x1c4 */

    int GetSpriteNum() const { return count; }
    Sprite *GetSprite(int sprite_index)
    {
        if (!(sprite_index >= 0 && sprite_index < GetSpriteNum())) {
            DebugPrint(ASSERT_FORMAT, SPRITE_INDEX_TEXT, SPRITE_H, 1014);
            for (;;) {
            }
        }
        return sprites[sprite_index];
    }
};

extern "C" {
float SinF(float);
void SpriteSetHidden(Sprite *sprite, int hidden);
void SelectorUpdate(ChoiceMenu *self);
void SoundPlay(char *sounds, int cue);
Sprite *SpriteAt(ChoiceMenu *self, int index);
void SpriteShow(Sprite *sprite);
void SpriteResetSize(Sprite *sprite);
void SpriteSetScale(Sprite *sprite, float x, float y);
void SpriteMoveTo(Sprite *sprite, int x, int y);
const float *MinRef(const float *a, const float *b);
extern char SOUNDS[];
extern int LAST_STEP;
extern const float LOGO_LAST_TIME;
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

extern "C" void FUN_001a7684(ChoiceMenu *self)
{
    if (self->GetSprite(0)->IsHidden() && self->GetSprite(1)->IsHidden() && self->GetSprite(2)->IsHidden())
        return;
    SpriteShow(SpriteAt(self, SPRITE_LOGO));
    float time = (float)self->logoTime;
    float scale = 28.0f - *MinRef(&LOGO_LAST_TIME, &time);
    SpriteResetSize(SpriteAt(self, SPRITE_LOGO));
    SpriteSetScale(SpriteAt(self, SPRITE_LOGO), scale, scale);
    Sprite *logo = SpriteAt(self, SPRITE_LOGO);
    int x = (int)(288.0f - self->x + 24.0f * (scale - 1.0f));
    int y = (int)(128.0f - self->y - 68.0f * (scale - 1.0f));
    SpriteMoveTo(logo, x, y);
    if (++self->logoTime == LOGO_SOUND_TIME)
        SoundPlay(SOUNDS, SOUND_LOGO);
    if (self->state == STATE_CHOOSE) {
        SelectorUpdate(self);
        if (self->frame >= READY_FRAMES && self->confirmed) {
            self->state = STATE_FLASH;
            self->step = 0;
            SpriteSetHidden(self->GetSprite(3), 1);
            switch (self->cursor) {
            case 0:
                SpriteSetHidden(self->GetSprite(1), 1);
                SpriteSetHidden(self->GetSprite(2), 1);
                break;
            case 1:
                SpriteSetHidden(self->GetSprite(0), 1);
                SpriteSetHidden(self->GetSprite(2), 1);
                break;
            case 2:
                SpriteSetHidden(self->GetSprite(0), 1);
                SpriteSetHidden(self->GetSprite(1), 1);
                break;
            }
            SoundPlay(SOUNDS, SOUND_CONFIRM);
        }
        if (self->moved) {
            self->frame = 0;
            self->step = 0;
            SoundPlay(SOUNDS, SOUND_MOVE);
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
        SinF(6.2831855f * (float)(self->step % 16) / 16.0f);
        Approach(chosenScale, 1.0f);
        Approach(otherScale1, 0.8f);
        Approach(otherScale2, 0.8f);
        Inflate(chosen, *chosenScale);
        Inflate(other1, *otherScale1);
        Inflate(other2, *otherScale2);
        self->step = Min(self->step + 1, LAST_STEP);
        float t = Half(SinF(6.2831855f * (float)((self->frame + 18) % 21) / 21.0f));
        AddColor(chosen, (short)(32.0f * t));
    } else if (self->state == STATE_FLASH) {
        SpriteSetHidden(self->GetSprite(3), 1);
        SpriteSetHidden(self->GetSprite(4), 1);
        SpriteSetHidden(self->GetSprite(5), 1);
        self->GetSprite(0)->color = self->normal[0].color;
        self->GetSprite(1)->color = self->normal[1].color;
        self->GetSprite(2)->color = self->normal[2].color;
        float t = Half(SinF(6.2831855f * (float)(self->step % 4) / 4.0f));
        AddColor(chosen, (short)(64.0f * t));
        self->step++;
        self->logoTime = 50;
        if (self->step >= FLASH_FRAMES)
            self->state = STATE_DONE;
    }
    SpriteSetHidden(self->GetSprite(1), 1);
    SpriteSetHidden(self->GetSprite(2), 1);
    self->frame++;
}
