#include "domain/OrderService.h"

#include <iomanip>
#include <sstream>

namespace domain {

std::string ToString(InventoryLevel level) {
    switch (level) {
        case InventoryLevel::Sufficient: return "여유";
        case InventoryLevel::Low: return "부족";
        case InventoryLevel::Depleted: return "고갈";
    }
    return "UNKNOWN";
}

mvc::Color ToColor(InventoryLevel level) {
    switch (level) {
        case InventoryLevel::Sufficient: return mvc::Color::BrightGreen;
        case InventoryLevel::Low: return mvc::Color::BrightYellow;
        case InventoryLevel::Depleted: return mvc::Color::BrightRed;
    }
    return mvc::Color::Default;
}

namespace {
std::string GenerateOrderId(std::size_t sequence) {
    std::ostringstream oss;
    oss << "ORD-" << std::setw(4) << std::setfill('0') << sequence;
    return oss.str();
}
} // namespace

OrderService::OrderService(SampleRepository& sampleRepository, OrderRepository& orderRepository,
                            ProductionLine& productionLine)
    : sampleRepository_(sampleRepository), orderRepository_(orderRepository), productionLine_(productionLine) {}

OperationResult OrderService::PlaceOrder(const std::string& sampleId, const std::string& customerName,
                                          int quantity, Order* createdOrder) {
    if (quantity <= 0) {
        return OperationResult::Fail("주문 수량은 1 이상이어야 합니다.");
    }

    auto sample = sampleRepository_.FindById(sampleId);
    if (!sample.has_value()) {
        return OperationResult::Fail("등록되지 않은 시료 ID입니다: " + sampleId);
    }

    std::string orderId = GenerateOrderId(orderRepository_.Count() + 1);
    Order order(orderId, sampleId, customerName, quantity, OrderStatus::Reserved);
    orderRepository_.Add(order);

    if (createdOrder != nullptr) {
        *createdOrder = order;
    }
    return OperationResult::Ok("예약 접수 완료: " + orderId);
}

OperationResult OrderService::ApproveOrder(const std::string& orderId) {
    auto order = orderRepository_.FindById(orderId);
    if (!order.has_value()) {
        return OperationResult::Fail("존재하지 않는 주문번호입니다: " + orderId);
    }
    if (order->GetStatus() != OrderStatus::Reserved) {
        return OperationResult::Fail("RESERVED 상태의 주문만 승인할 수 있습니다.");
    }

    auto sample = sampleRepository_.FindById(order->GetSampleId());
    if (!sample.has_value()) {
        return OperationResult::Fail("주문에 연결된 시료를 찾을 수 없습니다: " + order->GetSampleId());
    }

    const int required = order->GetQuantity();
    const int stock = sample->GetStock();

    if (stock >= required) {
        sample->AddStock(-required);
        sampleRepository_.Update(*sample);

        order->SetStatus(OrderStatus::Confirmed);
        orderRepository_.Update(*order);
        return OperationResult::Ok("재고 충분: 즉시 CONFIRMED 처리되었습니다.");
    }

    const int shortfall = required - stock;
    sample->SetStock(0);
    sampleRepository_.Update(*sample);

    order->SetStatus(OrderStatus::Producing);
    orderRepository_.Update(*order);

    productionLine_.Enqueue(order->GetId(), *sample, shortfall);
    return OperationResult::Ok("재고 부족: 생산 라인에 등록되었습니다 (부족분 " + std::to_string(shortfall) + "ea).");
}

OperationResult OrderService::RejectOrder(const std::string& orderId) {
    auto order = orderRepository_.FindById(orderId);
    if (!order.has_value()) {
        return OperationResult::Fail("존재하지 않는 주문번호입니다: " + orderId);
    }
    if (order->GetStatus() != OrderStatus::Reserved) {
        return OperationResult::Fail("RESERVED 상태의 주문만 거절할 수 있습니다.");
    }

    order->SetStatus(OrderStatus::Rejected);
    orderRepository_.Update(*order);
    return OperationResult::Ok("주문이 거절되었습니다.");
}

OperationResult OrderService::ShipOrder(const std::string& orderId) {
    auto order = orderRepository_.FindById(orderId);
    if (!order.has_value()) {
        return OperationResult::Fail("존재하지 않는 주문번호입니다: " + orderId);
    }
    if (order->GetStatus() != OrderStatus::Confirmed) {
        return OperationResult::Fail("CONFIRMED 상태의 주문만 출고할 수 있습니다.");
    }

    order->SetStatus(OrderStatus::Released);
    orderRepository_.Update(*order);
    return OperationResult::Ok("출고 처리 완료.");
}

std::map<OrderStatus, int> OrderService::CountOrdersByStatus() const {
    std::map<OrderStatus, int> counts{
        {OrderStatus::Reserved, 0},
        {OrderStatus::Producing, 0},
        {OrderStatus::Confirmed, 0},
        {OrderStatus::Released, 0},
    };

    for (const auto& order : orderRepository_.GetAll()) {
        if (order.GetStatus() == OrderStatus::Rejected) {
            continue; // 정상 흐름 외의 상태이므로 모니터링에서 제외
        }
        counts[order.GetStatus()]++;
    }
    return counts;
}

int OrderService::GetOutstandingDemand(const std::string& sampleId) const {
    int demand = 0;
    for (const auto& order : orderRepository_.GetAll()) {
        if (order.GetSampleId() != sampleId) {
            continue;
        }
        if (order.GetStatus() == OrderStatus::Reserved || order.GetStatus() == OrderStatus::Producing) {
            demand += order.GetQuantity();
        }
    }
    return demand;
}

InventoryLevel OrderService::GetInventoryLevel(const std::string& sampleId) const {
    auto sample = sampleRepository_.FindById(sampleId);
    if (!sample.has_value() || sample->GetStock() <= 0) {
        return InventoryLevel::Depleted;
    }

    const int demand = GetOutstandingDemand(sampleId);
    if (demand > 0 && sample->GetStock() < demand) {
        return InventoryLevel::Low;
    }
    return InventoryLevel::Sufficient;
}

} // namespace domain
