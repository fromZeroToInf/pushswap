*This project has been created as part of the 42 curriculum by shur.*

# ft_printf

## Description

`ft_printf` is a re-implementation of the C standard library function `printf()`. The goal of the project is to learn how **variadic functions** work in C (`va_start`, `va_arg`, `va_end`) and to build a small, well-structured formatting engine.

The result is a static library, `libftprintf.a`, that provides:

```c
int	ft_printf(const char *format, ...);
```

It writes the formatted output to the standard output and returns the number of characters written (or `-1` on error), just like `printf()`.

**Supported conversions (mandatory part):**

| Conversion | Output |
|---|---|
| `%c` | a single character |
| `%s` | a string (`(null)` for a `NULL` pointer) |
| `%p` | a pointer in hexadecimal, prefixed with `0x` (`(nil)` for `NULL`) |
| `%d` / `%i` | a signed decimal integer |
| `%u` | an unsigned decimal integer |
| `%x` / `%X` | an unsigned hexadecimal integer, lower / upper case |
| `%%` | a percent sign |

**Supported flags (bonus part):** any combination of `-`, `0`, `.` (precision) and the minimum field width for all conversions, as well as `#`, `+` and ` ` (space).

The reference behaviour is glibc on Linux. Undefined combinations (e.g. `%5%` or `%+s`) do not crash; the undefined flags are simply ignored.

## Instructions

### Compilation

```sh
make        # builds libftprintf.a (libft is built through its own Makefile)
make bonus  # same library: the bonus flags are part of the implementation
make clean  # removes object files
make fclean # removes object files and libftprintf.a
make re     # fclean + all
```

The library is compiled with `cc -Wall -Wextra -Werror`, created with `ar`, and contains the objects of `libft` as well, so linking `libftprintf.a` alone is enough.

### Usage

```c
#include "ft_printf.h"

int	main(void)
{
	int	n;

	n = ft_printf("%s has %d chars, address %p, hex %#x\n",
			"hello", 5, (void *)0x2a, 255);
	ft_printf("returned %d\n", n);
	return (0);
}
```

```sh
cc main.c libftprintf.a -o demo && ./demo
```

## Algorithm and data structure

### Overview

Every conversion goes through the same pipeline:

```
ft_printf ── normal character ──► write
    │
    └── '%' ──► read_fmt ──► parse_rule_cleaner ──► type_dispatcher ──► output
                (parse)       (resolve conflicts)    (va_arg + route)
```

`ft_printf` walks through the format string. Plain characters are written immediately. At every `%`, a helper function parses one conversion, writes it and moves the format pointer past it. All writes go directly to `write(1, ...)`, as the subject forbids re-implementing printf's buffer management.

### Data structure: `t_parse_rules`

A conversion is described by one struct:

```c
typedef struct s_struct
{
	int	fill_zero;    // '0' flag
	int	hash;         // '#' flag
	int	left_side;    // '-' flag
	int	precision;    // -1 = no precision, otherwise the value after '.'
	int	sign;         // '+' flag
	int	type;         // conversion character: c s p d i u x X
	int	width;        // minimum field width
	int	whitespace;   // ' ' flag
	int	error;        // unknown conversion or '%' at the end of the string
	int	percent;      // "%%"
}	t_parse_rules;
```

**Why a struct:** parsing and printing are separated. The parser only fills the struct; the printing functions only read it. This keeps each function small (Norm: 25 lines, 4 parameters) and lets every function receive one pointer instead of many separate values. A fresh struct is created for each conversion, so rules never leak from one conversion into the next.

**Why `precision = -1`:** `%d` (no precision) and `%.0d` (precision 0) behave differently for the value 0 (`"0"` vs. `""`), so "no precision" needs its own value.

### Step 1: parsing (`read_fmt`)

A conversion follows a fixed grammar, parsed in four phases:

```
%  [flags]*  [width]  [.[precision]]  type
    -0# +     digits     digits       cspdiuxX
```

- **Flags** may appear in any order and any number of times; each one just switches a field on.
- A `0` directly after `%` is always a flag, because a width never starts with `0`.
- `.` without digits means precision 0.
- An unknown type sets `error`. The raw conversion is then printed as-is, which is what glibc does. The parser never moves past the terminating `'\0'`, so a `%` at the end of the string is safe.

### Step 2: resolving conflicts (`parse_rule_cleaner`)

The C standard defines which flags win and which flags are valid for which conversion. These rules are applied once, before printing:

| Rule | Reason |
|---|---|
| `+` and ` ` → ` ` is ignored | `+` takes precedence |
| `-` and `0` → `0` is ignored | left alignment cannot pad with zeros |
| precision with `d i u x X` → `0` is ignored | precision already produces the leading zeros |
| `+`, ` ` only for `d i`; `#` only for `x X`; `0` only for `d i u x X`; precision only for `d i u x X s` | other combinations are undefined and therefore dropped |

After this step the printing code never has to check for conflicting flags.

### Step 3: fetching the argument (`type_dispatcher`)

`va_arg` needs the exact type the caller passed, so each conversion has its own branch:

| Conversion | `va_arg` type |
|---|---|
| `c` | `int` (default argument promotion) |
| `s` | `char *` |
| `p` | `void *` |
| `d`, `i` | `int` |
| `u`, `x`, `X` | `unsigned int` |

The `va_list` is passed as a pointer (`va_list *`) so that every helper consumes arguments from the same list.

**Numbers are normalised** right after `va_arg` into an absolute value (`unsigned long`) plus a "negative" flag. `d`/`i` go through a `long` first, so that `INT_MIN` can be negated without overflow. With this representation, one single code path prints `d i u x X p`: only the base (10 or 16), the letter case and the prefix differ. `unsigned long` is also large enough for any pointer.

`c` and `s` (and `%%`, `(nil)`) are text: they only need a content, a length and padding.

### Step 4: output

Numbers are printed following this layout, where at most one of the three paddings is non-empty:

```
[spaces]  prefix  [zeros]  [precision zeros]  digits  [spaces]
 no -/0           '0'                                  '-'
```

- **prefix:** `-`, `+`, ` `, `0x` / `0X` (with `#` and a non-zero value), or `0x` for `%p`.
- **precision zeros:** `max(0, precision - number of digits)`.
- **padding:** `max(0, width - max(precision, digits) - prefix length)`.
- With precision 0 and value 0, no digit is printed at all.

All lengths are computed first, then the parts are written from left to right. Digits are written recursively (most significant digit first), which avoids a temporary buffer and works for any width.

Text is simpler: `[spaces] content [spaces]`, where `%s` is cut to the precision. The content is written with its length instead of `strlen`, so `%c` with `'\0'` writes exactly one byte.

## Resources

- `man 3 printf`: conversion specifiers, flags, return value
- `man 3 stdarg`: `va_start`, `va_arg`, `va_copy`, `va_end`

### Use of AI

An AI assistant (Claude) was used during this project:

- **Understanding concepts:** variadic functions and `va_list`, default argument promotions, the exact meaning of each flag, conflict rules between flags, undefined behaviour, glibc-specific outputs (`(nil)`, `(null)`).
- Creating this readme file.
