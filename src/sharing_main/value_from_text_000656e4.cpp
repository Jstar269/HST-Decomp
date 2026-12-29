/* HSTMATCH module=hstp_trans_main.prx start=0x000656e4 end=0x00065884 symbol=FUN_000656e4 lang=c++ */
/* Reconstruction by an AI agent (port of src/eboot/value_from_text_00064820.cpp, addresses substituted), corrected by an AI agent (Claude Code, claude-opus-5-6): the text value comes from the ordinary operator new, without exceptions; exact match verified; names and types await human review. */
/* Turns a text into a value object. A text made only of digits, '.' and '-' is a number; the scan stops at
   the first '.', which makes it a real number. Any other text, and the empty one, stays a text value. */
#include <stddef.h>

/* The function has no clean-up of the memory for a constructor that throws. */
#pragma exceptions off

extern "C" {
size_t strlen(const char *);
char *strcpy(char *, const char *);
double atof(const char *);
int atoi(const char *);
}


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
        return new TextValue(text);
    }
    if (isReal) {
        return new RealValue(atof(text));
    }
    return new IntValue(atoi(text));
}
