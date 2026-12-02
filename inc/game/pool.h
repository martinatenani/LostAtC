#ifndef POOL_H
#define POOL_H

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

#define POOL_MAX_SLOTS 20
#define POOL_SLOT_ITEM_SIZE 128
/// @brief Define a static pool structure that can hold a fixed number of items of a specified size. 
///A pool of this type could be implemented with a macro, to avoid using void* types.
typedef struct{
    uint8_t data[POOL_MAX_SLOTS * POOL_SLOT_ITEM_SIZE]; //allocate enough space
    bool active[POOL_MAX_SLOTS]; //track which slots are active
    size_t capacity;
    size_t item_size; //pass also the size of the items
}StaticPool;

/// @brief Initialize a static pool with the specified capacity and item size.
/// @param pool the static pool to initialize
/// @param capacity the maximum number of items the pool is holding
/// @param item_size the size of each item in the pool
void pool_init(StaticPool* pool, size_t capacity, size_t item_size);

/// @brief Acquire a slot from the static pool. The first unused.
/// @param pool the static pool to acquire from
/// @param out_index a pointer to store the index of the acquired slot
/// @return a pointer to the acquired slot, or NULL if no slots are available
void* pool_acquire(StaticPool* pool, size_t* out_index);

/// @brief Release a slot back into the static pool.
/// @param pool the static pool to release into
/// @param index the index of the slot to release
void pool_release(StaticPool* pool, size_t index);

/// @brief Get a pointer to the item at the specified index.
/// @param pool the static pool to access
/// @param index the index of the item to retrieve
/// @return a pointer to the item, or NULL if the index is invalid
void* pool_get(StaticPool* pool, size_t index);

/// @brief Get a pointer to the item at the specified index.
/// Safer version.
/// @param pool the static pool to access
/// @param index the index of the item to retrieve
/// @return a constant pointer to the item, or NULL if the index is invalid
const void* pool_get_const(const StaticPool* pool, size_t index);

/// @brief Clear a pool.
/// @param pool the pool to destroy
void pool_destroy(StaticPool* pool);

#endif //POOL_H