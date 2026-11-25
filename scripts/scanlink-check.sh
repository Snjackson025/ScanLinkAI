#!/bin/sh
# scanlink-check.sh — local check for ScanLinkAI.
# Compiles the scanner, runs a scripted session (list, scan AI + robot,
# capabilities, diagnostics, upgrades, learning, diagnostics again),
# and verifies the output.
# Run from the repo root: sh scripts/scanlink-check.sh
set -e
cd "$(dirname "$0")/.."

CXX="${CXX:-g++}"
echo "== compile =="
"$CXX" -std=c++17 -Wall -Wextra -o /tmp/scanlink_check ScanLinkAI.cpp
echo "compile OK"

echo "== run scripted session =="
printf '1\n2\n3\n4\nAI-001\n5\nAI-001\n6\nAI-001\n7\nAI-001\nMemory\n1\n5\nAI-001\n0\n' | /tmp/scanlink_check > /tmp/scanlink_check.log 2>&1
echo "run exit 0"

check() {
  if ! grep -q "$1" /tmp/scanlink_check.log; then
    echo "FAIL: output missing: $1"
    exit 1
  fi
}
check "AI-001 | Sample AI Model"
check "BOT-001 | Sample Robotics Unit"
check "Scan complete"
check "Memory                 Available: NO | Confidence: 0%"
check "Capability coverage: 57.1%"
check "Upgrade: Memory Bridge"
check "Upgrade: Navigation Module"
check "Upgrade: Execution Bridge"
check "\[LEARNING\] Memory updated"
check "Memory                 Available: YES | Confidence: 10.0%"
check "Capability coverage: 71.4%"
check "ScanLink shutting down"
echo "output checks OK"
echo "ALL CHECKS PASSED"
