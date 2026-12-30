# Fragments

Name each file `yyyymmdd-hhmmss-subject.md`. Start with `type: Added`, then a blank line and one entry with a bold summary.
Use Added, Changed, Deprecated, Removed, Fixed or Security.

From the project root on Linux, run `nix develop`. Use these commands:

- `./build.sh changelog check` checks the roadmap, fragments and latest release against `VERSION` in `src/product/product.fm`.
- `./build.sh changelog preview` prints the pending notes.
- `./build.sh changelog assemble X.Y.Z` writes a new section, removes its fragments and updates `VERSION`.

Use a higher stable version without a `v` prefix. Review the local changes before publication.
Assembly does not commit, sign, tag or publish a release.
