/* HSTMATCH module=hstp_trans_main.prx start=0x000588b4 end=0x000589c0 symbol=FUN_000588b4 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224p7, Gemini 4 Neon, medium); exact match verified; names and types await human review. */
/* Checks whether a given animation channel (or any channel in [first, last] when index < 0) is playing and has reached start + clip length. */
struct Clip {
    char pad00[8];
    float length;
};

struct Channel {
    int unk00;
    Clip **clip;
    char pad08[0x10];
    float time;
    char pad1c[8];
    int playing;
    float start;
    char pad2c[8];
};

struct Player {
    char pad00[0xf0];
    Channel channels[2];
    int first;
    int last;
    int Last() const { return last; }
    const Channel *Chan(int index) const { return &channels[index]; }
};

extern "C" int FUN_000588b4(Player *self, int index)
{
    if (index < 0) {
        for (int i = self->first; i <= self->Last(); i++) {
            const Channel *c = self->Chan(i);
            if (c->playing != 0 && self->channels[i].time >= c->start + (self->channels[i].clip ? (*self->channels[i].clip)->length : 0.0f))
                return 1;
        }
        return 0;
    }
    const Channel *c = self->Chan(index);
    if (c->playing != 0 && self->channels[index].time >= c->start + (self->channels[index].clip ? (*self->channels[index].clip)->length : 0.0f))
        return 1;
    return 0;
}
