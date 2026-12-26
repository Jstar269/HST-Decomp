/* HSTMATCH module=EBOOT.BIN start=0x0021dc84 end=0x0021dd0c symbol=FUN_0021dc84 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224p2, Gemini 4 Neon, medium); exact match verified; names and types await human review. */
struct TimerInfo_0021dc84 {
    char pad00[0x78];
    float remaining;
};

struct SubObj_0021dc84 {
    char pad00[0x64];
    int state;
    char pad68[8];
    TimerInfo_0021dc84 *timer;
};

struct Obj_0021dc84 {
    char pad00[0x16c];
    SubObj_0021dc84 *sub;
    char pad170[0x1fc - 0x170];
    int limit;
    int count;
    bool HasSub() const { return sub != 0; }
    bool IsSubDone() const { return sub != 0 && (sub->state < 0 || sub->timer->remaining <= 0.0f); }
    bool IsReady() const { return !HasSub() || IsSubDone(); }
};

extern "C" int FUN_0021dc84(Obj_0021dc84 *o)
{
    int r = 0;
    if (o->count >= o->limit) {
        if (o->IsReady())
            r = 1;
    }
    return r;
}
