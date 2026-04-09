#!/bin/bash

echo "=== Сборка ==="
make
echo ""

echo "=== Создание файла A ==="
chmod +x create_test_file_A.sh
./create_test_file_A.sh
echo ""

echo "=== Шаг 1: A -> B (sparse) ==="
./myprogram A B

echo "=== Шаг 2: сжатие A и B ==="
gzip -c A > A.gz
gzip -c B > B.gz

echo "=== Шаг 3: распаковка B.gz -> C ==="
gzip -cd B.gz | ./myprogram C

echo "=== Шаг 4: A -> D (блок 100 байт) ==="
./myprogram -b 100 A D

echo ""
echo "=== Результаты stat ==="
echo "========================"

echo "A:"
stat A | grep -E "Size|Blocks"

echo ""
echo "A.gz:"
stat A.gz | grep -E "Size|Blocks"

echo ""
echo "B:"
stat B | grep -E "Size|Blocks"

echo ""
echo "B.gz:"
stat B.gz | grep -E "Size|Blocks"

echo ""
echo "C:"
stat C | grep -E "Size|Blocks"

echo ""
echo "D:"
stat D | grep -E "Size|Blocks"

echo ""
echo "=== Готово! Результаты в result.txt ==="


{
echo "=== ОТЧЁТ ==="
echo "Дата: $(date)"
echo ""
echo "=== Шаги ==="
echo "1. A -> B (sparse файл)"
echo "2. Сжатие A и B в gzip"
echo "3. Распаковка B.gz -> C"
echo "4. A -> D (блок 100 байт)"
echo ""
echo "=== STAT ==="
stat A A.gz B B.gz C D
} > result.txt
