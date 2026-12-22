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
    return fabsf(diff) >= tolerance ? old + rate * diff : target;
}

static inline bool Pending(Item *it, float rest) {
    bool r = true;
    bool moved = (it->f60 != 0.0f || it->f64 != 0.0f);
    if (!moved) {
        if (rest == it->f78) r = false;
    }
    return r;
}

extern "C" void FUN_000f10ec(Obj *self) {
    if (self->f54 != 0) {
        return;
    }

    for (int i = 0; i < 3; i++) {
        Item *item = self->items[i];
        float target_y = (self->fa0 != 0) ? 0.0f : -14.0f;
        if (item != 0) {
            bool flag;
            if (self->f94 != 0) {
                flag = Pending(item, 1.0f);
                item->f60 = Approach(item->f60, 0.0f, 0.2f, 1.0f);
                item->f64 = Approach(item->f64, target_y, 0.2f, 1.0f);
                item->f78 = Approach(item->f78, 1.0f, 0.2f, 0.01f);
            } else {
                flag = Pending(item, 0.0f);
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
// hst-hud-near lane (~50 compiles): 94 -> 24 words differ (175/175), all of them FP register naming.
// Found: (1) retail's `andi v1,v1,0xff` in the first bc1t delay slot and v0/v1 roles (flag in v1, `moved` in v0) come from an inline
//   `bool Pending(Item*, float rest){ bool r = true; bool moved = f60 != 0 || f64 != 0; if (!moved) if (rest == f78) r = false; return r; }`
//   (inline returning a bool local gives the lazy andi 0xff); `rest == it->f78` (constant on the left) gives c.eq.s $f0,$f1.
// (2) Approach as a ternary `return fabsf(diff) >= tolerance ? old + rate * diff : target;` gives retail's plain `bc1t ..; nop`; the if-form with a
//   result variable gives the right registers but bc1tl + duplicated store.
// Left: with the ternary, old is $f4 and target/result $f3 at the constant-target sites (retail old $f3, target/result $f4); the $f5 target_y site matches.
// Ruled out (no change): permuting the helper's parameter order (23 perms), cur/goal copies, by-reference helper `Approach(float &v,..)`, `ad = fabsf(diff)`, `!(a<b)`.
// near miss from lane hst-hud-near (unreviewed)
