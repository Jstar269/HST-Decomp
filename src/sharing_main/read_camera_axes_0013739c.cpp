/* HSTMATCH module=hstp_trans_main.prx start=0x0013739c end=0x00137630 symbol=FUN_0013739c lang=c++ */
/* Clone of src/eboot/read_camera_axes_0012bf30.cpp (hstclone.py tag c1222e0): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
struct Cfg {
    char pad[0x89];
    signed char a:2, b:2, c:2, d:2;
    char pad8a[6];
    float x, y;
};
extern "C" {
    extern void *DAT_003e48b4;
    extern Cfg *DAT_003751d4;
    extern float DAT_00381ac4, DAT_00381ac8, DAT_00381acc, DAT_00381ad0, DAT_00381ad4, DAT_00381ad8, DAT_00381adc, DAT_00381ae0;
    int FUN_00138c6c(void *);
}
inline float Clamp(const float &v, const float &lo, const float &hi)
{
    return v < lo ? lo : (v > hi ? hi : v);
}
extern "C" int FUN_0013739c(float *x, float *y, int digital)
{
    if (DAT_003e48b4 && FUN_00138c6c(DAT_003e48b4)) {
        *x = 0.0f;
        *y = 0.0f;
        return 0;
    }
    *x = -DAT_003751d4->y;
    *y = -DAT_003751d4->x;
    if (digital) {
        if (DAT_003751d4->a == 1)
            *x = Clamp(*y + 1.0f, DAT_00381ac4, DAT_00381ac8);
        if (DAT_003751d4->c == 1)
            *x = Clamp(*y - 1.0f, DAT_00381acc, DAT_00381ad0);
        if (DAT_003751d4->d == 1)
            *y = Clamp(*y + 1.0f, DAT_00381ad4, DAT_00381ad8);
        if (DAT_003751d4->b == 1)
            *y = Clamp(*y - 1.0f, DAT_00381adc, DAT_00381ae0);
    }
    return 1;
}
