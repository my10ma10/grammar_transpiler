# Описание
Лабораторная работа #5 — транслятор-интерпретатор для грамматики цикла *for* на C++

## Автор
*Соколов Никита КМБО-05-23, вариант 13-2-1*

# Грамматика

```bnf
<for_loop> ::= for <brace_expr> <for_loop> print(<print_expr>) | ε 

<brace_expr> ::= (<init_expr>; <cond_expr>; <incr_decr_expr>)

<init_expr> ::= <assignment> <assignment_tail> | ε
<assignment_tail> ::= ',' <assignment> <assignment_tail> | ε
<assignment> ::= V=<operand>
<operand> ::= V | N

<cond_expr> ::= <simple_cond> | ε

<simple_cond> ::= <operand> < <operand>

<incr_decr_expr> ::= V <incr_decr_operator> | ε
<incr_decr_operator> ::= '++' | '--'

<print_expr> ::= V <print_tail> | N
<print_tail> ::= <incr_decr_operator> | ε
```

## Сборка
Для сборки необходимо находится в директории проекта, а также требуется наличие компилятора gcc и cmake

```bash
cmake -S . -B build 
cmake --build build
```

## Запуск тестов
Имеется три файла с тестирующими скриптами:
- `positive.sh` - тесты с ожидаемым верным выводом, проверяющие основые запуски
- `negative.sh` - тесты с ожидаемым неверным выводом
- `recursive.sh` - тесты, проверяющие бесконечный цикл программы; скрипт возможно остановить только вручную (ctrl + c)

```bash
./tests/positive.sh
./tests/negative.sh
./tests/recursive.sh
```

Также можно запустить программу вручную:
```bash
./build/src/transpiler
```


