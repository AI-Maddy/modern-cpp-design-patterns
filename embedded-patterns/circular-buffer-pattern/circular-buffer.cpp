/**
 * Circular Buffer Pattern baseline implementation.
 */

#include <array>
#include <cstdint>
#include <iostream>
#include <string_view>

class RingBuffer {
public:
    bool initialize() {
        initialized_ = true;
        return initialized_;
    }

    int step(std::string_view event) {
        if (!initialized_) {
            return -1;
        }
        if (event == "tick") {
            ++processed_;
        } else if (event == "fault") {
            faults_++;
        }
        return processed_ - faults_;
    }

    int processed() const { return processed_; }
    int faults() const { return faults_; }

private:
    bool initialized_{false};
    int processed_{0};
    int faults_{0};
};

int main() {
    RingBuffer core;
    core.initialize();

    constexpr std::array<std::string_view, 4> kEvents{"tick", "tick", "fault", "tick"};
    for (const auto event : kEvents) {
        core.step(event);
    }

    std::cout << "[CIRCULAR_BUFFER_PATTERN] processed=" << core.processed()
              << " faults=" << core.faults() << "\n";
    return 0;
}
