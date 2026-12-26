/* HSTMATCH module=hstp_trans_main.prx start=0x001377d0 end=0x0013799c symbol=FUN_001377d0 lang=c++ */
/* Clone of src/eboot/route_set_0012c364.cpp (hstclone.py tag r25e): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s6, Claude Opus 5.6; started from the near-miss wip of lanes sx4 and terraflex); exact match verified; names and types await human review. */
/* Avatar::SetRoute: copies the route points, moves the avatar to the first one and computes the tangents.
   A route needs at least two points. The helper layers of PointList (each with its own empty tag) follow the
   template library; their number is what gives retail's stack slots. */
#include "hst/avatar_route.h"
#pragma inline_depth(8)

struct Tag {};
struct PointList;
struct RouteLists;
extern "C" {
extern const char DAT_00381b18[]; /* "ERROR: Avatar::SetRoute(): route_num require >= 2.\n" */
extern float DAT_002d11a0[];
void FUN_00131f8c(const char *message);
void FUN_000ed8d4(PointList *list, unsigned count, Tag);
void FUN_000ed8e4(PointList *list, unsigned count, const RouteVec4 &x, Tag);
void FUN_00137c44(RouteLists *route);
void FUN_00137e74(PointList *list, const RouteVec4 &x, Tag);
}
inline void *operator new(unsigned, void *p) { return p; }

struct PointList {
    RouteVec4 *data;
    unsigned size;
    unsigned capacity;
    void EraseEnd(unsigned n, Tag) { FUN_000ed8d4(this, n, Tag()); }
    void Shrink(unsigned n) { EraseEnd(n, Tag()); }
    void clear() { Shrink(size); }
    void Fill(unsigned n, const Tag &tag) { FUN_000ed8e4(this, n, RouteVec4(), tag); }
    void AppendDefault(unsigned n, Tag) { Fill(n, Tag()); }
    void Append(unsigned n) { AppendDefault(n, Tag()); }
    void resize(unsigned n)
    {
        if (size < n)
            Append(n - size);
        else if (n < size)
            Shrink(size - n);
    }
    void push_back(const RouteVec4 &x, Tag)
    {
        if (size < capacity) {
            new (data + size) RouteVec4(x);
            size++;
        } else {
            FUN_00137e74(this, x, Tag());
        }
    }
};
/* Route with its two lists as PointList (hst/avatar_route.h has the plain C view, Route). */
struct RouteLists {
    RouteMat4 basis;        /* 0x00 */
    const void *unk40;      /* 0x40 */
    char pad44[0xc];
    float t;                /* 0x50 */
    char pad54[0xc];
    RouteVec4 pos;          /* 0x60 */
    PointList pts;          /* 0x70 */
    unsigned count;         /* 0x7c */
    unsigned idx;           /* 0x80 */
    PointList tangents;     /* 0x84 */
};
struct BackInserter {
    PointList *list;
    BackInserter(PointList &l) : list(&l) {}
};
inline void Copy(const RouteVec4 *first, const RouteVec4 *last, BackInserter out)
{
    if (first != last) {
        PointList *list = out.list;
        for (; first != last; ++first)
            list->push_back(*first, Tag());
    }
}

extern "C" int FUN_001377d0(RouteLists *route, const RouteVec4 *points, unsigned count)
{
    if (count < 2) {
        FUN_00131f8c(DAT_00381b18);
        return 0;
    }
    route->pts.clear();
    Copy(points, points + count, BackInserter(route->pts));
    route->count = count;
    route->idx = 0;
    route->t = 0.0f;
    route->unk40 = DAT_002d11a0;
    route->pos = *points;
    route->idx = 1;
    route->tangents.clear();
    route->tangents.resize(count);
    FUN_00137c44(route);
    return 1;
}
