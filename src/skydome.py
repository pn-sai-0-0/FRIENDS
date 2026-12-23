"""Compile the original sky field, with extra resolution near the horizon."""
from pathlib import Path
from tempfile import TemporaryDirectory
import subprocess
import os

def bake():
    path = Path('cumulus.bin')
    if path.exists() and path.stat().st_size == 4096*1152*3 and path.stat().st_mtime_ns > Path('monsoon_sky.cpp').stat().st_mtime_ns:
        return
    with TemporaryDirectory(dir='.') as folder:
        f = Path(folder)
        subprocess.run(['g++', '-std=c++17', '-ffp-contract=off', '-O3', '-fopenmp',
                        'monsoon_sky.cpp', '-o', str(f/'generator')], check=True)
        subprocess.run([str(f/'generator'),str(f/'sky')],
                       env={**os.environ, 'OMP_NUM_THREADS': '6'},check=True)
        assert (f/'sky').stat().st_size == 4096*1152*3
        (f/'sky').replace(path)
if __name__=='__main__':
    bake()

def diffuse(vertices, count):
    with TemporaryDirectory(dir='.') as folder:
        f = Path(folder)
        (f/'static').write_bytes(memoryview(vertices)[:count*24])
        subprocess.run(['g++','-O3','-ffp-contract=off','-fopenmp','-std=c++17',
                        'bounce.cpp','-o',str(f/'diffuse')],check=True)
        subprocess.run([str(f/'diffuse'),str(f/'static'),'cumulus.bin',str(f/'volume')],check=True)
        (f/'volume').replace('sunlight.bin')
