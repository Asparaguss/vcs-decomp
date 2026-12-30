typedef unsigned U;
struct ScriptThread { U prefix[16]; };
extern "C" {
void fn_08802e68(void*,const void*);
void fn_088030dc(void*,int);
void fn_0880273c(void*,int);
void fn_08802654(void*,int);
void fn_08802de0(void*,const void*,int);
void fn_08802da8(void*);
int  fn_088038b0(void*,int);
void fn_0880282c(void*,int);
int  fn_08802ae0(void*,int);
int  fn_08802634(void*);
int  fn_08802888(void*,int);
void fn_08803644(void*,int,int);
void* fn_08802cc8(void*,int);
void fn_08802564(void*,void*,int);
int  fn_0886e734(void*,int);
void fn_088033cc(void*,int);
void fn_08803098(void*,int);
int  fn_08803890(void*);
void fn_088031ac(void*,int,int);
void fn_08899a8c(void*,int,int);
void fn_0880348c(void*,int,int);
extern char gpstr_08bab758[4];
extern char gpstr_08bab760[4];
extern char gpstr_08bab768[4];
extern char gpstr_08bab770[4];
extern char gpstr_08bab778[4];
}
int handle_0888594c(ScriptThread* self){
    fn_08802e68(self,gpstr_08bab758);
    fn_088030dc(self,-10001);
    fn_0880273c(self,1);
    fn_08802654(self,1);
    fn_08802de0(self,gpstr_08bab778,4);
    fn_08802de0(self,gpstr_08bab760,4);
    fn_08802de0(self,gpstr_08bab768,6);
    fn_08802de0(self,gpstr_08bab770,7);
    fn_088030dc(self,1);
    fn_08802da8(self);
    while(fn_088038b0(self,5)!=0){
        fn_0880282c(self,2);
        fn_088030dc(self,-2);
        bool active=fn_08802ae0(self,-1)!=0;
        fn_08802654(self,-2);
        if(!active){
            bool valid=false;
            int count=fn_08802634(self);
            fn_0880282c(self,3);
            fn_088030dc(self,-2);
            if(fn_08802888(self,-1)!=1) fn_08803644(self,0,-1);
            if(fn_08802634(self)>count){
                valid=fn_08802ae0(self,count+1)!=0;
            }
            if(valid){
                fn_0880282c(self,4);
                fn_088030dc(self,count);
                void* r=fn_08802cc8(self,-1);
                fn_08802654(self,-2);
                int rem=fn_08802634(self)-count-1;
                if(rem>0){
                    fn_08802564(self,r,rem);
                }else{
                    rem=0;
                }
                int res=fn_0886e734(r,rem);
                if(res==0 && fn_08802634(r)!=0 && (fn_08802888(r,-1)!=1 || (fn_08802ae0(r,-1)!=0 && fn_08802888(r,-1)!=0))){
                    fn_0880282c(self,3);
                    fn_08802564(r,self,1);
                    fn_088033cc(self,count);
                    fn_08802654(r,0);
                }else{
                    fn_0880282c(self,2);
                    fn_08803098(self,1);
                    fn_088033cc(self,count);
                    if(res!=0){
                        fn_08802564(r,self,1);
                        return fn_08803890(self);
                    }
                }
            }
            fn_08802654(self,count);
        }
        fn_08802654(self,-2);
    }
    int s1=1;
    int s3=1;
    for(;;){
        fn_088031ac(self,5,s1);
        if(fn_08802888(self,-1)!=5) break;
        s1++;
        fn_0880282c(self,2);
        fn_088030dc(self,-2);
        bool ok=fn_08802ae0(self,-1)!=0;
        fn_08802654(self,-2);
        if(!ok){
            fn_0880348c(self,5,s3++);
        }else{
            fn_08802654(self,-2);
        }
    }
    fn_08899a8c(self,5,s3-1);
    if(s3<s1){
        do{
            fn_08802da8(self);
            fn_0880348c(self,5,s3++);
        }while(s3<s1);
    }
    fn_08802654(self,0);
    return 0;
}
