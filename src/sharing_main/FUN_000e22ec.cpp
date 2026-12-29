/* HSTMATCH module=hstp_trans_main.prx start=0x000e22ec end=0x000e23f4 symbol=FUN_000e22ec lang=c++ */
/* Reconstruction by an AI agent (port of src/eboot/FUN_000de100.cpp, addresses substituted), corrected by an AI agent (Claude Code, claude-opus-5-6): typed members, and the smaller of the two points through an inline Min() on references (C++) instead of volatile reads; exact match verified; names and types await human review. */
struct Rally {
    char pad00[0xc0];
    int unkc0;
    int unkc4;
    int unkc8;
    int unkcc;
    int unkd0[2];       /* 0xd0 one for each side */
};

extern "C" {
extern unsigned char DAT_003eaaf3;
int FUN_000e30f8(const Rally *);
}

static inline const int &Min(const int &a, const int &b)
{
    return b < a ? b : a;
}

/* The points of both sides, less what both have when each is at least one short of the end; then `*even` says that nobody
   is ahead and `*ahead` which side is, or -1. */
extern "C" void FUN_000e22ec(const Rally *self, int *points, unsigned char *even, int *ahead)
{
    *even = 0;
    *ahead = -1;
    points[0] = self->unkd0[0];
    points[1] = self->unkd0[1];
    if (FUN_000e30f8(self) != 0)
        return;
    if (DAT_003eaaf3 == 1)
        return;
    int limit = self->unkcc - 1;
    if (points[0] < limit)
        return;
    if (points[1] < limit)
        return;

    int both = Min(points[0], points[1]);
    points[0] -= both;
    points[1] -= both;
    if (points[0] == points[1])
        *even = 1;
    else if (points[1] < points[0])
        *ahead = 0;
    else
        *ahead = 1;
}
