#!/usr/bin/env bash
set -euxo pipefail
cd "$(dirname "$0")/.."
mkdir -p build/rfm1
SOURCE="https://github.com/cxsta13/anomaly-os/tree/${GITHUB_SHA:-$(git rev-parse HEAD 2>/dev/null || echo rfm1-alpha)}"
CC_WASM=${CC_WASM:-clang}
exports=(rfm1_version rfm1_get rfm1_layout rfm1_alloc rfm1_free rfm1_options rfm1_boot_options rfm1_init rfm1_tick rfm1_frame rfm1_idle rfm1_audio rfm1_midi_in rfm1_midi_out_take rfm1_halted rfm1_shutdown rfm1_flash_stage rfm1_flash rfm1_flash_dirty rfm1_flash_sync rfm1_stats rfm1_ui_info rfm1_labels_epoch rfm1_label)
flags=()
for sym in "${exports[@]}"; do flags+=("-Wl,--export=$sym"); done
"$CC_WASM" --target=wasm32-unknown-unknown -std=c11 -O2 -ffreestanding -fno-builtin -fno-stack-protector -ffp-contract=off -mno-bulk-memory -mno-reference-types -mno-sign-ext -mno-nontrapping-fptoint -nostdlib '-DAN_SOURCE="'"$SOURCE"'"' native/dsp.c native/params.c native/arp.c native/ui.c native/host.c "-Wl,--no-entry,--export-memory,--initial-memory=8388608,--max-memory=8388608,-z,stack-size=65536,--strip-all,--compress-relocations" "${flags[@]}" -o build/rfm1/anomaly.wasm
python3 native/package.py build/rfm1/anomaly.wasm build/rfm1/anomaly-0.3.0.rfm1 "$SOURCE"
node native/test-rfm1.mjs build/rfm1/anomaly-0.3.0.rfm1
