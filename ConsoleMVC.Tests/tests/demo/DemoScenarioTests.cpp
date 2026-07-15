// End-to-end demo scenario: drives the exact console flow described in the
// "반도체 시료 생산주문관리 시스템" spec (주문 접수 -> 승인(재고 부족) ->
// 생산 -> 출고 -> 모니터링) through the real Application/Controller/View
// stack, using ScriptedConsoleIO instead of a real terminal. This is meant
// to demonstrate the whole MVC wiring works together, not just individual
// units.

#include "domain/Domain.h"
#include "mvc/Mvc.h"

#include <gtest/gtest.h>

namespace {

using namespace domain;

class DemoScenarioTest : public ::testing::Test {
protected:
    InMemorySampleRepository sampleRepository;
    InMemoryOrderRepository orderRepository;
    ProductionLine productionLine{sampleRepository, orderRepository};
    OrderService orderService{sampleRepository, orderRepository, productionLine};

    std::shared_ptr<controllers::SampleController> sampleController;
    std::shared_ptr<controllers::OrderController> orderController;
    std::shared_ptr<controllers::ApprovalController> approvalController;
    std::shared_ptr<controllers::MonitoringController> monitoringController;
    std::shared_ptr<controllers::ProductionController> productionController;
    std::shared_ptr<controllers::ShipmentController> shipmentController;

    mvc::ConsoleApplication app{"S-SEMI", "반도체 시료 생산주문관리 시스템"};

    void SetUp() override {
        sampleRepository.Add(Sample("S-003", "SiC 파워기판-6인치", 0.8, 0.92, 30));

        sampleController = std::make_shared<controllers::SampleController>(sampleRepository);
        orderController = std::make_shared<controllers::OrderController>(sampleRepository, orderService);
        approvalController = std::make_shared<controllers::ApprovalController>(
            sampleRepository, orderRepository, orderService);
        monitoringController = std::make_shared<controllers::MonitoringController>(sampleRepository, orderService);
        productionController = std::make_shared<controllers::ProductionController>(productionLine);
        shipmentController = std::make_shared<controllers::ShipmentController>(
            sampleRepository, orderRepository, orderService);

        app.RegisterController("1", sampleController);
        app.RegisterController("2", orderController);
        app.RegisterController("3", approvalController);
        app.RegisterController("4", monitoringController);
        app.RegisterController("5", productionController);
        app.RegisterController("6", shipmentController);
    }
};

TEST_F(DemoScenarioTest, FullOrderLifecycleFromReservationToRelease) {
    // Entries entering/leaving a controller (root menu keys, "0" back) don't
    // pause; every leaf action (RequiresPause() == true, the default) needs
    // one "" entry afterward to acknowledge Menu's "press enter" prompt
    // before the screen redraws.
    mvc::ScriptedConsoleIO io({
        // [2] 시료 주문 -> [1] 시료 예약
        "2", "1", "S-003", "삼성전자 파운드리", "200", "", "0",
        // [3] 주문 승인/거절 -> [1] 목록 -> [2] 승인
        "3", "1", "", "2", "ORD-0001", "", "0",
        // [5] 생산 라인 -> [1] 현황 -> [2] 생산 완료 처리
        "5", "1", "", "2", "", "0",
        // [6] 출고 처리 -> [1] 목록 -> [2] 출고
        "6", "1", "", "2", "ORD-0001", "", "0",
        // [4] 모니터링 -> [1] 대시보드
        "4", "1", "", "0",
        // 종료
        "0",
    });

    app.Run(io);

    // 재고 부족(30 < 200) -> shortfall 170 -> ceil(170/0.92) = 185 실생산
    auto sample = sampleRepository.FindById("S-003");
    ASSERT_TRUE(sample.has_value());
    EXPECT_EQ(sample->GetStock(), 15); // 185 생산 - 170 부족분 소비 = 15 잔여 재고

    auto order = orderRepository.FindById("ORD-0001");
    ASSERT_TRUE(order.has_value());
    EXPECT_EQ(order->GetStatus(), OrderStatus::Released);

    EXPECT_FALSE(productionLine.HasActiveJob());

    const std::string output = io.Output();
    EXPECT_NE(output.find("예약 접수 완료"), std::string::npos);
    EXPECT_NE(output.find("생산 라인에 등록"), std::string::npos);
    EXPECT_NE(output.find("생산 완료"), std::string::npos);
    EXPECT_NE(output.find("출고 처리 완료"), std::string::npos);
    EXPECT_NE(output.find("RELEASED"), std::string::npos);
}

TEST_F(DemoScenarioTest, RejectedOrderNeverReachesShipmentAndIsExcludedFromMonitoring) {
    mvc::ScriptedConsoleIO io({
        "2", "1", "S-003", "고객B", "5", "", "0",
        "3", "3", "ORD-0001", "", "0", // 주문 거절
        "4", "1", "", "0",
        "0",
    });

    app.Run(io);

    auto order = orderRepository.FindById("ORD-0001");
    ASSERT_TRUE(order.has_value());
    EXPECT_EQ(order->GetStatus(), OrderStatus::Rejected);

    auto counts = orderService.CountOrdersByStatus();
    int total = 0;
    for (const auto& [status, count] : counts) {
        total += count;
    }
    EXPECT_EQ(total, 0); // the only order is REJECTED, excluded everywhere
}

TEST_F(DemoScenarioTest, SampleListPaginatesAndSupportsNextPreviousNavigation) {
    // kTablePageSize is 5; register enough samples to need 2 pages (S-003
    // from SetUp + 5 more = 6 samples -> pages of 5/1).
    for (int i = 1; i <= 5; ++i) {
        sampleRepository.Add(Sample("S-EXTRA-" + std::to_string(i), "추가 시료 " + std::to_string(i), 1.0, 1.0, 10));
    }

    mvc::ScriptedConsoleIO io({
        // [1] 시료 관리 -> [2] 시료 조회 -> n(2페이지) -> p(1페이지로) -> 아무 키(닫기) -> 뒤로 -> 종료
        "1", "2", "n", "p", "", "0",
        "0",
    });

    app.Run(io);

    const std::string output = io.Output();
    EXPECT_NE(output.find("페이지 1 / 2"), std::string::npos);
    EXPECT_NE(output.find("페이지 2 / 2"), std::string::npos);
    EXPECT_NE(output.find("총 6종"), std::string::npos);
}

} // namespace
