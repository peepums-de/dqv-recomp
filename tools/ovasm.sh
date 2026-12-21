# ovasm.sh OVxxx START END [arm]: disassembly of an overlay's gap object between two addresses (Thumb, or ARM)
cd "$(git rev-parse --show-toplevel)" || exit 1
o=$(ls build/eur/delinks/_dsd_gap@$1_*.o | head -1)
base=$(llvm-objdump -t "$o" | awk '$NF ~ /^func_'$1'_/ {print $1, $NF}' | sort | head -1)
b0=$(echo $base | awk '{print $1}'); a0=$(echo $base | awk '{print $2}' | sed 's/.*_//')
off=$(( 16#$b0 - 16#$a0 ))
t=thumbv5te; [ "$4" = arm ] && t=armv5te
llvm-objdump -dr --triple=$t --start-address=$(( $2 + off )) --stop-address=$(( $3 + off )) "$o" | grep -v "^$\|file format\|Disassembly"
