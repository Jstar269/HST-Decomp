/* HSTMATCH module=EBOOT.BIN start=0x00049774 end=0x00049970 symbol=FUN_00049774 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s5, Claude Opus 5.6; started from the near-miss wip of lane fm11 and agy1224s5); exact match verified; names and types await human review. */
/* Starts and drives the fade in and the fade out of a motion from its two blend tables; the fade out starts one
   step early. */
#pragma inline_depth(8)
struct Fade {
    char pad0[0xc];
    float duration;  /* 0x0c */
    float remaining; /* 0x10 */
    char pad14[0x52 - 0x14];
    bool active; /* 0x52 */
    void Stop() { duration = 0.0f; active = false; }
};
struct Motion {
    char pad0[0x100];
    float step; /* 0x100 */
    float time; /* 0x104 */
};
struct Player {
    Motion *motion; /* 0x00 */
    char pad4[0x20 - 4];
    float fade_time; /* 0x20 */
};
extern "C" {
extern float DAT_002d0810; /* 0.000001 */
extern Fade *DAT_00331b84; /* fade in */
extern Fade *DAT_00331b88; /* fade out */
float FUN_00049fbc(Player *self); /* blend of the start table */
float FUN_0004a080(Player *self); /* blend of the end table */
void FUN_00058f38(Motion *self, int index, float time);
void FUN_00059174(Motion *self);
void FUN_0006391c(Fade *self, int frames, float value);
void FUN_00063d08(Fade *self, int frames, float value, float limit);
}

extern "C" void FUN_00049774(Player *self)
{
    float before = FUN_00049fbc(self);
    if (self->motion->time == 0.0f)
        before = 1.0f;
    FUN_00059174(self->motion);
    float now = FUN_00049fbc(self);
    if (now + DAT_002d0810 < 1.0f) {
        if (before + DAT_002d0810 >= 1.0f)
            FUN_0006391c(DAT_00331b84, -1, self->fade_time);
        DAT_00331b84->remaining = 1.0f - now;
    } else {
        DAT_00331b84->Stop();
    }

    float old = FUN_0004a080(self);
    float time = self->motion->time;
    if (time == 0.0f)
        old = 0.0f;
    FUN_00058f38(self->motion, -1, time + self->motion->step);
    float next = FUN_0004a080(self);
    FUN_00058f38(self->motion, -1, time);
    FUN_00059174(self->motion);
    bool started = false;
    if (next - DAT_002d0810 > 0.0f && old - DAT_002d0810 <= 0.0f) {
        FUN_00063d08(DAT_00331b88, -1, self->fade_time, -1.0f);
        started = true;
    }
    float blend = FUN_0004a080(self);
    if (blend - DAT_002d0810 > 0.0f)
        DAT_00331b88->remaining = blend;
    else if (!started)
        DAT_00331b88->Stop();
}
