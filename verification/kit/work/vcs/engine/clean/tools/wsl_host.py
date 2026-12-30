"""Use one WSL distribution for every child of a verification run."""
import json
import os
from pathlib import Path
import shutil
import subprocess
import sys


_SELECTION = 'VCS_REPLAY_WSL_DISTRO'


def _prefix(name):
    if name is None:
        return ['wsl.exe', '--exec']
    if not name.strip() or name.startswith('-') or not name.isprintable():
        raise ValueError('Specify a WSL distribution name from wsl.exe --list --verbose')
    return ['wsl.exe', '--distribution', name, '--exec']


def command(*args):
    return [*_prefix(os.environ.get(_SELECTION)), *args]


def select(requested, verification):
    """Resolve the default once so a later Windows default change cannot split a run."""
    script = Path(__file__).resolve().relative_to(verification).as_posix()
    cmd = [*_prefix(requested), 'nice', '-n', '8', 'python3', '-I', '-B', script]
    try:
        result = subprocess.run(cmd, cwd=verification, stdin=subprocess.DEVNULL,
                                stdout=subprocess.PIPE, timeout=90, check=True,
                                creationflags=subprocess.CREATE_NO_WINDOW)
        name = json.loads(result.stdout)['distro']
    except (OSError, subprocess.SubprocessError, ValueError, KeyError) as error:
        raise RuntimeError(
            f'WSL preflight failed for {requested or "the default distribution"}. '
            'Check wsl.exe --list --verbose, Python 3, nice, the Windows drive mount '
            'and the emulator libraries. Use --wsl-distro NAME to select another distribution.'
        ) from error
    if not isinstance(name, str) or not name:
        raise RuntimeError('WSL did not report a distribution name')
    if requested is not None and requested.casefold() != name.casefold():
        raise RuntimeError(f'WSL selected {name!r} instead of {requested!r}')
    _prefix(name)
    os.environ[_SELECTION] = name
    print('WSL distribution:', name, flush=True)
    return name


def probe():
    """Run inside WSL from the verification directory, before any builds."""
    if sys.platform != 'linux' or not os.environ.get('WSL_DISTRO_NAME'):
        raise SystemExit('Run the probe through WSL.')
    binary = Path('ppsspp/PPSSPPHeadless').resolve(strict=True)
    if shutil.which('ldd'):
        result = subprocess.run(['ldd', str(binary)], stdout=subprocess.PIPE,
                                stderr=subprocess.STDOUT, env=dict(os.environ, LC_ALL='C'))
        if result.returncode or b'not found' in result.stdout:
            raise SystemExit(result.stdout.decode(errors='replace'))
    print(json.dumps({'distro': os.environ['WSL_DISTRO_NAME']}))


if __name__ == '__main__':
    probe()
