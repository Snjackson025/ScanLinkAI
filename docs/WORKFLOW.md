# ScanLinkAI — workflow notes

ScanLinkAI v0.1 scans AI models and robots/droids, shows their capability
profiles, runs diagnostics, recommends upgrades for missing capabilities,
and learns from test results.

## Systems

- **ScannerEngine** — examines a registered target, counts its capability
  records, tracks how many times it has been scanned.
- **CapabilityEngine** — displays a target's capability profile (available
  YES/NO, confidence %) and checks for a named capability.
- **DiagnosticEngine** — reports capability coverage as a percentage
  (available capabilities / all capabilities).
- **AdaptationEngine** — recommends upgrades for capabilities a target is
  missing (Memory Bridge, Vision Bridge, Communication Bridge, Navigation
  Module, Execution Bridge, Feedback Engine).
- **LearningEngine** — records a test result: success marks the capability
  available and raises confidence by 10 (max 100); failure lowers
  confidence by 10 (min 0).
- **ScanLinkSystem** — menu (list, scan AI, scan robot/droid, capabilities,
  diagnostics, upgrades, learning, exit) with two registered targets:
  AI-001 "Sample AI Model" and BOT-001 "Sample Robotics Unit".

## Build

CMake (C++17), no Visual Studio project file needed:

```
cmake -S . -B build
cmake --build build --config Debug
```

## Workflow

`.github/workflows/scanlink.yml` (windows-latest):

1. Checks out the repo.
2. Configures and builds with CMake (Debug).
3. Runs the smoke test: feeds a scripted session from a file
   (`cmd /c "exe < smoke-input.txt"`, no PowerShell piping) and fails
   unless the exe exits 0, lists AI-001, completes a scan, reports
   57.1% coverage, recommends the Memory Bridge upgrade, and shuts
   down cleanly. The program output is printed to the log.
4. Runs every day at 06:00 UTC (01:00 EST).

Muse cannot write `.github/workflows/*` through the GitHub API, so the
workflow file is added by hand in the GitHub web UI:
create `.github/workflows/scanlink.yml` on the default branch and paste
in the file contents.

## Local check

```
sh scripts/scanlink-check.sh
```

Compiles with g++, runs the scripted session (list, scan AI + robot,
capabilities, diagnostics, upgrades, a successful Memory learning
result, diagnostics again), and checks the output, including the
coverage going from 57.1% to 71.4% after learning.
