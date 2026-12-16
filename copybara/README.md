# Framework imports

Copybara owns the upstream portions of these stable source trees:

- `roo_testing/frameworks/arduino-esp32`
- `roo_testing/frameworks/esp-idf`
- `roo_testing/frameworks/pico-sdk`
- `roo_testing/frameworks/arduino-pico`

The current pins match [Espressif's Arduino-ESP32 4.0.0 release](https://github.com/espressif/arduino-esp32/releases/tag/4.0.0).
Arduino-ESP32 is pinned to `bc8ab15634eb0402d39e1e259a5a4a29be3e6e1c`
and ESP-IDF 6.1.1 to `051e4c4eb20346e043cdd47bc388fde75ff8af63`.

## Ownership boundary

The import is intentionally narrower than either upstream repository. It keeps
the ESP32 core, the Arduino libraries exposed by roo_testing, the generic ESP32, ESP32-S3, and ESP32-C3
variants, and the ESP-IDF components required by those APIs. Upstream examples,
tests, bulk documentation trees, precompiled target artifacts, and source
dedicated to unsupported Espressif chips are excluded in `copy.bara.sky`.

Bazel `BUILD`, `BUILD.bazel`, and `.bzl` files under the imported trees are
destination-owned overlays. The host `sdkconfig.h`, deliberately named
`roo_testing_*` bridge files, and IDF's `roo_testing_host_include` CPU overlay
are protected the same way. Copybara's `destination_files` filters preserve
them across updates. Host implementations should otherwise live in
`roo_testing/frameworks/esp32_shims`; if an upstream source file must change,
record that delta in the applicable patch series instead of editing an
imported file without a patch.

ESP-IDF embeds many Git submodules. The workflow fetches only the lwIP and
SPIFFS source submodules and explicitly excludes target binary libraries and
unrelated third-party stacks. Keep ESP-IDF's origin on a full fetch: Copybara
v20260629's partial-fetch mode materializes only the top-level files from these
submodules and silently omits their source directories. The Arduino origin can
use partial fetch because none of its submodules are imported.

A previous partial fetch can leave sparse-checkout settings in the cached
submodule repositories. Check that the export contains both
`components/lwip/lwip/src/include/lwip/init.h` and
`components/spiffs/spiffs/src/spiffs.h`. If either is missing, repeat the
IDF workflow with a fresh Copybara `--output-root`. A successful migration
alone does not guarantee that the submodule source directories were copied.

## Prerequisites

Install a Copybara weekly release and its matching Java runtime. The v20261026
release used for Pico validation requires Java 25. Either put the
`copybara` executable on `PATH`, set `COPYBARA_BIN` to its path, or set
`COPYBARA_JAR` to a Copybara deploy jar. Git credentials are not needed when
using `import.sh`, because it overrides the destination with the current local
repository.

Validate the configuration without checking out either upstream repository:

```sh
copybara/import.sh validate
```

## Running an import

Imports require a clean worktree. The helper targets the currently checked-out
branch and Copybara creates a normal squash commit there. Review a prospective
update first:

```sh
copybara/import.sh --dry-run esp-idf
copybara/import.sh --dry-run arduino-esp32
```

Apply one or both workflows after reviewing the diff:

```sh
copybara/import.sh esp-idf
copybara/import.sh arduino-esp32
copybara/import.sh all
```

The first Copybara import into a repository that has no origin-revision label
may need `--force` once to establish its baseline:

```sh
copybara/import.sh --dry-run --force all
copybara/import.sh --force all
```

`all` imports ESP-IDF before Arduino so the framework pair is committed in
dependency order. Each workflow has its own origin revision label, so future
runs import only changes since that framework's previous revision.

## Updating the framework pair

1. Choose an Arduino-ESP32 release and the ESP-IDF release line declared by
   that Arduino release.
2. Resolve both tags to immutable commits and update `versions.bara.sky`.
3. If new APIs require more source, extend `ARDUINO_LIBRARIES` or
   `ESP_IDF_COMPONENTS` deliberately. Do not broaden the import to the complete
   upstream repositories.
4. Refresh patches against the new upstream revisions and list them in their
   `series` files.
5. Run both workflows with `--dry-run`, inspect all additions and deletions,
   then run the real imports.
6. Build and test roo_testing and its dependent libraries before publishing the
   update.

An explicit revision may also be supplied as the final Copybara argument when
running Copybara directly. Normal updates should change the reviewed pins in
`versions.bara.sky`, ensuring that everyone reproduces the same source trees.

## Patch series

Patch paths are relative to this directory and use standard Git patches with
`a/` and `b/` prefixes. Each non-comment line in a `series` file names one patch
relative to that series file. Patches apply before Copybara moves the upstream
checkout into its stable destination.

Keep patches small and ordered by abstraction: compatibility fixes first,
behavioral shims second. A typical refresh starts from a clean checkout at the
pinned revision, reapplies the roo_testing change, and captures it with
`git diff --binary --full-index`. Empty patch series are valid.

Do not put Bazel overlays in patches. BUILD files remain ordinary destination
files so they can evolve independently of upstream source and survive every
Copybara refresh.

## Pico source pair

Pico integration stage 2 adds `pico-sdk` and `arduino-pico` import actions, also
included in `all` after the existing ESP32 pair. Pins in `versions.bara.sky`
select Arduino-Pico 6.3.1 and exactly its Pico SDK gitlink, version 2.3.1. Update
them together and verify the gitlink before importing. Run the SDK workflow
before the Arduino workflow. Their independent origin labels are
`PicoSdk-Origin-RevId` and `ArduinoPico-Origin-RevId`.

The SDK allowlist imports common base/time sources, host sources, and the Pico
board header. Stage 2 compiled the host platform and timer; stage 3 compiles only the host
platform and uses the destination-owned shared-clock adapter for time.
Arduino imports stage the RP2040 core, SPI/Wire libraries, and original Pico
variant plus release metadata. The core API submodule is imported by its own pinned workflow (see below);
FreeRTOS, USB, networking and other submodules are not fetched. The tracked
`cores/rp2040/api` files forward to that submodule. There is no nested second
SDK copy under Arduino-Pico.

The initial source trees were materialized from the immutable upstream source
archives, checked against these allowlists and patched with the recorded series.
The stage commit carries both origin labels to seed subsequent Copybara imports.
Destination-owned BUILD overlays and `roo_testing_host_include` survive refreshes;
upstream BUILD/Bzlmod files remain excluded. See the
[Pico support matrix](../roo_testing/frameworks/pico_support/README.md) for compiled
sources, exact macros/header roots, patches, and interim behavior.

Both new workflows were also exported to isolated folders with Copybara
v20261026 and compared byte-for-byte with the imported files, excluding only
the destination-owned overlays.

Stage 9 imports Arduino-Pico's actual `ArduinoCore-API` gitlink at
`82928635c893189343cf8eb78569f0c4136fded0` via `arduino_pico_api`. The files under
`cores/rp2040/api` are forwarding includes, not the implementation itself; the
nested API source is required. The original Pico variant also includes
`variants/generic/common.h`, now included in the core allowlist. The core
workflow preserves the separately imported API subtree. Refresh both from their
immutable pins with `copybara/import.sh arduino-pico-api` and `arduino-pico`.

Arduino-Pico native boundary patches keep the pinned public API and portable
core sources. The API patch series also excludes networking and USB umbrella
includes from the supported host subset and advances Stream timeout polling.
Destination-owned BUILD files and `arduino_pico_support` are not upstream files.

## Pico FreeRTOS kernel

`copybara/import.sh pico-freertos` imports Arduino-Pico's pinned FreeRTOS gitlink
into `frameworks/arduino-pico/FreeRTOS-Kernel`. The kernel's POSIX port runs the
one-core host runtime. Its patch series fixes the host minimum pthread stack and
uses a 32-bit tick type. Native configuration/hooks live in destination-owned
`frameworks/freertos_posix`. Arduino core imports exclude this separately owned
kernel tree. The initial import carries `PicoFreeRtos-Origin-RevId`.

The Pico POSIX event patch releases condition-variable mutexes during pthread
cancellation. Native event and repeated runner tests cover the shutdown race.
