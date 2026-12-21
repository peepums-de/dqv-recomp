# dqasm.sh START END: DQV's disassembly of [START, END) (main; dsd's listing in build/eur/asm)
cd "$(git rev-parse --show-toplevel)" || exit 1
f=$(grep -l "; $1\$" build/eur/asm/*.s | head -1)
s=$(grep -n "; $1\$" $f | cut -d: -f1); e=$(grep -n "; $2\$" $f | cut -d: -f1)
sed -n "${s},${e}p" $f | grep -v "^\s*$\|\.global\|func_end\|func_start"
