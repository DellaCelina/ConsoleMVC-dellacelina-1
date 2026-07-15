#pragma once

#include "domain/OrderStatus.h"
#include "mvc/Entity.h"

#include <string>

namespace domain {

// A customer order for a given Sample/quantity. Implements mvc::IEntity so
// it can be stored in any mvc::IRepository<Order, std::string>.
class Order : public mvc::IEntity<std::string> {
public:
    Order() = default;

    Order(std::string id, std::string sampleId, std::string customerName, int quantity,
          OrderStatus status = OrderStatus::Reserved)
        : id_(std::move(id)),
          sampleId_(std::move(sampleId)),
          customerName_(std::move(customerName)),
          quantity_(quantity),
          status_(status) {}

    std::string GetId() const override { return id_; }
    const std::string& GetSampleId() const { return sampleId_; }
    const std::string& GetCustomerName() const { return customerName_; }
    int GetQuantity() const { return quantity_; }
    OrderStatus GetStatus() const { return status_; }

    void SetStatus(OrderStatus status) { status_ = status; }

private:
    std::string id_;
    std::string sampleId_;
    std::string customerName_;
    int quantity_ = 0;
    OrderStatus status_ = OrderStatus::Reserved;
};

} // namespace domain
