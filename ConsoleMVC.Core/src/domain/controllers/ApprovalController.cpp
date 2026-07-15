#include "domain/controllers/ApprovalController.h"

#include "domain/UiConstants.h"
#include "domain/views/OrderListView.h"
#include "mvc/Color.h"
#include "mvc/Command.h"
#include "mvc/PagedList.h"

namespace domain::controllers {

namespace {
std::vector<domain::views::OrderRow> BuildReservedRows(SampleRepository& sampleRepository,
                                                         OrderRepository& orderRepository) {
    std::vector<domain::views::OrderRow> rows;
    for (const auto& order : orderRepository.GetAll()) {
        if (order.GetStatus() != OrderStatus::Reserved) continue;

        std::string sampleName = order.GetSampleId();
        if (auto sample = sampleRepository.FindById(order.GetSampleId()); sample.has_value()) {
            sampleName = sample->GetName();
        }
        rows.push_back({order, sampleName});
    }
    return rows;
}
} // namespace

ApprovalController::ApprovalController(SampleRepository& sampleRepository, OrderRepository& orderRepository,
                                        OrderService& orderService)
    : sampleRepository_(sampleRepository), orderRepository_(orderRepository), orderService_(orderService) {}

std::string ApprovalController::GetTitle() const {
    return "주문 승인/거절";
}

mvc::Menu ApprovalController::BuildMenu() {
    mvc::Menu menu(GetTitle());
    menu.AddCommand(std::make_shared<mvc::FunctionCommand>(
        "1", "접수된 주문 목록 (RESERVED)", [this](mvc::IConsoleIO& io) { return ListReserved(io); },
        /*requiresPause=*/false));
    menu.AddCommand(std::make_shared<mvc::FunctionCommand>(
        "2", "주문 승인", [this](mvc::IConsoleIO& io) { return Approve(io); }));
    menu.AddCommand(std::make_shared<mvc::FunctionCommand>(
        "3", "주문 거절", [this](mvc::IConsoleIO& io) { return Reject(io); }));
    menu.AddCommand(std::make_shared<mvc::FunctionCommand>(
        "0", "뒤로", [](mvc::IConsoleIO&) { return false; }));
    return menu;
}

bool ApprovalController::ListReserved(mvc::IConsoleIO& io) {
    auto rows = BuildReservedRows(sampleRepository_, orderRepository_);
    mvc::ShowPagedList<domain::views::OrderRow>(io, "접수된 주문 목록 (RESERVED)", rows, kTablePageSize,
                                                &domain::views::RenderOrderRow);
    return true;
}

bool ApprovalController::Approve(mvc::IConsoleIO& io) {
    std::string orderId;
    io.Write("승인할 주문번호 > ");
    if (!io.ReadLine(orderId)) return false;

    auto result = orderService_.ApproveOrder(orderId);
    mvc::WriteColoredLine(io, result.success ? mvc::Color::BrightGreen : mvc::Color::Red,
                          result.success ? result.message : ("오류: " + result.message));
    return true;
}

bool ApprovalController::Reject(mvc::IConsoleIO& io) {
    std::string orderId;
    io.Write("거절할 주문번호 > ");
    if (!io.ReadLine(orderId)) return false;

    auto result = orderService_.RejectOrder(orderId);
    mvc::WriteColoredLine(io, result.success ? mvc::Color::BrightGreen : mvc::Color::Red,
                          result.success ? result.message : ("오류: " + result.message));
    return true;
}

} // namespace domain::controllers
