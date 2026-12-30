"""Rebuild witness packets in memory and read back an existing campaign. Never start a guest."""
import argparse,json,re,sys
from pathlib import Path

if not __debug__:raise RuntimeError('Assertions required')
sys.dont_write_bytecode=True
HERE=Path(__file__).resolve().parent
sys.path.insert(0,str(HERE))
import pe_inputs as identity
import pe_packets as campaign
from pe_inputs import read,canonical,checked,sha as digest

EFFECTS='55dcb9fb7bb23fc1eaa2f6be28cc1705aec87185dd94f50a4f6fff545b0337bc'


def directory(label):
    assert re.fullmatch('[a-z0-9][a-z0-9-]{0,40}',label)
    path=HERE/('cached-'+label)
    assert not path.is_symlink() and path.resolve()==path and path.parent==HERE
    return path


def arguments(run=False):
    parser=argparse.ArgumentParser()
    if run:
        parser.add_argument('label')
        parser.add_argument('--workers',type=int,choices=(1,2),default=2)
    else:
        parser.add_argument('--result',type=Path)
    origin=parser.add_mutually_exclusive_group(required=True)
    origin.add_argument('--stock',action='store_true')
    origin.add_argument('--trial',type=int,choices=(1,2))
    origin.add_argument('--build',type=int)
    parser.add_argument('--sha')
    parser.add_argument('--profile',default=identity.DEFAULT,choices=(identity.DEFAULT,))
    args=parser.parse_args()
    if (args.build is None)!=(args.sha is None):parser.error('Supply --build and --sha together')
    origin=dict(trial=args.trial,build=args.build,sha=args.sha,profile=args.profile)
    return args,origin


def packets(*,trial=None,build=None,sha=None,profile=identity.DEFAULT):
    assert EFFECTS is not None, 'Independent effects pin required'
    data,m=campaign.packets(trial=trial,build=build,digest=sha,profile=profile)
    assert json.loads(canonical(m))==m, 'Non-roundtrippable case manifest'
    assert m['independent_effects_sha256']==EFFECTS
    assert m['positive_rows_per_base']==campaign.oracle.ROWS and len(m['tests'])==34
    assert m['clean_credit']==0 and m['cpu_mhz']==333
    return data,m


def generator_hash(manifest):
    return digest(json.dumps(manifest['generator'],sort_keys=True,separators=(',',':')).encode())


def receipt(folder,manifest):
    result=folder/'result.json'
    details=read(result)
    assert details['passed'] is True and details['cpu_mhz']==333 and details['graphics']=='null'
    assert details['binary_sha256']==campaign.RUNTIME and details['assets_sha256']==campaign.ASSETS
    assert details['linux_cache']['retained'] is True and details['linux_cache']['runner']==campaign.BENCH
    assert details['workers'] in (1,2) and details['cases']==manifest
    assert (folder/'cases/cases.json').read_bytes()==canonical(manifest)
    expected=sorted((name,cpu,test['expected']) for name,test in manifest['tests'].items()
                    for cpu in ('interpreter','jit'))
    assert len(expected)==68 and sorted((r['name'],r['cpu'],r['marker']) for r in details['checks'])==expected
    for label,test in manifest['tests'].items():
        checked(folder/'cases'/(label+'.elf'),test['sha256'])
    return dict(result_sha256=digest(result.read_bytes()),manifest=digest(canonical(manifest)),
                effects=EFFECTS,checks=len(expected),controls=len(expected),cpu_mhz=333,rows_per_base=campaign.oracle.ROWS,
                workers=details['workers'],retained_cache=True,credit=0,
                input=manifest['provenance']['input'],generator=generator_hash(manifest))


def verify(label,*,trial=None,build=None,sha=None,profile=identity.DEFAULT):
    """Revalidate the specified origin, all 34 ELFs, both backends and the immutable receipt."""
    folder=directory(label)
    payload,manifest=packets(trial=trial,build=build,sha=sha,profile=profile)
    del payload
    actual=receipt(folder,manifest)
    assert read(folder/'success.json')==actual
    return dict(label=label,success=digest((folder/'success.json').read_bytes()),**actual)


if __name__=='__main__':
    args,origin=arguments()
    if args.result:
        path=args.result.absolute()
        assert path.name=='result.json' and path.parent.parent==HERE
        label=path.parent.name.removeprefix('cached-')
        assert directory(label)==path.parent
        print(json.dumps(verify(label,**origin),sort_keys=True))
    else:
        payload,m=packets(**origin)
        print(json.dumps(dict(offline_only=True,origin=m['provenance']['input'],credit=0,
            images=len(payload),rows_per_base=m['positive_rows_per_base'],generator=generator_hash(m),
            manifest=digest(canonical(m)),effects=m['independent_effects_sha256']),sort_keys=True))
