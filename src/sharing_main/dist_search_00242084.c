/* HSTMATCH module=hstp_trans_main.prx start=0x00242084 end=0x00242184 symbol=FUN_00242084 lang=c99 */
/* Clone of src/eboot/dist_search_00231f84.c (hstclone.py tag ds1011s): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
extern float FUN_0000ce54(float value, float period);
extern float sqrtf(float value);

void FUN_00242084(char *self, int *out_idx, float *out_dist)
{
    int best_idx = 0;
    float best = 99999.0f;
    int i = 0;
    char *p = self;
    for (; i < 10; i++, p += 4) {
        int ok = 0;
        if (*(int *)(p + 0x200) >= 2)
            ok = 1;
        if (!ok)
            continue;
        float sx = FUN_0000ce54(*(float *)(self + 0x1ec) - *(float *)(p + 0x2a0), 2.0f);
        float sy = FUN_0000ce54(*(float *)(self + 0x1f0) - *(float *)(p + 0x2c8), 2.0f);
        float d = sx + sy;
        if (d < best) {
            best = d;
            best_idx = i;
        }
    }
    *out_idx = best_idx;
    *out_dist = sqrtf(best);
}
