#pragma once

#include "domain/OrderService.h"
#include "domain/Repositories.h"
#include "mvc/Controller.h"

namespace domain::controllers {

// 주문 승인/거절: RESERVED 목록을 보고 개별 주문을 승인하거나 거절.
class ApprovalController final : public mvc::IController {
public:
    ApprovalController(SampleRepository& sampleRepository, OrderRepository& orderRepository,
                        OrderService& orderService);

    std::string GetTitle() const override;
    mvc::Menu BuildMenu() override;

private:
    SampleRepository& sampleRepository_;
    OrderRepository& orderRepository_;
    OrderService& orderService_;

    bool ListReserved(mvc::IConsoleIO& io);
    bool Approve(mvc::IConsoleIO& io);
    bool Reject(mvc::IConsoleIO& io);
};

} // namespace domain::controllers
