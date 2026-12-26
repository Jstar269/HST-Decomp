/* HSTMATCH module=hstp_trans_main.prx start=0x000f67b4 end=0x000f6a70 symbol=FUN_000f67b4 lang=c++ */
/* Reconstruction by an AI agent: port of pane_offsets_ease_000f10ec.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* The three items of the pane ease to their places: shown with alpha 1, hidden with alpha 0. */
enum { ITEM_COUNT = 3 };

struct Item {
    char pad00[0x60];
    float x;                  /* 0x60 */
    float y;                  /* 0x64 */
    char pad68[0x78 - 0x68];
    float alpha;              /* 0x78 */
};

struct Pane {
    char pad00[0x54];
    unsigned char paused;     /* 0x54 */
    char pad55[3];
    Item *items[ITEM_COUNT];  /* 0x58 */
    char pad64[0x90 - 0x64];
    float alpha;              /* 0x90 */
    unsigned char shown;      /* 0x94 */
    char pad95[0xa0 - 0x95];
    unsigned char lowered;    /* 0xa0 */
};

extern "C" {
float fabsf(float);
void FUN_00108558(Item *);
void FUN_00108a2c(Pane *);
}

static inline float approach(float current, float target, float scale, float limit)
{
    float diff = target - current;
    if (fabsf(diff) >= limit)
        current = current + scale * diff;
    else
        current = target;
    return current;
}

static inline bool IsMoving(Item *item, float alpha)
{
    bool moving = true;
    bool moved = item->x != 0.0f || item->y != 0.0f;
    if (!moved) {
        if (alpha == item->alpha)
            moving = false;
    }
    return moving;
}

extern "C" void FUN_000f67b4(Pane *self)
{
    if (self->paused)
        return;
    for (int i = 0; i < ITEM_COUNT; i++) {
        Item *item = self->items[i];
        float y = self->lowered ? 0.0f : -14.0f;
        if (item) {
            bool moving;
            if (self->shown) {
                moving = IsMoving(item, 1.0f);
                item->x = approach(item->x, 0.0f, 0.2f, 1.0f);
                item->y = approach(item->y, y, 0.2f, 1.0f);
                item->alpha = approach(item->alpha, 1.0f, 0.2f, 0.01f);
            } else {
                moving = IsMoving(item, 0.0f);
                item->x = approach(item->x, 0.0f, 1.0f, 1.0f);
                item->y = approach(item->y, y, 1.0f, 1.0f);
                item->alpha = approach(item->alpha, 0.0f, 1.0f, 0.01f);
            }
            if (moving)
                FUN_00108558(item);
            self->alpha = item->alpha;
        }
    }
    FUN_00108a2c(self);
}
