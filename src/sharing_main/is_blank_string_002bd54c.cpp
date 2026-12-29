/* HSTMATCH module=hstp_trans_main.prx start=0x002bd54c end=0x002bd594 symbol=FUN_002bd54c lang=c++ */
/* Clone of src/eboot/is_blank_string_002add24.cpp with the addresses of this module; corrected by an AI agent (Claude Code, claude-opus-5-6): a plain loop over the 16-bit units; exact match verified; names and types await human review. */
/* True when every code unit of the zero-terminated 16-bit string is 0x20 or 0x3000 (empty string included). */
extern "C" bool FUN_002bd54c(const unsigned short *s)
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
