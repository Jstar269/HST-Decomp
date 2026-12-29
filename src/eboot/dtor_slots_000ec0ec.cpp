/* HSTMATCH module=EBOOT.BIN start=0x000ec0ec end=0x000ec204 symbol=__dt__12FootprintMgrFv lang=c++ */
/* Reconstruction by an AI agent from the disassembly (starting from a near-miss draft of lane km2); corrected by an AI agent (Claude Code, claude-opus-5-6): the destructor of FootprintMgr as C++; the members and the base class destroy themselves; exact match verified; names and types await human review. */
#pragma opt_strength_reduction off
#include "hst/footprint_mgr.h"

extern "C" {
extern const char DAT_00307728[];   /* virtual functions of the class */
void FUN_000ec664(FootprintMgr *);  /* deletes the sprites */
}

/* Deletes the sprites and the vertices of the prints, then empties the records. */
FootprintMgr::~FootprintMgr()
{
    vtable = DAT_00307728;
    FUN_000ec664(this);
    for (int i = 0; i < FOOT_PRINTS; i++) {
        if (prints[i].batch != 0) {
            delete prints[i].batch;
            prints[i].batch = 0;
        }
    }
    records.clear();
}
