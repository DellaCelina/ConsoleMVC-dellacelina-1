#pragma once

#include "mvc/Color.h"

#include <string>

namespace domain {

// Order lifecycle per the S-Semi sample production/order management spec.
enum class OrderStatus {
    Reserved,   // 주문 접수
    Rejected,   // 주문 거절 (정상 흐름 제외, 모니터링에서 제외)
    Producing,  // 승인 완료, 재고 부족으로 생산 중
    Confirmed,  // 승인 완료, 출고 대기 중
    Released,   // 출고 완료
};

std::string ToString(OrderStatus status);

// Color a status badge is drawn in across every view (order lists,
// monitoring dashboard, ...) so the same status always reads the same way.
mvc::Color ToColor(OrderStatus status);

} // namespace domain
