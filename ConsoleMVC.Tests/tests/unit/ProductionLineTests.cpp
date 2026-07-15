#include "domain/ProductionLine.h"
#include "domain/Repositories.h"

#include <gtest/gtest.h>

namespace {

using namespace domain;

class ProductionLineTest : public ::testing::Test {
protected:
    InMemorySampleRepository sampleRepository;
    InMemoryOrderRepository orderRepository;
    ProductionLine productionLine{sampleRepository, orderRepository};
};

TEST_F(ProductionLineTest, EnqueueComputesActualQuantityUsingCeilOfShortfallOverYield) {
    // yield 0.92, shortfall 170 -> ceil(170/0.92) = ceil(184.78..) = 185
    Sample sample("S-003", "SiC 파워기판-6인치", 0.8, 0.92, 0);
    sampleRepository.Add(sample);
    orderRepository.Add(Order("ORD-1", "S-003", "고객A", 200, OrderStatus::Producing));

    productionLine.Enqueue("ORD-1", sample, 170);

    ASSERT_TRUE(productionLine.HasActiveJob());
    EXPECT_EQ(productionLine.GetActiveJob()->actualQuantity, 185);
}

TEST_F(ProductionLineTest, FirstEnqueuedJobBecomesActiveOthersWaitInFifoOrder) {
    Sample sample("S-001", "실리콘 웨이퍼", 0.5, 1.0, 0);
    sampleRepository.Add(sample);
    orderRepository.Add(Order("ORD-1", "S-001", "고객A", 50, OrderStatus::Producing));
    orderRepository.Add(Order("ORD-2", "S-001", "고객B", 30, OrderStatus::Producing));

    productionLine.Enqueue("ORD-1", sample, 50);
    productionLine.Enqueue("ORD-2", sample, 30);

    ASSERT_TRUE(productionLine.HasActiveJob());
    EXPECT_EQ(productionLine.GetActiveJob()->orderId, "ORD-1");

    auto queued = productionLine.GetQueuedJobs();
    ASSERT_EQ(queued.size(), 1u);
    EXPECT_EQ(queued.front().orderId, "ORD-2");
}

TEST_F(ProductionLineTest, ProcessNextRestocksSampleAndConfirmsOrderThenAdvancesQueue) {
    Sample sample("S-001", "실리콘 웨이퍼", 0.5, 1.0, 0);
    sampleRepository.Add(sample);
    orderRepository.Add(Order("ORD-1", "S-001", "고객A", 50, OrderStatus::Producing));
    orderRepository.Add(Order("ORD-2", "S-001", "고객B", 30, OrderStatus::Producing));

    productionLine.Enqueue("ORD-1", sample, 50);
    productionLine.Enqueue("ORD-2", sample, 30);

    auto finished = productionLine.ProcessNext();

    ASSERT_TRUE(finished.has_value());
    EXPECT_EQ(finished->orderId, "ORD-1");
    EXPECT_EQ(orderRepository.FindById("ORD-1")->GetStatus(), OrderStatus::Confirmed);
    // yield 1.0 -> actualQuantity == shortfall, so all of it is consumed by ORD-1, stock stays 0
    EXPECT_EQ(sampleRepository.FindById("S-001")->GetStock(), 0);

    ASSERT_TRUE(productionLine.HasActiveJob());
    EXPECT_EQ(productionLine.GetActiveJob()->orderId, "ORD-2");
}

TEST_F(ProductionLineTest, ProcessNextOnEmptyQueueReturnsNullopt) {
    EXPECT_FALSE(productionLine.ProcessNext().has_value());
}

} // namespace
