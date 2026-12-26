/* HSTMATCH module=EBOOT.BIN start=0x000d99b8 end=0x000d9a00 symbol=FUN_000d99b8 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224p2, Gemini 4 Neon, medium); exact match verified; names and types await human review. */
struct EtcOffset_000d99b8 { short x, y, z; };
struct InTag_000d99b8 {};
struct FwdTag_000d99b8 : InTag_000d99b8 {};
class OffsetVec_000d99b8;
extern "C" void FUN_000d9ccc(OffsetVec_000d99b8 *, EtcOffset_000d99b8 *, EtcOffset_000d99b8 *, FwdTag_000d99b8);

class OffsetVec_000d99b8 {
public:
    EtcOffset_000d99b8 *data;
    unsigned size;
    unsigned capacity;
    OffsetVec_000d99b8() : data(0), size(0), capacity(0) {}
    OffsetVec_000d99b8(const OffsetVec_000d99b8 &o) : data(0), size(0), capacity(0)
    {
        FUN_000d9ccc(this, o.data, o.data + o.size, FwdTag_000d99b8());
    }
};

struct EtcPair_000d99b8 {
    short first;
    OffsetVec_000d99b8 second;
    EtcPair_000d99b8(short f, const OffsetVec_000d99b8 &s) : first(f), second(s) {}
};

extern "C" EtcPair_000d99b8 FUN_000d99b8(short first, OffsetVec_000d99b8 second)
{
    return EtcPair_000d99b8(first, second);
}
