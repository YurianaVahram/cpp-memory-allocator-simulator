
#include <iostream>
#include <vector>
#include <cstddef> //use for size in bytes (like int,char..)
#include "BlockMetadata.h"
#include "MemoryPool.h"
#include <iomanip>
#include <string>
#include "AllocationController.h"
#include <limits>

std::string StrategyName(AllocationStrategy strategy)
{
    switch (strategy)
    {
    case AllocationStrategy::FirstFit:
        return "First Fit";

    case AllocationStrategy::BestFit:
        return "Best Fit";

    case AllocationStrategy::WorstFit:
        return "Worst Fit";
    }

    return "Unknown";
}

void ShowBlocks(const AllocationController& simulator)
{
    std::cout << "\n===== MEMORY BLOCKS =====\n";

    for (const auto& block : simulator.GetBlocks())
    {
        std::cout
            << "Offset: " << block.offset
            << " | Size: " << block.size
            << " | Status: "
            << (block.status == BlockStatus::Free
                ? "Free" : "Allocated")
            << '\n';
    }
}

void ShowStatistics(const AllocationController& simulator)
{
    const auto& pool = simulator.GetPool();

    std::cout << "\n===== STATISTICS =====\n";
    std::cout << "Pool size: "
        << pool.GetSize() << " bytes\n";

    std::cout << "Allocated: "
        << pool.GetAllocatedMemory() << " bytes\n";

    std::cout << "Free: "
        << pool.GetFreeMemory() << " bytes\n";

    std::cout << std::fixed << std::setprecision(2);

    std::cout << "Utilization: "
        << pool.GetMemoryUtilization() << "%\n";

    std::cout << "External fragmentation: "
        << pool.GetExternalFragmentation() << "%\n";
}

int main()
{
    std::size_t poolSize;

    std::cout << "Enter memory pool size: ";
    std::cin >> poolSize;

    AllocationController simulator(
        poolSize,
        AllocationStrategy::FirstFit
    );

    int choice;

    while (true)
    {
        std::cout << "\n===== MEMORY SIMULATOR =====\n";
        std::cout << "Pool size: " << poolSize << " bytes\n";
        std::cout << "Algorithm: "
            << StrategyName(simulator.GetStrategy()) << "\n\n";

        std::cout << "1. Allocate memory\n";
        std::cout << "2. Free memory\n";
        std::cout << "3. Show memory blocks\n";
        std::cout << "4. Show statistics\n";
        std::cout << "5. Change algorithm\n";
        std::cout << "0. Exit\n";

        std::cout << "\nChoose action: ";
        std::cin >> choice;

        if (choice == 0)
            break;

        if (choice == 1)
        {
            std::size_t size;

            std::cout << "Enter allocation size: ";
            std::cin >> size;

            int id = simulator.Allocate(size);

            if (id == -1)
                std::cout << "Allocation failed!\n";
            else
                std::cout << "Allocated successfully! ID: "
                << id << '\n';
        }
        else if (choice == 2)
        {
            int id;

            std::cout << "Enter allocation ID: ";
            std::cin >> id;

            if (simulator.Deallocate(id))
                std::cout << "Memory released successfully!\n";
            else
                std::cout << "Invalid allocation ID!\n";
        }
        else if (choice == 3)
        {
            ShowBlocks(simulator);
        }
        else if (choice == 4)
        {
            ShowStatistics(simulator);
        }
        else if (choice == 5)
        {
            int algorithm;

            std::cout << "\n1. First Fit\n";
            std::cout << "2. Best Fit\n";
            std::cout << "3. Worst Fit\n";
            std::cout << "Choose algorithm: ";

            std::cin >> algorithm;

            switch (algorithm)
            {
            case 1:
                simulator.SetStrategy(AllocationStrategy::FirstFit);
                break;

            case 2:
                simulator.SetStrategy(AllocationStrategy::BestFit);
                break;

            case 3:
                simulator.SetStrategy(AllocationStrategy::WorstFit);
                break;

            default:
                std::cout << "Invalid choice!\n";
                break;
            }
        }
        else
        {
            std::cout << "Invalid choice!\n";
        }
    }

    std::cout << "Simulator closed.\n";

    return 0;
}
