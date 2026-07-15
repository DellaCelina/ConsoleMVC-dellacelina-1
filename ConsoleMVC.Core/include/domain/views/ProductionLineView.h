#pragma once

#include "domain/ProductionLine.h"
#include "mvc/Color.h"
#include "mvc/ConsoleIO.h"

#include <optional>
#include <sstream>
#include <string>

namespace domain::views {

inline std::string FormatProductionJob(const ProductionJob& job) {
    std::ostringstream oss;
    oss << job.orderId << "  " << job.sampleName << "  | 부족분 " << job.shortfall << "ea"
        << "  | 실생산량 " << job.actualQuantity << "ea"
        << "  | 예상 소요 " << job.durationMinutes << "min";
    return oss.str();
}

// Renders "[현재 생산 중]": at most one job (the line only ever runs one at
// a time), so this is always shown in full above the (potentially long,
// paginated) queue table.
inline void RenderActiveJob(mvc::IConsoleIO& io, const std::optional<ProductionJob>& active) {
    mvc::WriteColoredLine(io, mvc::Color::BrightCyan, "[현재 생산 중]");
    if (!active.has_value()) {
        io.WriteLine("  (생산 중인 작업이 없습니다)");
        return;
    }
    io.SetColor(mvc::Color::BrightBlue);
    io.WriteLine("  " + FormatProductionJob(*active));
    io.ResetColor();
}

// One row of the paginated "[대기 중인 생산 큐 (FIFO)]" table; see
// mvc::ShowPagedList. `index` is the 1-based FIFO position, precomputed by
// the caller so it stays correct across pages.
struct QueuedJobRow {
    std::size_t index;
    ProductionJob job;
};

inline void RenderQueuedJobRow(mvc::IConsoleIO& io, const QueuedJobRow& row) {
    io.WriteLine("  " + std::to_string(row.index) + ". " + FormatProductionJob(row.job));
}

} // namespace domain::views
