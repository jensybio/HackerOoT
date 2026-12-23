# Git Worktrees

This project uses a shared bare Git repository with
multiple linked worktrees.

The purpose of this architecture is to support independent
development of multiple ROM hacks while sharing Git history,
common improvements and development tools.

## 1. Repository structure

```text
ocarina-of-time/
├── HackerOoT.git/
├── Vanilla/
├── Foundation/
├── In-First-Person/
├── Hero-of-Blocks/
└── Ocarina-of-Time.code-workspace
```

| Directory | Branch | Purpose |
|---|---|---|
| HackerOoT.git | — | Shared Git database |
| Vanilla | main | Unmodified HackerOoT reference |
| Foundation | foundation | Shared development improvements |
| In-First-Person | in-first-person | First-person gameplay |
| Hero-of-Blocks | hero-of-blocks | Hero of Blocks ROM hack |

Each worktree has an independent working directory,
HEAD and staging area.

All linked worktrees share the Git object database,
branches, tags and common repository configuration.

## 2. Development architecture

### Vanilla

The `main` branch serves as a reference for unmodified
HackerOoT.

Project-specific development should take place on
separate branches.

### Foundation

The `foundation` branch contains improvements intended
for multiple projects.

Examples include:

- Development environment documentation
- Editor configuration
- Build tools
- Function and variable naming
- Code readability improvements
- Shared debugging utilities
- Behaviour-preserving refactoring

Changes should remain independent of individual ROM hacks.

### In First Person

The `in-first-person` branch develops a reusable
first-person gameplay system based on HackerOoT.

The standalone project aims to provide a complete
first-person gameplay experience.

The underlying functionality should remain suitable
for integration into other ROM hacks.

### Hero of Blocks

The `hero-of-blocks` branch contains the complete
Hero of Blocks project, including custom gameplay,
actors, environments and puzzle mechanics.

It can incorporate shared improvements from both
Foundation and In First Person.

## 3. Initial setup

The following procedure creates a new local development
environment from the published GitHub repository.

Run these commands from the directory in which the
project collection should be created.

On Windows, use a WSL terminal and preferably store
the repository within the Linux filesystem.

### 3.1 Create the parent directory

```bash
mkdir -p ocarina-of-time
cd ocarina-of-time
```

### 3.2 Clone the bare repository

```bash
git clone --bare https://github.com/jensybio/HackerOoT.git HackerOoT.git
cd HackerOoT.git
```

Verify the repository.

```bash
git rev-parse --is-bare-repository
git branch -a
git remote -v
git tag --list
```

The first command should return `true`.

### 3.3 Configure remote tracking

A bare clone requires additional configuration for
the remote-tracking workflow used by this project.

```bash
git config remote.origin.fetch '+refs/heads/*:refs/remotes/origin/*'
git fetch origin
git remote set-head origin --auto
```

Configure upstream branches.

```bash
git branch --set-upstream-to=origin/main main
git branch --set-upstream-to=origin/foundation foundation
git branch --set-upstream-to=origin/in-first-person in-first-person
git branch --set-upstream-to=origin/hero-of-blocks hero-of-blocks
```

Verify the configuration.

```bash
git branch -avv
```

### 3.4 Create linked worktrees

```bash
git worktree add ../Vanilla main
git worktree add ../Foundation foundation
git worktree add ../In-First-Person in-first-person
git worktree add ../Hero-of-Blocks hero-of-blocks
```

Verify the resulting structure.

```bash
git worktree list
```

Return to the parent directory.

```bash
cd ..
```

### 3.5 Local exclusions

Machine-specific Git exclusions can be added to the
shared repository's `info/exclude` file.

Locate the file from the Foundation worktree.

```bash
git -C Foundation rev-parse --git-path info/exclude
```

On macOS, the following pattern can be used to ignore
generated debug symbol directories.

```gitignore
*.dSYM/
```

Local exclusions apply to all linked worktrees and
remain local to the repository.

## 4. Build environments

Each buildable worktree maintains its own generated
files and local dependencies.

| Resource | Shared |
|---|---|
| Git object database | Yes |
| Git branches and tags | Yes |
| System compiler installation | Yes |
| System development tools | Yes |
| Working directory | No |
| Staging area | No |
| Python virtual environment | No |
| Local base ROM | No |
| Extracted assets | No |
| Build output | No |

Vanilla and Foundation can be used as reference
worktrees without preparing a complete build environment.

For macOS build instructions, see
[macOS setup](../setup/macos.md).

## 5. Visual Studio Code workspace

Create the following file in the parent directory:

```text
Ocarina-of-Time.code-workspace
```

Use the following configuration.

```json
{
    "folders": [
        {
            "name": "Vanilla",
            "path": "Vanilla"
        },
        {
            "name": "Foundation",
            "path": "Foundation"
        },
        {
            "name": "In First Person",
            "path": "In-First-Person"
        },
        {
            "name": "Hero of Blocks",
            "path": "Hero-of-Blocks"
        }
    ],
    "settings": {
        "files.exclude": {
            "**/.venv": true,
            "**/__pycache__": true,
            "**/.DS_Store": true,
            "**/build": true,
            "**/extracted": true
        },
        "search.exclude": {
            "**/build/**": true,
            "**/extracted/**": true,
            "**/.venv/**": true
        }
    }
}
```

Open the workspace from the parent directory.

```bash
code Ocarina-of-Time.code-workspace
```

For projects containing the Foundation IntelliSense
configuration, select the following C/C++ configuration:

```text
hackeroot-ntsc-1.0-us
```

The workspace file is stored outside the Git repository
and must be recreated on each development machine.

## 6. Daily workflow

### Inspect the current worktree

```bash
git status
git branch -vv
```

### Update remote references

```bash
git fetch origin
```

### Update the current branch

```bash
git pull --ff-only
```

If a fast-forward is impossible, inspect the diverging
history before choosing an integration strategy.

### Review local changes

```bash
git --no-pager diff
git --no-pager diff --stat
```

### Stage and review changes

```bash
git add path/to/file
git --no-pager diff --cached
git --no-pager diff --cached --check
```

### Commit and publish

```bash
git commit -m "Describe the change"
git push
```

## 7. Distributing shared improvements

Changes intended for multiple projects should normally
be implemented and committed in Foundation first.

Update Foundation before merging its changes into
other projects.

From the parent directory:

```bash
git -C Foundation pull --ff-only
```

### Merge Foundation into In First Person

```bash
cd In-First-Person
git status
git --no-pager diff --stat HEAD...foundation
git merge --no-edit foundation
```

Review the result and publish after verification.

```bash
git push
cd ..
```

### Merge Foundation into Hero of Blocks

```bash
cd Hero-of-Blocks
git status
git --no-pager diff --stat HEAD...foundation
git merge --no-edit foundation
```

Review the result and publish after verification.

```bash
git push
cd ..
```

Start merges with a clean working tree and resolve
any conflicts before publishing.

Git automatically selects a fast-forward when possible
under its default merge configuration.

Diverged development histories normally require a
merge commit.

### Integrating In First Person into Hero of Blocks

The original first-person prototype was developed
inside Hero of Blocks.

The standalone In First Person implementation and
the existing prototype may therefore contain overlapping
changes.

The initial integration requires deliberate review
and reconciliation of both implementations.

Subsequent improvements can be merged and tested
independently.

## 8. Creating a new project

New projects can use Foundation as their starting point.

Example from the bare repository:

```bash
cd HackerOoT.git
git worktree add -b new-project ../New-Project foundation
cd ../New-Project
git push -u origin new-project
```

Prepare a separate build environment for the new project.

## 9. Removing a worktree

Before removing a worktree, inspect its tracked,
untracked and ignored files.

```bash
git -C New-Project status --short --ignored
```

Back up any local resources that should be preserved.

From the parent directory:

```bash
git -C HackerOoT.git worktree remove ../New-Project
```

Removing a linked worktree preserves its branch and
committed history.

Deleting a branch is a separate operation.

## 10. Git cheat sheet

| Command | Purpose |
|---|---|
| `git status` | Inspect working tree |
| `git branch -vv` | Inspect branches and upstreams |
| `git worktree list` | List registered worktrees |
| `git remote -v` | List remotes |
| `git fetch origin` | Update remote references |
| `git pull --ff-only` | Update without a merge commit |
| `git add <file>` | Stage a file |
| `git commit -m "Message"` | Create a commit |
| `git push` | Publish commits |
| `git merge <branch>` | Integrate another branch |
| `git merge --abort` | Abort an ongoing merge |
| `git merge-base A B` | Find a common ancestor |
| `git rev-parse HEAD` | Resolve the current commit |
| `git rev-parse HEAD^1` | Resolve the first parent |
| `git rev-parse HEAD^2` | Resolve the second parent |
| `git rev-parse HEAD~2` | Follow two first-parent generations |
| `git cat-file -p HEAD` | Inspect a commit object |
| `git tag --list` | List local tags |

## 11. Historical milestones

| Tag | Description |
|---|---|
| `milestone-01` | First playable Zoraban gauntlet |
| `hob-ifp-prototype-1.0` | Hero of Blocks first-person prototype 1.0 |