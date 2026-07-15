#pragma once

#include "domain/Order.h"
#include "domain/OrderStatus.h"
#include "mvc/Color.h"
#include "mvc/ConsoleIO.h"

#include <sstream>
#include <string>

namespace domain::views {

struct OrderRow {
    Order order;
    std::string sampleName;
};

// Renders one row of a paginated order table (RESERVED approval queue,
// CONFIRMED shipment queue, ...); see mvc::ShowPagedList.
inline void RenderOrderRow(mvc::IConsoleIO& io, const OrderRow& row) {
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

} // namespace domain::views
