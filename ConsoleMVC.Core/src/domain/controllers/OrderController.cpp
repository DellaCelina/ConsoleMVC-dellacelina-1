#include "domain/controllers/OrderController.h"

#include "mvc/Color.h"
#include "mvc/Command.h"

namespace domain::controllers {

OrderController::OrderController(SampleRepository& sampleRepository, OrderService& orderService)
    : sampleRepository_(sampleRepository), orderService_(orderService) {}

std::string OrderController::GetTitle() const {
    return "시료 주문";
}

mvc::Menu OrderController::BuildMenu() {
    mvc::Menu menu(GetTitle());
    menu.AddCommand(std::make_shared<mvc::FunctionCommand>(
        "1", "시료 예약", [this](mvc::IConsoleIO& io) { return PlaceOrder(io); }));
    menu.AddCommand(std::make_shared<mvc::FunctionCommand>(
        "0", "뒤로", [](mvc::IConsoleIO&) { return false; }));
    return menu;
}

bool OrderController::PlaceOrder(mvc::IConsoleIO& io) {
    std::string sampleId;
    io.Write("시료 ID > ");
    if (!io.ReadLine(sampleId)) return false;

    if (!sampleRepository_.FindById(sampleId).has_value()) {
        mvc::WriteColoredLine(io, mvc::Color::Red, "등록되지 않은 시료 ID입니다: " + sampleId);
        return true;
    }

    std::string customerName;
    io.Write("고객명 > ");
    if (!io.ReadLine(customerName)) return false;

    std::string quantityInput;
    io.Write("주문 수량 > ");
    if (!io.ReadLine(quantityInput)) return false;

    int quantity = 0;
    try {
        quantity = std::stoi(quantityInput);
    } catch (const std::exception&) {
        io.WriteLine("수량은 숫자로 입력해 주세요.");
        return true;
    }

    Order created;
    auto result = orderService_.PlaceOrder(sampleId, customerName, quantity, &created);
    if (result.success) {
        mvc::WriteColoredLine(io, mvc::Color::BrightGreen, result.message);
        io.Write("현재 상태 : ");
        io.SetColor(domain::ToColor(created.GetStatus()));
        io.Write(domain::ToString(created.GetStatus()));
        io.ResetColor();
        io.WriteLine("");
    } else {
        mvc::WriteColoredLine(io, mvc::Color::Red, "오류: " + result.message);
    }
    return true;
}

} // namespace domain::controllers
