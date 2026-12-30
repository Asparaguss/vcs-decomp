"""Pin one proved backend diagnostic. All other compiler messages remain fatal."""
from objects import *
import sys
def run():
    expected=ROOT/'src/level_facing/facing.cpp'
    message=(str(expected)+'(24): warning: potential uninitialized reference to "extra" in func "partFacing"\r\n').encode('ascii')
    check_diagnostic(expected,'gp',message)
    refusals=0
    for p,k,b in ((expected,'stream',message),(expected.with_name('other.cpp'),'gp',message),
                  (expected,'gp',message*2),(expected,'gp',message.replace(b'24',b'23')),
                  (expected,'gp',message.replace(b'extra',b'depth')),(expected,'gp',message+b'\n')):
        try:check_diagnostic(p,k,b)
        except AssertionError:refusals+=1
        else:raise AssertionError('unreviewed warning passed')
    proof=OUT/'render-plus/facing-checks.json'
    assert filehash(proof)=='0e3b17ff68f95ecb3f0c9c24033017aff4eb83e37a77735dbe8f3e6fcedf406b'
    tested=json.loads(proof.read_bytes())
    totals=[0,0,0]
    for f in range(65536):
        if f&0x600:
            totals[0]+=1
            if f&0x200:totals[1]+=1
            elif f&0x400:totals[2]+=1
            else:raise AssertionError(f)
    assert [tested[k] for k in ('guarded','first','second')]==totals==[49152,32768,16384]
    out=dict(guarded=totals[0],primary=totals[1],secondary=totals[2],rejected=refusals,warning=message.split(b'facing.cpp')[-1].decode(),
             source=filehash(expected),header=filehash(ROOT/'src/level_draw/part_view.hpp'),stock_vm=filehash(proof))
    dump(OUT/'compile-study/facing-diagnostic.json',out)
    return out
if __name__=='__main__':print(run())
