#pragma once

#include <cstddef>
#include <cstdint>

namespace sjtu {

constexpr size_t MEMORY_SIZE = 1024 * 1024; // 1 MB

struct MemoryBlock {
    int address;
    int size;
    bool is_free;
    MemoryBlock* next = nullptr;
};

inline MemoryBlock* head = nullptr; // 内存块链表头指针

inline MemoryBlock* splitBlock(MemoryBlock* block, size_t size) {
    if (block->size < static_cast<int>(size + sizeof(MemoryBlock))) {
        return nullptr; // 无法拆分
    }
    MemoryBlock* new_block = new MemoryBlock;
    new_block->address = block->address + static_cast<int>(sizeof(MemoryBlock)) + static_cast<int>(size);
    new_block->size = block->size - static_cast<int>(size) - static_cast<int>(sizeof(MemoryBlock));
    new_block->is_free = true;
    new_block->next = block->next;
    block->size = static_cast<int>(size);
    block->next = new_block;
    return new_block;
}

inline void mergeBlock(MemoryBlock* block){
    MemoryBlock* nxt = block->next;
    if (nxt == nullptr) return;
    block->size += static_cast<int>(sizeof(MemoryBlock)) + nxt->size;
    block->next = nxt->next;
    delete nxt;
}

// 分配（首次适配），必要时拆分
inline MemoryBlock* allocate(int size){
    if (size <= 0) return nullptr;
    if (head == nullptr) return nullptr;

    MemoryBlock* cur = head;
    while (cur) {
        if (cur->is_free && cur->size >= size) {
            // 能否拆分出一个新块（保留头部空间）
            if (cur->size >= size + static_cast<int>(sizeof(MemoryBlock))) {
                splitBlock(cur, static_cast<size_t>(size));
            }
            // 无论是否拆分，都占用当前块
            cur->is_free = false;
            return cur;
        }
        cur = cur->next;
    }
    return nullptr;
}

// 释放并向后合并
inline void deallocate(MemoryBlock* ptr){
    if (ptr == nullptr) return;
    ptr->is_free = true;
    // 向后连续合并所有相邻空闲块
    while (ptr->next && ptr->next->is_free) {
        mergeBlock(ptr);
    }
}

inline void resetMemory(){
    MemoryBlock* temp = head;
    while (temp) {
        MemoryBlock* next = temp->next;
        delete temp;
        temp = next;
    }
    head = new MemoryBlock;
    head->address = 0;
    head->size = static_cast<int>(MEMORY_SIZE - sizeof(MemoryBlock));
    head->is_free = true;
    head->next = nullptr;
}

} // namespace sjtu

