#pragma once

#include "domain/Order.h"
#include "domain/OrderStatus.h"
#include "mvc/Color.h"
#include "mvc/View.h"

#include <sstream>
#include <string>
#include <vector>

namespace domain::views {

struct OrderRow {
    Order order;
    std::string sampleName;
};

// Renders a list of orders (used for RESERVED approval queue, CONFIRMED
// shipment queue, etc). The title is decided by the caller/controller.
class OrderListView final : public mvc::IView<std::vector<OrderRow>> {
public:
    void Render(mvc::IConsoleIO& io, const std::vector<OrderRow>& rows) override {
        if (rows.empty()) {
            io.WriteLine("  (해당하는 주문이 없습니다)");
            return;
        }

        for (const auto& row : rows) {
            std::ostringstream oss;
            oss << "  " << row.order.GetId() << "  " << row.order.GetCustomerName()
                << "  | " << row.sampleName << "  | " << row.order.GetQuantity() << "ea"
                << "  | ";
            io.Write(oss.str());

            io.SetColor(domain::ToColor(row.order.GetStatus()));
            io.Write(domain::ToString(row.order.GetStatus()));
            io.ResetColor();
            io.WriteLine("");
        }
    }
};

} // namespace domain::views
