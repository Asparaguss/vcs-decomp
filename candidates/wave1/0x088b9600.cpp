extern "C" unsigned f_88b9600(unsigned x){
    unsigned e=0;
    while(x>=8){x=(x+1)>>1;++e;}
    return (e<<3)|x;
}
