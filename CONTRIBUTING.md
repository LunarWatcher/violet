# Contribution guidelines

## Basic guidelines

### Use of generative AI is banned

Generative AI uses training data [based on plagiarism and piracy](https://web.archive.org/web/20250000000000*/https://www.theatlantic.com/technology/archive/2025/03/libgen-meta-openai/682093/), has [significant environmental costs associated with it](https://doi.org/10.21428/e4baedd9.9070dfe7), and [generates fundamentally insecure code](https://doi.org/10.1007/s10664-024-10590-1). GenAI is not ethically built, ethical to use, nor safe to use for programming applications. When caught, you will be permanently banned from contributing to the project, and any prior contributions will be checked and potentially reverted. Any and all contributions you've made cannot be trusted if AI slop machines were involved.

### The built-in themes are not open for additional themes or major features

Though additional themes may be added in the future, trying to maintain them all is an exercise in futility, and may add a significant maintainer overhead that I don't want to deal with. The crushing weight of themes is one of the reasons a later-sloppified zsh framework ended up refusing them as well.

The `_default` theme is explicitly designed to be minimal, to be the bare minimum required to get a site rendered without first having to set up all the things:tm: and allow for incremental changes for existing sites off a blank site without having everything ready in advance.

By all means, make a theme - but only _very_ special themes get added to the core, and only the bare minimum of features gets added to the existing built-in themes. Additions that are planned but not yet made are listed in the [issue tracker on codeberg](https://codeberg.org/LunarWatcher/violet/issues).

### Development contributions

#### Pull requests only go to one codeforge

This repo is primarily hosted on [Codeberg](https://codeberg.org/LunarWatcher/violet), but is also available on [GitHub](https://github.com/LunarWatcher/violet), where CI resources are used. Pull requests are preferred on Codeberg, but are also accepted on GitHub. However, do not make a pull request to both - I'll deal with syncing the two after merging.

#### Update the changelog

Add whatever changes you made to `docs/changelogs/unreleased.md`. The contents of this file are moved to an appropriately versioned file when the changes are released.

There's no exact science to what to write in the changelog, but note that it is meant to communicate changes to the users. If you want some inspiration, take a look at some of the other changelogs. The general structure in terms of headers used across most changelogs is:

* Migration guide (if and only if the version has breaking or very recommended changes)
* Added
* Changed
* Fixed
* Removed

If you want to know more about the technical details for the changelog setup, see the [docs for the default theme](https://lunarwatcher.codeberg.page/violet/themes/default.html#changelogs).

## Development setup

```bash
# Set up the pre-commit hook. This only changes the repo-local settings
./scripts/dev-setup.sh

# Run CMake
mkdir build
cd build
cmake .. -DCMAKE_BUILD_TYPE=Debug
cmake --build .
```

### Running tests

```bash
cmake --build . --target test
```

### Testing policy

As much of the code should be tested as possible, within reason.

The primary goal of tests is to ensure there's a support framework that prevents backsliding in code quality. With enough tests, you don't need to worry as much about breaking something unrelated to what you were working on. 100% coverage is a pointless metric, but coverage tools can be useful to tell what critical paths aren't being tested. In real code, many paths may legitimately be unreachable without doing an awful lot of fucking around, particularly in exception handlers. Doing elaborate bullshit to test every possible path in the code, including trivial paths, is a waste of time and effort.

In practice, this means:

* If you're writing new functionality, write tests for the core parts of it
* If you're fixing a bug that was reported, write regression tests
* If you're working with edge-cases, test them

Writing tests isn't always feasible, but it should be attempted whereever possible. However, if any tests break, they must be fixed. Removal should only be done if the corresponding functionality is removed, and not as a way to bypass the test failures to maybe perhaps fix later.

If you're not sure how to write the specific tests you want, or you aren't sure what needs testing, you're encouraged to ask.

### Pre-commit checks

This part is documentation for what the pre-commit script does. It doesn't matter if you let git run it for you (the recommended setup), or run it manually. 

All it does is run the same build and tests that you may have already done, but making sure that `-DVIOLET_SANITISE=ON` and `-DVIOLET_CLANG_TIDY=ON` in a separate build dir with the cache wiped before running.

It does this twice, once for your default compiler, and once for clang, because clang runs different checks. Basically just hedging that one of two compilers should be able to pick up problems.

### Development utils

Some dev utils have been added in `dev/devenv/.shell.devenv`. You can either source it manually, or use [`umbra devenv`](https://codeberg.org/LunarWatcher/umbra) to load it. This file primarily contains utilities meant for stuff like generating the docs, because the command for it is kinda shit. It also contains maintainer-only commands like `publish`, which is meant to save a few characters over `../scripts/publish.sh`.

This script does not help with general setup of CMake or similar.

The available commands are:

* `gen-docs`: must be run from the build directory. Used to run violet to generate violet's docs for local preview. Note that this command uses `-p /` to be valid with [firefox local mode](https://firefox-source-docs.mozilla.org/devtools-user/local_mode/index.html)
  * `gen-docs-local`: Alternative version of `gen-docs` that passes `-l` to generate. Useful if you don't use firefox and can't use the local
* `publish`: **Maintainer only**. Runs `publish.sh`
* `genpkg`: Runs `pkgbuild-gen.sh`

## Naming conventions

### Enum values and constants

To maintain support for Windows, PascalCase is used for enums and constants. `SCREAMING_SNAKE_CASE` is functionally unusable as long as Windows is part of the target operating systems, due to Windows defining fucking everything as a macro.

## Modifying themes

### In the event of new or removed files

Because CMake:tm:, a manual list of files has to be maintained. Modify `themes/CMakeLists.txt` and add or remove the file(s) to the asset list so they're copied to the build directory.

## Maintainer-specific instructions

### Publishing the doc page

For now, the doc page is published manually using `scripts/publish.sh`. Running it uses the locally built violet (or one in the PATH if the local one isn't found) to generate and push the page to Codeberg pages.

This script will eventually probably also publish to GitHub, but it's currently just a proof of concept.

### Releases

Releases are made on both codeberg and github. The GitHub release is required for GitHub Actions-based workflows to work, and it has its assets created automagically. Codeberg currently does not have any assets, because I'm not entirely sure how I want to go about making releases on Codeberg yet since CI stuff is hard.

Don't forget to move the `[unreleased]` changelog section to a named version

