struct Entry { unsigned char data[128]; };
extern Entry table_0834b00[];
Entry* findFree_08827784(){
    for(int i = 0; i < 45; ++i)
        if(!table_0834b00[i].data[125]) return &table_0834b00[i];
    return 0;
}
