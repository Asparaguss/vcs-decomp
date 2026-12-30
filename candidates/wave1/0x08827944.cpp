typedef unsigned U;
extern U array_0834a78[];
extern U g_count_08c1e9c;
void append_08827944(U value){
    U i = g_count_08c1e9c;
    if(i < 31){
        array_0834a78[i] = value;
        g_count_08c1e9c = i + 1;
    }
}
