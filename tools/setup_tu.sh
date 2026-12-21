# tools/setup_tu.sh SRC START END: DQIV's source (if not there), a temporary delinks entry, compile, pair
# (an overlay: DQ_MODULE=ov001 bash tools/setup_tu.sh ...)
src=$1; s=$2; e=$3
DL=$(PYTHONPATH=tools python -c "import module; print(module.DELINKS.as_posix())")
[ -f "$src" ] || python -c "
import sys;p=sys.argv[1];b=open('ref/dqiv/'+p,'rb').read().replace(b'\r\n',b'\n')
open(p,'wb').write(b'// Dragon Quest V: from DQIV-DECOMP\'s '+p.encode()+b', changed to DQV\'s'+bytes([10])+b)" "$src"
grep -q "^$src:" "$DL" || printf '\n%s:\n    complete\n    .text start:%s end:%s\n' "$src" "$s" "$e" >> "$DL"
python tools/configure.py eur >/dev/null
ninja "build/eur/${src%.cpp}.o" 2>&1 | grep -v "^\[" | grep ":[0-9]*:" | head -20
PYTHONPATH=tools python tools/fpair.py "build/eur/${src%.cpp}.o" $s $e
