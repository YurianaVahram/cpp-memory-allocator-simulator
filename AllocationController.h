#pragma once

#include "MemoryPool.h"
#include "AllocationRecord.h"
#include <vector>

class AllocationController
{
public:
    AllocationController(std::size_t poolSize, AllocationStrategy strategy);

    int Allocate(std::size_t size);
    bool Deallocate(int id);

    const std::vector<AllocationRecord>& GetAllocations() const;
    const std::vector<BlockMetadata>& GetBlocks() const;

    MemoryPool& GetPool();
    const MemoryPool& GetPool() const;

    void SetStrategy(AllocationStrategy strategy);
    AllocationStrategy GetStrategy() const;

private:
    MemoryPool pool;
    std::vector<AllocationRecord> allocations;
    int nextId = 1;
};