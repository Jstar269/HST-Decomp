/* HSTMATCH module=EBOOT.BIN start=0x0012c2dc end=0x0012c364 symbol=FUN_0012c2dc lang=c99 */
/* Ghidra pseudocode (hstgen.py tag s256a) corrected by an AI agent (Claude Code, claude-opus-5-6): typed members of Route in place of an address held in an int; exact match verified; names and types await human review. MATCH-PENDING matching idiom: a local pointer to the first list only; the test of the second list goes through the object. */
#include "hst/avatar_route.h"

extern u8 DAT_002c0e30;
extern void FUN_0012ca4c(RouteVecBuf *, unsigned);

/* Constructor of a route: empty point and tangent lists with room reserved, speed 1.0 and spline mode off. */
Route *FUN_0012c2dc(Route *route)
{
  RouteVecBuf *pts;

  route->unk40 = &DAT_002c0e30;
  route->pts.data = 0;
  route->pts.size = 0;
  route->pts.capacity = 0;
  route->tangents.data = 0;
  route->tangents.size = 0;
  route->tangents.capacity = 0;
  pts = &route->pts;
  if (pts->capacity < ROUTE_INITIAL_CAPACITY)
    FUN_0012ca4c(pts, ROUTE_INITIAL_CAPACITY);
  if (route->tangents.capacity < ROUTE_INITIAL_CAPACITY)
    FUN_0012ca4c(&route->tangents, ROUTE_INITIAL_CAPACITY);
  route->speed = 1.0f;
  route->flag = 0;
  return route;
}
