"""Isolated SNC experiments. These trials never count as a clean build."""
from objects import *
from difflib import SequenceMatcher
from collections import Counter
import re, json, os
from concurrent.futures import ThreadPoolExecutor

def compile_profile(file,profile):
    with tempfile.TemporaryDirectory(dir=WORK/'tmp',prefix='cl') as d:
        wd=Path(d)
        msg=execute([SNC/'pspsnc.exe',*PROFILES[profile],'-c',file,'-o',wd/'unit.o'],WORK,temporary=wd)
        return (wd/'unit.o').read_bytes(),msg

