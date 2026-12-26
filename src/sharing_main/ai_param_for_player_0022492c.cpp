/* HSTMATCH module=hstp_trans_main.prx start=0x0022492c end=0x00224a48 symbol=FUN_0022492c lang=c++ */
/* Reconstruction by an AI agent from src/eboot/compute_node_address_00215a58.c and the disassembly (lane agy1224p5, Gemini 4 Neon, medium); exact match verified; names and types await human review. */
/* Gives the parameters of the computer player for its play style and rank. */

struct AIParam {
    char pad000[0x230];
};

struct AIParamVec {
    AIParam *data;
    unsigned int size_;
    unsigned int size() const { return size_; }
};

struct AIParameterBase {
    char pad00[0x14];
    AIParamVec m_Param;
    char pad1c[0x20 - 0x1c];

    AIParam *GetParam(int index);
};

struct CharaInfo {
    char pad00[0x14];
    signed char playStyle;
};

extern "C" {
extern AIParameterBase *DAT_003f39d8;
extern const char DAT_003978bc[];
extern const char DAT_003978fc[];
extern const char DAT_00397da8[];
extern const char DAT_00397dc8[];
extern const char DAT_002d9dd4[];
extern const char DAT_002d9dac[];
extern const char DAT_002d9d9c[];
void FUN_002164c4(const char *, ...);
CharaInfo *FUN_000b6e80(void *self);
int FUN_0021a14c(void *self);
}

#define HST_ASSERT_CPP(cond, text, line) do { if (!(cond)) { FUN_002164c4(DAT_003978bc, text, DAT_003978fc, line); for (;;) {} } } while (0)
#define HST_ASSERT_H(cond, text, line) do { if (!(cond)) { FUN_002164c4(DAT_002d9dd4, text, DAT_002d9d9c, line); for (;;) {} } } while (0)

inline AIParam *AIParameterBase::GetParam(int index)
{
    HST_ASSERT_H(0 <= index && index < m_Param.size(), DAT_002d9dac, 235);
    return &m_Param.data[index];
}

extern "C" AIParam *FUN_0022492c(void *self)
{
    int style = FUN_000b6e80(self)->playStyle;
    HST_ASSERT_CPP(0 <= style - 1 && style - 1 < 3, DAT_00397da8, 5792);
    int rank = FUN_0021a14c(self);
    HST_ASSERT_CPP(0 <= rank && rank < DAT_003f39d8[style - 1].m_Param.size(), DAT_00397dc8, 5797);
    return DAT_003f39d8[style - 1].GetParam(rank);
}
