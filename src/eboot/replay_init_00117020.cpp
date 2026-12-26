/* HSTMATCH module=EBOOT.BIN start=0x00117020 end=0x00117128 symbol=FUN_00117020 lang=c++ helpers=FUN_00116f98@0x00116f98-0x00116fc4 */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s25, Gemini 4 Neon, medium); exact match verified; names and types await human review. */
struct ReplayInitObj {
    char pad00[0x44];
    int unk44;
    int unk48;
    unsigned char unk4c;
    char pad4d[3];
    int unk50;
    unsigned char unk54;
    char pad55[3];
    int unk58;
    int unk5c;
    int unk60;
    int unk64;
    int unk68;
    int unk6c;
    int unk70;
    char pad74[0x470 - 0x74];
    char *player_buf[4][9]; /* 0x470 */
    char *common_buf[9];    /* 0x500 */
};

extern "C" {
extern char DAT_002d93e4[];
char *FUN_0001cbfc(void);
int FUN_0001cc54(void);
static void FUN_00116f98(...) {}
}

extern "C" void FUN_00117020(ReplayInitObj *self)
{
    self->unk4c = 0;
    self->unk50 = 0;
    self->unk54 = 0;
    self->unk58 = 0;
    self->unk44 = 0;
    self->unk48 = 0;
    self->unk5c = 0;
    self->unk60 = 0;
    self->unk64 = 0;
    self->unk68 = 0;
    self->unk6c = 0;
    self->unk70 = 0;
    char *end = FUN_0001cbfc() + FUN_0001cc54();
    char *hi = end - 0x7e900;
    char *lo = hi - 0xfd20;
    FUN_00116f98(DAT_002d93e4, (unsigned int)(end - lo) >> 10);
    for (int i = 0; i < 9; i++) {
        self->common_buf[i] = lo;
        lo += 0x1c20;
    }
    for (int j = 0; j < 4; j++) {
        for (int i = 0; i < 9; i++) {
            self->player_buf[j][i] = hi;
            hi += 0x3840;
        }
    }
}
