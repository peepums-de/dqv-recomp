#!/bin/sh
# rcheevos (RetroAchievements' client library, MIT) at a pinned release, in
# ref/rcheevos (not in git). runtime/build_android.sh compiles its src/.
set -e
TAG=v12.5.0
[ -d ref/rcheevos ] || git clone -q https://github.com/RetroAchievements/rcheevos ref/rcheevos
cd ref/rcheevos
git fetch -q --tags origin || true
git checkout -q -f $TAG
echo "rcheevos $TAG ready"
