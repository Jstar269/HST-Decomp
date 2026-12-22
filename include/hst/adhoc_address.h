/* Six-byte ad-hoc peer address. */
#ifndef HST_ADHOC_ADDRESS_H
#define HST_ADHOC_ADDRESS_H

struct AdhocAddress {
    char value[6];
    AdhocAddress() {}
};

#endif
