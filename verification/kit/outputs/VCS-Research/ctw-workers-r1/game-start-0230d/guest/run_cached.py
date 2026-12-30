"""Owner-run isolated PPSSPPHeadless batch with a fresh label and one authenticated origin."""
from pathlib import Path
import sys

if not __debug__:raise RuntimeError('Assertions required')
sys.dont_write_bytecode=True
HERE=Path(__file__).resolve().parent
sys.path.insert(0,str(HERE))
import verify
from gs_inputs import TOOLS,canonical,checked,read


def main():
    assert verify.EFFECTS is not None, 'Unpinned draft'
    args,origin=verify.arguments(run=True)
    out=verify.directory(args.label)
    assert not out.exists()
    checked(TOOLS/'regression_batch.py','8691331654656af83676448d33d65e686b4a6d05b8b2141ff7cad2d20c2afc84')
    checked(TOOLS/'linux_session.py','2fddc3d6cbbece359595d4c4245bad2cb8fc3e4d13b3c269b4e85dc562ef2a53')
    import regression_batch as tests
    tests.pin()
    payload,manifest=verify.packets(**origin)
    verify.campaign.store(out,payload,manifest)
    del payload
    cache=tests.cached(out/'cases',out/'result.json',args.workers,out/'run.log')
    assert read(out/'result.json')['linux_cache']==cache
    receipt=verify.receipt(out,manifest)
    assert receipt['workers']==args.workers
    with (out/'success.json').open('xb') as f:f.write(canonical(receipt))
    print('Verified',receipt['checks'],'interpreter and JIT checks at 333 MHz.',out)


if __name__=='__main__':
    main()
