# Repository Guidelines

## Project Structure & Module Organization
- `srcs/` holds `main.c`, stack operations, and future solver modules; keep new algorithms modular and reuse shared helpers.
- `includes/` exposes the public API (`stack.h`, `push_swap.h`); mirror structs and function prototypes here before use elsewhere.
- `ft_printf/` contains the custom printf clone plus bundled libft; rebuild `libftprintf.a` when touching its sources.
- `tests/` hosts regression suites; expand with focused unit tests per module to keep functions testable.
- Reference assets live under `checker_linux/` and `en.subject.pdf`; use them to validate solver output and spec alignment.

## Build, Test, and Development Commands
- `make push_swap` builds the primary solver binary; run after modifying sources under `srcs/` or headers.
- `make bonus` reuses core objects to build the checker bonus target; confirm shared code stays norm-compliant.
- `make clean` / `make fclean` / `make re` remove intermediates, binaries, and `libftprintf.a`; use before full rebuilds.
- `cc -Wall -Wextra -Werror -Iincludes tests/test_stack.c srcs/stack.c ft_printf/libftprintf.a -o tests/test_stack` compiles the stack unit test until a dedicated make target exists.
- `./push_swap $(python tests/gen.py 20) | ./checker_linux/checker_linux $(python tests/gen.py 20)` provides a quick smoke run through the reference checker.

## Coding Style & Naming Conventions
- Follow 42 Norminette: tab indent, ≤25-line functions, snake_case identifiers, and wrap near 80 characters.
- Prefix static helpers with their module (e.g., `ops_rotate`); expose only shared APIs via `includes/`.
- Run `norminette srcs includes` before commits to catch styling violations early.

## Testing Guidelines
- Add targeted tests under `tests/`, preferring small, deterministic cases alongside random permutations.
- Treat any `KO` from `checker_linux` as a blocker; investigate before merging.
- Track operation counts against benchmarks (≤700 moves for 100 inputs, ≤5500 for 500) during stress runs.

## Commit & Pull Request Guidelines
- Use Conventional Commits (`feat:`, `fix:`, `test:`, etc.) and keep changes scoped per module (parser, stack, solver, checker, tests).
- PRs should document algorithm choices, covered test cases, and benchmark summaries; attach logs for edge-case fixes.
- Reference relevant tasks or issue trackers and ensure updated docs/tests accompany behavior changes.

## Development Environment Tips
- Assume `ft_printf/` as an external dependency; avoid direct edits without rebuilding the archive.
- Keep `en.subject.pdf` handy when refactoring to confirm solver requirements and constraints.
