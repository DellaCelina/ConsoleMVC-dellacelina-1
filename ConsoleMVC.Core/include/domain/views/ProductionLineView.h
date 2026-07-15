#pragma once

#include "domain/ProductionLine.h"
#include "mvc/Color.h"
#include "mvc/View.h"

#include <optional>
#include <sstream>
#include <vector>

namespace domain::views {

struct ProductionLineViewModel {
    std::optional<ProductionJob> active;
    std::vector<ProductionJob> queued; // FIFO order, excludes active
};

// Renders "생산 라인": the job currently occupying the (single) line and
// the FIFO queue of jobs waiting behind it.
class ProductionLineView final : public mvc::IView<ProductionLineViewModel> {
public:
    void Render(mvc::IConsoleIO& io, const ProductionLineViewModel& model) override {
        mvc::WriteColoredLine(io, mvc::Color::BrightCyan, "[현재 생산 중]");
        if (!model.active.has_value()) {
            io.WriteLine("  (생산 중인 작업이 없습니다)");
        } else {
            io.SetColor(mvc::Color::BrightBlue);
            io.WriteLine("  " + FormatJob(*model.active));
            io.ResetColor();
        }

        io.WriteLine("");
        mvc::WriteColoredLine(io, mvc::Color::BrightCyan, "[대기 중인 생산 큐 (FIFO)]");
        if (model.queued.empty()) {
            io.WriteLine("  (대기 중인 작업이 없습니다)");
            return;
        }
        int order = 1;
        for (const auto& job : model.queued) {
            io.WriteLine("  " + std::to_string(order++) + ". " + FormatJob(job));
        }
    }

private:
    static std::string FormatJob(const ProductionJob& job) {
        std::ostringstream oss;
        oss << job.orderId << "  " << job.sampleName
            << "  | 부족분 " << job.shortfall << "ea"
            << "  | 실생산량 " << job.actualQuantity << "ea"
            << "  | 예상 소요 " << job.durationMinutes << "min";
        return oss.str();
    }
};

} // namespace domain::views
