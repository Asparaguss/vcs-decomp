namespace clean_random {
typedef unsigned U;
extern "C" {
extern int randomSeed;
// 08b20934. Keep the two signed arithmetic results before reduction.
U randomWord(){
    int hi=randomSeed/127773;
    int lo=randomSeed%127773;
    randomSeed=lo*16807-hi*2836;
    if(randomSeed<=0)randomSeed+=2147483647;
    return randomSeed;
}
float randomFraction(){
    return float(randomWord())*(1.f/2147483648.f);
}
U advanceRandom(){
    randomWord();
    return 0;
}
}
}
