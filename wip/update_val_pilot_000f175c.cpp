/* HSTMATCH module=EBOOT.BIN start=0x000f175c end=0x000f1820 symbol=FUN_000f175c lang=c++ */

extern "C" float fabsf(float);
extern "C" void FUN_00103480(void *);
extern "C" void FUN_00103128(void *);

struct Sub {
    char pad[120];
    float val;
};

struct Obj {
    char pad0[84];
    struct Sub *sub84;
    struct Sub *sub88;
    char pad1[80];
    int count;
    float val;

    float GetVal() const { return val; }
};

extern "C" void FUN_000f175c(struct Obj *obj) {
    float old_val = obj->GetVal();
    if (obj->count >= 20) {
        float next = 0.0f;
        float diff = next - old_val;
        if (fabsf(diff) >= 0.01f) next = old_val + diff * 0.3f;
        obj->val = next;
    }
    float new_val = obj->val;
    obj->sub84->val = new_val;
    obj->sub88->val = new_val;
    if (old_val > 0.0f || obj->val > 0.0f) {
        FUN_00103480(obj);
    }
    FUN_00103128(obj);
    obj->count++;
}

// NEAR 2 words (hstmatch MISMATCH 49/49 words, 2 differ, first at +0x40; earlier lane's source reproduced, 3 compiles in the pilot lane).
// Left: ours `bc1tl 0xf17bc` + the store duplicated into the delay slot; retail `bc1t 0xf17b8; nop` onto the shared `swc1 $f4,176(s0)`.
// Pilot lane tried: an inline `Approach(cur, target)` helper returning from two branches (6 words: old_val/next registers swap), the same body written with a braced `if` (2 words, identical to this file).
// Earlier lane's notes (96-file grid of declaration/compare/update spellings) are the full list of what is ruled out; none reaches plain bc1t with the right float registers.
// near miss from lane pilot-hst8-sonnet (unreviewed)
