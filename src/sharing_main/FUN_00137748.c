/* HSTMATCH module=hstp_trans_main.prx start=0x00137748 end=0x001377d0 symbol=FUN_00137748 lang=c99 */
/* Clone of src/eboot/FUN_0012c2dc.c (hstclone.py tag x14) corrected by an AI agent (Claude Code, claude-opus-5-6): typed members of Route in place of an address held in an int; exact match verified; names and types await human review. MATCH-PENDING matching idiom: a local pointer to the first list only; the test of the second list goes through the object. */
#include "hst/avatar_route.h"

extern u8 DAT_002d10e0;
extern void FUN_00137eb8(RouteVecBuf *, unsigned);

/* Constructor of a route: empty point and tangent lists with room reserved, speed 1.0 and spline mode off. */
Route *FUN_00137748(Route *route)
{
  RouteVecBuf *pts;

  route->unk40 = &DAT_002d10e0;
  route->pts.data = 0;
  route->pts.size = 0;
  route->pts.capacity = 0;
  route->tangents.data = 0;
  route->tangents.size = 0;
  route->tangents.capacity = 0;
  pts = &route->pts;
  if (pts->capacity < ROUTE_INITIAL_CAPACITY)
    FUN_00137eb8(pts, ROUTE_INITIAL_CAPACITY);
  if (route->tangents.capacity < ROUTE_INITIAL_CAPACITY)
    FUN_00137eb8(&route->tangents, ROUTE_INITIAL_CAPACITY);
  route->speed = 1.0f;
  route->flag = 0;
  return route;
}
