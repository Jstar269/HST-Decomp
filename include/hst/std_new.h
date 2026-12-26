#ifndef HST_STD_NEW_H
#define HST_STD_NEW_H

/* What the two forms of operator new in CodeWarrior's C++ runtime use of namespace std. */
#include <stddef.h>

extern "C" void *FUN_000104b0(size_t size); /* takes a block from the heap, or returns 0 */

namespace std {
    class exception {
    public:
        virtual ~exception() {}
        virtual const char *what() const;
    };
    class bad_alloc : public exception {
    public:
        bad_alloc() {}
        virtual ~bad_alloc();
    };
    struct nothrow_t {};
    typedef void (*new_handler)();
}

#endif
