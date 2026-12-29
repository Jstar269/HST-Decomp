/* HSTMATCH module=EBOOT.BIN start=0x001e2a54 end=0x001e2c84 symbol=FUN_001e2a54 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane lib, Claude Opus 5.6; started from the near-miss wip draft); exact match verified; names and types await human review. MATCH-PENDING matching idiom: a check whose value is thrown away (as a release assert leaves it) splits the block before the widths; about 30 forms without it, with the digits, the widths or the centring as inline functions, leave 22 words or more, and the debug build shows no assert there. */
/* Shows a number of up to three digits without leading zeroes and centres the row: the caption, the digits and the
   unit after them. */
#define DIGIT_COUNT 3
#define SCREEN_CENTRE_X 240
#define ASSERT(cond) ((void)(cond))

struct Sprite {
    char pad00[4];
    short left;                 /* 0x04 */
    short top;
    short right;                /* 0x08 */
    char pad0a[4];
    unsigned short flags;       /* 0x0e the low two bits hide it */
    char pad10[0x24 - 0x10];
    int frame;                  /* 0x24 */
    int baseFrame;              /* 0x28 */
};

struct Holder {
    Sprite *sprite;
    int unk04[4];
};

struct NumberPanel {
    char pad00[0xdc];
    Holder items[5];            /* 0xdc caption, digits, unit */
    int captionX;               /* 0x140 */
    int digitX;                 /* 0x144 */
    char pad148[0x164 - 0x148];
    int endX;                   /* 0x164 */
};

extern "C" {
void *FUN_001ee200();
int FUN_001fb524(void *);
void FUN_000ffb3c(Sprite *, int hide);
}

static inline short Width(const Sprite *sprite) { return sprite->right - sprite->left; }

static inline void MoveX(Sprite *sprite, short x)
{
    short way = x - sprite->left;
    sprite->left = x;
    sprite->right = sprite->right + way;
}

extern "C" void FUN_001e2a54(NumberPanel *self)
{
    int number = FUN_001fb524(FUN_001ee200());
    int unit = 100;
    int shown = -1;             /* digits that are shown, -1 before the first one */
    for (int i = 0; i < DIGIT_COUNT; i++) {
        Holder *digit = &self->items[i + 1];
        int value = number / unit;
        if (value == 0 && i < DIGIT_COUNT - 1 && shown < 0) {
            FUN_000ffb3c(digit->sprite, 1);
        } else {
            if (shown < 0)
                shown = DIGIT_COUNT - i;
            FUN_000ffb3c(digit->sprite, 0);
            digit->sprite->frame = digit->sprite->baseFrame + value;
        }
        number = number % unit;
        unit = unit / 10;
    }

    Holder *digit = &self->items[1];
    Holder *last = &self->items[4];
    int captionX = self->captionX;
    int span = self->endX - captionX;
    int gap = self->digitX - captionX;
    Sprite *caption = self->items[0].sprite;
    ASSERT(shown >= 0 && shown <= DIGIT_COUNT);
    int digitWidth = Width(digit->sprite);
    int lastWidth = Width(last->sprite);
    int half = (span - digitWidth * (DIGIT_COUNT - shown)) / 2;
    int start = SCREEN_CENTRE_X - half;
    int end = half + SCREEN_CENTRE_X;
    MoveX(caption, start);
    int x = start + gap;
    int i = 0;
    int offset = 0;
    for (; i < DIGIT_COUNT; i++) {
        Sprite *sprite = digit->sprite;
        if ((sprite->flags & 3) == 0) {
            MoveX(sprite, x + offset);
            offset = offset + digitWidth;
        }
        digit++;
    }
    MoveX(last->sprite, end - lastWidth);
}
