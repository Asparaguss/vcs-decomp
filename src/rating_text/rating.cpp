namespace rating_text {
typedef unsigned char Byte;
struct Text { char* first; char* end; char* limit; };
struct Allocator { Allocator() {} };
struct Player { Byte prefix[176]; int balance; Byte suffix[172]; };
typedef char validLayout[sizeof(Player)==352 && sizeof(Text)==12 && sizeof(Allocator)==1 ? 1 : -1];
extern "C" {
extern Byte currentPlayerIndex;
extern Player playerTable[];
extern int stat_08bb40ac;
int playerRating();
Text* constructRating(Text*,const char*,const Allocator&);
extern const char ratingKey53[8];
extern const char ratingKey54[8];
extern const char ratingKey55[8];
extern const char ratingKey56[8];
extern const char ratingKey57[8];
extern const char ratingKey1[8];
extern const char ratingKey2[8];
extern const char ratingKey3[8];
extern const char ratingKey4[8];
extern const char ratingKey5[8];
extern const char ratingKey6[8];
extern const char ratingKey7[8];
extern const char ratingKey8[8];
extern const char ratingKey9[8];
extern const char ratingKey10[8];
extern const char ratingKey11[8];
extern const char ratingKey12[8];
extern const char ratingKey13[8];
extern const char ratingKey14[8];
extern const char ratingKey15[8];
extern const char ratingKey16[8];
extern const char ratingKey17[8];
extern const char ratingKey18[8];
extern const char ratingKey19[8];
extern const char ratingKey20[8];
extern const char ratingKey21[8];
extern const char ratingKey22[8];
extern const char ratingKey23[8];
extern const char ratingKey24[8];
extern const char ratingKey25[8];
extern const char ratingKey26[8];
extern const char ratingKey27[8];
extern const char ratingKey28[8];
extern const char ratingKey29[8];
extern const char ratingKey30[8];
extern const char ratingKey31[8];
extern const char ratingKey32[8];
extern const char ratingKey33[8];
extern const char ratingKey34[8];
extern const char ratingKey35[8];
extern const char ratingKey36[8];
extern const char ratingKey37[8];
extern const char ratingKey38[8];
extern const char ratingKey39[8];
extern const char ratingKey40[8];
extern const char ratingKey41[8];
extern const char ratingKey42[8];
extern const char ratingKey43[8];
extern const char ratingKey44[8];
extern const char ratingKey45[8];
extern const char ratingKey46[8];
extern const char ratingKey47[8];
extern const char ratingKey48[8];
extern const char ratingKey49[8];
extern const char ratingKey50[8];
extern const char ratingKey51[8];
extern const char ratingKey52[8];
}

extern "C" Text* ratingText(Text* out)
{
    const int score=playerRating();
    if(score<0) {
        if(score>=-499) return constructRating(out,ratingKey53,Allocator());
        else if(score>=-1999) return constructRating(out,ratingKey54,Allocator());
        else if(score>=-3999) return constructRating(out,ratingKey55,Allocator());
        else if(score>=-5999) return constructRating(out,ratingKey56,Allocator());
        else return constructRating(out,ratingKey57,Allocator());
    }
    else if(score<20) return constructRating(out,ratingKey1,Allocator());
    else if(score<50) return constructRating(out,ratingKey2,Allocator());
    else if(score<75) return constructRating(out,ratingKey3,Allocator());
    else if(score<100) return constructRating(out,ratingKey4,Allocator());
    else if(score<120) return constructRating(out,ratingKey5,Allocator());
    else if(score<150) return constructRating(out,ratingKey6,Allocator());
    else if(score<200) return constructRating(out,ratingKey7,Allocator());
    else if(score<240) return constructRating(out,ratingKey8,Allocator());
    else if(score<270) return constructRating(out,ratingKey9,Allocator());
    else if(score<300) return constructRating(out,ratingKey10,Allocator());
    else if(score<335) return constructRating(out,ratingKey11,Allocator());
    else if(score<370) return constructRating(out,ratingKey12,Allocator());
    else if(score<400) return constructRating(out,ratingKey13,Allocator());
    else if(score<450) return constructRating(out,ratingKey14,Allocator());
    else if(score<500) return constructRating(out,ratingKey15,Allocator());
    else if(score<550) return constructRating(out,ratingKey16,Allocator());
    else if(score<600) return constructRating(out,ratingKey17,Allocator());
    else if(score<610) return constructRating(out,ratingKey18,Allocator());
    else if(score<650) return constructRating(out,ratingKey19,Allocator());
    else if(score<700) return constructRating(out,ratingKey20,Allocator());
    else if(score<850) return constructRating(out,ratingKey21,Allocator());
    else if(score<1000) return constructRating(out,ratingKey22,Allocator());
    else if(score<1005) return constructRating(out,ratingKey23,Allocator());
    else if(score<1150) return constructRating(out,ratingKey24,Allocator());
    else if(score<1300) {
        if(stat_08bb40ac>0) return constructRating(out,ratingKey25,Allocator());
        else return constructRating(out,ratingKey24,Allocator());
    }
    else if(score<1500) return constructRating(out,ratingKey26,Allocator());
    else if(score<1700) return constructRating(out,ratingKey27,Allocator());
    else if(score<2000) return constructRating(out,ratingKey28,Allocator());
    else if(score<2100) return constructRating(out,ratingKey29,Allocator());
    else if(score<2300) return constructRating(out,ratingKey30,Allocator());
    else if(score<2500) return constructRating(out,ratingKey31,Allocator());
    else if(score<2750) return constructRating(out,ratingKey32,Allocator());
    else if(score<3000) return constructRating(out,ratingKey33,Allocator());
    else if(score<3500) return constructRating(out,ratingKey34,Allocator());
    else if(score<4000) return constructRating(out,ratingKey35,Allocator());
    else if(score<5000) return constructRating(out,ratingKey36,Allocator());
    else if(score<7500) return constructRating(out,ratingKey37,Allocator());
    else if(score<10000) return constructRating(out,ratingKey38,Allocator());
    else if(score<20000) return constructRating(out,ratingKey39,Allocator());
    else if(score<30000) return constructRating(out,ratingKey40,Allocator());
    else if(score<40000) return constructRating(out,ratingKey41,Allocator());
    else if(score<50000) return constructRating(out,ratingKey42,Allocator());
    else if(score<65000) return constructRating(out,ratingKey43,Allocator());
    else if(score<80000) return constructRating(out,ratingKey44,Allocator());
    else if(score<100000) return constructRating(out,ratingKey45,Allocator());
    else if(score<150000) return constructRating(out,ratingKey46,Allocator());
    else if(score<200000) return constructRating(out,ratingKey47,Allocator());
    else if(score<300000) return constructRating(out,ratingKey48,Allocator());
    else if(score<375000) return constructRating(out,ratingKey49,Allocator());
    else if(score<500000) {
        int progress=11;
        if(progress>=11) return constructRating(out,ratingKey50,Allocator());
        else return constructRating(out,ratingKey49,Allocator());
    }
    else if(score<1000000) return constructRating(out,ratingKey51,Allocator());
    if(playerTable[currentPlayerIndex].balance>10000000) return constructRating(out,ratingKey52,Allocator());
    else return constructRating(out,ratingKey51,Allocator());
}
}
