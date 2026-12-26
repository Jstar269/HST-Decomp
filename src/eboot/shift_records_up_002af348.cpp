/* HSTMATCH module=EBOOT.BIN start=0x002af348 end=0x002af480 symbol=FUN_002af348 lang=c++ */
/* Reconstruction by an AI agent: port of shift_records_down_002af5b0.cpp from the same module, addresses and asserts taken from the disassembly (lane agy1224s25, Gemini 4 Neon, medium); exact match verified; names and types await human review. */
#define RECORD_COUNT 100
struct F2 { float x, y; };
struct Rec {
    char unk00[16];
    F2 pos;
    char unk18[21];
    float unk30;
    int unk34;
    int unk38;
    char unk3c[75];
    int unk88;
    int unk8c;
    int unk90;
    int unk94;
    int unk98;
    int unk9c;
    float unka0;
    float unka4;
    int unka8;
    int unkac;
    Rec() {}
};

extern "C" void FUN_002af348(Rec *base, int count)
{
    Rec *dst = base + RECORD_COUNT;
    Rec *src = dst - count;
    while (base < src) {
        --src;
        --dst;
        *dst = *src;
    }
}
