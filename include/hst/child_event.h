#ifndef HST_CHILD_EVENT_H
#define HST_CHILD_EVENT_H

struct ChildEventName {
    char c[6];
};

struct ChildEventTag {
    char c;
};

struct ChildEventRecord {
    virtual ~ChildEventRecord();
    int unk04;
    int unk08;
    ChildEventName name;
    char pad12[2];
    int dataLen;
    void *data;

    ChildEventRecord() {
        data = 0;
    }
};

struct ChildEventVector {
    ChildEventRecord **data;
    unsigned int size;
    unsigned int capacity;

    ChildEventVector() {
        data = 0;
        size = 0;
        capacity = 0;
    }

    ChildEventRecord **append_slot() {
        ++size;
        return &data[size - 1];
    }
};

struct ChildEventContext {
    char pad00[0x34];
    void *mutex;
    char pad38[0x10];
    ChildEventVector *unk48;
    ChildEventVector *unk4c;
};

#endif
