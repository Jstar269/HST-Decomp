/* HSTMATCH module=EBOOT.BIN start=0x0025950c end=0x002595e8 symbol=FUN_0025950c lang=c99 */
/* Reconstruction by an AI agent, corrected by an AI agent (Claude Code, claude-opus-5-6): the name test is an inline that counts a missing name as different; names are strings; exact match verified; names and types await human review. MATCH-PENDING matching idiom: the helper Missing() with its `? 0 : 1` is there only for the form of the two null tests; `a == 0 ||` and `!a ||` are 9 words shorter. */
typedef struct NameView {
    char pad00[0xf8];
    const char *name;       /* 0xf8 */
    char padfc[0x138 - 0xfc];
    int id;                 /* 0x138 */
} NameView;
extern int FUN_00014934(const char *, const char *);  /* strcmp */
extern void FUN_0010d4a8(NameView *);

static inline int Missing(const char *s) { return s ? 0 : 1; }

/* A missing name counts as different. */
static inline int NamesDiffer(const char *a, const char *b)
{
    return Missing(a) || Missing(b) || FUN_00014934(a, b) != 0;
}

/* Stores a new name and id; the change helper runs when forced, when the name differs or when the id differs. */
void FUN_0025950c(NameView *self, const char *name, int id, int force)
{
    int notify = 1;
    int changed = 1;
    if (!force && !NamesDiffer(self->name, name)) changed = 0;
    if (!changed && self->id == id) notify = 0;
    self->name = name;
    self->id = id;
    if (notify)
        FUN_0010d4a8(self);
}
