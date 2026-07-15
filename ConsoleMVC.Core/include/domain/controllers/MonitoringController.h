#pragma once

#include "domain/OrderService.h"
#include "domain/Repositories.h"
#include "mvc/Controller.h"

namespace domain::controllers {

// 모니터링: 상태별 주문 수 및 시료별 재고 현황.
class MonitoringController final : public mvc::IController {
public:
    MonitoringController(SampleRepository& sampleRepository, OrderService& orderService);

    std::string GetTitle() const override;
    mvc::Menu BuildMenu() override;

private:
    SampleRepository& sampleRepository_;
    OrderService& orderService_;

    bool ShowDashboard(mvc::IConsoleIO& io);
};

} // namespace domain::controllers
