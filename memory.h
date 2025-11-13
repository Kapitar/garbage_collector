// Block of memory
typedef struct block {
    unsigned int size;
    block_t* next;
} block_t;

#define BLOCK_SIZE sizeof(block_t)
