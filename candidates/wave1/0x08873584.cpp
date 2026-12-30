extern "C" int controllerForPlayer(int);
extern "C" int menuX(int);
extern "C" int ga_08873584;
extern "C" int gb_08873584;
extern "C" int sub_08873584()
{
    int t = menuX(controllerForPlayer(0));
    if (t >= 126) {
        if ((unsigned)(ga_08873584 - gb_08873584) >= 201) {
            gb_08873584 = ga_08873584;
            return 1;
        }
    } else {
        gb_08873584 = ga_08873584;
    }
    return 0;
}
