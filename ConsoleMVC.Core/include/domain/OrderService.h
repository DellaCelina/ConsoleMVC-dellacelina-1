#pragma once

#include "domain/ProductionLine.h"
#include "domain/Repositories.h"
#include "mvc/Color.h"

#include <map>
#include <string>

namespace domain {

struct OperationResult {
    bool success = false;
    std::string message;

    static OperationResult Ok(std::string message = "") { return {true, std::move(message)}; }
    static OperationResult Fail(std::string message) { return {false, std::move(message)}; }
};

enum class InventoryLevel {
    Sufficient, // 여유
    Low,        // 부족
    Depleted,   // 고갈
};

std::string ToString(InventoryLevel level);
mvc::Color ToColor(InventoryLevel level);

// Business logic (the "M" side beyond plain CRUD): order placement,
// approval/rejection, production hand-off and shipment, plus the read-model
// queries the monitoring screen needs. Controllers call into this instead of
// touching repositories/ProductionLine directly, keeping the state-machine
// rules in one place.
class OrderService {
public:
    OrderService(SampleRepository& sampleRepository, OrderRepository& orderRepository,
                 ProductionLine& productionLine);

    // 시료 예약: creates a new order in RESERVED state.
    OperationResult PlaceOrder(const std::string& sampleId, const std::string& customerName, int quantity,
                                Order* createdOrder = nullptr);

    // 주문 승인: sufficient stock -> CONFIRMED (stock decremented);
    // insufficient stock -> PRODUCING and the shortfall is queued on the
    // production line.
    OperationResult ApproveOrder(const std::string& orderId);

    // 주문 거절: RESERVED -> REJECTED.
    OperationResult RejectOrder(const std::string& orderId);

    // 출고 처리: CONFIRMED -> RELEASED.
    OperationResult ShipOrder(const std::string& orderId);

    // 상태별 주문 수 (REJECTED excluded, it is not part of the normal flow).
    std::map<OrderStatus, int> CountOrdersByStatus() const;

    // 재고량 확인: 여유/부족/고갈 based on stock vs. outstanding demand
    // (RESERVED + PRODUCING quantities) for that sample.
    InventoryLevel GetInventoryLevel(const std::string& sampleId) const;

private:
    SampleRepository& sampleRepository_;
    OrderRepository& orderRepository_;
    ProductionLine& productionLine_;

    int GetOutstandingDemand(const std::string& sampleId) const;
};

} // namespace domain
