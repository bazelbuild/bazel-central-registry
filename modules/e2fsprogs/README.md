# e2fsprogs

BCR overlay for [e2fsprogs](https://github.com/tytso/e2fsprogs).

## Provenance

The `BUILD.bazel` overlay, generated `config.h` template, and `e2fsprogs_generate.bzl` rule were adapted from [hermeticbuild/actiond](https://github.com/hermeticbuild/actiond/blob/ca39423bbd78916457f3225dcab826283c18f412/third_party/e2fsprogs/e2fsprogs.BUILD.bazel).

## Updating to a new version

1. Update the source URL, mirror URLs, `strip_prefix`, and archive integrity hash in `source.json`.
2. Update `@E2FSPROGS_VERSION@` in `overlay/BUILD.bazel` (`ext2_err_et`) and check `lib/config.h` defines against upstream `configure.ac` / `lib/config.h.in`.
3. Update source lists in `e2fsprogs_libs` and `mkfs.ext4` if upstream added or renamed `.c` files.
4. Recompute overlay hashes in `source.json` and verify with `bazel run //tools:bcr_validation -- --check=e2fsprogs@<version>`.
