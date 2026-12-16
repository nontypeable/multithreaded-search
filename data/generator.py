#!/usr/bin/env python3

import argparse
import os
import random
import string
import sys


def parse_args():
    parser = argparse.ArgumentParser(
        description="Генерирует файл со случайными словами (по одному на строку)."
    )
    parser.add_argument("--output", default="data/words.txt",
                        help="путь к выходному файлу (по умолчанию: data/words.txt)")
    parser.add_argument("--count", type=int, default=1_000_000,
                        help="количество строк (по умолчанию: 1000000)")
    parser.add_argument("--seed", type=int, default=42,
                        help="seed генератора случайных чисел (по умолчанию: 42)")
    parser.add_argument("--min-len", type=int, default=3,
                        help="минимальная длина слова (по умолчанию: 3)")
    parser.add_argument("--max-len", type=int, default=10,
                        help="максимальная длина слова (по умолчанию: 10)")
    parser.add_argument("--alphabet", default=string.ascii_lowercase,
                        help="алфавит, из которого состоят слова (по умолчанию: a-z)")
    parser.add_argument("--inject", default="target",
                        help="подстрока, гарантированно вставленная в одну строку; "
                             "пустая строка отключает вставку (по умолчанию: target)")
    parser.add_argument("--inject-line", type=int, default=None,
                        help="номер строки для вставки, с нуля (по умолчанию: середина файла)")
    return parser.parse_args()


def main():
    args = parse_args()

    if args.count < 1:
        print("error: --count must be >= 1", file=sys.stderr)
        return 1
    if args.min_len < 1 or args.min_len > args.max_len:
        print("error: need 1 <= --min-len <= --max-len", file=sys.stderr)
        return 1
    if not args.alphabet:
        print("error: --alphabet must not be empty", file=sys.stderr)
        return 1

    inject_line = None
    if args.inject:
        inject_line = args.count // 2 if args.inject_line is None else args.inject_line
        if not (0 <= inject_line < args.count):
            print("error: --inject-line must be in [0, count)", file=sys.stderr)
            return 1

    rng = random.Random(args.seed)
    alphabet = args.alphabet

    out_dir = os.path.dirname(args.output)
    if out_dir:
        os.makedirs(out_dir, exist_ok=True)

    with open(args.output, "w", encoding="utf-8", newline="\n") as f:
        for i in range(args.count):
            if inject_line is not None and i == inject_line:
                f.write("xx" + args.inject + "yy\n")
            else:
                length = rng.randint(args.min_len, args.max_len)
                word = "".join(rng.choices(alphabet, k=length))
                f.write(word + "\n")

    print(f"generated {args.count} lines -> {args.output}")
    if inject_line is not None:
        print(f"injected {args.inject!r} at line {inject_line}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
