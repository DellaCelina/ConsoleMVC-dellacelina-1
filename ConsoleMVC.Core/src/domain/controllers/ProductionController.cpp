#include "domain/controllers/ProductionController.h"

#include "domain/views/ProductionLineView.h"
#include "mvc/Color.h"
#include "mvc/Command.h"

namespace domain::controllers {

ProductionController::ProductionController(ProductionLine& productionLine) : productionLine_(productionLine) {}

std::string ProductionController::GetTitle() const {
    return "생산 라인";
}

mvc::Menu ProductionController::BuildMenu() {
    mvc::Menu menu(GetTitle());
    menu.AddCommand(std::make_shared<mvc::FunctionCommand>(
        "1", "생산 현황 조회", [this](mvc::IConsoleIO& io) { return ShowStatus(io); }));
    menu.AddCommand(std::make_shared<mvc::FunctionCommand>(
        "2", "현재 작업 생산 완료 처리", [this](mvc::IConsoleIO& io) { return CompleteCurrent(io); }));
    menu.AddCommand(std::make_shared<mvc::FunctionCommand>(
        "0", "뒤로", [](mvc::IConsoleIO&) { return false; }));
    return menu;
}

bool ProductionController::ShowStatus(mvc::IConsoleIO& io) {
    domain::views::ProductionLineViewModel model;
    model.active = productionLine_.GetActiveJob();
    model.queued = productionLine_.GetQueuedJobs();

    domain::views::ProductionLineView view;
    view.Render(io, model);
    return true;
}

bool ProductionController::CompleteCurrent(mvc::IConsoleIO& io) {
    auto job = productionLine_.ProcessNext();
    if (!job.has_value()) {
        mvc::WriteColoredLine(io, mvc::Color::BrightYellow, "현재 생산 중인 작업이 없습니다.");
        return true;
    }

    mvc::WriteColoredLine(io, mvc::Color::BrightGreen,
                          "생산 완료: " + job->orderId + " (" + job->sampleName + ") 실생산량 " +
                              std::to_string(job->actualQuantity) + "ea -> 주문 상태 CONFIRMED");
    return true;
}

} // namespace domain::controllers
