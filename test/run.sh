#!/bin/sh
# Compiles the node identity checks for each NODE_ID; a failed static_assert fails the build.
set -e
cd "$(dirname "$0")"
pass=0; fail=0
check() { # $1 label, $2.. compiler flags
    label=$1; shift
    if g++ -std=c++17 -fsyntax-only "$@" node_config_test.cpp 2>/tmp/node_config_err.txt; then
        echo "ok   $label"; pass=$((pass + 1))
    else
        echo "FAIL $label"; grep -m1 'static assertion\|error' /tmp/node_config_err.txt; fail=$((fail + 1))
    fi
}
check "default is node 1" -DEXPECTED_NODE=1
check "NODE_ID=1"         -DEXPECTED_NODE=1 -DNODE_ID=1
check "NODE_ID=2"         -DEXPECTED_NODE=2 -DNODE_ID=2
check "NODE_ID=3"         -DEXPECTED_NODE=3 -DNODE_ID=3
echo "tests $((pass + fail)), pass $pass, fail $fail"
[ "$fail" -eq 0 ]
