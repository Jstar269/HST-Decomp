#ifndef HST_STRING_RUNTIME_H
#define HST_STRING_RUNTIME_H

/* Types of the C++ library's string code at 0x2ae8 to 0x4408. The names are descriptions, not the library's own. */

/* An empty class, passed by value to choose an overload. */
struct EmptyTag {
};

/* The first byte of a text that is stored in the string object itself. */
struct ShortText {
    unsigned char is_long : 1;
    unsigned char length : 7;
};

/* The reference count of a shared text; named after its destructor at 0x2c98. */
class C_00002c98 {
public:
    C_00002c98();
    virtual ~C_00002c98();        /* slot 0x08 */
    virtual void vf0c();           /* slot 0x0c */
    virtual void vf10();           /* slot 0x10, called when the last use ends */

    int uses;                      /* 0x4 */
    int weak;                      /* 0x8 */
};

#endif
