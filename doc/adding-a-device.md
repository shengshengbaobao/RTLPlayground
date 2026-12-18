# Adding a new device

A device is supported by adding an entry to `machine/machines.json` and a PCB
definition under `machine/pcb/`. The build selects the entry by its `machine`
value, and CI compiles every machine/PCB pair it finds.

To compile for your added device, do:
```
make MACHINE=<MACHINE>
```
## Names
Names are derived from the board, not invented. Using an example device here we can see how
to construct the name.

The example uses `CSCI` as the vendor Name and `SW-425A` as the switch model (these are from
labels on the outside of the device itself/the box it came from/the advert). The other text is from
the PCB inside the casing and the photo shows where this is from.

![PCB](images/S1100W-88T-1SX_SE_PCB_IDENTIFIER.jpg)

- `<PCB_IDENTIFIER>` is `S1100W-88T-1SX_SE V1.05` — the text inside the red box in the picture, even large distances between characters should be represented by a single space.
- `<PCB_DOC_NAME>` is `S1100W-88T-1SX_SE_V1.05`: the identifier with each space replaced by `_`.
- `<MACHINE_PCB>` is `S1100W_88T_1SX_SE_V1_05`: the `PCB_DOC_NAME` with every remaining punctuation character (hyphens, dots, ...) converted to `_`.
- `<MACHINE_PCB_EXT>` is `S1100W_88T_1SX_SE_V1_05__POE`: `<MACHINE_PCB>` plus an extension suffix for an _optional_ add-on; see the later section for details.
- `<MACHINE_MODEL>` is `CSCI SW-425A` — the human-readable vendor and model string shown in the UI.
- `<MACHINE>` is `CSCI_SW_425A`: (`<MACHINE_MODEL>`) in capitals with each run of punctuation and spaces converted to one `_`, trimming leading and trailing separators. This is the name passed to `make MACHINE=...`.

Use the brand followed by the retail model. Use `OEM` for generic designs
or when no brand can be established. Follow the spelling on the
product label or the manufacturer's product page. Preserve the case of
brands such as `iKuai`, `POEPlus`, `keepLINK` and `MiMC`. The device helper
reuses an existing brand's spelling from `machine/machines.json`. For a new
brand it keeps the spelling you enter. Use one spelling across all models.
Include the revision or wiring variant in both names when needed to distinguish
otherwise identical models.
For example, `Lianguo LG-SG5T1 (WEB)` becomes `LIANGUO_LG_SG5T1_WEB`.

Omit vendor prefixes from the PCB identifier and its document and photo paths.
Keep model prefixes printed as part of the board number. Encode a PCB `+` as
`_PLUS` so that `__` remains available for a variant. Document the literal
silkscreen and any differences between variants on the same board page.

After editing the registry manually, run `python3 tools/machine_catalog.py --write`
and update the matching device page and [hardware table](supported_devices.md).
The interactive helper also regenerates the [target index](machine_targets.md).
`make machine_check` checks the naming rules and index before compiling.

### Quick Start
> [!TIP]
> The interactive helper `tools/add_device.py` implements this workflow for you: it derives
> the names from the PCB silkscreen identifier, checks whether the device is already supported,
> then creates the needed files (machine description, board definition, device doc skeleton).
> Run it from the repository root: `python3 tools/add_device.py` (use `-n` for a dry run).

1. Start from your `<PCB_IDENTIFIER>`, not from the printed vendor or model name: those are often misleading, and the same product name can correspond to several different PCBs.
2. Check whether `doc/devices/<PCB_DOC_NAME>.md` exists. If it does, your device is most likely already supported.
   - If you find a doc file that matches your `<PCB_DOC_NAME>` except for punctuation, please file a bug report so we can investigate as this should not happen.
3. If your device's PCB is already covered then reuse the existing definition:
   - run `ls machine/pcb/<MACHINE_PCB>*.c` to list the supported variants and pick the one matching your PCB
   - add an entry to `machine/machines.json` with its target name, model name
     and the name of the matching `machine/pcb/<MACHINE_PCB>.c` or
     `machine/pcb/<MACHINE_PCB_EXT>.c` board definition
   - build with `make MACHINE=<MACHINE> CI=1` and verify on your hardware
   - when everything works, update the documentation and open a pull request.

### Extension suffixes
These are usually additional boards that add functionality to the base model. They are also 
used to clarify differences in the Uplink/10GBE port population on boards where the PCB markings
are insufficient to do so. These are represented by the following suffixes, appended onto the 
`<MACHINE_PCB>` with two `_` (underscores). Additional plugins are appended with a single underscore (`_`).

The current list of suffixes is:
* POE: `POE`
* Reset/VLAN-switch: `VLANSW`
* `LOS51` for the alternate GPIO51 RX_LOS connection
* Special Case[^1]: `UNMANAGED`

Uplink port configurations:
* 1xSFP + 1xRJ45: `1S1C`
* 2xRJ45: `2C`
* For the 8x1-variant: `1C`

For example for `MY_BOARD_V1_0.c` the 1SFP, 1RJ, POE variant would be: `MY_BOARD_V1_0__1S1C_POE.c`

[^1]: This is only used in the situation where it is necessary to disambiguate between a
managed and unmanaged device that share the same PCB but do not share the same pin map. In all cases
the managed switch assumes the base name and the unmanaged has _UNMANAGED appended.

## What a new device consists of

| File | Purpose |
|------|---------|
| `machine/pcb/<MACHINE_PCB>.c` | `MACHINE_CHIPSET` and the `struct machine machine` board definition |
| `machine/machines.json` | machine target, friendly name and PCB source name; the PCB name is shown in the GUI |
| `doc/devices/<PCB_DOC_NAME>.md` and `doc/supported_devices.md` | user-facing documentation |
| `doc/devices/photos/<PCB_DOC_NAME>/` | Directory for holding photos of the devices |

`<MACHINE>` is the machine symbol without its `MACHINE_` prefix, so `MACHINE` is
passed exactly as spelled on the command line: `make MACHINE=BRAND_MODEL_V1_0`
needs an entry with `"machine": "BRAND_MODEL_V1_0"` in `machine/machines.json`.

## Step 1: machine build settings

The Makefile uses `jq` to read the matching `machine`, `friendly_name` and
`pcb` entry from `machine/machines.json`. It passes the model as
`-DFRIENDLY_NAME="..."` to the compiler. `MACHINE_CHIPSET` is read from the
selected PCB source and passed to all translation units. It selects the
default logical port range:
`MACHINE_MIN_PORT` is `0` for RTL8373 and `3` for RTL8372, while
`MACHINE_MAX_PORT` is `8`, the highest logical port index.

The device product string is what the CLI or the Web-Interface prints to
identify the device.

> [!NOTE]
> `machine_name` is a `char[32]` with room for 31 ASCII bytes and the null
> terminator. Longer names fail the build. A direct `PCB=` build displays
> `GENERIC_PCB` as the product name.

## Step 2: the machine description and PCB definition

The `machine/machines.json` registry records each target's name, product name
and PCB source. Keep a separate entry for each product so multiple devices can
share one PCB definition while retaining their own names:

```json
{
  "machine": "BRAND_MODEL_V1_0",
  "friendly_name": "Brand Model V1.0",
  "pcb": "MY_BOARD_1_0"
}
```

The `pcb` value is the PCB source basename without `.c`. The Makefile passes
the model string with `-DFRIENDLY_NAME`, so it is available to all translation
units.

`machine/pcb/<MACHINE_PCB>.c` defines the board selected by the registry entry.
Several machine targets can share the same definition. If there is no matching
board, use a similar existing definition as a starting point and verify the
port mapping, SFP wiring, LEDs and other board signals against the hardware.

The struct should contain important comments such as the LED colour and
port-type as shown in the following example and nothing else:

When a port is unused mark that location with `NOP`.
When the serdes is unused, mark it with `.sds_settings[sds].usage = SDS_UNUSED`.

Serdes `usage` has many mode:
- `SDS_UNUSED`: When the serdes is unused.
- `SDS_SFP`: Serdes is connected to a SFP-cage, see `struct sfp_port`.
- `SDS_FIXED_LINK`: Serdes is connected to a other chip eg RTL8372, see `struct fixed_link`.
  Please use FIXED_LINK-macro `FIXED_LINK(sds_mode)`.
- `SDS_EPHY`: When connected to an external PHY, see `struct ephy`.
  For the supported PHYs there are macros to simplify the init.
  - RTL8224: `EPHY_RTL8224(pin_reset)`
  - EPHY_RTL8221B: `EPHY_RTL8221B(phy_address, pin_reset)`
    `phy_address` probbely `0`, use `PHY_ADDR_RTL8221B_DEFAULT`-define.
  - EPHY_RTL8261BE: `RTL8261BE(phy_address, pin_reset, settings_ptr)`
    Use on top of the machine-struct the EPHY_RTL8261BE settings.
```c
#include "rtl837x_phy.h"

__code const struct phy_settings_rtl8261be rtl8261be_settings = {
	.serdes_hso_inv = <bool-value>,
	.serdes_hsi_inv = <bool-value>,
};
```


```c
#include "machine_defs.h"
#include "rtl837x_phy.h"

__code const struct phy_settings_rtl8261be rtl8261be_settings = {
	.serdes_hso_inv = false,
	.serdes_hsi_inv = true,
};

__code const struct machine machine = {
	MACHINE_COMMON_SETTING,
	.log_to_phys_port = {NOP, NOP, NOP, 5, 1, 2, 3, 4, 6},
    // Left port
    .sds_settings[0] = EPHY_RTL8261BE(MAC_SDS0, GPIO_NA, rtl8261be_settings),
    // SFP port
    .sds_settings[1].usage = SDS_SFP,
    .sds_settings[1].sds_settings_t.sfp.pin_detect = GPIO38,
    .sds_settings[1].sds_settings_t.sfp.pin_los = GPIO_NA,
    .sds_settings[1].sds_settings_t.sfp.pin_tx_disable = GPIO_NA,
    .sds_settings[1].sds_settings_t.sfp.i2c = I2CBUS( GPIO39_I2C_SDA4, GPIO40_I2C_SCL3_MDC1 ),
	.reset_pin = GPIO54_ACL_BIT2_EN,
	.high_leds = { .mux = LED_27 | LED_29, .enable = LED_28_SYS | LED_29 },
	.port_led_set = { 0, 0, 0, 1, 0, 0, 0, 0, 1},
	.led_sets = {
		{   /* RJ45: Green LED */
			 LEDS_10G | LEDS_1G | LEDS_100M | LEDS_10M | LEDS_ACT | LEDS_LINK,
			0,
			/* Amber LED */
			LEDS_2G5 | LEDS_LINK | LEDS_ACT,
			0
		}, { /* SFP PORT: SINGLE GREEN LED */
			LEDS_10G | LEDS_2G5 | LEDS_1G | LEDS_100M | LEDS_10M | LEDS_ACT | LEDS_LINK,
			0,
			0,
			0,
		},
	},
};
```

`MACHINE_COMMON_SETTING` (from `machine_defs.h`) initializes `machine_name` and
`isRTL8373` from `FRIENDLY_NAME` and `MACHINE_CHIPSET`. Keep this initializer
first. The build derives `MACHINE_MIN_PORT` and `MACHINE_MAX_PORT` from the
nine literal entries in `log_to_phys_port`. Use each panel number from 1 to N
once, in the order wired to the MACs. Mark unused positions at either end
with `NOP`. The port loops require a contiguous range of populated MACs.
Both normal builds and `machine_check` reject gaps and duplicate numbers.

### Fields

| Field | Meaning |
|-------|---------|
| `MACHINE_COMMON_SETTING` | expands to `machine_name` (`FRIENDLY_NAME`) and `isRTL8373` (`1` for `RTL8373`, `0` for `RTL8372`) |
| `log_to_phys_port[9]` | logical port (0-based index) → physical front-panel port number |
| `sds_settings[2]` | per-serdes settings, 0 = serdes 0 = MAC 3, 1 = serdes 1 = MAC 8 |
| `reset_pin` | GPIO of the reset button, `GPIO_NA` if unpopulated |
| `high_leds` | mux/enable for the LED pins 27–29 (`LED_27`, `LED_28_SYS`, `LED_29`) |
| `port_led_set[9]` | which LED set (0–3) each logical port uses |
| `led_sets[4][4]` | Each port can have up to 4 GPIO output pins assigned. 4 sets of LEDs with 4 LED-conditions per set; the conditions define which GPIO pins become active for a port given a port link-state. Which LEDs are then enabled depends on the wiring of the pins to up to 3 LEDs for that port, which can make a logical combination of the 4 LED output-pins. |
| `led_mux_custom` / `led_mux[28]` | `1` plus the 28 mux values when the stock LED muxing does not fit the board |
| `mac_flash_offset` | flash offset of the factory MAC address, omit or `0` if the board does not store one |
| `mdi_cfg` | RTL8372 copper pair polarity for physical ports 1–4, set with `MDI_CFG()`. Omit for the default `0xc`. |
| `gpio_exp` | a PCA9555-style I2C GPIO expander, see below; omit if the board has none |

The port LED switch controls pads 0–27, including SFP indicators. A single
SYS or PWR lamp stays on during normal operation. If the product has both
lamps, set `"separate_sys_led": true` on its entry in `machine/machines.json`.
This selects the hardware slow blink for SYS and leaves PWR on. Check the
actual panel because products sharing a PCB can have different indicators.
Omit the field if the wiring is unknown. A direct `PCB=` build uses the
slow blink only when every registered product on that PCB requests it.

Each `struct sfp_port` entry holds `pin_detect`, `pin_los`, `pin_tx_disable`,
and `i2c` (built with `I2CBUS(sda, scl)`,
or `GPIO_NA`-based values where a cage has no such pin).

Some boards wire the SFP and reset button signals to an I2C GPIO expander
instead of SoC GPIOs. Describe it with `.gpio_exp = { .addr, .i2c, .out, .dir }`:
its 7-bit I2C address, the `I2CBUS()` it sits on, and the output (registers
2/3) and direction (registers 6/7, bit set = input) values written at boot.
Its pins are `GPIO_EXP(n)`, with P0.x as `n = x` and P1.x as `n = 8 + x`, and
can be used for `pin_detect`, `pin_los`, `pin_tx_disable` and `reset_pin`.
Take the boot values from the stock firmware, so pins the board uses for
something else keep their stock levels.

`I2CBUS(...)` only accepts the pin pairs listed in `machine_defs.h`. A wrong
pair is caught at compile time: SDCC reports
`error 176: sizeof applied to an incomplete type` pointing at the offending
`.i2c` line, because the macro deliberately turns an invalid bus number into an
array of size 0.

> [!TIP]
> Instead of guessing the `led_sets` and `led_mux` of a new definition, extract
> them from the **stock** firmware *before* you flash: run
> `tools/led_gpio_utils/dec_leds_from_rtl837x_uart.py` against the switch while
> it still has its original firmware. It reads the LED registers over the
> console and prints `.led_mux`, `.led_sets` and the set each port uses,
> formatted to paste into the board definition. This has to happen first because
> RTLPlayground overwrites these registers at boot with the values from the
> build that is flashed, so once it is running they no longer show the vendor
> settings. See `tools/led_gpio_utils/README.md` for the options (`-p` port,
> `--gpio`, ...).

### Reusing an existing definition

When devices use the same PCB and wiring, their entries in
`machine/machines.json` can refer to the same `pcb` value. Maintain the port,
SFP, LED and board initialization settings in that shared PCB definition.
Confirm the physical board and variant before selecting the definition.

For example, `FOXNEO_FNS_1200`, `HISOURCE_HI_K0402WS_V3_0` and
`MIMC_D4S2TX_P` each select `PCB_K0402W_V3_0`. The [machine target list](machine_targets.md)
shows the current assignments. A change to a shared PCB definition affects
every target that selects it. Document the validation scope for each device.

Existing separately named PCB definitions may use symlinks when they share the
same implementation. Preserve distinct definitions when their wiring differs.

### Custom initialization

When a PCB needs custom initialization, define its `machine_custom_init()`
hook with `MACHINE_CUSTOM_INIT(body)` at the end of
`machine/pcb/<MACHINE_PCB>.c`. The macro places the hook in `BANK2`. If no
custom initialization is needed, omit the macro; the Makefile links a default
empty hook. Do not add `#pragma constseg BANK2` here: default constants and the
machine descriptor reside in the fixed `HOME` area so they can be read from
every code bank.

The hook is compiled with the PCB definition, so every machine that includes
that PCB source uses the same initialization.

A PCB needing a PHY or SerDes hook can declare its capabilities in
`machine/pcb/<MACHINE_PCB>.h`. The build selects this header from the
resolved PCB source for both machine and direct PCB builds. Implement
`machine_phy_init(mac)` or `machine_serdes_config(sds, mode)` in that
PCB source. Keep per-board register tables there. The per-machine
`profile_header` still selects early boot settings independently.

## Step 3: build and verify

```
make MACHINE=BRAND_MODEL_V1_0 CI=1
```

The generated flash image appears under `output/BRAND_MODEL_V1_0/` as
`rtlplayground-<version>-BRAND_MODEL_V1_0.bin`.
An unknown or empty `MACHINE` fails before anything is compiled.

Then run the checks CI runs:

```
make machine_check    # compiles every selected PCB and any default init hook it needs
make -C test          # host-side unit tests
```

`make machine_check` checks every entry in `machine/machines.json`, so a new
target is included automatically after the index is regenerated. The workflow in
`.github/workflows/build.yml` checks the registry on pushes and pull
requests. On the default branch it builds and publishes images for every
entry. Other branches and pull requests compile representative 4+2 and 8+1
boards.

A successful compile only proves the definition is syntactically valid. The
actual behaviour — port numbering, SFP detection, LEDs — has to be confirmed on
hardware, and the console commands (`port`, `stat`, `sfp`, `leds`) are the
tools for that.

## Step 4: documentation

Document a new profile when it is added. State clearly whether each claim is
based on the source, a build, a factory image or a hardware test. Update the
results as testing progresses:

1. Add a row to the table in [Supported devices](supported_devices.md).
   Keep the table sorted by brand and then model, both case insensitive.
   Run `python3 tools/check_device_docs.py` to check the product, board link
   and target against the registry.
2. Add `doc/devices/<PCB_DOC_NAME>.md` describing the board, the build target
   (`make MACHINE=BRAND_MODEL_V1_0`), what works and what is unverified, plus
   available photos and the PCB silkscreen marking.
   When available, useful photos include: the front and reverse of the PCB and should be
   as straight as possible and croppped to show just the PCB; front of the device.
   The rear of the device is only necessary if it has a switch or power-port, other
   photos such as the label are not required.
   The file sizes should be a maximum of 4MB, jpeg format.
   If there is a specific detail that needs to be visible
   it is acceptable to include another photo zoomed into the detail.
   If the device has an internal power supply, it is critical that a warning is
   added to the documentation regarding the danger such as:

> [!CAUTION]
> This device contains a mains voltage power supply, which is a potentially lethal hazard. Even after the device is unplugged, high-voltage capacitors can remain charged afterward and may still shock you. Do not attempt to open/disassemble a mains powered device unless you understand how to do so safely.


3. If the board shares a PCB with other revisions, follow
   [the keepLINK example](devices/2M-PCB43-V2.1.md) and document which `MACHINE` to pick for
   which silkscreen.

### Identifying the CPU variant

Use the read-only console command below to distinguish the CPU variants:

```text
regget 4
```

| Register 0x0004 value | CPU |
|---|---|
| `0x83720000` | RTL8372 |
| `0x83727000` | RTL8372N |
| `0x83730000` | RTL8373 |
| `0x83737000` | RTL8373N |

Record the identified CPU in the device documentation. These values identify
only the CPU variant; document PHY and flash-chip models separately when verified.

Note:
The RTL8372 is always paired with the RTL8224 whereas
the RTL8372N is always paired with the RTL8224N
