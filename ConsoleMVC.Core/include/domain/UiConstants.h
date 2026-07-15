#pragma once

#include <cstddef>

namespace domain {

// Rows per screen for every paginated table in the app (시료 목록, 주문
// 목록, 생산 큐, 재고 현황, ...). One shared constant keeps paging feel
// consistent across screens.
constexpr std::size_t kTablePageSize = 5;

} // namespace domain
