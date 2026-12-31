typedef unsigned U;
struct ScriptThread { U prefix[16]; };
extern "C" {
void fn_08802e68(void*,const void*);
void fn_088030dc(void*,int);
void fn_0880273c(void*,int);
int  fn_08802cc8(void*,int);
void fn_08898ffc(void*,int,const void*);
void fn_08802654(void*,int);
void fn_08802de0(void*,const void*,int);
void fn_08802da8(void*);
int  fn_088038b0(void*,int);
void fn_08803098(void*,int);
void fn_0880282c(void*,int);
void fn_088033cc(void*,int);
extern char gpstr_08bab758[4];
extern char gpstr_08bab768[4];
extern char gpstr_08bab770[4];
extern char gpstr_08bab778[4];
extern char text_08876420[];
}
int handle_088856b8(ScriptThread* self){
    fn_08802e68(self,gpstr_08bab758);
    fn_088030dc(self,-10001);
    int ret=1;
    fn_0880273c(self,1);
    int sel=fn_08802cc8(self,2);
    if(sel==0){
        fn_08898ffc(self,2,text_08876420);
    }
    fn_08802654(self,1);
    fn_08802de0(self,gpstr_08bab768,6);
    fn_08802de0(self,gpstr_08bab770,7);
    fn_088030dc(self,1);
    fn_08802da8(self);
    while(fn_088038b0(self,3)){
        fn_0880282c(self,2);
        fn_088030dc(self,-2);
        if(fn_08802cc8(self,-1)==sel) goto found;
        fn_08802654(self,-3);
    }
    fn_08803098(self,0);
    return ret;
found:
    fn_08802de0(self,gpstr_08bab778,4);
    fn_08803098(self,1);
    fn_088033cc(self,-4);
    fn_08803098(self,1);
    return ret;
}
