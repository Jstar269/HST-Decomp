/* Reader state (16 bytes) used by the table-file helpers: initialise, open by name, fetch values by row and column, close. */
#ifndef HST_TABLE_READER_H
#define HST_TABLE_READER_H

#include "hst/types.h"

typedef struct TableReader {
  int unk0;  /* 0x00 */
  int unk4;  /* 0x04 */
  int unk8;  /* 0x08 */
  int unkc;  /* 0x0c */
} TableReader;

typedef struct TreeHeader {
  u32 unk00;
  u32 unk04;
  u8 flag;
  char pad09[0x3];
  u32 *root;
} TreeHeader;

typedef struct KeyNode {
  char pad00[0xc];
  int key;
} KeyNode;

typedef struct InsertResult {
  KeyNode *node;
  u8 inserted;
} InsertResult;

#ifdef __cplusplus
/* A map from names to positions, and the table that has one for its rows and one for its columns. */
struct LookupNode {
  LookupNode *left;
  LookupNode *right;
  u32 parent;
};

struct LookupEntry : LookupNode {
  const char *key;            /* 0x0c */
  int index;                  /* 0x10 */
};

struct LookupIter {
  LookupNode *p;
  LookupIter() {}
  LookupIter(LookupNode *node) : p(node) {}
  LookupIter(const LookupIter &o) : p(o.p) {}
  LookupEntry *operator->() const { return static_cast<LookupEntry *>(p); }
};
inline bool operator!=(const LookupIter &a, const LookupIter &b) { return a.p != b.p; }

struct LookupTree;
extern "C" void FUN_00065c60(LookupIter *found, LookupTree *tree, const char *const *key);

struct LookupTree {
  int unk00;
  LookupNode header;          /* 0x04 its `left` is the root */
  LookupIter end() { return LookupIter(&header); }
  LookupIter find(const char *const &key)
  {
    LookupIter found;
    FUN_00065c60(&found, this, &key);
    return found;
  }
};

struct LookupObject {
  virtual void vfn0();
  virtual int vfn1();
  virtual float vfn2();
  virtual int vfn3();
};

struct LookupRow {
  LookupObject **items;
  char pad04[0x8];
};

struct LookupTable {
  void *vtable;
  LookupRow *rows;            /* 0x04 */
  char pad08[0x8];
  LookupTree rowNames;        /* 0x10 */
  LookupTree columnNames;     /* 0x20 */

  /* Position of a name, -1 when the map does not have it. */
  static int IndexOf(LookupTree &names, const char *name)
  {
    LookupIter it = names.find(name);
    return it != names.end() ? it->index : -1;
  }
};
#endif

#endif
