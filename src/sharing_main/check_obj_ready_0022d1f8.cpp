/* HSTMATCH module=hstp_trans_main.prx start=0x0022d1f8 end=0x0022d280 symbol=FUN_0022d1f8 lang=c++ */
/* Clone of src/eboot/check_obj_ready_0021dc84.cpp: addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224p2, Gemini 4 Neon, medium); exact match verified; names and types await human review. */
struct TimerInfo_0022d1f8 {
    char pad00[0x78];
    float remaining;
};

struct SubObj_0022d1f8 {
    char pad00[0x64];
    int state;
    char pad68[8];
    TimerInfo_0022d1f8 *timer;
};

struct Obj_0022d1f8 {
    char pad00[0x16c];
    SubObj_0022d1f8 *sub;
    char pad170[0x1fc - 0x170];
    int limit;
    int count;
    bool HasSub() const { return sub != 0; }
    bool IsSubDone() const { return sub != 0 && (sub->state < 0 || sub->timer->remaining <= 0.0f); }
    bool IsReady() const { return !HasSub() || IsSubDone(); }
};

extern "C" int FUN_0022d1f8(Obj_0022d1f8 *o)
{
    int r = 0;
    if (o->count >= o->limit) {
        if (o->IsReady())
            r = 1;
    }
    return r;
}
