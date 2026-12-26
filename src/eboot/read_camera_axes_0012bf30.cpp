/* HSTMATCH module=EBOOT.BIN start=0x0012bf30 end=0x0012c1c4 symbol=FUN_0012bf30 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
struct Cfg {
    char pad[0x89];
    signed char a:2, b:2, c:2, d:2;
    char pad8a[6];
    float x, y;
};
extern "C" {
    extern void *DAT_0033b574;
    extern Cfg *DAT_002cfc8c;
    extern float DAT_002da9d4, DAT_002da9d8, DAT_002da9dc, DAT_002da9e0, DAT_002da9e4, DAT_002da9e8, DAT_002da9ec, DAT_002da9f0;
    int FUN_0012d76c(void *);
}
inline float Clamp(const float &v, const float &lo, const float &hi)
{
    return v < lo ? lo : (v > hi ? hi : v);
}
extern "C" int FUN_0012bf30(float *x, float *y, int digital)
{
    if (DAT_0033b574 && FUN_0012d76c(DAT_0033b574)) {
        *x = 0.0f;
        *y = 0.0f;
        return 0;
    }
    *x = -DAT_002cfc8c->y;
    *y = -DAT_002cfc8c->x;
    if (digital) {
        if (DAT_002cfc8c->a == 1)
            *x = Clamp(*y + 1.0f, DAT_002da9d4, DAT_002da9d8);
        if (DAT_002cfc8c->c == 1)
            *x = Clamp(*y - 1.0f, DAT_002da9dc, DAT_002da9e0);
        if (DAT_002cfc8c->d == 1)
            *y = Clamp(*y + 1.0f, DAT_002da9e4, DAT_002da9e8);
        if (DAT_002cfc8c->b == 1)
            *y = Clamp(*y - 1.0f, DAT_002da9ec, DAT_002da9f0);
    }
    return 1;
}
