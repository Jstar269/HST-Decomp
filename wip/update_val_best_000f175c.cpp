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
        if (fabsf(diff) >= 0.01f) {
            next = old_val + diff * 0.3f;
        }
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
// near miss from lane pilot-hst8-haiku (unreviewed)
