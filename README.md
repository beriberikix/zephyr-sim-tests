# zephyr-sim-tests

Test app collection for validating zephyr-test-server orchestrator behaviors across native_sim and QEMU.

## Layout

- `apps/`: all Zephyr test applications
- `apps/west.yml`: T3 forest-topology manifest (Zephyr `main` + imported modules)
- `build_all.sh`: builds all app/board combinations that apply

## Initialize A West Workspace

Because the manifest file is inside `apps/`, initialize west with `--mf apps/west.yml`.

```bash
west init -m https://github.com/beriberikix/zephyr-sim-tests --mf apps/west.yml zephyr-sim-workspace
cd zephyr-sim-workspace
west update
```

## Build Everything

From repository root:

```bash
./build_all.sh
```

Build outputs are placed under:

- `builds/<app>/<board_slug>/`

where `/` in board names is replaced with `_`.

## Boards Covered

- `native_sim`
- `native_sim/native/64`
- `qemu_cortex_a53`
- `qemu_kvm_arm64`

## App Groups

- Tier 1: `hello_world`, `exit_codes`, `ztest_pass`, `ztest_fail`
- Tier 2: `infinite_loop`, `delayed_exit`, `slow_output`
- Tier 3 (native_sim options): `rt_timing`, `seed_rng`, `rtc_check`, `testargs_echo`
- Tier 4 (networking): `tcp_echo_server`, `net_disabled`
- Tier 5 (QEMU): `qemu_basic`, `qemu_smp`, `qemu_gdb_halt`
- Tier 6 (interactive shell): `shell_basic` (serial shell with a simple `ping` command)
