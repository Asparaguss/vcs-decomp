typedef unsigned int U;
typedef unsigned char B;

struct Node_08818b84 {
    Node_08818b84* next;
    U key;
};
struct Bucket_08818b84 {
    Node_08818b84* head;
    U count;
    B rest[20];
};
struct Lists_08818b84 {
    B prefix[0x104];
    Bucket_08818b84 headers[5];
};

extern "C" U leaf_08818b84(U p0, U p1, U p2, B* p3, B* p4)
{
    Lists_08818b84* lists = (Lists_08818b84*)p0;
    *(Node_08818b84**)p3 = 0;
    Node_08818b84* node = lists->headers[p1].head;
    *(Node_08818b84**)p4 = node;
    while (node != 0) {
        if (node->key == p2)
            return 1;
        *(Node_08818b84**)p3 = node;
        node = node->next;
        *(Node_08818b84**)p4 = node;
    }
    return 0;
}
