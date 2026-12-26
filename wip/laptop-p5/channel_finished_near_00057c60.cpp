/* HSTMATCH module=EBOOT.BIN start=0x00057c60 end=0x00057d6c symbol=FUN_00057c60 lang=c++ */
/* Unchanged code, copied from wip/laptop-p5/range_check_00057c60.cpp (its lane is not recorded); NOT exact: 40 words differ. */
/* 66 of 67 words. The game walks two bases (a2 = self + index * 52, and a copy in a1) and reads
   self->last again in the loop (`lw v0,348(a0)`); here it stays in a1 (from 0x057c6c on).
   No effect (p5): other mixes of At() and channels[] for playing, time and end, a Done() member,
   explicit returns. The older drafts of lanes om1 and sy3 in wip/ are further off (63). */
struct Clip { char pad00[8]; float length; };
struct Channel { int unk00; Clip **clip; char pad08[0x10]; float time; char pad1c[8]; int playing; float start; char pad2c[8];
    float Length() const { return clip != 0 ? (*clip)->length : 0.0f; }
    float End() const { return start + Length(); }
};
struct Player { char pad00[0xf0]; Channel channels[2]; int first; int last;
    const Channel &At(int index) const { return channels[index]; }
    Channel (&Channels())[2] { return channels; }
    bool Finished(int index) const { return At(index).playing != 0 && channels[index].time >= channels[index].End(); }
};
extern "C" int FUN_00057c60(Player *self, int index)
{
    if (index < 0) { for (int i = self->first; i <= self->last; i++) if (self->Finished(i)) return 1; return 0; } return self->Finished(index) ? 1 : 0;
}
