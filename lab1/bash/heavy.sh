#!/bin/bash
cd "$(dirname "${BASH_SOURCE[0]}")" || exit 1
du -sk -- */ 2>/dev/null | sort -n | tail -n 3
