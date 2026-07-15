#pragma once

#include "domain/OrderService.h"
#include "domain/OrderStatus.h"
#include "domain/Sample.h"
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
        io.WriteLine("[상태별 주문 현황]");
        for (auto status : {domain::OrderStatus::Reserved, domain::OrderStatus::Confirmed,
                             domain::OrderStatus::Producing, domain::OrderStatus::Released}) {
            auto it = model.statusCounts.find(status);
            int count = (it != model.statusCounts.end()) ? it->second : 0;
            io.WriteLine("  " + domain::ToString(status) + " : " + std::to_string(count) + "건");
        }

        io.WriteLine("");
        io.WriteLine("[재고 현황]");
        if (model.inventory.empty()) {
            io.WriteLine("  (등록된 시료가 없습니다)");
            return;
        }
        for (const auto& row : model.inventory) {
            std::ostringstream oss;
            oss << "  " << row.sample.GetName() << "  | 재고 " << row.sample.GetStock() << "ea"
                << "  | 상태 " << domain::ToString(row.level);
            io.WriteLine(oss.str());
        }
    }
};

} // namespace domain::views
