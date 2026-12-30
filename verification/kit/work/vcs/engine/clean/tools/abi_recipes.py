"""SNC virtual dispatch and signed-byte return ABI candidates."""
from genclone import run
from recipes import Recipe
import argparse

PRELUDE="""// The compiler emits its own SNC virtual call sequence.
// Unobserved virtual slots and actual type names are provisional.
struct OwnedObject {
    unsigned tag;
    virtual ~OwnedObject();
};
extern "C" {
"""

def handlers():
    # The leaf returns zero through a stack byte. Its callers can treat it as
    # a one-byte record, so this signature remains explicitly provisional.
    yield Recipe(0x08821bd8,'zeroByte','tags','''
int @name(){
    signed char result=0;
    void* storage=&result;
    return *static_cast<volatile signed char*>(storage);
}''',{})
    yield Recipe(0x0881b100,'deleteOwned','virtuals','''
void @name(void*,OwnedObject* p){
    delete p;
}''',{})
    for pc,size,n in ((0x0884edb0,36,4),(0x08a7a638,92,16),(0x08b2477c,8,7)):
        methods='\n'.join('    virtual void method%d();'%j for j in range(1,n+1))
        yield Recipe(pc,'dispatchVirtual'+str(n),'virtuals','''
struct @type {
    unsigned char state[%d];
%s
};
void @name(@type* p){
    p->method%d();
}'''%(size,methods,n),{})

if __name__=='__main__':
    args=argparse.ArgumentParser()
    args.add_argument('revision',type=int)
    args.add_argument('mode',choices=('seeds','clones'))
    args.add_argument('unit')
    args.add_argument('--write',action='store_true')
    a=args.parse_args()
    snapshot={'seeds05':50,'clones05':52}.get(a.unit)
    run(a.revision,a.mode,a.unit,a.write,handlers(),prelude=PRELUDE,snapshot=snapshot)
