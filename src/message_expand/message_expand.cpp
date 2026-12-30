#include "message_expand.hpp"
extern "C" void expandMessage(Half* buffer,const Half* param){
    if(!buffer||!param)return;
    // The native copy uses the sum of input lengths, including the marker.
    Half output[256];
    Half n=0,count=0;
    const Half* p=buffer;
    while(*p){++p;++n;}
    p=param;
    while(*p){++p;++count;}
    n+=count;
    Half j=0,i=0;
    Half k;
    while(i<n){
        if(buffer[j]=='~' && buffer[j+1]=='a' && buffer[j+2]=='~'){
            j+=3;
            k=0;
            while(k<count)output[i++]=param[k++];
        } else output[i++]=buffer[j++];
    }
    output[i]=0;
    for(i=0;i<n;++i)buffer[i]=output[i];
    for(;i<256;++i)buffer[i]=0;
}

extern "C" int controllerKey(const Half* token,Half* output){
    int k;
    Half key[256];
    int n=2;
    fillBytes(key,0,sizeof(key));
    key[0]='C';
    switch(controllerForPlayer(0)->mode){
    case 0:key[1]='0';break;
    case 1:key[1]='1';break;
    case 2:key[1]='2';break;
    case 3:key[1]='3';break;
    case 4:key[1]='4';break;
    case 5:key[1]='5';break;
    case 6:key[1]='6';break;
    case 7:key[1]='7';break;
    case 8:key[1]='8';break;
    case 9:key[1]='9';break;
    default:break;
    }
    while(*token!='~')++token;
    ++token;
    k=1;
    while(*token!='~'){key[n++]=*token;token++;++k;}
    const Half* str=resolveLabel(labels(),narrowControllerLabel(key));
    while(*str){*output=*str;++output;++str;*output=0;}
    return k;
}

extern "C" void insertNumbers(const Half* format,int a,int b,int c,int d,int e,int f,Half* output){
    const Half* p;
    if(!format){*output=0;return;}
    char number[10];
    Half wide[10];
    Byte slot=0;
    formatPath(number,decimalFormat,a);
    U size=stringBytes(number);
    widenLabel(number,wide);
    U n=0;
    p=format;
    while(*p){++n;++p;}
    U i=0,j=0;
    while(i<n){
        if(format[i]=='~'&&format[i+1]=='1'&&format[i+2]=='~'){
            // The first native slot switch leaves the prepared string unchanged.
            switch(slot){
            case 0:break;
            case 1:break;
            case 2:break;
            case 3:break;
            case 4:break;
            case 5:break;
            default:break;
            }
            i+=3;
            U k=0;
            while(k<size)output[j++]=wide[k++];
            ++slot;
            switch(slot){
            case 1:formatPath(number,decimalFormat,b);break;
            case 2:formatPath(number,decimalFormat,c);break;
            case 3:formatPath(number,decimalFormat,d);break;
            case 4:formatPath(number,decimalFormat,e);break;
            case 5:formatPath(number,decimalFormat,f);break;
            case 6:break;
            default:break;
            }
            size=stringBytes(number);
            widenLabel(number,wide);
        }else output[j++]=format[i++];
    }
    output[j]=0;
}
