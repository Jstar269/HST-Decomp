/* Reader of the CSV tables in data/common/parameter as the parameter loaders use it: a local object built from the file
   and torn down at the end of the loader. C++ only; names provisional. */
#ifndef HST_PARAM_CSV_H
#define HST_PARAM_CSV_H

/* The sources of hstp_trans_main.prx define HST_SHARING_MAIN: the reader has other addresses there. */
#ifdef HST_SHARING_MAIN
#define ParamCsvInit FUN_00065884
#define ParamCsvRowCount FUN_00065fa4
#define ParamCsvOpen FUN_00066260
#define ParamCsvGetInt FUN_00066700
#define ParamCsvGetFloat FUN_0006682c
#define ParamCsvIndexInit FUN_0008d97c
#define ParamCsvIndexDestroy FUN_0006778c
#define PARAM_CSV_VTABLE DAT_003b0388
#else
#define ParamCsvInit FUN_000649c0
#define ParamCsvRowCount FUN_000650e0
#define ParamCsvOpen FUN_000651b8
#define ParamCsvGetInt FUN_00065554
#define ParamCsvGetFloat FUN_000655f8
#define ParamCsvIndexInit FUN_0008c230
#define ParamCsvIndexDestroy FUN_00066338
#define PARAM_CSV_VTABLE DAT_003070bc
#endif

/* The index nests its tree four classes deep; all of them are inline. */
#pragma inline_depth(8)

struct ParamCsvBase;
struct ParamCsvIndex;
struct ParamCsv;

extern "C" {
void ParamCsvInit(ParamCsvBase *);
void ParamCsvIndexInit(ParamCsvIndex *);
void ParamCsvIndexDestroy(ParamCsvIndex *, int);
int ParamCsvOpen(ParamCsv *, const char *path, int, int, const char *separator);
int ParamCsvRowCount(ParamCsv *);
int ParamCsvGetInt(ParamCsv *, int row, const char *column);
float ParamCsvGetFloat(ParamCsv *, int row, const char *column);
extern const void *const PARAM_CSV_VTABLE[];
}

/* Search tree of the index, as the library nests it. */
struct ParamCsvTree {
    int data[4];
    ParamCsvTree() { ParamCsvIndexInit((ParamCsvIndex *)this); }
    ~ParamCsvTree() { ParamCsvIndexDestroy((ParamCsvIndex *)this, 0); }
};

struct ParamCsvMapBase {
    ParamCsvTree tree;
};

struct ParamCsvMap {
    ParamCsvMapBase base;
};

/* Row or column index of the table. */
struct ParamCsvIndex {
    ParamCsvMap map;
};

struct ParamCsvBase {
    const void *const *vtable;
    int rows[3];
    ParamCsvBase()
    {
        ParamCsvInit(this);
        vtable = PARAM_CSV_VTABLE;
    }
    ~ParamCsvBase();
};

struct ParamCsv : ParamCsvBase {
    ParamCsvIndex rowIndex;
    ParamCsvIndex columnIndex;
    ~ParamCsv() { vtable = PARAM_CSV_VTABLE; }
};

#endif
