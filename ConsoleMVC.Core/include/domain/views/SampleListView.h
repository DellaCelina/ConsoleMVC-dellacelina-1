#pragma once

#include "domain/Sample.h"
#include "mvc/View.h"

#include <iomanip>
#include <sstream>
#include <vector>

namespace domain::views {

// Renders "시료 조회": all registered samples with current stock.
class SampleListView final : public mvc::IView<std::vector<Sample>> {
public:
    void Render(mvc::IConsoleIO& io, const std::vector<Sample>& samples) override {
        io.WriteLine("등록 시료 목록 (총 " + std::to_string(samples.size()) + "종)");
        if (samples.empty()) {
            io.WriteLine("  (등록된 시료가 없습니다)");
            return;
        }

        for (const auto& sample : samples) {
            std::ostringstream oss;
            oss << "  " << sample.GetId() << "  " << sample.GetName()
                << "  | 평균생산시간 " << sample.GetAvgProductionTimeMinutes() << "min/ea"
                << "  | 수율 " << std::fixed << std::setprecision(2) << sample.GetYieldRate()
                << "  | 재고 " << sample.GetStock() << "ea";
            io.WriteLine(oss.str());
        }
    }
};

} // namespace domain::views
