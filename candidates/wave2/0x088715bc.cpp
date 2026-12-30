struct Z; struct Y;
struct X { char pad[12]; Y* value; };
struct Z { virtual void z0(); virtual void z1(); virtual int check(void* thread); };
struct YBase { char pad[72]; int field72; char padx[16];
    virtual void y0(); virtual void y1(); virtual void y2(); virtual void y3();
    virtual void y4(); virtual void y5(); virtual void y6(); virtual void y7();
    virtual void y8(); virtual void y9(); virtual void y10(); virtual void y11();
    virtual void y12(); virtual void y13(); virtual void y14(); virtual void y15();
    virtual void y16(); virtual void y17(); virtual void y18(); virtual void y19();
    virtual void y20(); virtual void y21(); virtual void y22(); virtual void y23();
    virtual void y24(); virtual void y25(); virtual void y26(); virtual void y27();
    virtual Z* getZ(); };
struct Y : YBase {};
struct ThreadBase { char pad[92];
    virtual void t0(); virtual void t1(); virtual void t2(); virtual void t3();
    virtual void t4(); virtual void t5(); virtual void t6(); virtual void t7();
    virtual void t8(); virtual void t9(); virtual void t10(); virtual void t11();
    virtual void t12(); virtual void t13(); virtual void t14(); virtual void t15();
    virtual void t16(); virtual void t17(); virtual void t18(); virtual void t19();
    virtual void t20(); virtual void t21(); virtual void t22(); virtual void t23();
    virtual void t24(); virtual void t25(); virtual void t26(); virtual X* getX(); };
struct Thread : ThreadBase { char pad2[1364-96]; void** errorPtr; };
extern "C" void reportError(void* state, int code);
extern "C" void func15bc(void* state, Thread* thread)
{
    if (thread->getX()->value) {
        bool ok = (thread->getX()->value->field72 & 0xe) == 6;
        if (ok & 0xff) {
            Z* z = thread->getX()->value->getZ();
            if (z->check(thread)) { reportError(state,(int)*thread->errorPtr); return; }
        }
    }
    reportError(state,0x2b);
}
