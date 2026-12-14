#include "AllocationController.h"

AllocationController::AllocationController(
    std::size_t poolSize,
    AllocationStrategy strategy)
    : pool(poolSize, strategy)
{
}

int AllocationController::Allocate(std::size_t size)
{
    void* ptr = pool.Allocate(size);

    if (ptr == nullptr)
    {
        return -1;
    }

    int id = nextId++;

    allocations.push_back({ id, ptr, size });

    return id;
}

bool AllocationController::Deallocate(int id)
{
    for (std::size_t i = 0; i < allocations.size(); i++)
    {
        if (allocations[i].id == id)
        {
            pool.Deallocate(allocations[i].ptr);

            allocations.erase(allocations.begin() + i);

            return true;
        }
    }

    return false;
}

const std::vector<AllocationRecord>&
AllocationController::GetAllocations() const
{
    return allocations;
}

const std::vector<BlockMetadata>& AllocationController::GetBlocks() const
{
    return pool.GetBlocks();
}

MemoryPool& AllocationController::GetPool()
{
    return pool;
}

const MemoryPool& AllocationController::GetPool() const
{
    return pool;
}

void AllocationController::SetStrategy(AllocationStrategy strategy)
{
    pool.SetStrategy(strategy);
}

AllocationStrategy AllocationController::GetStrategy() const
{
    return pool.GetStrategy();
}