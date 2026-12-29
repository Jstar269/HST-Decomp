/* Rectangle page object (C++ only): the element arrays and the entry list that the entry-queue and rectangle-setup sources fill. */
#ifndef HST_RECT_PAGE_H
#define HST_RECT_PAGE_H

#define RECT_PAGE_SMALL 6      /* elements of the first kind, and sprites */
#define RECT_PAGE_WIDE 12      /* elements of the wide kind */
#define RECT_PAGE_ELEMS 30     /* all the elements */
#define RECT_PAGE_FIRST_SPR 6  /* where the sprites start */
#define RECT_PAGE_FIRST_WIDE 18 /* where the wide elements start */
#define RECT_PAGE_ENTRIES 10   /* entries in the entry list */

struct PageDev {
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void m3();
};

/* Element with a rectangle given by its top-left and bottom-right corners. */
struct RectElem {
  int unk00;
  short x;           /* 0x04 */
  short y;           /* 0x06 */
  short x2;          /* 0x08 */
  short y2;          /* 0x0a */
  char pad0c[0x24 - 0x0c];
  int unk24;         /* 0x24 */
  int unk28;         /* 0x28 */
};

/* One queued entry: a type tag and the rectangle origin and size. */
struct RectEntry {
  int type;          /* 0x00 */
  int x;             /* 0x04 */
  int y;             /* 0x08 */
  float w;           /* 0x0c */
  float h;           /* 0x10 */
};

struct RectPage {
  PageDev *dev;                          /* 0x00 */
  RectElem *elem[RECT_PAGE_ELEMS];       /* 0x04 the small ones, the sprites, six unknown ones and the wide ones */
  int vals[RECT_PAGE_ELEMS];             /* 0x7c a value for each element, used for the wide ones */
  RectEntry ent[RECT_PAGE_ENTRIES];      /* 0xf4 */
  int count;                             /* 0x1bc, entries in use */
};

#endif
