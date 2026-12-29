/* HSTMATCH module=EBOOT.BIN start=0x0018c660 end=0x0018c704 symbol=FUN_0018c660 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): loop over the two tables, released through small helpers; exact match verified; names and types await human review. */
/* Releases the data and the pre-render object of each character (FUN_0018c4dc loads them). */
extern "C" void FUN_000104e0(void *);

struct PreRender {
    virtual ~PreRender();
};

enum { CHARACTERS = 15 };

extern "C" {
extern char *DAT_00341530[];
extern PreRender *DAT_0034156c[];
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

extern "C" void FUN_0018c660(void)
{
    for (int i = 0; i < CHARACTERS; i++) {
        if (DAT_00341530[i] != 0)
            FileFree(DAT_00341530[i]);
        if (DAT_0034156c[i] != 0)
            SafeDelete(DAT_0034156c[i]);
    }
}
