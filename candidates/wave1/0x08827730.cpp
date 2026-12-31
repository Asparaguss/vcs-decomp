extern unsigned char table_0834b00[];
extern "C" void call_0242fc(void*);
void updateAll_08827730(){
    int i = 0;
    unsigned char* p = table_0834b00;
    while(i < 45){
        if(p[125]) call_0242fc(p);
        ++i;
        p += 128;
    }
}
