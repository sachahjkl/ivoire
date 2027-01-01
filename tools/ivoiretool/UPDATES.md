# Signed releases

Ivoire follows the `stable` channel of the latest GitHub release of `sachahjkl/ivoire`.
The signed manifest binds the product, version, platform, channel, file name, size and SHA-256 digest.
A mirror must provide the same files. Changing the address does not change the key or channel.

## Trust key

Use the Linux development shell to sign release manifests. Use `./build.sh update` to build the tool and run its update commands.

1. Use the existing Ivoire update key. Keep it separate from the licence key.
2. If the product has never had a key, set `umask 077`. Run `./build/ivoiretool update keygen <private-file>` once. Specify an absolute path in a private directory outside Git.
3. Store the file contents as the protected release secret `UPDATE_SIGNING_KEY` (32 Ed25519 seed bytes, unpadded base64url).
4. Give only the signing job access to that environment variable. Run `./build/ivoiretool update pubkey` to print the public key.
5. Set `UPDATE.public_key` in `src/product/product.fm` to that public key before building the archives.

Builds without a public key need a manual replacement. They cannot acquire trust through the update channel.
Keep the same key across versions. A new key cannot authenticate an update to old clients.

## Linux and Windows release files

Set `VERSION` to a higher `X.Y.Z` before each release. Build and test the distribution on Linux and Windows.
Take the final executables from the portable archives after stripping and any Windows code signing.
Keep the archives for first installs. The updater replaces only the executable.
If the new executable requires different audio banks or runtime files, withhold its manifest and distribute the full archive.

For version `0.1.0`, name the executables as shown below. Run these commands from the repository root.

```sh
./build/ivoiretool update manifest ivoire-0.1.0-linux-x64 0.1.0 stable update-linux-x64-stable.json
./build/ivoiretool update manifest ivoire-0.1.0-windows-x64.exe 0.1.0 stable update-windows-x64-stable.json
```

Each command signs the manifest and verifies the signature against the embedded key.
If either command fails, discard the output. Verify the staged manifests again without the secret:

```sh
./build/ivoiretool update verify update-linux-x64-stable.json stable
./build/ivoiretool update verify update-windows-x64-stable.json stable
```

Check each executable against its manifest's size and SHA-256. Add both executables, both manifests and both `.json.sig` files to the draft release.

## Apple Silicon release files

The macOS updater and signing commands require a Trame pin with Apple Silicon update support.
The workflow requires Trame's `prepare-macos-download` and `sign-macos-update` actions.
The download action must support the `branch` and `artifact` inputs.
Use the DMG that passed the Apple Silicon workflow on `main` for the release commit.
The workflow saves it separately as `ivoire-darwin-arm64-dmg`.

After the Darwin run succeeds, run **Prepare the signed macOS update** on that same commit on `main`.
Enter the version from `src/product/product.fm`.
Protect the `release` environment with an approval and restrict it to `main`.
The workflow compiles the update tool before signing. Only the signing action receives the existing `UPDATE_SIGNING_KEY`.
The signing action passes absolute asset paths to the compiled tool.
The workflow stages four files as an Actions artifact. It does not publish them.

| File in the artifact | Purpose |
|---|---|
| `ivoire-<version>-macos-arm64.dmg` | Tested disk image for manual installs and updates |
| `ivoire-<version>-macos-arm64.dmg.sha256` | Checksum for manual installs |
| `update-macos-arm64-stable.json` | Signed stable manifest |
| `update-macos-arm64-stable.json.sig` | Detached signature |

For version `0.3.4`, the equivalent commands are:

```sh
./build/ivoiretool update manifest-dmg ivoire-0.3.4-macos-arm64.dmg 0.3.4 stable update-macos-arm64-stable.json
env -u UPDATE_SIGNING_KEY ./build/ivoiretool update verify-dmg update-macos-arm64-stable.json ivoire-0.3.4-macos-arm64.dmg 0.3.4 stable
```

Use the stable channel for Ivoire. The signing tool checks the channel against the product settings.
The manifest refers to the versioned DMG. Do not sign a rebuilt DMG or an extracted executable.
On macOS, Trame replaces the complete app, including its resources and notices.
Automatic checks never install it. Select **Restart** after installation to open the replaced app.
If Ivoire cannot save the final settings or complete shutdown, it cancels the restart.
After Ivoire closes, open it manually to use the installed update.

## Publish a release

Add all four macOS files to the draft, along with the Linux and Windows files.
Mark the release as latest only after all assets are present. Keep bank releases and previews out of `latest`.
The generated site uses direct tag URLs. Deploy it only after the new links work.
Keep the published assets `ivoire-macos-arm64.dmg` and `ivoire-macos-arm64.dmg.sha256` through tag `v0.3.3`.
Do not modify existing tags or replace their assets.

For a future channel, define its own folder and channel name in the client and signing tool first.
Sign a separate manifest for that channel. Renaming a stable manifest invalidates the channel check.
