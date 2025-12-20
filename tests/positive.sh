echo "\n=======================\nПозитивные тесты\n=======================\n"

# 1
echo "Ввод: for (i = 0; i < 10; i++) print(i)"
./build/src/transpiler << 'EOF'
2
for (i = 0; i < 10; i++) print(i)
EOF

echo "\n======================="

# 2
echo "for (i = -10; i < 20; i++) print(i++)" >> input.txt
echo "Ввод: for (i = -10; i < 20; i++) print(i++)"
./build/src/transpiler << 'EOF'
1
input.txt
for (i = -10; i < 20; i++) print(i++)
EOF
rm input.txt

echo "\n======================="

# 3
echo "Ввод: for (i = 0; i < 10; i++) for (j = 0; j < i; j++) print(i) print(j)"
./build/src/transpiler << 'EOF'
2
for (i = 0; i < 10; i++) for (j = 0; j < i; j++) print(i) print(j)
EOF

echo "\n======================="

# 4
echo "Ввод: for (i = 0; i < 10; i++) for (j = 0; j < i; j++) print(i) print()"
./build/src/transpiler << 'EOF'
2
for (i = 0; i < 10; i++) for (j = 0; j < i; j++) print(i) print()
EOF

echo "\n======================="
