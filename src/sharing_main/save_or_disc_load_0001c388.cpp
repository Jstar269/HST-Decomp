/* HSTMATCH module=hstp_trans_main.prx start=0x0001c388 end=0x0001c5f4 symbol=FUN_0001c388 lang=c++ */
/* Reconstruction by an AI agent: port of save_or_disc_load_0001c858.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/loader_obj.h"

struct StatBlock {
    int w[10];
};

inline void *operator new[](unsigned, void *p) { return p; }
extern StatBlock DAT_003b8ecc;
extern int DAT_003b8ef4;
extern int DAT_003b8ef8;
extern int DAT_00374f74;
extern int DAT_003b3e84;
extern int DAT_003b3e88;
extern char DAT_003b3e6c[];
extern char DAT_00375128[];
extern char DAT_0037515c[];
extern char DAT_00375178[];
extern "C" void FUN_0001298c(StatBlock *);
extern "C" void FUN_0004f5f0(int *, int *);
extern "C" void FUN_000149a8(char *, const char *);
extern "C" int FUN_001023b4(char *, int);
extern "C" int FUN_00102f44(char *, int, int, int *);
extern "C" void FUN_0001bc2c(char *, int);
extern "C" void FUN_000143b0(char *, char *, char *);
extern "C" u8 FUN_0001bb40(char *, char *, int);

/* Load the game data bundle by lower-cased name: from the memory-stick saved copy when use_save is set (falling back to the disc file), else from the disc; returns the result flag. */
extern "C" u8 FUN_0001c388(LoaderObj *self, const char *src_name)
{
    char name[128];
    char path[128];
    int state;
    StatBlock st;
    FUN_0001298c(&st);
    DAT_003b8ecc.w[0] = st.w[0];
    DAT_003b8ecc.w[1] = st.w[1];
    DAT_003b8ecc.w[2] = st.w[2];
    DAT_003b8ecc.w[3] = st.w[3];
    DAT_003b8ecc.w[4] = st.w[4];
    DAT_003b8ecc.w[5] = st.w[5];
    DAT_003b8ecc.w[6] = st.w[6];
    DAT_003b8ecc.w[7] = st.w[7];
    DAT_003b8ecc.w[8] = st.w[8];
    DAT_003b8ecc.w[9] = st.w[9];
    FUN_0004f5f0(&DAT_003b8ef4, &DAT_003b8ef8);
    new (name) char[128]();
    char *p;
    FUN_000149a8(name, src_name);
    for (p = name; *p; p++) {
        if (*p >= 'A' && *p <= 'Z')
            *p += 32;
    }
    self->use_save = 0;
    if (DAT_00374f74 == 3) {
        if (self->use_save) {
            self->result = 0;
            state = 0;
            if (FUN_001023b4(DAT_00375128, 0) && FUN_00102f44(name, DAT_003b3e84, DAT_003b3e88, &state)) {
                self->result = 1;
                if (state == 1)
                    self->result = 0;
                else
                    FUN_0001bc2c(DAT_003b3e6c, DAT_003b3e84);
            } else {
                self->use_save = 0;
            }
        }
        if (!self->use_save) {
            FUN_000143b0(path, DAT_0037515c, name);
            self->result = FUN_0001bb40(DAT_003b3e6c, path, 0);
        }
    } else {
        self->result = 0;
        if (FUN_001023b4(DAT_00375178, 1) && FUN_00102f44(name, DAT_003b3e84, DAT_003b3e88, 0)) {
            self->result = 1;
            FUN_0001bc2c(DAT_003b3e6c, DAT_003b3e84);
        }
    }
    self->loaded = 1;
    return self->result;
}
