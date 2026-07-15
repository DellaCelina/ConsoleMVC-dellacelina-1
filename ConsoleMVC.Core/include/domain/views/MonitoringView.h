#pragma once

#include "domain/OrderService.h"
#include "domain/OrderStatus.h"
#include "domain/Sample.h"
#include "mvc/Color.h"
#include "mvc/View.h"

#include <map>
#include <sstream>
#include <vector>

namespace domain::views {

struct SampleInventoryRow {
    Sample sample;
    InventoryLevel level;
};

struct MonitoringViewModel {
    std::map<domain::OrderStatus, int> statusCounts;
    std::vector<SampleInventoryRow> inventory;
};

// Renders the monitoring dashboard: order counts by status (REJECTED
// excluded) and per-sample inventory level (여유/부족/고갈).
class MonitoringView final : public mvc::IView<MonitoringViewModel> {
public:
    void Render(mvc::IConsoleIO& io, const MonitoringViewModel& model) override {
        mvc::WriteColoredLine(io, mvc::Color::BrightCyan, "[상태별 주문 현황]");
        for (auto status : {domain::OrderStatus::Reserved, domain::OrderStatus::Confirmed,
                             domain::OrderStatus::Producing, domain::OrderStatus::Released}) {
            auto it = model.statusCounts.find(status);
            int count = (it != model.statusCounts.end()) ? it->second : 0;

            io.Write("  ");
            io.SetColor(domain::ToColor(status));
            io.Write(domain::ToString(status));
            io.ResetColor();
            io.WriteLine(" : " + std::to_string(count) + "건");
        }

        io.WriteLine("");
        mvc::WriteColoredLine(io, mvc::Color::BrightCyan, "[재고 현황]");
        if (model.inventory.empty()) {
            io.WriteLine("  (등록된 시료가 없습니다)");
            return;
        }
        for (const auto& row : model.inventory) {
            std::ostringstream oss;
            oss << "  " << row.sample.GetName() << "  | 재고 " << row.sample.GetStock() << "ea"
                << "  | 상태 ";
            io.Write(oss.str());

            io.SetColor(ToColor(row.level));
            io.Write(ToString(row.level));
            io.ResetColor();
            io.WriteLine("");
        }
    }
};

} // namespace domain::views
