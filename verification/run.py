"""Replay the checkpoint in a new directory. No source updates or publication."""
import argparse
import os
from pathlib import Path
import subprocess
import sys

if not __debug__ or not sys.flags.isolated or not sys.dont_write_bytecode:
    raise RuntimeError('Run python -I -B verification/run.py with assertions enabled')
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
from stage import DATA, KIT, REPO, OUT, install, check_disc, build, baseline, read, save, sha
import campaign
import review
import wsl_host


def check_kit():
    pins = read(HERE / 'manifest.json')
    paths = {p.relative_to(HERE).as_posix() for p in HERE.rglob('*')
             if p.is_file() and p != HERE / 'manifest.json' and '__pycache__' not in p.parts}
    assert pins.keys() == paths, 'Verification files missing or added'
    for name, pin in pins.items():
        path = HERE / name
        assert path.resolve(strict=True) == path and sha(path) == pin, name
    return sha(HERE / 'manifest.json')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--iso', type=Path, help='Local US 1.03 ISO')
    parser.add_argument('--module', type=Path, help='Unrelocated module for the same disc')
    parser.add_argument('--compatible-disc', action='store_true', help='Allow a different whole-disc hash only after checking all four records and the full module')
    checks = parser.add_mutually_exclusive_group()
    checks.add_argument('--check-disc', action='store_true', help='Check inputs only. No compiler or WSL needed.')
    checks.add_argument('--check-wsl', action='store_true', help='Check WSL prerequisites only. No game or compiler needed.')
    parser.add_argument('--wsl-distro', metavar='NAME', help='Installed WSL2 distribution (default: Windows WSL default)')
    for param, desc in [('work', 'New directory outside the clone'), ('snc', 'Original compiler tar.gz'),
                        ('objdiff', 'objdiff-cli.exe 3.8.3'), ('zig', 'zig.exe 0.13.0')]:
        parser.add_argument('--' + param, type=Path, help=desc)
    args = parser.parse_args()
    if args.check_wsl:
        if sys.platform != 'win32':
            parser.error('Run the WSL preflight from Windows')
        check_kit()
        wsl_host.select(args.wsl_distro, HERE)
        return
    if not args.iso or not args.module:
        parser.error('Disc checks and full replay require --iso and --module')
    if not args.check_disc:
        if sys.platform != 'win32' or sys.version_info < (3, 11):
            parser.error('Full replay requires 64-bit Windows with Python 3.11 or later')
        if not all((args.work, args.snc, args.objdiff, args.zig)):
            parser.error('Full replay requires --work, --snc, --objdiff and --zig')
    kit_pin = check_kit()
    identity = check_disc(args.iso, args.module, args.compatible_disc)
    if args.check_disc:
        return
    work = args.work.resolve()
    if work.is_relative_to(REPO) or work.exists():
        parser.error('Choose a new, empty path outside the checkout')
    distro = wsl_host.select(args.wsl_distro, HERE)
    work.mkdir(parents=True, exist_ok=False)
    save(work / 'disc.json', identity)
    # Isolate all original child scripts from user Python settings.
    for key in list(os.environ):
        if key.upper().startswith('PYTHON'):
            del os.environ[key]
    os.environ.update(PYTHONNOUSERSITE='1', PYTHONDONTWRITEBYTECODE='1')
    def snapshot():
        subprocess.run([sys.executable, '-I', '-B', REPO / 'tools/check.py', '--reference', args.module], check=True)
    snapshot()
    base, current = work / 'b', work / 'c'
    install(args, base, prior=True)
    install(args, current)
    baseline(base, current)
    build(current)
    review.builds(current, base)
    campaign.guests(current)
    campaign.controls(current)
    campaign.regression(current)
    review.reviewed_stage(current)
    review.builds(current, base)
    snapshot()
    assert check_kit() == kit_pin
    assert sha(args.module) == identity['module_sha256'] and sha(args.iso) == identity['sha256']
    report = dict(checkpoint='0232', passed=True, wsl_distro=distro, whole_disc_exact=identity['whole_disc_exact'],
                  disc=identity['sha256'], module=identity['module_sha256'], kit=kit_pin,
                  stable_files=607, reviewed_functions=57, pilot_checks=1224, linked_checks=816,
                  preflight_rejections=3557, controls=read(current / 'controls.json'),
                  regressions=read(DATA / 'suites.json'), matched_bytes=479276, exact_entries=3228,
                  whole_game_tested=False, new_credit=0)
    save(work / 'passed.json', report)
    print('Checkpoint 0232 replay passed.', work / 'passed.json')
    if not identity['whole_disc_exact']:
        print('Compatible input only. Whole-disc SHA-256 differs from the reference.')


if __name__ == '__main__':
    main()
