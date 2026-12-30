extern "C" int controllerForPlayer(int);
extern "C" int menuX(int);
extern "C" int ga_0887352c;
extern "C" int gb_0887352c;
extern "C" int sub_0887352c()
{
    int t = menuX(controllerForPlayer(0));
    if (t < -125) {
        if ((unsigned)(ga_0887352c - gb_0887352c) >= 201) {
            gb_0887352c = ga_0887352c;
            return 1;
        }
    } else {
        gb_0887352c = ga_0887352c;
    }
    return 0;
}
