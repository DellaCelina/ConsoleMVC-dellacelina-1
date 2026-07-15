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

} // namespace domain
