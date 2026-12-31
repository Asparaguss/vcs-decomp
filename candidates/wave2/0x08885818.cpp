typedef unsigned U;
struct ScriptThread { U prefix[16]; };
extern "C" {
void fn_0880363230();
void fn_08803220(void*);
void fn_08802de0(void*,const void*,int);
void fn_08802fa8(void*,const void*,int);
void fn_088033cc(void*,int);
void fn_08802e68(void*,const void*);
void fn_0880273c(void*,int);
extern void* g_service_08bb3e10;
extern char gpstr_08bab758[4];
extern char gpstr_08bab770[4];
extern char gpstr_08bab780[4];
extern char gpstr_08bab788[4];
extern char gpstr_08bab790[4];
extern char fnptr_08881528[];
extern char fnptr_088816b8[];
extern char fnptr_0888194c[];
}
void handle_08885818(ScriptThread* self){
    if(g_service_08bb3e10==0) fn_0880363230();
    ScriptThread* s0=*(ScriptThread**)((char*)g_service_08bb3e10+16);
    fn_08803220(s0);
    fn_08802de0(s0,gpstr_08bab780,5);
    fn_08802fa8(s0,fnptr_08881528,0);
    fn_088033cc(s0,-3);
    fn_08802de0(s0,gpstr_08bab788,4);
    fn_08802fa8(s0,fnptr_088816b8,0);
    fn_088033cc(s0,-3);
    fn_08802de0(s0,gpstr_08bab790,4);
    fn_08802fa8(s0,fnptr_0888194c,0);
    fn_088033cc(s0,-3);
    fn_08802de0(s0,gpstr_08bab770,7);
    fn_08803220(s0);
    fn_088033cc(s0,-3);
    fn_08802e68(s0,gpstr_08bab758);
    fn_0880273c(s0,-2);
    fn_088033cc(s0,-10001);
}
