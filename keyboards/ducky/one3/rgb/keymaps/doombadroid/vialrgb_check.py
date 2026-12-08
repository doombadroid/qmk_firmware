#!/usr/bin/env python3
"""Check the VialRGB handler in keymap.c by talking to the keyboard the way OpenRGB 1.1's "QMK VialRGB" driver does
(Controllers/QMKController/QMKVialRGBController). Shows red for 2 s in Direct mode, then puts the previous mode back.
Nothing here writes the keyboard's EEPROM."""
import glob, os, select, struct, time

dev = next('/dev/' + os.path.basename(h) for h in glob.glob('/sys/class/hidraw/hidraw*')
           if '00003233:00002108' in open(h + '/device/uevent').read()
           and open(h + '/device/report_descriptor', 'rb').read(3) == b'\x06\x60\xff')
fd = os.open(dev, os.O_RDWR)

def cmd(*b):
    os.write(fd, bytes([0]) + bytes(b).ljust(32, b'\0'))
    assert select.select([fd], [], [], 1.0)[0], f'no reply to {bytes(b[:2]).hex()}'
    return os.read(fd, 64)

assert cmd(0x01)[2] >= 9, 'VIA protocol'
vial = cmd(0xFE, 0x00)
assert struct.unpack_from('<I', vial)[0] >= 4 and vial[12] & 1, f'Vial id / VialRGB flag: {vial.hex()}'
assert cmd(0x08, 0x40)[2:5] == bytes([1, 0, 255]), 'VialRGB info'

ids, gt = [0], 0  # OpenRGB's CmdGetSupportedEffects loop
while gt != 0xFFFF:
    for v in struct.unpack_from('<15H', cmd(0x08, 0x42, *struct.pack('<H', gt)), 2):
        gt = v
        if v == 0xFFFF: break
        ids.append(v)
assert ids == list(range(45)), f'effect ids must be dense 0..44: {ids}'

n = struct.unpack_from('<H', cmd(0x08, 0x43), 2)[0]
assert n == 114, n
leds = [cmd(0x08, 0x44, *struct.pack('<H', i))[2:7] for i in range(n)]
keyed = [(l[3], l[4]) for l in leds if l[3] != 0xFF]
assert len(keyed) == 110 and len(set(keyed)) == 110 and all(r < 8 and c < 16 for r, c in keyed), 'LED matrix positions'
assert leds[0][:2] == bytes([5, 5]) and (leds[0][3], leds[0][4]) == (0, 0), 'LED 0 = Esc'

mode = cmd(0x08, 0x41)[2:8]  # id, speed, h, s, v
assert mode[0] in ids and mode[1] == 0, mode.hex()
assert cmd(0x08, 3, 2)[:3] == bytes([0x08, 3, 2]), 'VIA rgb_matrix channel still answers'
assert cmd(0x08, 0x45)[0] == 0xFF, 'unknown sub-id stays unhandled'

cmd(0x07, 0x41, 1, 0)  # Direct
assert cmd(0x08, 0x41)[2] == 1
t = time.time()
for i in range(0, n, 9):  # one OpenRGB frame: 13 packets of 9 LEDs, h s v
    cmd(0x07, 0x42, *struct.pack('<HB', i, min(9, n - i)), *([0, 255, 255] * 9))
frame = time.time() - t
after = cmd(0x08, 0x41)[2:8]
assert after[2:] == mode[2:], 'Direct must not change speed/hsv'
time.sleep(2)
cmd(0x07, 0x41, *mode)  # back to the previous mode
assert cmd(0x08, 0x41)[2:8] == mode
print(f'OK on {dev}: 45 effects, {n} LEDs, mode {mode[0]}, direct frame {frame * 1000:.0f} ms ({1 / frame:.0f} fps)')
