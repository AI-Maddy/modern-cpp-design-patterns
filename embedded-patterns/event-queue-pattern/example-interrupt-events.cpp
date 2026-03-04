/**
 * Event Queue Pattern example: Interrupt Events.
 */

#include <array>
#include <iostream>
#include <string_view>

struct Metric {
    std::string_view phase;
    int cost;
};

int main() {
    constexpr std::array<Metric, 4> kMetrics{
        Metric{"capture", 1},
        Metric{"validate", 1},
        Metric{"process", 2},
        Metric{"report", 1},
    };

    int total = 0;
    for (const auto& metric : kMetrics) {
        total += metric.cost;
    }

    std::cout << "Event Queue Pattern | Interrupt Events | total=" << total
              << " | module=EventQueue\n";
    return 0;
}
