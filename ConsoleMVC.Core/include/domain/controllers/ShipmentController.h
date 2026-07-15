#pragma once

#include "domain/OrderService.h"
#include "domain/Repositories.h"
#include "mvc/Controller.h"

namespace domain::controllers {

// 출고 처리: CONFIRMED 주문에 대해 출고 실행.
class ShipmentController final : public mvc::IController {
public:
    ShipmentController(SampleRepository& sampleRepository, OrderRepository& orderRepository,
                        OrderService& orderService);

    std::string GetTitle() const override;
    mvc::Menu BuildMenu() override;

private:
    SampleRepository& sampleRepository_;
    OrderRepository& orderRepository_;
    OrderService& orderService_;

    bool ListShippable(mvc::IConsoleIO& io);
    bool Ship(mvc::IConsoleIO& io);
};

} // namespace domain::controllers
