#include "domain/OrderStatus.h"

namespace domain {

std::string ToString(OrderStatus status) {
    switch (status) {
        case OrderStatus::Reserved: return "RESERVED";
        case OrderStatus::Rejected: return "REJECTED";
        case OrderStatus::Producing: return "PRODUCING";
        case OrderStatus::Confirmed: return "CONFIRMED";
        case OrderStatus::Released: return "RELEASED";
    }
    return "UNKNOWN";
}

mvc::Color ToColor(OrderStatus status) {
    switch (status) {
        case OrderStatus::Reserved: return mvc::Color::BrightYellow;
        case OrderStatus::Rejected: return mvc::Color::BrightRed;
        case OrderStatus::Producing: return mvc::Color::Cyan;
        case OrderStatus::Confirmed: return mvc::Color::BrightBlue;
        case OrderStatus::Released: return mvc::Color::BrightGreen;
    }
    return mvc::Color::Default;
}

} // namespace domain
