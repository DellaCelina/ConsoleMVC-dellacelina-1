#pragma once

#include "domain/Sample.h"
#include "mvc/Color.h"
#include "mvc/ConsoleIO.h"

#include <iomanip>
#include <sstream>

namespace domain::views {

// Renders one row of the paginated 시료 목록/검색 table (see
// mvc::ShowPagedList).
inline void RenderSampleRow(mvc::IConsoleIO& io, const Sample& sample) {
    std::ostringstream oss;
    oss << "  " << sample.GetId() << "  " << sample.GetName()
        << "  | 평균생산시간 " << sample.GetAvgProductionTimeMinutes() << "min/ea"
        << "  | 수율 " << std::fixed << std::setprecision(2) << sample.GetYieldRate()
        << "  | 재고 ";
    io.Write(oss.str());

    io.SetColor(sample.GetStock() > 0 ? mvc::Color::BrightGreen : mvc::Color::BrightRed);
    io.Write(std::to_string(sample.GetStock()) + "ea");
    io.ResetColor();
    io.WriteLine("");
}

} // namespace domain::views
