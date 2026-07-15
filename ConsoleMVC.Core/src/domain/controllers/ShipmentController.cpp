#include "domain/controllers/ShipmentController.h"

#include "domain/UiConstants.h"
#include "domain/views/OrderListView.h"
#include "mvc/Color.h"
#include "mvc/Command.h"
#include "mvc/PagedList.h"

namespace domain::controllers {

namespace {
std::vector<domain::views::OrderRow> BuildConfirmedRows(SampleRepository& sampleRepository,
                                                          OrderRepository& orderRepository) {
    std::vector<domain::views::OrderRow> rows;
    for (const auto& order : orderRepository.GetAll()) {
        if (order.GetStatus() != OrderStatus::Confirmed) continue;

        std::string sampleName = order.GetSampleId();
        if (auto sample = sampleRepository.FindById(order.GetSampleId()); sample.has_value()) {
            sampleName = sample->GetName();
        }
        rows.push_back({order, sampleName});
    }
    return rows;
}
} // namespace

ShipmentController::ShipmentController(SampleRepository& sampleRepository, OrderRepository& orderRepository,
                                        OrderService& orderService)
    : sampleRepository_(sampleRepository), orderRepository_(orderRepository), orderService_(orderService) {}

std::string ShipmentController::GetTitle() const {
    return "출고 처리";
}

mvc::Menu ShipmentController::BuildMenu() {
    mvc::Menu menu(GetTitle());
    menu.AddCommand(std::make_shared<mvc::FunctionCommand>(
        "1", "출고 가능 주문 목록 (CONFIRMED)", [this](mvc::IConsoleIO& io) { return ListShippable(io); },
        /*requiresPause=*/false));
    menu.AddCommand(std::make_shared<mvc::FunctionCommand>(
        "2", "출고 처리", [this](mvc::IConsoleIO& io) { return Ship(io); }));
    menu.AddCommand(std::make_shared<mvc::FunctionCommand>(
        "0", "뒤로", [](mvc::IConsoleIO&) { return false; }));
    return menu;
}

bool ShipmentController::ListShippable(mvc::IConsoleIO& io) {
    auto rows = BuildConfirmedRows(sampleRepository_, orderRepository_);
    mvc::ShowPagedList<domain::views::OrderRow>(io, "출고 가능 주문 목록 (CONFIRMED)", rows, kTablePageSize,
                                                &domain::views::RenderOrderRow);
    return true;
}

bool ShipmentController::Ship(mvc::IConsoleIO& io) {
    std::string orderId;
    io.Write("출고할 주문번호 > ");
    if (!io.ReadLine(orderId)) return false;

    auto result = orderService_.ShipOrder(orderId);
    mvc::WriteColoredLine(io, result.success ? mvc::Color::BrightGreen : mvc::Color::Red,
                          result.success ? result.message : ("오류: " + result.message));
    return true;
}

} // namespace domain::controllers
