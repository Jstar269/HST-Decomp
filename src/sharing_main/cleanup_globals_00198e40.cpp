/* HSTMATCH module=hstp_trans_main.prx start=0x00198e40 end=0x00198ee4 symbol=FUN_00198e40 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): loop over the two tables, released through small helpers; exact match verified; names and types await human review. */
/* Releases the data and the pre-render object of each character. */
extern "C" void FUN_000104e0(void *);

struct PreRender {
    virtual ~PreRender();
};

enum { CHARACTERS = 15 };

extern "C" {
extern char *DAT_003ea870[];
extern PreRender *DAT_003ea8ac[];
}

inline void FileFree(char *&data)
{
    if (data != 0) {
        FUN_000104e0(data);
        data = 0;
    }
}

template <class T> inline void SafeDelete(T *&p)
{
    if (p != 0) {
        delete p;
        p = 0;
    }
}

extern "C" void FUN_00198e40(void)
{
    for (int i = 0; i < CHARACTERS; i++) {
        if (DAT_003ea870[i] != 0)
            FileFree(DAT_003ea870[i]);
        if (DAT_003ea8ac[i] != 0)
            SafeDelete(DAT_003ea8ac[i]);
    }
}
