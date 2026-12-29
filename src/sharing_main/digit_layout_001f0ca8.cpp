/* HSTMATCH module=hstp_trans_main.prx start=0x001f0ca8 end=0x001f0ed8 symbol=FUN_001f0ca8 lang=c++ */
/* Reconstruction by an AI agent: port of digit_layout_001e2a54.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. MATCH-PENDING matching idiom: a check whose value is thrown away (as a release assert leaves it) splits the block before the widths; about 30 forms without it, with the digits, the widths or the centring as inline functions, leave 22 words or more, and the debug build shows no assert there. */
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
void *FUN_001fc5c8();
int FUN_00209c3c(void *);
void FUN_00105470(Sprite *, int hide);
}

static inline short Width(const Sprite *sprite) { return sprite->right - sprite->left; }

static inline void MoveX(Sprite *sprite, short x)
{
    short way = x - sprite->left;
    sprite->left = x;
    sprite->right = sprite->right + way;
}

extern "C" void FUN_001f0ca8(NumberPanel *self)
{
    int number = FUN_00209c3c(FUN_001fc5c8());
    int unit = 100;
    int shown = -1;             /* digits that are shown, -1 before the first one */
    for (int i = 0; i < DIGIT_COUNT; i++) {
        Holder *digit = &self->items[i + 1];
        int value = number / unit;
        if (value == 0 && i < DIGIT_COUNT - 1 && shown < 0) {
            FUN_00105470(digit->sprite, 1);
        } else {
            if (shown < 0)
                shown = DIGIT_COUNT - i;
            FUN_00105470(digit->sprite, 0);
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
