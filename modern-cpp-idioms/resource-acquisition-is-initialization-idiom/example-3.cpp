/**
 * Resource Acquisition Is Initialization Idiom example: Scenario 3.
 */

#include <array>
#include <iostream>
#include <numeric>

struct Step {
    int cost;
};

int main() {
    constexpr std::array<Step, 4> flow{Step{1}, Step{1}, Step{2}, Step{1}};
    const int total = std::accumulate(flow.begin(), flow.end(), 0,
        [](int sum, const Step& s) { return sum + s.cost; });

    std::cout << "Resource Acquisition Is Initialization Idiom | Scenario 3 | total=" << total << "\n";
    return 0;
}
