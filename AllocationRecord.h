#pragma once
#include <cstddef>

struct AllocationRecord
{
    int id;
    void* ptr;
    std::size_t size;
};
