/* HSTMATCH module=hstp_trans_main.prx start=0x000656e4 end=0x00065884 symbol=FUN_000656e4 lang=c++ */
/* Reconstruction by an AI agent (lane p6, Claude Sonnet 5.6) from the disassembly, starting from the drafts of lane agy1224s5 (Claude Opus 5.6) and lane p4 (Claude Sonnet 5.6); exact match verified; names and types await human review. MATCH-PENDING matching idiom: the text value is allocated through an inline tagged operator new with no matching operator delete, so the compiler adds no cleanup for a throwing constructor. */
/* Turns a text into a value object. A text made only of digits, '.' and '-' is a number; the scan stops at
   the first '.', which makes it a real number. Any other text, and the empty one, stays a text value. */
#include <stddef.h>

extern "C" {
size_t strlen(const char *);
char *strcpy(char *, const char *);
double atof(const char *);
int atoi(const char *);
}

enum HeapId { HEAP_DEFAULT };
inline void *operator new(size_t size, HeapId) { return ::operator new(size); }

struct Value {
    virtual ~Value();
};

struct TextValue : public Value {
    char *text;
    TextValue(const char *source) : text(0)
    {
        if (source != 0) {
            text = new char[strlen(source) + 1];
            strcpy(text, source);
        }
    }
    virtual ~TextValue();
};

struct RealValue : public Value {
    float number;
    RealValue(float value) { number = value; }
    virtual ~RealValue();
};

struct IntValue : public Value {
    int number;
    IntValue(int value) { number = value; }
    virtual ~IntValue();
};

extern "C" Value *FUN_000656e4(const char *text)
{
    bool isText = false;
    bool isReal = false;
    const char *p;
    char c;

    for (p = text; *p != 0; p++) {
        c = *p;
        if (!((c >= '0' && c <= '9') || c == '.' || c == '-')) {
            isText = true;
            break;
        }
        if (c == '.') {
            isReal = true;
            break;
        }
    }
    if (isText || strlen(text) == 0) {
        return new (HEAP_DEFAULT) TextValue(text);
    }
    if (isReal) {
        return new RealValue(atof(text));
    }
    return new IntValue(atoi(text));
}
