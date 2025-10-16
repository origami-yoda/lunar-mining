#include <iostream>
#include <cstdlib>
#include "simulation.h"

int main(int argc, char* argv[]) 
{
    // default
    int numTrucks = 10;
    int numStations = 3;
    unsigned int seed = 42;

    if (argc >= 3) 
    {
        numTrucks = std::atoi(argv[1]);
        numStations = std::atoi(argv[2]);
        
        if (argc >= 4) 
        {
            seed = static_cast<unsigned int>(std::atoi(argv[3]));
        }
    } 
    else if (argc == 2) 
    {
        std::cout << "Usage: " << argv[0] << " <num_trucks> <num_stations> [seed]\n";
        std::cout << "Example: " << argv[0] << " 10 3 42\n";
        return 1;
    }

    if (numTrucks <= 0 || numStations <= 0) 
    {
        std::cerr << "Error: Number of trucks and stations must be positive.\n";
        return 1;
    }

    std::cout << "========================================\n";
    std::cout << "  Lunar Helium-3 Mining Simulation\n";
    std::cout << "========================================\n";
    std::cout << "Configuration:\n";
    std::cout << "  Trucks:   " << numTrucks << "\n";
    std::cout << "  Stations: " << numStations << "\n";
    std::cout << "  Seed:     " << seed << "\n";
    std::cout << "========================================\n\n";


    Simulation sim(numTrucks, numStations, seed);
    sim.run();
    sim.printStatistics();

    return 0;
}