typedef unsigned U;
struct S { U head; U* arr; U pad[5]; signed char idx; unsigned char gap; unsigned char flag; };
U fetch_0882e950(S* self){
    if(self->flag) return self->head;
    return self->arr[self->idx];
}
