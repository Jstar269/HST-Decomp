/* Layout lookup records filled by the result-screen setup functions. */
#ifndef HST_RESULT_LAYOUT_H
#define HST_RESULT_LAYOUT_H

#include "hst/types.h"
#include "hst/layout_list.h"
#include "hst/animator.h"

struct NumberWidget;

/* One row of a name table: a pane id followed by the entry name. */
typedef struct LayoutEnt {
    u8 id;        /* 0x00 */
    char name[32]; /* 0x01 */
} LayoutEnt;      /* size 0x21 */

/* Result of a by-name lookup (12 bytes). */
typedef struct LayoutRef {
    void *res; /* 0x0 */
    struct NumberWidget *number; /* 0x4 */
    u32 color; /* 0x8 */
} LayoutRef;

/* Rank page of the result screen: its layout, nine items and three number widgets. */
enum { RANK_ITEMS = 9, RANK_REFS = 3 };

typedef struct ResultRank {
    char pad[0x175c];
    void *layout;                 /* 0x175c */
    ModeNode *panes[1];           /* 0x1760 */
    LayoutItem items[RANK_ITEMS]; /* 0x1764 */
    LayoutRef refs[RANK_REFS];    /* 0x1818 */
    Animator layout_anim;         /* 0x183c */
    Animator item_anim;           /* 0x18c8 */
} ResultRank;

#endif
