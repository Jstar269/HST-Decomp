/* HSTMATCH module=hstp_trans_main.prx start=0x000c8330 end=0x000c8538 symbol=FUN_000c8330 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224h2, Gemini 4 Neon, high); exact match verified; names and types await human review. */
extern "C" {
extern unsigned char DAT_003eaaf0;
extern int DAT_0037c4c8[];
extern int DAT_0037c4d8[];
extern int DAT_0037c4e8[];
extern int DAT_003e1e34[];
extern const char DAT_0037c478[];
extern const char DAT_0037c4b8[];
extern const char DAT_0037c500[];
extern const char DAT_0037c520[];
extern const char DAT_0037c538[];
void FUN_000c8188(void);
void FUN_000c7fa4(const char *, ...);
}

#define HST_ASSERT(cond, txt, line) do { if (!(cond)) { FUN_000c7fa4(DAT_0037c478, txt, DAT_0037c4b8, line); for (;;) {} } } while (0)

extern "C" void FUN_000c8330(void)
{
    FUN_000c8188();
    int numPl = DAT_003eaaf0 == 0 ? 2 : 4;
    for (int i = 0; i < numPl; i++) {
        DAT_0037c4d8[i] = -1;
    }
    int index = 0;
    for (int i = 0; i < numPl; i++) {
        int start = index;
        int count = 0;
        for (int j = 0; j < numPl; j++) {
            int team = DAT_0037c4c8[j];
            HST_ASSERT(team >= 0, DAT_0037c500, 170);
            if (team == i) {
                HST_ASSERT(DAT_0037c4d8[j] == -1, DAT_0037c520, 196);
                DAT_0037c4d8[j] = index;
                index++;
                count++;
            }
        }
        if (count > 0) {
            DAT_0037c4e8[i] = start;
            DAT_003e1e34[i] = count;
        } else {
            DAT_0037c4e8[i] = -1;
            DAT_003e1e34[i] = 0;
        }
    }
    HST_ASSERT(index == numPl, DAT_0037c538, 213);
}
