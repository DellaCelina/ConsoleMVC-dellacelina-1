#pragma once

#include "mvc/Entity.h"

#include <string>

namespace domain {

// A registered semiconductor sample type. Implements mvc::IEntity<std::string>
// so it can be stored in any mvc::IRepository<Sample, std::string>.
class Sample : public mvc::IEntity<std::string> {
public:
    Sample() = default;

    Sample(std::string id, std::string name, double avgProductionTimeMinutes, double yieldRate, int stock = 0)
        : id_(std::move(id)),
          name_(std::move(name)),
          avgProductionTimeMinutes_(avgProductionTimeMinutes),
          yieldRate_(yieldRate),
          stock_(stock) {}

    std::string GetId() const override { return id_; }
    const std::string& GetName() const { return name_; }
    double GetAvgProductionTimeMinutes() const { return avgProductionTimeMinutes_; }
    double GetYieldRate() const { return yieldRate_; }
    int GetStock() const { return stock_; }

    void SetStock(int stock) { stock_ = stock; }
    void AddStock(int delta) { stock_ += delta; }

private:
    std::string id_;
    std::string name_;
    double avgProductionTimeMinutes_ = 0.0;
    double yieldRate_ = 1.0;
    int stock_ = 0;
};

} // namespace domain
