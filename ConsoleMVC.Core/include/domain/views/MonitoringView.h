#pragma once

#include "domain/OrderService.h"
#include "domain/OrderStatus.h"
#include "domain/Sample.h"
#include "mvc/Color.h"
#include "mvc/ConsoleIO.h"

#include <map>
#include <sstream>
#include <string>

namespace domain::views {

struct SampleInventoryRow {
    Sample sample;
    InventoryLevel level;
};

// Renders "[상태별 주문 현황]": a short, fixed-length (4 rows) summary, so
// it is always shown in full above the (potentially long, paginated)
// inventory table.
inline void RenderStatusCounts(mvc::IConsoleIO& io, const std::map<domain::OrderStatus, int>& statusCounts) {
    mvc::WriteColoredLine(io, mvc::Color::BrightCyan, "[상태별 주문 현황]");
    for (auto status : {domain::OrderStatus::Reserved, domain::OrderStatus::Confirmed,
                         domain::OrderStatus::Producing, domain::OrderStatus::Released}) {
        auto it = statusCounts.find(status);
        int count = (it != statusCounts.end()) ? it->second : 0;

        io.Write("  ");
        io.SetColor(domain::ToColor(status));
        io.Write(domain::ToString(status));
        io.ResetColor();
        io.WriteLine(" : " + std::to_string(count) + "건");
    }
}

// Renders one row of the paginated "[재고 현황]" table; see
// mvc::ShowPagedList.
inline void RenderInventoryRow(mvc::IConsoleIO& io, const SampleInventoryRow& row) {
    std::ostringstream oss;
    oss << "  " << row.sample.GetName() << "  | 재고 " << row.sample.GetStock() << "ea"
        << "  | 상태 ";
    io.Write(oss.str());

    io.SetColor(ToColor(row.level));
    io.Write(ToString(row.level));
    io.ResetColor();
    io.WriteLine("");
}

} // namespace domain::views
