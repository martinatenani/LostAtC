#include "pool.h"
#include <string.h>

void pool_init(StaticPool* pool, size_t capacity, size_t item_size){
    if(!pool) return;
    if(capacity > POOL_MAX_SLOTS) capacity = POOL_MAX_SLOTS; // cap it
    if(item_size > POOL_SLOT_ITEM_SIZE) item_size = POOL_SLOT_ITEM_SIZE;
    
    pool->capacity = capacity;
    pool->item_size = item_size;
    memset(pool->data, 0, sizeof(pool->data)); //because it's on the stack
    
    //deactivate all items (esure trailing slots are zero too)
    for(size_t i= 0; i<POOL_MAX_SLOTS; ++i){
        pool->active[i] = false;
    }
}

void* pool_acquire(StaticPool* pool, size_t* out_index){
    if(!pool) return NULL;
    if(pool->item_size == 0) return NULL;

    for(size_t i = 0; i<pool->capacity; ++i){
        if(!pool->active[i]){
            pool->active[i] = true;
            memset(pool->data + (i*pool->item_size), 0, pool->item_size);
            if(out_index) *out_index = i; //the found element
            return pool->data + (i*pool->item_size);
        }
    }

    return NULL;
}

void pool_release(StaticPool* pool, size_t index){
    if(!pool) return;
    if(index >= pool->capacity) return;
    pool->active[index] = false;
}

void* pool_get(StaticPool* pool, size_t index){
    if(!pool) return NULL;
    if(index >= pool->capacity) return NULL;
    if(!pool->active[index]) return NULL;

    return pool->data + (index*pool->item_size);
}

const void* pool_get_const(const StaticPool* pool, size_t index){
    if(!pool) return NULL;
    if(index >= pool->capacity) return NULL;
    if(!pool->active[index]) return NULL;

    return pool->data + (index * pool->item_size);
}

size_t pool_active_count(const StaticPool *pool) {
    if (!pool) return 0;
    size_t count = 0;
    for (size_t i = 0; i < pool->capacity; i++) {
        if (pool->active[i]) count++;
    }
    return count;
}

void pool_destroy(StaticPool* pool){
    memset(pool->data, 0, sizeof(pool->data));
    for(size_t i = 0; i<POOL_MAX_SLOTS; ++i){
        pool->active[i] = false;
    }
    pool->capacity = 0;
    pool->item_size = 0;
}
