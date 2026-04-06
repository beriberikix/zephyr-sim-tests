#!/usr/bin/env bash
set -eEuo pipefail

current_app=""
current_board=""

on_error() {
  local exit_code=$?
  echo "Build failed for app=${current_app} board=${current_board} (exit=${exit_code})" >&2
  exit "${exit_code}"
}

trap on_error ERR

boards=(
  "native_sim"
  "native_sim/native/64"
  "qemu_cortex_a53"
  "qemu_kvm_arm64"
)

all_apps=(
  "hello_world"
  "exit_codes"
  "ztest_pass"
  "ztest_fail"
  "infinite_loop"
  "delayed_exit"
  "slow_output"
  "rt_timing"
  "seed_rng"
  "rtc_check"
  "testargs_echo"
  "tcp_echo_server"
  "tcp_echo_client"
  "net_disabled"
  "qemu_basic"
  "qemu_smp"
  "qemu_gdb_halt"
  "shell_basic"
)

native_only_apps=(
  "rt_timing"
  "seed_rng"
  "rtc_check"
  "testargs_echo"
  "tcp_echo_server"
  "tcp_echo_client"
  "net_disabled"
  "shell_basic"
)

qemu_only_apps=(
  "qemu_basic"
  "qemu_smp"
  "qemu_gdb_halt"
)

contains() {
  local needle="$1"
  shift
  for item in "$@"; do
    if [[ "$item" == "$needle" ]]; then
      return 0
    fi
  done
  return 1
}

is_native_board() {
  [[ "$1" == native_sim* ]]
}

is_qemu_board() {
  [[ "$1" == qemu_* ]]
}

echo "=== Cleaning previous build artifacts ==="
rm -rf builds
mkdir -p builds artifacts

for app in "${all_apps[@]}"; do
  for board in "${boards[@]}"; do
    if contains "$app" "${native_only_apps[@]}" && ! is_native_board "$board"; then
      continue
    fi

    if contains "$app" "${qemu_only_apps[@]}" && ! is_qemu_board "$board"; then
      continue
    fi

    current_app="${app}"
    current_board="${board}"

    board_slug="${board//\//_}"
    build_dir="builds/${app}/${board_slug}"

    echo "=== Building ${app} for ${board} ==="
    west build -b "$board" -d "$build_dir" "apps/$app"

    # Copy useful build artifacts with descriptive names
    zephyr_dir="${build_dir}/zephyr"
    artifact_prefix="artifacts/${app}-${board_slug}"

    if [[ -f "${zephyr_dir}/zephyr.elf" ]]; then
      cp "${zephyr_dir}/zephyr.elf" "${artifact_prefix}.elf"
    fi

    if [[ -f "${zephyr_dir}/zephyr.exe" ]]; then
      cp "${zephyr_dir}/zephyr.exe" "${artifact_prefix}.exe"
    fi

    if [[ -f "${zephyr_dir}/zephyr.bin" ]]; then
      cp "${zephyr_dir}/zephyr.bin" "${artifact_prefix}.bin"
    fi

    if [[ -f "${zephyr_dir}/zephyr.map" ]]; then
      cp "${zephyr_dir}/zephyr.map" "${artifact_prefix}.map"
    fi
  done
done

echo "All applicable app/board builds completed."
