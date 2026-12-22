#include "vector_generator.h"
#include <random>

std::vector<double> GenerateVector(const VectorParams& params)
{
    static std::mt19937 engine{ std::random_device{}() };
    std::uniform_real_distribution<double> distribution(params.minValue, params.maxValue);

    std::vector<double> items(params.n);
    for (double& item : items)
        item = distribution(engine);
    return items;
}
