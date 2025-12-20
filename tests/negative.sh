echo "\n=======================\nНегативные тесты\n=======================\n"

# 1
echo "Ввод: for (i = 0; i < 10; i++) print(10++)"
./build/src/transpiler << 'EOF'
2
for (i = 0; i < 10; i++) print(10++)
EOF

echo "\n======================="

# 2
echo "Ввод: for (i = 0; i < 10; i++) print(notinit)"
./build/src/transpiler << 'EOF'
2
for (i = 0; i < 10; i++) print(notinit)
EOF

echo "\n======================="

# 3
echo "Ввод: for (i = 0; i < 10; i++) for (j = 0; j < i; j++) print(i) print(notinit)"
./build/src/transpiler << 'EOF'
2
for (i = 0; i < 10; i++) for (j = 0; j < i; j++) print(i) print(notinit)
EOF
