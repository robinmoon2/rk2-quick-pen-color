# rk2-quick-pen-color

Double tap the screen of a reMarkable 2 with a finger to switch the pen between black and red, without opening the pen menu.

The reMarkable 2 screen is grayscale, so red looks gray on the tablet. The real color shows in the reMarkable apps and in exported pages.

> **Warning:** this is an unofficial modification, based on [xovi](https://github.com/asivery/rm-xovi-extensions). Sync or back up your notes first, and use it at your own risk.

## How it works

```
touchscreen -> app (C) -> /run/xovi-mb -> quick_color.qmd -> pen color changes
```

- `app` reads the touchscreen and detects double taps: two taps less than 0.3 s apart and within about 5 mm of each other.
- It sends the new color to `/run/xovi-mb`, a pipe created by the xovi-message-broker extension.
- `quick_color.qmd` runs inside the reMarkable app, receives the message and sets the color.

## Requirements

- A reMarkable 2 with SSH access. The password is in the tablet's settings, in the copyright and licenses section.
- [Docker](https://www.docker.com/), to build the program.
- A compatible tablet software version. `quick_color.qmd` uses internal names that community extensions use for versions 3.26 to 3.29. Other versions may need changes.

## Install

### 1. Build the program

From the project folder:

```sh
docker compose run --rm --build -v "${PWD}:/out" app sh -c "./entrypoint.sh && cp app /out/app"
```

### 2. Copy the files to the tablet

Download `xovi-arm32.tar.gz` from the [xovi releases](https://github.com/asivery/rm-xovi-extensions/releases) into the project folder. Connect the tablet over USB, then run:

```sh
scp app quick_color.qmd xovi-arm32.tar.gz root@10.11.99.1:/tmp/
ssh root@10.11.99.1
```

### 3. Install on the tablet

Install xovi and turn on the message broker. Skip the first line if you already have xovi.

```sh
tar -xzvf /tmp/xovi-arm32.tar.gz -C /home/root
mv /home/root/xovi/inactive-extensions/xovi-message-broker.so /home/root/xovi/extensions.d/
/home/root/xovi/rebuild_hashtable
```

Install the program and the extension:

```sh
mv /tmp/app /home/root/app
chmod +x /home/root/app
mv /tmp/quick_color.qmd /home/root/xovi/exthome/qt-resource-rebuilder/
```

Make the program start and stop with xovi:

```sh
mkdir -p /home/root/xovi/scripts/post-start /home/root/xovi/scripts/post-stock

cat > /home/root/xovi/scripts/post-start/quick-pen.sh <<'END'
#!/bin/bash
cat > /run/systemd/system/quick-pen.service <<'UNIT'
[Unit]
Description=Double tap to switch pen color

[Service]
ExecStart=/home/root/app
Restart=always
RestartSec=2
UNIT
systemctl daemon-reload
systemctl restart quick-pen
END

cat > /home/root/xovi/scripts/post-stock/quick-pen.sh <<'END'
#!/bin/bash
systemctl stop quick-pen
END

chmod +x /home/root/xovi/scripts/post-start/quick-pen.sh /home/root/xovi/scripts/post-stock/quick-pen.sh
```

### 4. Start it

```sh
/home/root/xovi/start
```

Open a notebook, select a normal pen and double tap with a finger.

**After a reboot**, the tablet returns to its original state. Run `/home/root/xovi/start` again, or install [xovi-tripletap](https://github.com/rmitchellscott/xovi-tripletap) to start xovi by pressing the power button three times. Do not start xovi automatically at boot: its author warns that this can leave the tablet stuck in a restart loop.

**After a tablet software update**, run `/home/root/xovi/rebuild_hashtable` before starting xovi.

## Change the color

In `src/main.c`, set `RED` to another number, then build again:

| Color | Number |
|---|---|
| Black | 0 |
| Gray | 1 |
| White | 2 |
| Blue | 6 |
| Red | 7 |

Update the program on the tablet:

```sh
scp app root@10.11.99.1:/home/root/app.new
ssh root@10.11.99.1 "mv /home/root/app.new /home/root/app && chmod +x /home/root/app && systemctl restart quick-pen"
```

## Troubleshooting

On the tablet:

```sh
systemctl status quick-pen                        # is the program running?
echo 'uswitchColor:7' > /run/xovi-mb              # set red without the program
journalctl -u xochitl -n 50 | grep switchColor    # colors received by the reMarkable app
```

## Uninstall

On the tablet. Check the `rm -rf` path carefully, because your notes are also stored under `/home/root`.

```sh
/home/root/xovi/stock
rm -rf /home/root/xovi
rm /home/root/app
reboot
```

This removes xovi completely, including any other xovi extensions you installed.

## Tests

The tests replay touches recorded on a real tablet (`tests/*.bin`):

```sh
docker compose run --rm test
```

## License

MIT, see [LICENSE](LICENSE).
