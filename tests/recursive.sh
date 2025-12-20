echo "\n=======================\Рекурсивный тест\n=======================\n"

# # 1
# echo "Ввод: for ( ;  ; ) print(1)"
# ./build/src/transpiler << 'EOF'
# 2
# for ( ;  ; ) print(1)
# EOF

# echo "\n======================="

# 2
echo "Ввод: for (i = 0; ; i++) print(i)"
./build/src/transpiler << 'EOF'
2
for (i = 0; ; i++ ) print(i)
EOF
