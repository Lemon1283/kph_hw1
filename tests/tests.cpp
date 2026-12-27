#include "console.hpp"

struct FakeCenter : ServiceCenter {
    bool approved = false;
    int calls = 0;

    bool inspect(const Transport&) override {
        ++calls;
        return approved;
    }
};

void check(bool condition) {
    if (!condition) {
        throw std::runtime_error("Проверка не прошла");
    }
}

void expectError(Fleet& fleet, const std::string& command) {
    try {
        execute(fleet, command);
    } catch (const std::invalid_argument&) {
        return;
    }
    throw std::runtime_error(command);
}

void inspectionTest() {
    FakeCenter center;
    Container app(center);
    Fleet& fleet = app.fleet;
    execute(fleet, "scooter 1 7 3");
    check(center.calls == 1 && fleet.inventory().empty() && fleet.totalEnergy() == 0);
    center.approved = true;
    execute(fleet, "bike 1 5");
    execute(fleet, "ebike 2 6 1.5");
    execute(fleet, "helmet 3");
    execute(fleet, "charger 4 2");
    execute(fleet, "scooter 5 10 1");
    check(center.calls == 4 && fleet.inventory().size() == 5);
    check(fleet.totalEnergy() == 4.5 && fleet.vehicles(false).size() == 3);
    auto easy = fleet.vehicles(true);
    check(easy.size() == 2 && easy[0]->number() == 2 && easy[1]->number() == 5);
    expectError(fleet, "helmet 1");
    expectError(fleet, "bike 4 6");
    check(center.calls == 4);
    execute(fleet, "list");
    execute(fleet, "report");
    execute(fleet, "easy");
}

int main() {
    inspectionTest();
    FakeCenter center;
    center.approved = true;
    Container app(center);
    for (auto line : {"bike 1 0", "bike 1 11", "helmet 0", "charger 1 -3", "bike 1 6.5",
                      "scooter 1 6.5", "bike 1+6", "abc"}) {
        expectError(app.fleet, line);
    }
    check(app.fleet.inventory().empty());
    check(center.calls == 0);
}
