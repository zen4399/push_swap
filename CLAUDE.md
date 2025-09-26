# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Commands

### Build Commands
- `make push_swap` - Build the primary solver binary
- `make bonus` - Build the checker bonus target
- `make clean` - Remove intermediate object files
- `make fclean` - Remove all generated files including binaries and `libftprintf.a`
- `make re` - Clean rebuild (equivalent to `make fclean` then `make`)

### Testing Commands
- `cc -Wall -Wextra -Werror -Iincludes tests/test_stack.c srcs/stack.c ft_printf/libftprintf.a -o tests/test_stack` - Compile stack unit tests
- `./push_swap $(python tests/gen.py 20) | ./checker_linux/checker_linux $(python tests/gen.py 20)` - Quick smoke test through reference checker
- `norminette srcs includes` - Check code style compliance with 42 Norminette

## Architecture

This is a 42 School push_swap project implementing a stack sorting algorithm with specific operation constraints.

### Core Data Structures
- `t_node`: Doubly-linked list node with `value`, `next`, `prev` pointers
- `t_stack`: Stack wrapper with `head` pointer and `size` counter
- Operations are performed on two stacks (stack_a and stack_b) using only allowed operations: `sa/sb/ss`, `pa/pb`, `ra/rb/rr`, `rra/rrb/rrr`

### Module Organization
- `srcs/`: Contains main.c, stack operations, parser, and solver modules
- `includes/`: Public API headers (`stack.h`, `push_swap.h`)
- `ft_printf/`: Custom printf implementation with bundled libft
- `tests/`: Unit tests and regression suites
- `practice/`: Learning materials and exercises

### Algorithm Strategy
The solver uses different strategies based on input size:
- `n ≤ 3`: Hardcoded swap/rotate sequences
- `4 ≤ n ≤ 5`: Move minimum to stack_b, sort remaining 3, then restore
- `n > 5`: Binary radix sort on compressed indices, or chunk-based greedy push for larger datasets (≥100)

### Performance Benchmarks
- 3 elements: ≤3 operations
- 5 elements: ≤12 operations
- 100 elements: ≤700 operations
- 500 elements: ≤5500 operations

### Code Style
Follow 42 Norminette standards: tab indentation, ≤25-line functions, snake_case identifiers, ~80 character line limit.

### Dependencies
The project uses a custom `ft_printf` library located in `ft_printf/` which must be built as `libftprintf.a` before linking with main project files.