# 0003: Experiments first, then specs

- **Status:** Accepted
- **Date:** 2026-12-24

## Context

We want to develop features from written specs, so that intent is reviewed before code
is written. Several hardware questions are still open, though, and a spec based on
wrong assumptions would have to be redone.

## Decision

Uncertain hardware is tested with small experiments first. Features are then planned
and built with [OpenSpec](https://github.com/Fission-AI/OpenSpec).

## Consequences

- Specs rest on measured results.
- Experiment code may be thrown away and is not held to the standard of the firmware.
- OpenSpec is set up when the first feature is specified, not before.
