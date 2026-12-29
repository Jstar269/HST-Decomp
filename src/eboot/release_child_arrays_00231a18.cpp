/* HSTMATCH module=EBOOT.BIN start=0x00231a18 end=0x00231b08 symbol=__dt__13ChallengeMenuFv lang=c++ */
/* Clone of src/sharing_main/release_child_arrays_00241b18.cpp (hstclone.py tag clean-twin-20261227): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the typed members of challenge_menu.h, and plain loops over the widgets; written as the real destructor of the class; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a5) corrected by an AI agent: ordered the typed cursor and count locals to match both virtual cleanup walks; exact match verified; names and types await human review. */
#include "hst/challenge_menu.h"

struct CharWidget { virtual ~CharWidget(); };
struct ExtraWidget { virtual ~ExtraWidget(); };

/* Deletes the character widgets and the extra widgets; the base class removes the rest. */
ChallengeMenu::~ChallengeMenu()
{
    for (int i = 0; i < CHALLENGE_CHARS; i++) {
        if (chars[i] != 0) {
            delete (CharWidget *)chars[i];
            chars[i] = 0;
        }
    }
    for (int i = 0; i < CHALLENGE_EXTRAS; i++) {
        if (extras[i] != 0) {
            delete (ExtraWidget *)extras[i];
            extras[i] = 0;
        }
    }
}
