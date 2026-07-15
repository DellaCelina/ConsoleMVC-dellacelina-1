#include "domain/controllers/MonitoringController.h"

#include "domain/UiConstants.h"
#include "domain/views/MonitoringView.h"
#include "mvc/Command.h"
#include "mvc/PagedList.h"

namespace domain::controllers {

MonitoringController::MonitoringController(SampleRepository& sampleRepository, OrderService& orderService)
    : sampleRepository_(sampleRepository), orderService_(orderService) {}

std::string MonitoringController::GetTitle() const {
    return "모니터링";
}

mvc::Menu MonitoringController::BuildMenu() {
    mvc::Menu menu(GetTitle());
    menu.AddCommand(std::make_shared<mvc::FunctionCommand>(
        "1", "주문량/재고량 확인", [this](mvc::IConsoleIO& io) { return ShowDashboard(io); },
        /*requiresPause=*/false));
    menu.AddCommand(std::make_shared<mvc::FunctionCommand>(
        "0", "뒤로", [](mvc::IConsoleIO&) { return false; }));
    return menu;
}

bool MonitoringController::ShowDashboard(mvc::IConsoleIO& io) {
    auto statusCounts = orderService_.CountOrdersByStatus();

    std::vector<domain::views::SampleInventoryRow> inventory;
    for (const auto& sample : sampleRepository_.GetAll()) {
        inventory.push_back({sample, orderService_.GetInventoryLevel(sample.GetId())});
    }

    mvc::ShowPagedList<domain::views::SampleInventoryRow>(
        io, "모니터링 - 재고 현황", inventory, kTablePageSize, &domain::views::RenderInventoryRow,
        [&statusCounts](mvc::IConsoleIO& out) { domain::views::RenderStatusCounts(out, statusCounts); });
    return true;
}

} // namespace domain::controllers
