/* HSTMATCH module=EBOOT.BIN start=0x000f10ec end=0x000f13a8 symbol=FUN_000f10ec lang=c++ */

struct Item {
    char pad_00[0x60];
    float f60;
    float f64;
    char pad_68[0x10];
    float f78;
};

struct Obj {
    char pad_00[0x54];
    unsigned char f54;
    char pad_55[3];
    Item *items[3];
    char pad_64[0x2c];
    float f90;
    unsigned char f94;
    char pad_95[0xb];
    unsigned char fa0;
};

extern "C" {
    float fabsf(float);
    void FUN_00102c54(Item *item);
    void FUN_00103128(Obj *self);
}
static inline float Approach(float old, float target, float rate, float tolerance) {
    float diff = target - old;
    if (fabsf(diff) >= tolerance)
        target = old + rate * diff;
    return target;
}

extern "C" void FUN_000f10ec(Obj *self) {
    if (self->f54 != 0) {
        return;
    }

    for (int i = 0; i < 3; i++) {
        Item *item = self->items[i];
        float target_y = (self->fa0 != 0) ? 0.0f : -14.0f;
        if (item != 0) {
            bool flag = true;
            if (self->f94 != 0) {
                bool moved = (item->f60 != 0.0f || item->f64 != 0.0f);
                if (!moved) {
                    if (item->f78 == 1.0f) {
                        flag = false;
                    }
                }
                item->f60 = Approach(item->f60, 0.0f, 0.2f, 1.0f);
                item->f64 = Approach(item->f64, target_y, 0.2f, 1.0f);
                item->f78 = Approach(item->f78, 1.0f, 0.2f, 0.01f);
            } else {
                bool moved = (item->f60 != 0.0f || item->f64 != 0.0f);
                if (!moved) {
                    if (item->f78 == 0.0f) {
                        flag = false;
                    }
                }
                item->f60 = Approach(item->f60, 0.0f, 1.0f, 1.0f);
                item->f64 = Approach(item->f64, target_y, 1.0f, 1.0f);
                item->f78 = Approach(item->f78, 0.0f, 1.0f, 0.01f);
            }
            if (flag) {
                FUN_00102c54(item);
            }
            self->f90 = item->f78;
        }
    }
    FUN_00103128(self);
}
// near miss from lane ag4 (unreviewed)
// 2026-12-05 retry: 94/175. Unlike the starter draft, each coordinate is
// assigned the target even when the difference is below threshold; the draft
// incorrectly left the old value in that case. An inline approach helper
// preserves this behavior and rate-first multiplication; boolean/coloring
// and the floating-point branch/store schedule still differ. Ternary and
// early-return approach variants did not improve it. Owner/item types require
// reconciliation.
// near miss from lane terraflex-20261205 (unreviewed)
