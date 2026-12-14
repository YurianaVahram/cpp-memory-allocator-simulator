#include "MemoryPool.h"
#include <vector>
#include "BlockMetadata.h"
#include <iostream>
/*реализация мемори пула*/


MemoryPool::MemoryPool(std::size_t size, AllocationStrategy strategy)
	:buffer(std::make_unique<std::byte[]>(size)),poolSize(size), strategy(strategy) {
	blocks.push_back({ 0, size, BlockStatus::Free });
}

std::size_t MemoryPool::GetSize() const { return poolSize; }
std::byte* MemoryPool::GetBase() const { return buffer.get(); }

void* MemoryPool::Allocate(std::size_t size)
{
    if (size == 0)
    {
        return nullptr;
    }

    std::size_t selectedIndex = blocks.size();

    for (std::size_t i = 0; i < blocks.size(); i++)
    {
        if (blocks[i].status != BlockStatus::Free ||
            blocks[i].size < size)
        {
            continue;
        }

        if (strategy == AllocationStrategy::FirstFit)
        {
            selectedIndex = i;
            break;
        }

        if (selectedIndex == blocks.size())
        {
            selectedIndex = i;
        }
        else if (strategy == AllocationStrategy::BestFit &&
            blocks[i].size < blocks[selectedIndex].size)
        {
            selectedIndex = i;
        }
        else if (strategy == AllocationStrategy::WorstFit &&
            blocks[i].size > blocks[selectedIndex].size)
        {
            selectedIndex = i;
        }
    }

    if (selectedIndex == blocks.size())
    {
        return nullptr;
    }

    std::size_t oldOffset = blocks[selectedIndex].offset;
    std::size_t oldSize = blocks[selectedIndex].size;

    blocks[selectedIndex].size = size;
    blocks[selectedIndex].status = BlockStatus::Allocated;

    if (oldSize > size)
    {
        blocks.insert(
            blocks.begin() + selectedIndex + 1,
            {
                oldOffset + size,
                oldSize - size,
                BlockStatus::Free
            }
        );
    }

    return buffer.get() + oldOffset;
}
void MemoryPool::Deallocate(void* ptr) {
	if (ptr == 0) {
		return;
	}
	std::byte* base = buffer.get();
	std::byte* target = static_cast<std::byte*>(ptr);
	std::size_t offset = target - base;
	for (std::size_t i = 0; i < blocks.size(); i++) {
		if (blocks[i].offset == offset && blocks[i].status == BlockStatus::Allocated)
		{
			blocks[i].status = BlockStatus::Free;
			MergeFreeBlocks();
			return;
		}
	}
}

void MemoryPool::MergeFreeBlocks()
{
	for (std::size_t i = 0; i + 1 < blocks.size(); )
	{
		if (blocks[i].status == BlockStatus::Free && blocks[i + 1].status == BlockStatus::Free && blocks[i].offset + blocks[i].size == blocks[i + 1].offset)
		{
			blocks[i].size += blocks[i + 1].size;
			blocks.erase(blocks.begin() + i + 1);
		}
		else
		{
			i++;
		}
	}
}

void MemoryPool::PrintBlocks() const
{
	std::cout << "\n--- Memory Pool ---\n";

	for (const auto& block : blocks)
	{
		std::cout << "Offset: " << block.offset
			<< " | Size: " << block.size
			<< " | Status: ";

		if (block.status == BlockStatus::Free)
			std::cout << "Free";
		else
			std::cout << "Allocated";

		std::cout << '\n';
	}
}

std::size_t MemoryPool::GetAllocatedMemory() const
{
    std::size_t total = 0;

    for (const auto& block : blocks)
    {
        if (block.status == BlockStatus::Allocated)
        {
            total += block.size;
        }
    }

    return total;
}


std::size_t MemoryPool::GetFreeMemory() const
{
    return poolSize - GetAllocatedMemory();
}


double MemoryPool::GetMemoryUtilization() const
{
    if (poolSize == 0)
    {
        return 0.0;
    }

    return (static_cast<double>(GetAllocatedMemory()) / poolSize) * 100.0;
}


double MemoryPool::GetExternalFragmentation() const
{
    std::size_t totalFree = 0;
    std::size_t largestFree = 0;

    for (const auto& block : blocks)
    {
        if (block.status == BlockStatus::Free)
        {
            totalFree += block.size;

            if (block.size > largestFree)
            {
                largestFree = block.size;
            }
        }
    }

    if (totalFree == 0)
    {
        return 0.0;
    }

    return (1.0 -
        static_cast<double>(largestFree) / totalFree) * 100.0;
}

const std::vector<BlockMetadata>& MemoryPool::GetBlocks() const
{
    return blocks;
}


void MemoryPool::SetStrategy(AllocationStrategy newStrategy)
{
    strategy = newStrategy;
}

AllocationStrategy MemoryPool::GetStrategy() const
{
    return strategy;
}