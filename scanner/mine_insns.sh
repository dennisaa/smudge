#!/bin/bash

if [ -z "$1" ]; then
  echo "Usage: $0 <binary>"
  exit 1
fi

objdump --wide -d $1 | egrep "^[[:space:]]+[0-9a-f]+:" | cut -f2 | tr -d "[:blank:]" | sort | uniq
