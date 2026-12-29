/* Deleting an object through a pointer that is kept. */
#ifndef HST_SAFE_DELETE_H
#define HST_SAFE_DELETE_H

#ifdef __cplusplus
/* Deletes the object, if there is one, and clears the pointer. */
template <class T> inline void SafeDelete(T *&object)
{
    if (object != 0) {
        delete object;
        object = 0;
    }
}
#endif

/* The same as a macro, for an element whose address is worked out at each use. */
#define SAFE_DELETE(object) \
    if ((object) != 0) {    \
        delete (object);    \
        (object) = 0;       \
    }

/* The same for an array. */
#define SAFE_DELETE_ARRAY(array) \
    if ((array) != 0) {          \
        delete[] (array);        \
        (array) = 0;             \
    }

#endif
