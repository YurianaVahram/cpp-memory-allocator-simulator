#pragma once //запрещает подключать файл дважды
#include <cstddef>
#include <vector>

/**/

enum class BlockStatus //тип с двумя значениями обращаться через ::
{
    Free,
    Allocated
};

struct BlockMetadata
{
    std::size_t offset; //start of block
    std::size_t size; //block's size in bytes
    BlockStatus status; //status of block
};

enum class AllocationStrategy
{
    FirstFit,
    BestFit,
    WorstFit
};
































