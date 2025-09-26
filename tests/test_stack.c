/* test_stack.c */
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* 既存ヘッダがあれば優先して使う */
#if __has_include("stack.h")
# include "stack.h"
#elif __has_include("push_swap.h")
# include "push_swap.h"
#else
/* ヘッダが無い場合の最小限プロトタイプ宣言 */
typedef struct s_node
{
	int				value;
	struct s_node	*next;
	struct s_node	*prev;
}					t_node;

typedef struct s_stack
{
	t_node			*head;
	int				size;
}					t_stack;

t_stack				*init_stack(void);
void				free_stack(t_stack *s);
void				stack_append(t_stack *s, int value);
void				push_stack(t_stack *s, int value);
#endif

#define ASSERT(cond)                                                                \

	do                                                                              \
	{                                                                               \
		if (!(cond))                                                                \
		{                                                                           \
			fprintf(stderr, "ASSERT FAIL: %s:%d: %s\n", __FILE__, __LINE__,
				#cond); \
			return (1);                                                               \
		}                                                                           \
	} while (0)

static int	check_invariants(const t_stack *s)
{
	const t_node	*p = s->head;
	int				cnt;

	if (s->size == 0)
		return (s->head == NULL);
	if (s->size == 1)
	{
		if (!s->head)
			return (0);
		if (s->head->next != s->head)
			return (0);
		if (s->head->prev != s->head)
			return (0);
		return (1);
	}
	/* size >= 2 ⇒ 環を一周して size に一致することを確かめる */
	cnt = 0;
	do
	{
		if (!p || !p->next || !p->prev)
			return (0);
		if (p->next->prev != p)
			return (0);
		if (p->prev->next != p)
			return (0);
		p = p->next;
		cnt++;
		if (cnt > 100000)
			return (0); /* 逸走防止 */
	} while (p != s->head);
	return (cnt == s->size);
}

static int	values_match_forward(const t_stack *s, const int *arr, int n)
{
	const t_node	*p = s->head;

	/* head から next 方向に n 個の値が arr と一致するか */
	if (s->size != n)
		return (0);
	if (n == 0)
		return (s->head == NULL);
	for (int i = 0; i < n; i++)
	{
		if (!p)
			return (0);
		if (p->value != arr[i])
			return (0);
		p = p->next;
	}
	return (1);
}

static int	test_empty_init(void)
{
	t_stack	*a;

	a = init_stack();
	ASSERT(a != NULL);
	ASSERT(a->size == 0);
	ASSERT(a->head == NULL);
	ASSERT(check_invariants(a));
	free_stack(a);
	return 0;
}

static int	test_append_preserves_argv_order(void)
{
	int		in[] = {2, 1, 3};
	t_stack	*a;

	/* argv: ./push_swap 2 1 3 ⇒ top=2 を期待
		stack_append を左→右で呼べば top は 2 のまま */
	a = init_stack();
	ASSERT(a);
	stack_append(a, in[0]);
	stack_append(a, in[1]);
	stack_append(a, in[2]);
	ASSERT(check_invariants(a));
	ASSERT(values_match_forward(a, in, 3)); /* 2,1,3 の順で巡回 */
	free_stack(a);
	return 0;
}

static int	test_push_stack_needs_reverse_input(void)
{
	int		in[] = {2, 1, 3};
	int		rev[] = {2, 1, 3};
	t_stack	*a;

	/* push_stack は「トップに積む」動作。
		argv を右→左で積むと top=2 を満たす。 */
	a = init_stack();
	ASSERT(a);
	/* 右→左: 3,1,2 の順で push_stack すれば top は 2 */
	push_stack(a, 3);
	push_stack(a, 1);
	push_stack(a, 2);
	ASSERT(check_invariants(a));
	ASSERT(values_match_forward(a, rev, 3)); /* 2,1,3 を期待 */
	free_stack(a);
	return 0;
}

static int	test_singleton_and_growth(void)
{
	t_stack	*a;

	a = init_stack();
	ASSERT(a);
	stack_append(a, 42);
	ASSERT(a->size == 1);
	ASSERT(check_invariants(a));
	ASSERT(a->head->value == 42);
	stack_append(a, 7);
	ASSERT(a->size == 2);
	ASSERT(check_invariants(a));
	/* head は 42 のまま、next が 7 になる想定 */
	ASSERT(a->head->value == 42);
	ASSERT(a->head->next->value == 7);
	free_stack(a);
	return 0;
}

static int	test_rotate_primitives(void)
{
	int		in[] = {10, 20, 30, 40};
	t_stack	*a;
	int		r1[] = {20, 30, 40, 10};

	/* ra/rra 相当の head 移動が O(1) で破綻しないかを見る */
	a = init_stack();
	ASSERT(a);
	for (int i = 0; i < 4; i++)
		stack_append(a, in[i]);
	ASSERT(check_invariants(a));
	/* ra: head=next */
	if (a->size > 1)
		a->head = a->head->next;
	ASSERT(values_match_forward(a, r1, 4));
	ASSERT(check_invariants(a));
	/* rra: head=prev */
	if (a->size > 1)
		a->head = a->head->prev;
	ASSERT(values_match_forward(a, in, 4));
	ASSERT(check_invariants(a));
	free_stack(a);
	return 0;
}

int	main(void)
{
	int	rc;
		const char *name;
		int (*fn)(void);
	int	nt;
	int	r;

	rc = 0;
	struct
	{
	} tests[] = {
		{"empty_init", test_empty_init},
		{"append_preserves_argv_order", test_append_preserves_argv_order},
		{"push_stack_needs_reverse_input", test_push_stack_needs_reverse_input},
		{"singleton_and_growth", test_singleton_and_growth},
		{"rotate_primitives", test_rotate_primitives},
	};
	nt = (int)(sizeof(tests) / sizeof(tests[0]));
	for (int i = 0; i < nt; i++)
	{
		r = tests[i].fn();
		if (r)
		{
			fprintf(stderr, "FAIL: %s\n", tests[i].name);
			rc = r;
		}
		else
		{
			printf("PASS: %s\n", tests[i].name);
		}
	}
	return rc;
}
