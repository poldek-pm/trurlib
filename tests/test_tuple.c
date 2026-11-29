/*
  A tuple holds more elements than 16 bits count: poldek keeps one for
  each directory of a package in its file list.
*/
#include <stdio.h>
#include <stdlib.h>

#include "nmalloc.h"
#include "ntuple.h"
#include "n_check.h"

#define NELEM 70000

START_TEST(test_tuple_large)
{
    tn_tuple *tu = n_tuple_new(NULL, NELEM, NULL);
    int i;

    expect_int(n_tuple_size(tu), NELEM);
    expect_null(n_tuple_nth(tu, NELEM - 1));
    for (i = 0; i < NELEM; i++)
        n_tuple_set_nth(tu, i, (void *)(long)(i + 1));
    expect_int((long)n_tuple_nth(tu, 0), 1);
    expect_int((long)n_tuple_nth(tu, NELEM - 1), NELEM);
    n_tuple_free(NULL, tu);
}
END_TEST

START_TEST(test_tuple_large_copy)
{
    void **data = n_malloc(NELEM * sizeof(*data));
    tn_tuple *tu;
    int i;

    for (i = 0; i < NELEM; i++)
        data[i] = (void *)(long)(i + 1);
    tu = n_tuple_new(NULL, NELEM, data);
    n_free(data);
    expect_int(n_tuple_size(tu), NELEM);
    expect_int((long)n_tuple_nth(tu, NELEM - 1), NELEM);
    n_tuple_free(NULL, tu);
}
END_TEST

struct item {
    int key;
    int seq;
};

static int item_cmp(const struct item *a, const struct item *b)
{
    return a->key - b->key;
}

/* equal keys keep their order, as in n_array_sort() */
START_TEST(test_tuple_sort_stability)
{
    struct item items[200];
    tn_tuple *tu = n_tuple_new(NULL, 200, NULL);
    int i;

    for (i = 0; i < 200; i++) {
        items[i].key = (200 - i) % 7;
        items[i].seq = i;
        n_tuple_set_nth(tu, i, &items[i]);
    }

    n_tuple_sort_ex(tu, (t_fn_cmp)item_cmp);

    for (i = 1; i < 200; i++) {
        const struct item *prev = n_tuple_nth(tu, i - 1);
        const struct item *it = n_tuple_nth(tu, i);

        fail_unless(prev->key <= it->key, "not sorted at %d", i);
        if (prev->key == it->key)
            fail_unless(prev->seq < it->seq, "not stable at %d", i);
    }
    n_tuple_free(NULL, tu);
}
END_TEST

START_TEST(test_tuple_sort_small)
{
    struct item item = { 1, 0 };
    tn_tuple *tu = n_tuple_new(NULL, 0, NULL);

    n_tuple_sort_ex(tu, (t_fn_cmp)item_cmp);
    expect_int(n_tuple_size(tu), 0);
    n_tuple_free(NULL, tu);

    tu = n_tuple_new(NULL, 1, NULL);
    n_tuple_set_nth(tu, 0, &item);
    n_tuple_sort_ex(tu, (t_fn_cmp)item_cmp);
    fail_unless(n_tuple_nth(tu, 0) == &item, "lost the only item");
    n_tuple_free(NULL, tu);
}
END_TEST

NTEST_RUNNER("tuple", test_tuple_large, test_tuple_large_copy,
             test_tuple_sort_stability, test_tuple_sort_small);
