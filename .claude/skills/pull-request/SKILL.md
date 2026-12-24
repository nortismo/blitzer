---
name: pull-request
description: Open a GitHub pull request or update its title and description. Use when the user asks to create, open or refresh a pull request.
---

# Pull request

1. Check the state: `git status --short`, `git branch --show-current` and
   `gh pr view --json number,title,body,url,baseRefName`. If a pull request already
   exists for the branch, update it instead of opening a second one.
2. If the branch is `main`, create a feature branch named `<type>/<short-title>` first.
   Ask the user about uncommitted changes; do not include them silently.
3. Read the whole branch, not only the last commit: `git log main..HEAD --oneline` and
   `git diff main...HEAD`.
4. Run the checks listed in `docs/development.md`.
5. Write the title as a conventional commit, for example `feat(ticket): add photo dithering`.
6. Write the description to a temporary file, using the sections below. Leave out a
   section that has nothing to say.
7. Push the branch, then run `gh pr create --title "<title>" --body-file <file>`, or
   `gh pr edit <number> --title "<title>" --body-file <file>` for an existing one.
8. Give the user the link. Never merge unless the user asks for it.

## Description

```markdown
## What and why

What changes for the user or the device, and the reason. Not a list of files.

## Tested

- Automated: which checks ran, and their result
- On hardware: what was tried and observed, or "not tested on hardware"

## Review focus

Risks, open questions, or the part that needs the closest look.

Closes #123
```

Use `Closes #123` only for an issue you have verified exists. Never include photos of
people, Wi-Fi credentials or other private data.
