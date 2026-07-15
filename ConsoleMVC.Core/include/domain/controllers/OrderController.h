#pragma once

#include "domain/OrderService.h"
#include "domain/Repositories.h"
#include "mvc/Controller.h"

namespace domain::controllers {

// 주문 (접수): 고객이 원하는 시료/수량으로 신규 예약 주문 생성.
class OrderController final : public mvc::IController {
public:
    OrderController(SampleRepository& sampleRepository, OrderService& orderService);

    std::string GetTitle() const override;
    mvc::Menu BuildMenu() override;

private:
    SampleRepository& sampleRepository_;
    OrderService& orderService_;

    bool PlaceOrder(mvc::IConsoleIO& io);
};

} // namespace domain::controllers
