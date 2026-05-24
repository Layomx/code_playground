# Spigot Algorithm for Pi Calulation

This project is part of my solutions of the challenges from **Modern C**.
It implements the Spigot Algorithm (Rabinowitz & Wagon) to compute $\pi$ digits.

## Characteristics
- **Efficency:** Use only integer arithmetic.
- **Memory:** Dynamic managment using `malloc` to support big amounts of digits.
- **Standard:** Written in C17 trying to follow good coding practices.

## Compilation (Debian/Linux)
Personally I use Debian:
```bash
gcc -std=c17 -Wall -Wextra -O3 -o pi_calc n_digits_pi.c
```
