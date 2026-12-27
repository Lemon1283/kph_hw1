#pragma once

#include "fleet.hpp"
#include <cctype>
#include <iostream>
#include <sstream>

struct ManualInspection : ServiceCenter {
    bool inspect(const Transport& vehicle) override {
        std::cout << vehicle.name() << " №" << vehicle.number()
                  << " прошёл техосмотр? (1 — да, 0 — нет)\n";
        std::string answer;
        std::getline(std::cin, answer);
        if (answer != "0" && answer != "1") {
            throw std::invalid_argument("Ожидалось 0 или 1");
        }
        return answer == "1";
    }
};

struct Container {
    ManualInspection manual;
    Fleet fleet;

    Container() : fleet(manual) {}
    explicit Container(ServiceCenter& center) : fleet(center) {}
};

inline void printAsset(const Inventory& asset) {
    std::cout << "№" << asset.number() << " " << asset.name() << '\n';
}

inline void execute(Fleet& fleet, const std::string& line) {
    std::istringstream input(line);
    std::string command;
    input >> command;
    int id, ease;
    double energy;
    std::unique_ptr<Transport> vehicle;

    auto number = [&input](auto& value) {
        if (!(input >> value)) {
            return false;
        }
        return input.eof() || std::isspace(input.peek());
    };
    auto finished = [&input] {
        input >> std::ws;
        return input.eof();
    };

    if (command == "report" && finished()) {
        std::cout << "Транспорт: " << fleet.vehicles(false).size()
                  << ", всего на балансе: " << fleet.inventory().size()
                  << ", расход: " << fleet.totalEnergy() << " кВт·ч/сутки\n";
        return;
    }
    if (command == "list" && finished()) {
        std::cout << "На балансе:\n";
        for (const auto& asset : fleet.inventory()) {
            printAsset(*asset);
        }
        return;
    }
    if (command == "easy" && finished()) {
        std::cout << "Для новичков:\n";
        for (auto vehicle : fleet.vehicles(true)) {
            printAsset(*vehicle);
        }
        return;
    }

    if (command == "bike" && number(id) && number(ease) && finished()) {
        vehicle = std::make_unique<Bike>(id, ease);
    } else if (command == "scooter" && number(id) && number(ease) && number(energy) && finished()) {
        vehicle = std::make_unique<Scooter>(id, ease, energy);
    } else if (command == "ebike" && number(id) && number(ease) && number(energy) && finished()) {
        vehicle = std::make_unique<ElectricBike>(id, ease, energy);
    } else if (command == "helmet" && number(id) && finished()) {
        fleet.addItem(std::make_unique<Helmet>(id));
    } else if (command == "charger" && number(id) && number(energy) && finished()) {
        fleet.addItem(std::make_unique<Charger>(id, energy));
    } else {
        throw std::invalid_argument("Проверьте команду и параметры");
    }

    if (vehicle && !fleet.admit(std::move(vehicle))) {
        std::cout << "Отказ по результатам техосмотра\n";
    } else {
        std::cout << "Добавлено\n";
    }
}
