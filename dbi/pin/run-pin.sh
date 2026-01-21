#!/bin/bash

PIN_CMD=~/bin/pin/pin-3.17-98314-g0c048d619-gcc-linux/pin

if [[ $# -lt 2 ]]
then
  echo "Usage: $0 <smudge tool> <target program> [<target arguments>]"
  exit 1
fi

SMUDGE_TOOL=$1
shift
TARGET_PROG=$1
shift

PIN_CMD="$PIN_CMD -t $SMUDGE_TOOL -- $TARGET_PROG $@"
echo "Running command '$PIN_CMD'"
$PIN_CMD

