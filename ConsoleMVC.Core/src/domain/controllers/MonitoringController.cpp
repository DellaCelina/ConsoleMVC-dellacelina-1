#include "domain/controllers/MonitoringController.h"

#include "domain/views/MonitoringView.h"
#include "mvc/Command.h"

namespace domain::controllers {

MonitoringController::MonitoringController(SampleRepository& sampleRepository, OrderService& orderService)
    : sampleRepository_(sampleRepository), orderService_(orderService) {}

std::string MonitoringController::GetTitle() const {
    return "모니터링";
}

mvc::Menu MonitoringController::BuildMenu() {
    mvc::Menu menu(GetTitle());
    menu.AddCommand(std::make_shared<mvc::FunctionCommand>(
        "1", "주문량/재고량 확인", [this](mvc::IConsoleIO& io) { return ShowDashboard(io); }));
    menu.AddCommand(std::make_shared<mvc::FunctionCommand>(
        "0", "뒤로", [](mvc::IConsoleIO&) { return false; }));
    return menu;
}

bool MonitoringController::ShowDashboard(mvc::IConsoleIO& io) {
    domain::views::MonitoringViewModel model;
    model.statusCounts = orderService_.CountOrdersByStatus();

    for (const auto& sample : sampleRepository_.GetAll()) {
        model.inventory.push_back({sample, orderService_.GetInventoryLevel(sample.GetId())});
    }

    domain::views::MonitoringView view;
    view.Render(io, model);
    return true;
}

} // namespace domain::controllers
