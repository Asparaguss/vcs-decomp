#include "font.hpp"
namespace clean_font {
extern "C" {
extern Byte alternateRed;
Byte* member_0897412c(Byte*);
void setTokenColor(Byte*,const Color*);

void useTokenColor(Byte* font,unsigned token){
    switch(token-'Y'){
    case 'w'-'Y':{
        Color c(255,255,255,member_0897412c(font)[3]);
        setTokenColor(font,&c);
        break;
    }
    case 'h'-'Y':{
        Color c(30,255,255,member_0897412c(font)[3]);
        setTokenColor(font,&c);
        break;
    }
    case 'r'-'Y':{
        if(alternateRed){
            Color c(237,130,180,member_0897412c(font)[3]);
            setTokenColor(font,&c);
        }else{
            Color c(174,0,0,member_0897412c(font)[3]);
            setTokenColor(font,&c);
        }
        break;
    }
    case 'g'-'Y':{
        Color c(75,151,75,member_0897412c(font)[3]);
        setTokenColor(font,&c);
        break;
    }
    case 'b'-'Y':{
        Color c(77,155,210,member_0897412c(font)[3]);
        setTokenColor(font,&c);
        break;
    }
    case 'Y'-'Y':
    case 'y'-'Y':{
        Color c(237,130,180,member_0897412c(font)[3]);
        setTokenColor(font,&c);
        break;
    }
    case 'p'-'Y':{
        Color c(151,82,197,member_0897412c(font)[3]);
        setTokenColor(font,&c);
        break;
    }
    case 'l'-'Y':{
        Color c(0,0,0,member_0897412c(font)[3]);
        setTokenColor(font,&c);
        break;
    }
    case 't'-'Y':{
        Color c(30,255,255,member_0897412c(font)[3]);
        setTokenColor(font,&c);
        break;
    }
    default:break;
    }
}
}
}
