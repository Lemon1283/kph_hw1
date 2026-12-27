#pragma once

#include <cmath>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

struct Inventory {
    virtual ~Inventory() = default;
    virtual int number() const = 0;
    virtual std::string name() const = 0;
};

struct EnergyConsumer {
    virtual ~EnergyConsumer() = default;
    virtual double energy() const = 0;
};

class ElectricDevice : public EnergyConsumer {
    double daily;

public:
    explicit ElectricDevice(double daily) : daily(daily) {
        if (daily < 0 || !std::isfinite(daily)) {
            throw std::invalid_argument("Расход должен быть неотрицательным");
        }
    }

    double energy() const override {
        return daily;
    }
};

class Asset : public Inventory {
    int id;

public:
    explicit Asset(int id) : id(id) {
        if (id <= 0) {
            throw std::invalid_argument("Номер должен быть положительным");
        }
    }

    int number() const override {
        return id;
    }
};

class Transport : public Asset {
    int ease;

public:
    Transport(int id, int ease) : Asset(id), ease(ease) {
        if (ease < 1 || ease > 10) {
            throw std::invalid_argument("Простота должна быть от 1 до 10");
        }
    }

    bool forBeginners() const {
        return ease >= 6;
    }
};

struct Bike : Transport {
    using Transport::Transport;
    std::string name() const override { return "Велосипед"; }
};

struct Scooter : Transport, ElectricDevice {
    Scooter(int id, int ease, double daily) : Transport(id, ease), ElectricDevice(daily) {}
    std::string name() const override { return "Электросамокат"; }
};

struct ElectricBike : Transport, ElectricDevice {
    ElectricBike(int id, int ease, double daily) : Transport(id, ease), ElectricDevice(daily) {}
    std::string name() const override { return "Электровелосипед"; }
};

struct Item : Asset {
    using Asset::Asset;
};

struct Helmet : Item {
    using Item::Item;
    std::string name() const override { return "Шлем"; }
};

struct Charger : Item, ElectricDevice {
    Charger(int id, double daily) : Item(id), ElectricDevice(daily) {}
    std::string name() const override { return "Зарядная станция"; }
};

struct ServiceCenter {
    virtual ~ServiceCenter() = default;
    virtual bool inspect(const Transport& vehicle) = 0;
};

class Fleet {
    ServiceCenter& center;
    std::vector<std::unique_ptr<Inventory>> assets;

    void checkNumber(int id) const {
        for (const auto& asset : assets) {
            if (asset->number() == id) {
                throw std::invalid_argument("Номер уже занят");
            }
        }
    }

public:
    explicit Fleet(ServiceCenter& center) : center(center) {}

    bool admit(std::unique_ptr<Transport> vehicle) {
        checkNumber(vehicle->number());
        if (!center.inspect(*vehicle)) {
            return false;
        }
        assets.push_back(std::move(vehicle));
        return true;
    }

    void addItem(std::unique_ptr<Item> item) {
        checkNumber(item->number());
        assets.push_back(std::move(item));
    }

    double totalEnergy() const {
        double total = 0;
        for (const auto& asset : assets) {
            if (auto consumer = dynamic_cast<const EnergyConsumer*>(asset.get())) {
                total += consumer->energy();
            }
        }
        return total;
    }

    std::vector<const Transport*> vehicles(bool beginnersOnly) const {
        std::vector<const Transport*> result;
        for (const auto& asset : assets) {
            auto vehicle = dynamic_cast<const Transport*>(asset.get());
            if (vehicle && (!beginnersOnly || vehicle->forBeginners())) {
                result.push_back(vehicle);
            }
        }
        return result;
    }

    const auto& inventory() const {
        return assets;
    }
};
