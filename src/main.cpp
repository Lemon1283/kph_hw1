#include "console.hpp"

int main() {
    Container app;
    std::cout << "ВышКат. Простота 1–10, расход в кВт·ч за сутки.\n"
                 "bike номер простота\nscooter или ebike номер простота расход\n"
                 "helmet номер\ncharger номер расход\n"
                 "list — баланс, report — сводка, easy — для новичков, exit — выход\n";
    std::string line;
    while (std::cout << "> " && std::getline(std::cin, line) && line != "exit") {
        try {
            execute(app.fleet, line);
        } catch (const std::invalid_argument& error) {
            std::cout << error.what() << '\n';
        }
    }
}
