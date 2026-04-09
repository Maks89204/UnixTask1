#!/bin/bash

SIZE=$((4 * 1024 * 1024 + 1))


head -c $SIZE /dev/zero > A


printf '\x01' | dd of=A bs=1 seek=0 conv=notrunc status=none
printf '\x01' | dd of=A bs=1 seek=10000 conv=notrunc status=none
printf '\x01' | dd of=A bs=1 seek=$((SIZE - 1)) conv=notrunc status=none

echo "Файл A создан: размер $SIZE байт"
