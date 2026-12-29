/* The layers of the library's containers. The innermost class holds the data and its destructor frees them; the outer
   ones only derive from it, each with the destructor that the compiler makes. Every layer tests the address of its base
   again, which is where the repeated null tests of the destructors come from. */
#ifndef HST_CONTAINER_LAYERS_H
#define HST_CONTAINER_LAYERS_H

/* vector: the container over its data */
template <class Data> struct Vector : Data {};

/* list: the container over its implementation and the data */
template <class Data> struct ListImp : Data {};
template <class Data> struct List : ListImp<Data> {};

/* map: the container over the tree, its implementation and the data */
template <class Data> struct TreeImp : Data {};
template <class Data> struct Tree : TreeImp<Data> {};
template <class Data> struct Map : Tree<Data> {};

#endif
