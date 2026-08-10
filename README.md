# Prism Family Organizer Patcher

True-dark Flutter installer, updater, and remover for [Prism Family Organizer Patch](https://github.com/silenceremember/prism-family-organizer-patch) on Windows.

The patcher detects PineconeMC, Prism Launcher, and Freesm Launcher executables; reads family payloads from the separate patch repository; verifies every download with SHA-256; and provides Install, Reinstall, Update, and Remove. Replacement uses a same-directory rollback and preserves the pristine launcher exactly once under `.organizer-patch/original/`.

Build with `flutter build windows --release`. The complete `build/windows/x64/runner/Release` directory is the distributable application and must be packaged as one ZIP.

The patch and patcher deliberately use separate release channels. This repository publishes only the shared patcher ZIP; family-specific patched launcher executables remain in the patch repository.

Current disposable prerelease: `0.1.0-test.1`.
