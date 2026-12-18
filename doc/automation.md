# Automation

The recommended initial installation uses a programmer and a full original Flash
backup. See the [flashing notes](flashing.md).

## Existing RTLPlayground devices

The firmware updater checks the image and device identity, uploads a standard
firmware image and waits for the device to return. The switch needs at least
1 MiB of Flash for update staging. It prompts for the password when
`RTLP_PASSWORD` is not set.

```sh
python3 tools/fwupdate.py "$SWITCH_IP" "$FIRMWARE_FILE_PATH"
```

The updater compares the running `pcb_ver` with the embedded board identifier.
After a PCB rename, an older installation can reject the new name or show
a mismatch warning. Check the physical board, variant and [target list](machine_targets.md)
before proceeding. Distinct variants can share the same printed PCB marking.

A connection failure during upload leaves the result unconfirmed. Check the
running version and device status before attempting another update. The updater
also supports a read-only status query when no image is supplied.

```sh
python3 tools/fwupdate.py "$SWITCH_IP"
```

The Web API uses HTTP and an authenticated session cookie. Protect the password
and cookie, and use the management interface only on a trusted network. See the
[HTTP API reference](api.md) for available endpoints and operations that alter
state.
