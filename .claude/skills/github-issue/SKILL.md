---
name: github-issue
description: Create or update a GitHub issue for a bug, feature or task. Use when the user asks to file, open or change an issue.
---

# GitHub issue

1. Look for duplicates: `gh issue list --state all --search "<keywords>"`. If one exists,
   show it to the user instead of creating another.
2. Write a specific title without a type prefix, for example
   "Printer does not reconnect after the hotspot restarts".
3. Write the body to a temporary file, using the matching template below. Do not invent
   missing facts. Ask, or write "unknown".
4. Run `gh issue create --title "<title>" --body-file <file> --label <label>`. Use the
   label `bug`, `enhancement` or `documentation`; leave it out if none fits.
5. Give the user the link.

To update an issue, read it first with `gh issue view <number>` and keep what still applies.

## Bug

```markdown
**What happens:**
**What should happen:**
**Steps to reproduce:**
**Firmware commit and hardware setup:**
**Serial log:**
```

## Feature or task

```markdown
**Goal:** what should be possible afterwards, and why
**Done when:**
- [ ] a result that can be checked
```

An issue says what is needed and why. The detailed behaviour of a feature belongs in its
OpenSpec proposal, so link to it rather than repeating it. Never include photos of
people, Wi-Fi credentials or other private data.
