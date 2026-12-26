/* HSTMATCH module=hstp_trans_main.prx start=0x00159324 end=0x00159604 symbol=FUN_00159324 lang=c++ rodata=0x002d1d78 helpers=FUN_00157280@0x00157280-0x001572ac */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s1, Sonnet 5.6); exact match verified; names and types await human review. */
extern "C" const char DAT_003836b8[], DAT_003836c4[], DAT_0038373c[], DAT_00383750[];
extern "C" const char DAT_003834cc[], DAT_00383570[], DAT_0038350c[], DAT_003835a0[], DAT_003835d0[];
extern "C" const char *DAT_002d1d58[];
extern "C" unsigned char DAT_003e9630;
extern "C" int DAT_003e9634[];
extern "C" float DAT_003e96b4[];
extern "C" {
static void FUN_00157280(...) {}
}
extern "C" double FUN_00020f84(float);
extern "C" int *FUN_00239eb4(int);
extern "C" float *FUN_00239f3c(int);
extern "C" int *FUN_00239f98(int);
extern "C" float *FUN_00239ff8(int);
struct Vars_00159324 {
    char pad_00[0xc];
    int ints[64];
    float floats[64];
    int &I(int i) { return ints[i]; }
    float &F(int i) { return floats[i]; }
    void SetInt(int i, int v) { ints[i] = v; }
    void SetFloat(int i, float v) { floats[i] = v; }
};
struct Script_00159324 { Vars_00159324 *vars; char pad_04[0x14]; int depth; };
struct Op_00159324 { char pad_00[8]; int type; int index; union { int i; float f; } value; };
#define ASSERT_00159324(expr, text, line) \
    if (!(expr)) { \
        FUN_00157280(DAT_003834cc, text, DAT_0038350c, line); \
        for (;;) {} \
    }
static inline void Prefix_00159324(const int &depth)
{
    if (DAT_003e9630) {
        FUN_00157280(DAT_003836b8);
        for (int i = 0; i < depth + 1; i++)
            FUN_00157280(DAT_003836c4);
    }
}
extern "C" int FUN_00159324(Op_00159324 *op, Script_00159324 *script)
{
    if (DAT_003e9630) {
        Prefix_00159324(script->depth);
        int type = op->type;
        switch (type) {
        case 1:
        case 3:
        case 5:
            FUN_00157280(DAT_0038373c, DAT_002d1d58[type], FUN_00020f84(op->value.f));
            break;
        default:
            FUN_00157280(DAT_00383750, DAT_002d1d58[type], op->value.i);
            break;
        }
    }
    Vars_00159324 *vars = script->vars;
    switch (op->type) {
    case 0:
        {
            int *p = FUN_00239eb4(op->index);
            *p = op->value.i;
        }
        break;
    case 1:
        {
            float *p = FUN_00239f3c(op->index);
            *p = op->value.f;
        }
        break;
    case 2:
        {
            int *p = FUN_00239f98(op->index);
            *p = op->value.i;
        }
        break;
    case 3:
        {
            float *p = FUN_00239ff8(op->index);
            *p = op->value.f;
        }
        break;
    case 4:
        ASSERT_00159324(op->index >= 0 && op->index < 64u, DAT_00383570, 362)
        vars->I(op->index) = op->value.i;
        break;
    case 5:
        ASSERT_00159324(op->index >= 0 && op->index < 64u, DAT_003835a0, 368)
        vars->F(op->index) = op->value.f;
        break;
    case 8:
        ASSERT_00159324(op->index >= 0 && op->index < 32, DAT_003835d0, 375)
        DAT_003e9634[op->index] = op->value.i;
        break;
    case 9:
        ASSERT_00159324(op->index >= 0 && op->index < 32, DAT_003835d0, 382)
        DAT_003e96b4[op->index] = op->value.f;
        break;
    }
    return 0;
}
