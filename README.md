# elf-parser

Парсер ELF-файлов на C: hex-дамп, заголовок ELF32/ELF64 и дизассемблер RISC-V32.

## Сборка

```sh
make
```

## Использование

```sh
./dump <путь-к-elf-файлу>
```

## Структура

- `src/main.c` — точка входа
- `src/elf-parser.c` — чтение и вывод ELF-заголовка
- `src/hex-dump.c` — hex-дамп
- `src/disasm_rv32.c` — дизассемблер RISC-V32
- `include/` — заголовочные файлы
