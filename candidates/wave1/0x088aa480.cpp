struct T { char pad[45]; unsigned char flag; char pad2[2]; };
extern T slots_88aa480[16];
extern "C" void f_88aa480() {
    for (int i = 0; i < 16; ++i) slots_88aa480[i].flag = 0;
}
