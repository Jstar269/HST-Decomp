/* HSTMATCH module=EBOOT.BIN start=0x0012c364 end=0x0012c530 symbol=FUN_0012c364 lang=c++ */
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
extern const char DAT_002daa28[]; /* "ERROR: Avatar::SetRoute(): route_num require >= 2.\n" */
extern float DAT_002c0ef0[];
void FUN_00126d1c(const char *message);
void FUN_000e8800(PointList *list, unsigned count, Tag);
void FUN_000e8810(PointList *list, unsigned count, const RouteVec4 &x, Tag);
void FUN_0012c7d8(RouteLists *route);
void FUN_0012ca08(PointList *list, const RouteVec4 &x, Tag);
}
inline void *operator new(unsigned, void *p) { return p; }

struct PointList {
    RouteVec4 *data;
    unsigned size;
    unsigned capacity;
    void EraseEnd(unsigned n, Tag) { FUN_000e8800(this, n, Tag()); }
    void Shrink(unsigned n) { EraseEnd(n, Tag()); }
    void clear() { Shrink(size); }
    void Fill(unsigned n, const Tag &tag) { FUN_000e8810(this, n, RouteVec4(), tag); }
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
            FUN_0012ca08(this, x, Tag());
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

extern "C" int FUN_0012c364(RouteLists *route, const RouteVec4 *points, unsigned count)
{
    if (count < 2) {
        FUN_00126d1c(DAT_002daa28);
        return 0;
    }
    route->pts.clear();
    Copy(points, points + count, BackInserter(route->pts));
    route->count = count;
    route->idx = 0;
    route->t = 0.0f;
    route->unk40 = DAT_002c0ef0;
    route->pos = *points;
    route->idx = 1;
    route->tangents.clear();
    route->tangents.resize(count);
    FUN_0012c7d8(route);
    return 1;
}
