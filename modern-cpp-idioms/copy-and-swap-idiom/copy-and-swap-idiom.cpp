/**
 * Copy And Swap Idiom baseline sample.
 */

#include <array>
#include <iostream>
#include <string_view>
#include <variant>

namespace copy_and_swap_idiom {

struct Ready {};
struct Busy {};
using Mode = std::variant<Ready, Busy>;

struct Engine {
    Mode mode{Ready{}};
    int handled{0};

    void apply(std::string_view op) {
        if (op == "start") {
            mode = Busy{};
        } else if (op == "stop") {
            mode = Ready{};
        }

        if (std::holds_alternative<Busy>(mode) && op == "work") {
            ++handled;
        }
    }
};

}  // namespace copy_and_swap_idiom

int main() {
    using namespace copy_and_swap_idiom;

    Engine engine;
    constexpr std::array<std::string_view, 4> kOps{"start", "work", "work", "stop"};
    for (const auto op : kOps) {
        engine.apply(op);
    }

    std::cout << "[COPY_AND_SWAP_IDIOM] handled=" << engine.handled << "\n";
    return 0;
}
