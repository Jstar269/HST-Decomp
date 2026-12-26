/* HSTMATCH module=hstp_trans_main.prx start=0x00000c7c end=0x00000e9c symbol=FUN_00000c7c lang=c99 */
/* Clone of src/eboot/type_match_00000c7c.c: addresses substituted; exact match verified; MATCH-PENDING matching idiom: the second walk uses its own copy of the thrown type's pointer; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s5, Claude Opus 5.6; started from the near-miss wip of lane om1); exact match verified; names and types await human review. MATCH-PENDING matching idiom: the second walk uses its own copy of the thrown type's pointer */
/* Tells whether a thrown type may be caught as the given type, both as mangled names: void pointers, the list of
   base classes (with the distance to the base, stored in *offset) and pointers whose target gains const or
   volatile. */
int FUN_00000c7c(const char *thrown, const char *caught, int *offset)
{
    const char *p;
    const char *type = thrown;

    *offset = 0;
    p = caught;
    if (p == 0)
        return 1;
    if (*p == 'P') {
        p++;
        if (*p == 'C')
            p++;
        if (*p == 'V')
            p++;
        if (*p == 'v') {
            if (*thrown == 'P' || *thrown == '*')
                return 1;
        }
        p = caught;
    }
    switch (*thrown) {
    case '*':
    case '!':
        if (*thrown++ != *p++)
            return 0;
        for (;;) {
            if (*thrown == *p++) {
                if (*thrown++ == '!') {
                    int distance = 0;
                    char c;
                    for (; (c = *thrown) != '!'; thrown++)
                        distance = distance * 10 + c - '0';
                    *offset = distance;
                    return 1;
                }
            } else {
                while (*thrown++ != '!')
                    ;
                while (*thrown++ != '!')
                    ;
                if (*thrown == 0)
                    return 0;
                p = caught + 1;
            }
        }
    }
    while ((*type == 'P' || *type == 'R') && *type == *p) {
        type++;
        p++;
        if (*p == 'C') {
            if (*type == 'C')
                type++;
            p++;
        }
        if (*type == 'C')
            return 0;
        if (*p == 'V') {
            if (*type == 'V')
                type++;
            p++;
        }
        if (*type == 'V')
            return 0;
    }
    for (; *type == *p; type++, p++) {
        if (*type == 0)
            return 1;
    }
    return 0;
}
