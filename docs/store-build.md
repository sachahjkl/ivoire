# Store builds

Run `build-store` on the target system from the repository root.
Set `TRAME` to the absolute path of a Trame checkout with the native `store_access` reader.
Use the same checkout to compile the tool and the application.

Only `build-store` enables `TRAME_STORE_ACCESS=true`. It sets `IVOIRE_DEVELOPMENT=false`.
The command checks the format of the public identifiers before it prepares the build.
It cannot verify ownership or Store registration. Copy the identifiers from the corresponding Store record.
Do not supply credentials.

## Mac App Store

Use Apple Silicon, Xcode and the usual Ivoire native build tools.
Set these environment variables from App Store Connect:

- `IVOIRE_STORE_APP_ID`: the app's positive decimal Apple ID, without leading zeros. It must fit in a `u64`.
- `IVOIRE_STORE_PRODUCT_ID`: the non-consumable product ID. Use up to 100 ASCII letters, digits, periods, hyphens or underscores.

```sh
mkdir -p build
formula build tools/ivoiretool --collection "trame=$TRAME/src" \
  --collection "vendor=$TRAME/vendor" -o build/ivoiretool
./build/ivoiretool build-store
```

Swift compiles the StoreKit reader and links `build/store/ivoire` for macOS 13 or later.
The executable needs an app bundle with ID `software.froment.ivoire` and the piano resources.
This command creates only the executable.

## Microsoft Store

Use an x64 Visual Studio developer prompt with MSVC, a recent Windows SDK, Formula, `clang-cl` and `lld-link`.
Set these environment variables:

- `IVOIRE_STORE_PACKAGE_FAMILY`: the full package family name from Partner Center, including the underscore and publisher ID.
- `IVOIRE_STORE_PRODUCT_ID`: the 12-character alphanumeric Store ID of the durable add-on. Omit the SKU and availability suffixes.
- `IVOIRE_STEINWAY`: the absolute path to `ivoire-steinway.ivp`.

```bat
build.bat build-store
```

MSVC compiles the C++20 reader and links `build/store/ivoire.exe` with the static runtime.
The command stages the piano bank beside the executable.
Store access requires the associated package running without elevation.

## Distribution

The command does not create, sign or publish a Store package. It does not update direct downloads or updater feeds.
The usual `build` and `package` commands ignore the Store identifiers.
