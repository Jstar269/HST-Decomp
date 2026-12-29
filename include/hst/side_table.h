/* Table of 20-byte rows reached through a global pointer: each row has two sides of two five-byte arrays. */
#ifndef HST_SIDE_TABLE_H
#define HST_SIDE_TABLE_H

#define SIDE_TABLE_ROW_OFFSET 0x3d00 /* rows start this many bytes into the table */
#define SIDE_COUNT 2                 /* sides per row */
#define SIDE_FIRST 0
#define SIDE_SECOND 1                /* side argument that selects the second side */
#define SIDE_COLS 5                  /* entries per array */

/* Byte offsets of the four arrays inside a row (first side a, first side b, second side a, second side b). */
enum { SIDE0_A_OFFSET = 0, SIDE0_B_OFFSET = 5, SIDE1_A_OFFSET = 10, SIDE1_B_OFFSET = 15 };

typedef struct SideEntry {
  unsigned char a[SIDE_COLS];        /* 0x00 */
  unsigned char b[SIDE_COLS];        /* 0x05 */
} SideEntry;

/* The four arrays one after the other; SideCell gives the index. */
typedef struct SideRow {
  unsigned char cell[SIDE_COUNT * 2 * SIDE_COLS];
} SideRow;                           /* size 0x14 */

/* Which of a side's two arrays. */
enum SideArray { SIDE_ARRAY_A, SIDE_ARRAY_B };

/* Index of a cell in its row: the first side's a and b, then the second side's. */
static inline int SideCell(int side, int array, int col)
{
  return side * (2 * SIDE_COLS) + array * SIDE_COLS + col;
}

typedef struct SideTable {
  char pad[SIDE_TABLE_ROW_OFFSET];
  SideRow rows[1];                   /* 0x3d00, row count is not fixed here */
} SideTable;

typedef struct SideStatus {
  char pad00[0x138];
  int unk138;
} SideStatus;

/* The side that the status selects: the second one while its word is 0. */
static inline int CurrentSide(const SideStatus *status)
{
  return status->unk138 == 0;
}

#endif
