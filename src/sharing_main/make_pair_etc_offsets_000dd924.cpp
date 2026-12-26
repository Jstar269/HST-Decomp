/* HSTMATCH module=hstp_trans_main.prx start=0x000dd924 end=0x000dd96c symbol=FUN_000dd924 lang=c++ */
/* Clone of src/eboot/make_pair_etc_offsets_000d99b8.cpp: addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224p2, Gemini 4 Neon, medium); exact match verified; names and types await human review. */
struct EtcOffset_000dd924 { short x, y, z; };
struct InTag_000dd924 {};
struct FwdTag_000dd924 : InTag_000dd924 {};
class OffsetVec_000dd924;
extern "C" void FUN_000ddc8c(OffsetVec_000dd924 *, EtcOffset_000dd924 *, EtcOffset_000dd924 *, FwdTag_000dd924);

class OffsetVec_000dd924 {
public:
    EtcOffset_000dd924 *data;
    unsigned size;
    unsigned capacity;
    OffsetVec_000dd924() : data(0), size(0), capacity(0) {}
    OffsetVec_000dd924(const OffsetVec_000dd924 &o) : data(0), size(0), capacity(0)
    {
        FUN_000ddc8c(this, o.data, o.data + o.size, FwdTag_000dd924());
    }
};

struct EtcPair_000dd924 {
    short first;
    OffsetVec_000dd924 second;
    EtcPair_000dd924(short f, const OffsetVec_000dd924 &s) : first(f), second(s) {}
};

extern "C" EtcPair_000dd924 FUN_000dd924(short first, OffsetVec_000dd924 second)
{
    return EtcPair_000dd924(first, second);
}
