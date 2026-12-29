/* HSTMATCH module=hstp_trans_main.prx start=0x002449c4 end=0x002457b8 symbol=FUN_002449c4 lang=c++ */
/* Clone of src/eboot/ai_param_load_00234898.cpp with the addresses of this module; corrected by an AI agent (Claude Code, claude-opus-5-6): the vector is emptied by its clear(); typed vtable of the CSV reader; exact match verified; names and types await human review. */
struct Tag {};
struct Alloc {};

extern "C" {
extern char DAT_003b0388[];
extern char DAT_0039d364[];
extern char DAT_0039d368[];
extern char DAT_0039d36c[];
extern char DAT_0039d37c[];
extern char DAT_0039d390[];
extern char DAT_0039d3a0[];
extern char DAT_0039d3b0[];
extern char DAT_0039d3c0[];
extern char DAT_0039d3cc[];
extern char DAT_0039d3d4[];
extern char DAT_0039d3e0[];
extern char DAT_0039d3f0[];
extern char DAT_0039d3fc[];
extern char DAT_0039d40c[];
extern char DAT_0039d418[];
extern char DAT_0039d424[];
extern char DAT_0039d434[];
extern char DAT_0039d444[];
extern char DAT_0039d450[];
extern char DAT_0039d45c[];
extern char DAT_0039d46c[];
extern char DAT_0039d478[];
extern char DAT_0039d488[];
extern char DAT_0039d49c[];
extern char DAT_0039d4b8[];
extern char DAT_0039d4cc[];
extern char DAT_0039d4e8[];
extern char DAT_0039d4f4[];
extern char DAT_0039d508[];
extern char DAT_0039d520[];
extern char DAT_0039d538[];
extern char DAT_0039d54c[];
extern char DAT_0039d55c[];
extern char DAT_0039d570[];
extern char DAT_0039d584[];
extern char DAT_0039d594[];
extern char DAT_0039d5a0[];
extern char DAT_0039d5b0[];
extern char DAT_0039d5c0[];
extern char DAT_0039d5d4[];
extern char DAT_0039d5e8[];
extern char DAT_0039d5fc[];
extern char DAT_0039d610[];
extern char DAT_0039d61c[];
extern char DAT_0039d628[];
extern char DAT_0039d634[];
extern char DAT_0039d640[];
extern char DAT_0039d64c[];
extern char DAT_0039d658[];
extern char DAT_0039d664[];
extern char DAT_0039d670[];
extern char DAT_0039d680[];
extern char DAT_0039d690[];
extern char DAT_0039d6a0[];
extern char DAT_0039d6ac[];
extern char DAT_0039d6b8[];
extern char DAT_0039d6c4[];
extern char DAT_0039d6d0[];
extern char DAT_0039d6e0[];
extern char DAT_0039d6ec[];
extern char DAT_0039d6fc[];
extern char DAT_0039d710[];
extern char DAT_0039d724[];
extern char DAT_0039d738[];
extern char DAT_0039d74c[];
extern char DAT_0039d760[];
extern char DAT_0039d778[];
extern char DAT_0039d784[];
extern char DAT_0039d798[];
extern char DAT_0039d7a4[];
extern char DAT_0039d7b0[];
extern char DAT_0039d7c8[];
extern char DAT_0039d7e4[];
extern char DAT_0039d7fc[];
extern char DAT_0039d814[];
extern char DAT_0039d82c[];
extern char DAT_0039d840[];
extern char DAT_0039d85c[];
extern char DAT_0039d874[];
extern char DAT_0039d890[];
extern char DAT_0039d8ac[];
extern char DAT_0039d8c0[];
extern char DAT_0039d8cc[];
extern char DAT_0039d8dc[];
extern char DAT_0039d8f0[];
extern char DAT_0039d904[];
extern char DAT_0039d918[];
extern char DAT_0039d930[];
extern char DAT_0039d944[];
extern char DAT_0039d958[];
extern char DAT_0039d96c[];
extern char DAT_0039d980[];
extern char DAT_0039d990[];
extern char DAT_0039d9a4[];
extern char DAT_0039d9bc[];
extern char DAT_0039d9d0[];
extern char DAT_0039d9e0[];
extern char DAT_0039d9f4[];
extern char DAT_0039da04[];
extern char DAT_0039da14[];
extern char DAT_0039da24[];
extern char DAT_0039da34[];
extern char DAT_0039da40[];
extern char DAT_0039da50[];
extern char DAT_0039da5c[];
extern char DAT_0039da6c[];
extern const char *DAT_0039d258[3][2];
extern const char *DAT_0039d294[6];
extern const char *DAT_0039d2bc[2];
extern const char *DAT_0039d334[12];
extern char DAT_002da4a4[];
void FUN_00065884(void *);
void FUN_000658cc(void *, int);
void FUN_0008d97c(void *);
void FUN_0006778c(void *, int);
int FUN_00066260(void *, const char *, int, int, char *);
int FUN_00065fa4(void *);
float FUN_0006682c(void *, int, const char *);
int FUN_00066700(void *, int, const char *);
int FUN_00066400(void *, const char *);
const char *FUN_000661a8(void *, int, int);
int FUN_00066038(void *, int, int);
const char *FUN_00066958(void *, int, const char *);
void FUN_000143b0(char *, const char *, ...);
int FUN_00014a40(const char *);
char *FUN_000149a8(char *, const char *);
int FUN_0000fe64(int);
int FUN_0000d644(const char *);
char *FUN_00015ea0(char *, const char *);
char *FUN_00014d64(const char *, const char *);
}

struct ShortVec {
    short *data;
    unsigned size;
    unsigned cap;
    void push_back(const short &x);
};

extern "C" void FUN_0024696c(ShortVec *, const short *, Tag);

inline void ShortVec::push_back(const short &x)
{
    if (size < cap) {
        ++size;
        data[size - 1] = x;
    } else {
        FUN_0024696c(this, &x, Tag());
    }
}

/* Array lengths of the AI parameter record. */
enum {
    AI_MOVE_TIME_KINDS = 6,   /* rows of the move-time group */
    AI_VARIATIONS = 3,        /* shot variation lists */
    AI_VARIATION_PARTS = 2,   /* short lists per variation */
    AI_PATTERN_LEN = 15,      /* pattern bytes */
    AI_SERVE_SIDES = 2,
    AI_SERVE_TYPES = 12
};

struct ShotVariation {
    ShortVec v[AI_VARIATION_PARTS];
    ShotVariation();
    ~ShotVariation();
};

struct MoveTime {
    float curve;
    short fast;
    short late;
};

struct AiParam {
    int id;
    char name[16];
    float moveForecast;
    float moveForecastSkill;
    MoveTime moveTime[AI_MOVE_TIME_KINDS];
    short moveGood;
    short moveBad;
    float moveSmash;
    int moveForeAdjust;
    float moveError;
    float moveErrorSmash;
    short moveAdvance;
    short moveKeep;
    short moveServiceline;
    short moveBaseline;
    short moveShort;
    short moveFore;
    short moveGoodHeight;
    short moveHigh;
    short moveStrongshot;
    float moveCertainshotId1;
    float moveCertainshotFrequency1;
    float moveCertainshotId2;
    float moveCertainshotFrequency2;
    float moveOutshot;
    int moveOutshotReaction;
    float moveSidespinForecast;
    float moveSidespinReaction;
    int movePursuePattern;
    float shotSituation;
    float shotAimTimingMin;
    float shotAimTimingMax;
    float shotAccuracy;
    short shotWidth;
    short shotWidthNet;
    short shotTimingError;
    short shotTimingErrorNet;
    float shotSwingmissMin;
    float shotSwingmissMax;
    float shotSwingmissMaxP;
    signed char shotMissA;
    signed char shotMissB;
    signed char shotMissC;
    signed char shotMissD;
    signed char shotMissE;
    signed char shotMissF;
    signed char shotMissG;
    signed char shotMissH;
    ShotVariation variation[AI_VARIATIONS];
    unsigned char pattern[AI_PATTERN_LEN];
    float returnTiming;
    float returnTimingNet;
    float returnError;
    float returnStop;
    float returnWait;
    float returnFront;
    float returnCenter;
    float returnBest;
    float returnBackward;
    float returnNetdashAll;
    float returnNetdashSlice;
    float returnNetdashSnatch;
    float returnNetdashTime;
    float returnNetdashServe;
    float returnNetdashReceive;
    signed char returnBias;
    signed char returnLimitedshot;
    float serveCare;
    float serve[AI_SERVE_SIDES][AI_SERVE_TYPES];
    float serveReceiveForecast;
    float serveReceiveForecastSkill;
    float serveReceiveTimeCurve;
    float serveReceiveTimeFast;
    float serveReceiveTimeLate;
    float serveReceiveError;
    float serveReceivePositionFirst;
    float serveReceiveAdjustFirst;
    float serveReceivePositionSecond;
    float serveReceiveAdjustSecond;
    signed char serveReceiveDash;
    float doublesJudgmentA;
    float doublesJudgmentB;
    float doublesJudgmentC;
    float doublesMoveTimeCurve;
    float doublesMoveTimeFast;
    float doublesMoveTimeLate;
    float doublesMoveError;
    float doublesTheoryRate;
    float doublesFreeShot;
    float doublesReturnTiming;
    float doublesReturnTimingNet;
    float doublesReturnError;
    float doublesSnatch;
    float doublesFrameshot;
    signed char doublesCircle;
    signed char doublesCross;
    signed char doublesTriangle;
    signed char doublesFront;
    signed char doublesHalf;
    signed char doublesBackward;
    signed char doublesLeft;
    signed char doublesCenter;
    signed char doublesRight;
};

struct AiParamVec;

extern "C" {
void FUN_00246f18(AiParamVec *, unsigned, Tag);
void FUN_00246f9c(AiParamVec *, unsigned);
void FUN_002457b8(AiParamVec *, const AiParam &);
}

struct AiParamVec {
    AiParam *data;
    unsigned size;
    unsigned cap;
    void clear() { shrink(size, Alloc()); }
    void shrink(unsigned n, Alloc) { FUN_00246f18(this, n, Tag()); }
};

/* Short string object (4 words). */
struct Str {
    int w[4];
    Str() { FUN_0008d97c(this); }
    ~Str() { FUN_0006778c(this, 0); }
};

struct Base16 {
    char *vtable;
    int w[3];
    Base16()
    {
        FUN_00065884(this);
        vtable = DAT_003b0388;
    }
    ~Base16() { FUN_000658cc(this, 0); }
};

/* CSV table reader: loads a file, then looks up cells by row and column name. */
struct CsvTable : Base16 {
    Str a;
    Str b;
    ~CsvTable() { vtable = DAT_003b0388; }
};

struct AiParamTable {
    char pad0[0x14];
    AiParamVec params;
};

/* Load the AI parameter table from a CSV file: one AiParam record per data row, columns found by name. */
extern "C" void FUN_002449c4(AiParamTable *self, const char *path)
{
    self->params.clear();
    CsvTable csv;
    if (FUN_00066260(&csv, path, 0, 1, DAT_0039d364)) {
        int row_count = FUN_00065fa4(&csv);
        if (self->params.cap < (unsigned)(row_count - 1)) {
            FUN_00246f9c(&self->params, row_count - 1);
        }
        for (int row = 1; row < row_count; row++) { /* row 0 is the header */
            AiParam param;
            int id_col = FUN_00066400(&csv, DAT_0039d368);
            if (id_col >= 0) {
                const char *text = FUN_000661a8(&csv, row, id_col);
                if (text != 0) {
                    FUN_000149a8(param.name, text);
                    while (!FUN_0000fe64(*text))
                        text++;
                    param.id = FUN_0000d644(text);
                } else {
                    param.id = FUN_00066038(&csv, row, id_col);
                }
            } else {
                param.id = 0;
            }
            /* movement columns */
            param.moveForecast = FUN_0006682c(&csv, row, DAT_0039d36c);
            param.moveForecastSkill = FUN_0006682c(&csv, row, DAT_0039d37c);
            for (unsigned k = 0; k < AI_MOVE_TIME_KINDS; k++) {
                char key[64];
                FUN_000143b0(key, DAT_0039d390, DAT_0039d294[k]);
                param.moveTime[k].curve = FUN_0006682c(&csv, row, key);
                FUN_000143b0(key, DAT_0039d3a0, DAT_0039d294[k]);
                param.moveTime[k].fast = FUN_00066700(&csv, row, key);
                FUN_000143b0(key, DAT_0039d3b0, DAT_0039d294[k]);
                param.moveTime[k].late = FUN_00066700(&csv, row, key);
            }
            param.moveGood = FUN_00066700(&csv, row, DAT_0039d3c0);
            param.moveBad = FUN_00066700(&csv, row, DAT_0039d3cc);
            param.moveSmash = FUN_0006682c(&csv, row, DAT_0039d3d4);
            param.moveForeAdjust = FUN_00066700(&csv, row, DAT_0039d3e0);
            param.moveError = FUN_0006682c(&csv, row, DAT_0039d3f0);
            param.moveErrorSmash = FUN_0006682c(&csv, row, DAT_0039d3fc);
            param.moveAdvance = FUN_00066700(&csv, row, DAT_0039d40c);
            param.moveKeep = FUN_00066700(&csv, row, DAT_0039d418);
            param.moveServiceline = FUN_00066700(&csv, row, DAT_0039d424);
            param.moveBaseline = FUN_00066700(&csv, row, DAT_0039d434);
            param.moveShort = FUN_00066700(&csv, row, DAT_0039d444);
            param.moveFore = FUN_00066700(&csv, row, DAT_0039d450);
            param.moveGoodHeight = FUN_00066700(&csv, row, DAT_0039d45c);
            param.moveHigh = FUN_00066700(&csv, row, DAT_0039d46c);
            param.moveStrongshot = FUN_00066700(&csv, row, DAT_0039d478);
            param.moveCertainshotId1 = FUN_0006682c(&csv, row, DAT_0039d488);
            param.moveCertainshotFrequency1 = FUN_0006682c(&csv, row, DAT_0039d49c);
            param.moveCertainshotId2 = FUN_0006682c(&csv, row, DAT_0039d4b8);
            param.moveCertainshotFrequency2 = FUN_0006682c(&csv, row, DAT_0039d4cc);
            param.moveOutshot = FUN_0006682c(&csv, row, DAT_0039d4e8);
            param.moveOutshotReaction = FUN_00066700(&csv, row, DAT_0039d4f4);
            param.moveSidespinForecast = FUN_0006682c(&csv, row, DAT_0039d508);
            param.moveSidespinReaction = FUN_0006682c(&csv, row, DAT_0039d520);
            param.movePursuePattern = FUN_00066700(&csv, row, DAT_0039d538);
            /* shot columns */
            param.shotSituation = FUN_0006682c(&csv, row, DAT_0039d54c);
            param.shotAimTimingMin = FUN_0006682c(&csv, row, DAT_0039d55c);
            param.shotAimTimingMax = FUN_0006682c(&csv, row, DAT_0039d570);
            param.shotAccuracy = FUN_0006682c(&csv, row, DAT_0039d584);
            param.shotWidth = FUN_00066700(&csv, row, DAT_0039d594);
            param.shotWidthNet = FUN_00066700(&csv, row, DAT_0039d5a0);
            param.shotTimingError = FUN_00066700(&csv, row, DAT_0039d5b0);
            param.shotTimingErrorNet = FUN_00066700(&csv, row, DAT_0039d5c0);
            param.shotSwingmissMin = FUN_0006682c(&csv, row, DAT_0039d5d4);
            param.shotSwingmissMax = FUN_0006682c(&csv, row, DAT_0039d5e8);
            param.shotSwingmissMaxP = FUN_0006682c(&csv, row, DAT_0039d5fc);
            param.shotMissA = FUN_00066700(&csv, row, DAT_0039d610);
            param.shotMissB = FUN_00066700(&csv, row, DAT_0039d61c);
            param.shotMissC = FUN_00066700(&csv, row, DAT_0039d628);
            param.shotMissD = FUN_00066700(&csv, row, DAT_0039d634);
            param.shotMissE = FUN_00066700(&csv, row, DAT_0039d640);
            param.shotMissF = FUN_00066700(&csv, row, DAT_0039d64c);
            param.shotMissG = FUN_00066700(&csv, row, DAT_0039d658);
            param.shotMissH = FUN_00066700(&csv, row, DAT_0039d664);
            /* shot variation lists: comma-separated numbers per cell */
            for (unsigned k = 0; k < AI_VARIATIONS; k++) {
                for (int j = 0; j < AI_VARIATION_PARTS; j++) {
                    const char *cell = FUN_00066958(&csv, row, DAT_0039d258[k][j]);
                    if (cell != 0) {
                        char *buf = new char[FUN_00014a40(cell) + 1];
                        FUN_000149a8(buf, cell);
                        for (char *t = FUN_00015ea0(buf, DAT_002da4a4); t != 0; t = FUN_00015ea0(0, DAT_002da4a4))
                            param.variation[k].v[j].push_back(FUN_0000d644(t));
                        if (buf != 0)
                            delete[] buf;
                    }
                }
            }
            /* pattern columns are numbered from 1 */
            for (unsigned k = 0; k < AI_PATTERN_LEN; k++) {
                char key[64];
                FUN_000143b0(key, DAT_0039d670, k + 1);
                int v = 0;
                int c = FUN_00066400(&csv, key);
                if (c >= 0)
                    v = FUN_00066038(&csv, row, c);
                param.pattern[k] = v;
            }
            /* return columns */
            param.returnTiming = FUN_0006682c(&csv, row, DAT_0039d680);
            param.returnTimingNet = FUN_0006682c(&csv, row, DAT_0039d690);
            param.returnError = FUN_0006682c(&csv, row, DAT_0039d6a0);
            param.returnStop = FUN_0006682c(&csv, row, DAT_0039d6ac);
            param.returnWait = FUN_0006682c(&csv, row, DAT_0039d6b8);
            param.returnFront = FUN_0006682c(&csv, row, DAT_0039d6c4);
            param.returnCenter = FUN_0006682c(&csv, row, DAT_0039d6d0);
            param.returnBest = FUN_0006682c(&csv, row, DAT_0039d6e0);
            param.returnBackward = FUN_0006682c(&csv, row, DAT_0039d6ec);
            param.returnNetdashAll = FUN_0006682c(&csv, row, DAT_0039d6fc);
            param.returnNetdashSlice = FUN_0006682c(&csv, row, DAT_0039d710);
            param.returnNetdashSnatch = FUN_0006682c(&csv, row, DAT_0039d724);
            param.returnNetdashTime = FUN_0006682c(&csv, row, DAT_0039d738);
            param.returnNetdashServe = FUN_0006682c(&csv, row, DAT_0039d74c);
            param.returnNetdashReceive = FUN_0006682c(&csv, row, DAT_0039d760);
            param.returnBias = FUN_00066700(&csv, row, DAT_0039d778);
            param.returnLimitedshot = FUN_00066700(&csv, row, DAT_0039d784);
            /* serve columns */
            param.serveCare = FUN_0006682c(&csv, row, DAT_0039d798);
            for (unsigned k = 0; k < AI_SERVE_SIDES; k++) {
                for (unsigned j = 0; j < AI_SERVE_TYPES; j++) {
                    char key[64];
                    FUN_000143b0(key, DAT_0039d7a4, DAT_0039d2bc[k], DAT_0039d334[j]);
                    param.serve[k][j] = FUN_0006682c(&csv, row, key);
                }
            }
            /* serve-receive columns */
            param.serveReceiveForecast = FUN_0006682c(&csv, row, DAT_0039d7b0);
            param.serveReceiveForecastSkill = FUN_0006682c(&csv, row, DAT_0039d7c8);
            param.serveReceiveTimeCurve = FUN_0006682c(&csv, row, DAT_0039d7e4);
            param.serveReceiveTimeFast = FUN_0006682c(&csv, row, DAT_0039d7fc);
            param.serveReceiveTimeLate = FUN_0006682c(&csv, row, DAT_0039d814);
            param.serveReceiveError = FUN_0006682c(&csv, row, DAT_0039d82c);
            param.serveReceivePositionFirst = FUN_0006682c(&csv, row, DAT_0039d840);
            param.serveReceiveAdjustFirst = FUN_0006682c(&csv, row, DAT_0039d85c);
            param.serveReceivePositionSecond = FUN_0006682c(&csv, row, DAT_0039d874);
            param.serveReceiveAdjustSecond = FUN_0006682c(&csv, row, DAT_0039d890);
            param.serveReceiveDash = FUN_00066700(&csv, row, DAT_0039d8ac);
            /* doubles columns exist only in the doubles tables (by file name) */
            if (FUN_00014d64(path, DAT_0039d8c0) != 0 || FUN_00014d64(path, DAT_0039d8cc) != 0) {
                param.doublesJudgmentA = FUN_0006682c(&csv, row, DAT_0039d8dc);
                param.doublesJudgmentB = FUN_0006682c(&csv, row, DAT_0039d8f0);
                param.doublesJudgmentC = FUN_0006682c(&csv, row, DAT_0039d904);
                param.doublesMoveTimeCurve = FUN_0006682c(&csv, row, DAT_0039d918);
                param.doublesMoveTimeFast = FUN_0006682c(&csv, row, DAT_0039d930);
                param.doublesMoveTimeLate = FUN_0006682c(&csv, row, DAT_0039d944);
                param.doublesMoveError = FUN_0006682c(&csv, row, DAT_0039d958);
                param.doublesTheoryRate = FUN_0006682c(&csv, row, DAT_0039d96c);
                param.doublesFreeShot = FUN_0006682c(&csv, row, DAT_0039d980);
                param.doublesReturnTiming = FUN_0006682c(&csv, row, DAT_0039d990);
                param.doublesReturnTimingNet = FUN_0006682c(&csv, row, DAT_0039d9a4);
                param.doublesReturnError = FUN_0006682c(&csv, row, DAT_0039d9bc);
                param.doublesSnatch = FUN_0006682c(&csv, row, DAT_0039d9d0);
                param.doublesFrameshot = FUN_0006682c(&csv, row, DAT_0039d9e0);
                param.doublesCircle = FUN_00066700(&csv, row, DAT_0039d9f4);
                param.doublesCross = FUN_00066700(&csv, row, DAT_0039da04);
                param.doublesTriangle = FUN_00066700(&csv, row, DAT_0039da14);
                param.doublesFront = FUN_00066700(&csv, row, DAT_0039da24);
                param.doublesHalf = FUN_00066700(&csv, row, DAT_0039da34);
                param.doublesBackward = FUN_00066700(&csv, row, DAT_0039da40);
                param.doublesLeft = FUN_00066700(&csv, row, DAT_0039da50);
                param.doublesCenter = FUN_00066700(&csv, row, DAT_0039da5c);
                param.doublesRight = FUN_00066700(&csv, row, DAT_0039da6c);
            }
            FUN_002457b8(&self->params, param);
        }
    }
}
