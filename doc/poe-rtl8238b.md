# KP-9000-9XHPML-X V3.1 PoE

The PoE variant of the keepLINK KP-9000-9XHPML-X V3.1 has two Realtek RTL8238B
controllers on I²C bus 0 at addresses `0x20` and `0x21`. The firmware image for
the controllers is volatile and loads at switch boot. Confirm the controller
type and the board revision before using the PoE build.

Extract the 8,028-byte controller program from a matching factory Flash dump
and provide it as a build input.

```sh
python3 tools/poe/extract_rtl8238b_image.py factory.bin --output rtl8238b.fw
make CI=1 MACHINE=KEEPLINK_KP_9000_9XHPML_X_V3_1 PSE_IMAGE=rtl8238b.fw
```

The build verifies SHA-256
`401d91bd543feb573ef9ecb99644c456c6f382cecbfcc346ffe89ea4f0d5676b`.
Only builds with `PSE_IMAGE` initialize the controller and expose PoE controls.
The **Ports** page shows the enabled state and estimated power while the
port is supplying a device. The console commands are `poe port <1-8> on`
and `poe port <1-8> off`. Save to Flash to retain port settings after reboot.
At startup, automatic detection is enabled only on ports permitted by the
saved configuration. Ports without a saved override default to enabled.

[Upstream driver and hardware report](https://github.com/RTLPlayground/firmware/pull/265)
