#include "domain/OrderService.h"
#include "domain/ProductionLine.h"
#include "domain/Repositories.h"

#include <gtest/gtest.h>

namespace {

using namespace domain;

class OrderServiceTest : public ::testing::Test {
protected:
    InMemorySampleRepository sampleRepository;
    InMemoryOrderRepository orderRepository;
    ProductionLine productionLine{sampleRepository, orderRepository};
    OrderService orderService{sampleRepository, orderRepository, productionLine};
};

TEST_F(OrderServiceTest, PlaceOrderRejectsUnknownSample) {
    auto result = orderService.PlaceOrder("no-such-id", "고객A", 10);
    EXPECT_FALSE(result.success);
}

TEST_F(OrderServiceTest, PlaceOrderRejectsNonPositiveQuantity) {
    sampleRepository.Add(Sample("S-001", "실리콘 웨이퍼", 0.5, 0.9, 100));
    auto result = orderService.PlaceOrder("S-001", "고객A", 0);
    EXPECT_FALSE(result.success);
}

TEST_F(OrderServiceTest, PlaceOrderCreatesReservedOrder) {
    sampleRepository.Add(Sample("S-001", "실리콘 웨이퍼", 0.5, 0.9, 100));

    Order created;
    auto result = orderService.PlaceOrder("S-001", "고객A", 10, &created);

    EXPECT_TRUE(result.success);
    EXPECT_EQ(created.GetStatus(), OrderStatus::Reserved);
    EXPECT_EQ(created.GetQuantity(), 10);
    EXPECT_TRUE(orderRepository.FindById(created.GetId()).has_value());
}

TEST_F(OrderServiceTest, ApproveOrderWithSufficientStockConfirmsImmediatelyAndDeductsStock) {
    sampleRepository.Add(Sample("S-001", "실리콘 웨이퍼", 0.5, 0.9, 100));
    Order created;
    orderService.PlaceOrder("S-001", "고객A", 40, &created);

    auto result = orderService.ApproveOrder(created.GetId());

    EXPECT_TRUE(result.success);
    EXPECT_EQ(orderRepository.FindById(created.GetId())->GetStatus(), OrderStatus::Confirmed);
    EXPECT_EQ(sampleRepository.FindById("S-001")->GetStock(), 60);
    EXPECT_FALSE(productionLine.HasActiveJob());
}

TEST_F(OrderServiceTest, ApproveOrderWithInsufficientStockEntersProductionQueue) {
    sampleRepository.Add(Sample("S-003", "SiC 파워기판", 0.8, 0.9, 30));
    Order created;
    orderService.PlaceOrder("S-003", "삼성전자 파운드리", 200, &created);

    auto result = orderService.ApproveOrder(created.GetId());

    EXPECT_TRUE(result.success);
    EXPECT_EQ(orderRepository.FindById(created.GetId())->GetStatus(), OrderStatus::Producing);
    EXPECT_EQ(sampleRepository.FindById("S-003")->GetStock(), 0);

    ASSERT_TRUE(productionLine.HasActiveJob());
    auto job = productionLine.GetActiveJob();
    EXPECT_EQ(job->shortfall, 170);
}

TEST_F(OrderServiceTest, ApproveOrderFailsWhenOrderNotReserved) {
    sampleRepository.Add(Sample("S-001", "실리콘 웨이퍼", 0.5, 0.9, 100));
    Order created;
    orderService.PlaceOrder("S-001", "고객A", 10, &created);
    orderService.ApproveOrder(created.GetId());

    auto secondAttempt = orderService.ApproveOrder(created.GetId());
    EXPECT_FALSE(secondAttempt.success);
}

TEST_F(OrderServiceTest, RejectOrderMovesReservedOrderToRejected) {
    sampleRepository.Add(Sample("S-001", "실리콘 웨이퍼", 0.5, 0.9, 100));
    Order created;
    orderService.PlaceOrder("S-001", "고객A", 10, &created);

    auto result = orderService.RejectOrder(created.GetId());

    EXPECT_TRUE(result.success);
    EXPECT_EQ(orderRepository.FindById(created.GetId())->GetStatus(), OrderStatus::Rejected);
}

TEST_F(OrderServiceTest, ShipOrderRequiresConfirmedStatus) {
    sampleRepository.Add(Sample("S-001", "실리콘 웨이퍼", 0.5, 0.9, 100));
    Order created;
    orderService.PlaceOrder("S-001", "고객A", 10, &created);

    auto tooEarly = orderService.ShipOrder(created.GetId());
    EXPECT_FALSE(tooEarly.success);

    orderService.ApproveOrder(created.GetId());
    auto shipped = orderService.ShipOrder(created.GetId());

    EXPECT_TRUE(shipped.success);
    EXPECT_EQ(orderRepository.FindById(created.GetId())->GetStatus(), OrderStatus::Released);
}

TEST_F(OrderServiceTest, CountOrdersByStatusExcludesRejected) {
    sampleRepository.Add(Sample("S-001", "실리콘 웨이퍼", 0.5, 0.9, 100));
    Order a, b;
    orderService.PlaceOrder("S-001", "고객A", 10, &a);
    orderService.PlaceOrder("S-001", "고객B", 10, &b);
    orderService.RejectOrder(b.GetId());

    auto counts = orderService.CountOrdersByStatus();

    EXPECT_EQ(counts[OrderStatus::Reserved], 1);
    EXPECT_EQ(counts.count(OrderStatus::Rejected), 0u);
}

TEST_F(OrderServiceTest, InventoryLevelReflectsStockAndDemand) {
    sampleRepository.Add(Sample("S-001", "여유", 0.5, 0.9, 500));
    sampleRepository.Add(Sample("S-002", "부족", 0.5, 0.9, 10));
    sampleRepository.Add(Sample("S-003", "고갈", 0.5, 0.9, 0));

    Order order;
    orderService.PlaceOrder("S-002", "고객A", 100, &order);

    EXPECT_EQ(orderService.GetInventoryLevel("S-001"), InventoryLevel::Sufficient);
    EXPECT_EQ(orderService.GetInventoryLevel("S-002"), InventoryLevel::Low);
    EXPECT_EQ(orderService.GetInventoryLevel("S-003"), InventoryLevel::Depleted);
}

} // namespace
