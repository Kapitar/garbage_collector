#include "memory.h"

static block_t base;
static block_t* free_start = &base;
static block_t* used_start;

/**
 * Search up for a space to insert block in the linked-list (pointers are sorted)
 * Merges the blocks if they are adjacent.
 */
static void add_to_list(block_t* to_add) {
    block_t* cur = free_start;

    while(!(cur < to_add && to_add < cur->next)) {
        if (cur >= cur->next && (cur < to_add || to_add < cur->next))
            break;
        cur = cur->next;
    }

    if (to_add + to_add->size == cur->next) {
        to_add->size += cur->next->size;
        to_add->next = cur->next->next;
    } else {
        to_add->next = cur->next;
    }

    if (cur + cur->size == to_add) {
        cur->size += to_add->size;
        cur->next = to_add->next;
    } else {
        cur->next = to_add;
    }

    free_start = cur;
}