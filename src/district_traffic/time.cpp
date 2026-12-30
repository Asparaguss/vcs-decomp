#include "../traffic/traffic.hpp"
namespace clean_traffic {
typedef unsigned short Half;
extern "C" {
extern Byte D_08bb3b40;
int testRule(U,U);
const Zone* zoneValuesAt(const ZoneMap*,const Vec*,Byte);

void readZone(const ZoneMap* map,const Vec* pos,Zone* out)
{
    int i;
    const Zone* day=zoneValuesAt(map,pos,1);
    const Zone* night=zoneValuesAt(map,pos,0);
    if(testRule(8,19)){
        out->field[0]=day->field[0];
        for(i=0;i<13;++i)out->field[1+i]=day->field[1+i];
        for(i=0;i<9;++i)out->field[14+i]=day->field[14+i];
        out->field[23]=day->field[23];
        out->field[24]=day->field[24];
        out->field[34]=day->field[34];
        for(i=0;i<9;++i)out->field[25+i]=day->field[25+i];
    }else if(testRule(22,5)){
        out->field[0]=night->field[0];
        for(i=0;i<13;++i)out->field[1+i]=night->field[1+i];
        for(i=0;i<9;++i)out->field[14+i]=night->field[14+i];
        out->field[23]=night->field[23];
        out->field[24]=night->field[24];
        out->field[34]=night->field[34];
        for(i=0;i<9;++i)out->field[25+i]=night->field[25+i];
    }else{
        float dayWeight,nightWeight;
        if(testRule(19,22)){
            dayWeight=Byte(D_08bb3b40-19)/3.0f;
            nightWeight=1.0f-dayWeight;
        }else{
            nightWeight=Byte(D_08bb3b40-5)/3.0f;
            dayWeight=1.0f-nightWeight;
        }
        // The first field blends both records. The remaining partial sums use
        // the night record twice, retaining both products and the truncation.
        out->field[0]=Half(day->field[0]*dayWeight+night->field[0]*nightWeight);
        for(i=0;i<13;++i)out->field[1+i]=Half(night->field[1+i]*dayWeight+night->field[1+i]*nightWeight);
        for(i=0;i<9;++i)out->field[14+i]=Half(night->field[14+i]*dayWeight+night->field[14+i]*nightWeight);
        out->field[23]=Half(night->field[23]*dayWeight+night->field[23]*nightWeight);
        out->field[24]=Half(night->field[24]*dayWeight+night->field[24]*nightWeight);
        out->field[34]=Half(night->field[34]*dayWeight+night->field[34]*nightWeight);
        for(i=0;i<9;++i)out->field[25+i]=Half(night->field[25+i]*dayWeight+night->field[25+i]*nightWeight);
    }
    if(testRule(5,19)){
        out->field[35]=day->field[35];
        return;
    }
    out->field[35]=night->field[35];
}
}
}
