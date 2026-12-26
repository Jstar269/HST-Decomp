/* HSTMATCH module=hstp_trans_main.prx start=0x00245ed0 end=0x00246144 symbol=FUN_00245ed0 lang=c++ */
/* Reconstruction by an AI agent: port of ai_shot_table_load_00235da4.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. MATCH-PENDING matching idiom: the same as in src/eboot/ai_shot_table_load_00235da4.cpp. */

extern "C" {
extern char DAT_0039d364;
extern char DAT_003b0388;
extern char DAT_0039da98[];
extern char DAT_0039dabc[];
extern char DAT_0039dac8[];
extern char DAT_0039dadc[];
extern char DAT_0039dae8[];
extern char DAT_0039daf4[];
extern char DAT_0039db04[];
extern const char DAT_0039d1b4[], DAT_0039db14[], DAT_0039d1e0[];
void FUN_002448c4(const char *, ...);
}

/* Empty marker argument passed by value to the container helpers. */
struct Tag {
  char c;
};

extern "C" void FUN_0008c888(void *, int, Tag);
extern "C" void FUN_00065884(void *);
extern "C" void FUN_000658cc(void *, int);
extern "C" void FUN_0008d97c(void *);
extern "C" void FUN_0006778c(void *, int);
extern "C" int FUN_00066260(void *, char *, int, int, void *);
extern "C" int FUN_00065fa4(void *);
extern "C" int FUN_00066700(void *, int, char *);
extern "C" void FUN_00247214(void *, void *, Tag);

enum { TABLE_COUNT = 3, AI_NOS_PER_TABLE = 100 };

struct Pair {
  short lo;
  short hi;
};

/* One CSV row as three short pairs (copied as an array): [0] ShotAINo / ShotSituationLimit,
   [1] ShotAllRank / ShotBaseRank, [2] ShotNetRank / ShotFrequency. */
struct Shot {
  Pair p[3];
};

/* Vector of rows (data, count, capacity). */
struct List {
  Shot *data;
  int count;
  int cap;
};

/* Local CSV reader object: vtable pointer, then two 16-byte sub-objects. */
struct Loader {
  void *vtable;
  char pad04[12];
  char bufA[16];
  char bufB[16];
};

extern "C" void FUN_00245ed0(List *tables)
{
  Loader ctx;
  Shot shot;
  List *list;
  Shot *elem;
  unsigned int u;
  int i;
  int n;

  for (u = 0; u < TABLE_COUNT; u++)
    FUN_0008c888(&tables[u], tables[u].count, Tag());

  Loader *lp0 = &ctx;
  Loader *&lp = lp0;
  FUN_00065884(lp);
  ctx.vtable = &DAT_003b0388;
  FUN_0008d97c(&ctx.bufA);
  FUN_0008d97c(&lp->bufB);

  if (FUN_00066260(lp, DAT_0039da98, 0, 1, &DAT_0039d364) != 0) {
    n = FUN_00065fa4(lp);
    /* row 0 is the header; each row goes to table ai_no / 100 */
    for (i = 1; i < n; i++) {
      shot.p[0].lo =  FUN_00066700(&ctx, i, DAT_0039dabc);
      shot.p[0].hi =  FUN_00066700(&ctx, i, DAT_0039dac8);
      shot.p[2].lo =  FUN_00066700(&ctx, i, DAT_0039dadc);
      shot.p[1].lo =  FUN_00066700(&ctx, i, DAT_0039dae8);
      shot.p[1].hi =  FUN_00066700(&ctx, i, DAT_0039daf4);
      shot.p[2].hi =  FUN_00066700(&ctx, i, DAT_0039db04);
      int index = shot.p[0].lo / AI_NOS_PER_TABLE;
      if (!(0 <= index && (unsigned int)index < TABLE_COUNT)) {
        FUN_002448c4(DAT_0039d1b4, DAT_0039db14, DAT_0039d1e0, 890);
        for (;;) {}
      }
      list = &tables[index];
      int &c = list->count;
      if ((unsigned int)list->count < (unsigned int)list->cap) {
        elem = list->data + list->count;
        if (elem != 0)
          *elem = shot;
        c = c + 1;
      } else {
        FUN_00247214(list, &shot, Tag());
      }
    }
  }

  ctx.vtable = &DAT_003b0388;
  FUN_0006778c(&ctx.bufB, 0);
  FUN_0006778c(&ctx.bufA, 0);
  FUN_000658cc(&ctx, 0);
}
