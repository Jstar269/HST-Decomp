/* HSTMATCH module=EBOOT.BIN start=0x002add24 end=0x002add6c symbol=FUN_002add24 lang=c++ */
/* Reconstruction by an AI agent, corrected by an AI agent (Claude Code, claude-opus-5-6): a plain loop over the 16-bit units; exact match verified; names and types await human review. */
/* True when every code unit of the zero-terminated 16-bit string is 0x20 or 0x3000 (empty string included). */
extern "C" bool FUN_002add24(const unsigned short *s)
{
    bool blank = true;
    for (unsigned short c; (c = *s) != 0; s++) {
        if (c != 0x20 && c != 0x3000) {
            blank = false;
            break;
        }
    }
    return blank;
}
