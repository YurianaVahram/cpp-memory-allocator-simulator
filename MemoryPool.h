#pragma once //connect only once
#include <cstddef>
#include <memory>
#include <vector>
#include "BlockMetadata.h"


/*size of MemoryPool is 1MiB
* for memory use std::byte
* use offset from <memory> for address
* rule: offset < PullSize
* тут у нас класс мемори пула
*/

class MemoryPool
{
public:
	explicit MemoryPool(std::size_t size, AllocationStrategy strategy);
	std::size_t GetSize() const;
	std::byte* GetBase() const; //start region of memory

	void* Allocate(std::size_t size);

	void Deallocate(void* ptr);

	void PrintBlocks() const;

	std::size_t GetAllocatedMemory() const;
	std::size_t GetFreeMemory() const;
	double GetMemoryUtilization() const;
	double GetExternalFragmentation() const;

	const std::vector<BlockMetadata>& GetBlocks() const;

	void SetStrategy(AllocationStrategy newStrategy);
	AllocationStrategy GetStrategy() const;

private:
	std::unique_ptr<std::byte[]> buffer; //
	std::size_t poolSize;
	void MergeFreeBlocks();
	AllocationStrategy strategy;
	std::vector<BlockMetadata> blocks;
};






