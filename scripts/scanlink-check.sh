#!/bin/sh
# scanlink-check.sh — local check for ScanLinkAI.
# Compiles the scanner, runs a scripted session (list, scan AI + robot,
# capabilities, diagnostics, upgrades, learning, diagnostics again),
# then a scripted Ask ScanLink conversation, then a second conversation
# that proves memory and learned state persist across sessions.
# Sessions run in a temp dir so scanlink_memory.txt never lands in the repo.
# Run from the repo root: sh scripts/scanlink-check.sh
set -e
cd "$(dirname "$0")/.."

CXX="${CXX:-g++}"
echo "== compile =="
"$CXX" -std=c++17 -Wall -Wextra -o /tmp/scanlink_check ScanLinkAI.cpp
echo "compile OK"

WORKDIR="$(mktemp -d)"
trap 'rm -rf "$WORKDIR"' EXIT
cp /tmp/scanlink_check "$WORKDIR/"
cd "$WORKDIR"

echo "== run scripted session =="
printf '1\n2\n3\n4\nAI-001\n5\nAI-001\n6\nAI-001\n7\nAI-001\nMemory\n1\n5\nAI-001\n0\n' | ./scanlink_check > /tmp/scanlink_check.log 2>&1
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

echo "== run conversation session =="
printf '8\nwhat can you do\nwhat is foxmail\nremember my name is Saul\nwhat is my name\nscan ai\ndiagnose AI-001\nrecommend AI-001\nlearn AI-001 Navigation yes\nwhat is the weather today\nwhat is the capital of France\nwhat is the population of Neptune\nwhat do you remember\nwhat is the three-leg hub\nexit\n0\n' | ./scanlink_check > /tmp/scanlink_chat.log 2>&1
echo "chat exit 0"

check_chat() {
  if ! grep -q "$1" /tmp/scanlink_chat.log; then
    echo "FAIL: chat output missing: $1"
    exit 1
  fi
}
check_chat "Hello, I am ScanLink"
check_chat "I can: list targets"
check_chat "FoxMail is Saul"
check_chat "Got it, Saul. I will remember your name."
check_chat "Your name is Saul"
check_chat "Scan complete"
check_chat "Capability coverage: 71.4%"
check_chat "Upgrade: Navigation Module"
check_chat "Upgrade: Execution Bridge"
check_chat "\[LEARNING\] Navigation updated"
check_chat "I cannot fetch live weather or news"
check_chat "Paris."
check_chat "I do not know that yet. I will not guess."
check_chat "You have talked with me"
check_chat "71 of 71 passing"
check_chat "Goodbye. I will remember what you told me."
echo "chat checks OK"

echo "== run persistence session =="
printf '8\nwhat is my name\ncapabilities AI-001\nexit\n0\n' | ./scanlink_check > /tmp/scanlink_chat2.log 2>&1
echo "persistence exit 0"

check_persist() {
  if ! grep -q "$1" /tmp/scanlink_chat2.log; then
    echo "FAIL: persistence output missing: $1"
    exit 1
  fi
}
check_persist "Welcome back, Saul"
check_persist "Memory.*Available: YES"
check_persist "Navigation.*Available: YES"
echo "persistence checks OK"
echo "ALL CHECKS PASSED"
