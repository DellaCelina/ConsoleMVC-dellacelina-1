#include "domain/controllers/ProductionController.h"

#include "domain/UiConstants.h"
#include "domain/views/ProductionLineView.h"
#include "mvc/Color.h"
#include "mvc/Command.h"
#include "mvc/PagedList.h"

namespace domain::controllers {

ProductionController::ProductionController(ProductionLine& productionLine) : productionLine_(productionLine) {}

std::string ProductionController::GetTitle() const {
    return "생산 라인";
}

mvc::Menu ProductionController::BuildMenu() {
    mvc::Menu menu(GetTitle());
    menu.AddCommand(std::make_shared<mvc::FunctionCommand>(
        "1", "생산 현황 조회", [this](mvc::IConsoleIO& io) { return ShowStatus(io); },
        /*requiresPause=*/false));
    menu.AddCommand(std::make_shared<mvc::FunctionCommand>(
        "2", "현재 작업 생산 완료 처리", [this](mvc::IConsoleIO& io) { return CompleteCurrent(io); }));
    menu.AddCommand(std::make_shared<mvc::FunctionCommand>(
        "0", "뒤로", [](mvc::IConsoleIO&) { return false; }));
    return menu;
}

bool ProductionController::ShowStatus(mvc::IConsoleIO& io) {
    auto active = productionLine_.GetActiveJob();

    std::vector<domain::views::QueuedJobRow> queued;
    std::size_t index = 1;
    for (const auto& job : productionLine_.GetQueuedJobs()) {
        queued.push_back({index++, job});
    }

    mvc::ShowPagedList<domain::views::QueuedJobRow>(
        io, "생산 라인 - 대기 중인 생산 큐 (FIFO)", queued, kTablePageSize, &domain::views::RenderQueuedJobRow,
        [&active](mvc::IConsoleIO& out) { domain::views::RenderActiveJob(out, active); });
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
