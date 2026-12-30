typedef unsigned char Byte;
typedef unsigned int Word;
struct NodeView { Byte pad0[12]; void* link; };
struct Node { Byte pad0[18]; signed char flag; int kind; NodeView* view; Byte pad1[20]; int f30; Byte pad2[4]; int f38; Byte pad3[4]; int f40; };
struct Record { Byte pad0[0x50]; Node* sub; Byte pad1[2]; short index; Byte pad2[0x2bc-0x58]; Byte area700[76]; int f308; Byte pad3[12]; Byte area318[68]; int f35c; Byte pad4[1276-0x360]; Byte area4fc[996]; signed char f8e0; signed char f8e1; };
extern "C" {
extern int node_count_08b1de8;
extern Node** node_table_08b1b1b8;
extern Byte* marker_08b6b3e0;
int initQueue_02cba70(Record*); void detach_069308(Node*); void attach_068ff8(Node*,void*);
void setSlot_0102484(Record*,int); void reset_01097c0(Record*); void layout_01049b8(Record*,Node*,int,int);
int check_01058ec(Record*); void bind_0ff84c(Node*,Node*); int install_0ff4e8(Node*,void*); void finish_02cc6ac(Record*);
void place_08906344(Record* record) {
    initQueue_02cba70(record);
    detach_069308(record->sub);
    attach_068ff8(record->sub, record->area700);
    short idx = record->index;
    short i1 = idx;
    short i2 = idx;
    short i3 = idx;
    int count = node_count_08b1de8;
    Node* entry = 0;
    Byte* marker = marker_08b6b3e0;
    bool valid = i1 < count;
    Node* volatile * table = node_table_08b1b1b8;
    if (valid) entry = table[i1];
    if (table[i2]->kind != (int)(marker+80)) {
        Node* node = 0;
        if (i3 < count) node = table[i3];
        signed char flag = 0;
        node->kind = (int)(marker+80);
        node->flag = flag;
    }

    record->f308 = entry->f30;
    setSlot_0102484(record, entry->f38);
    reset_01097c0(record);
    layout_01049b8(record, record->sub, record->f308, 6);
    if (check_01058ec(record) == 0) record->f35c |= 2;
    record->sub->view->link = record->area318;
    if (entry->f40 == 0) bind_0ff84c(entry, record->sub);
    record->f8e0 = install_0ff4e8(entry, record->area4fc);
    record->f8e1 = -1;
    finish_02cc6ac(record);
}
}
