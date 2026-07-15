#pragma once

#include "mvc/ConsoleIO.h"

namespace mvc {

// Generic View contract: renders a TViewModel to an IConsoleIO. Keeping the
// view model type generic lets each screen (list, detail, dashboard, ...)
// define exactly the data it needs without depending on domain Models
// directly.
template <typename TViewModel>
class IView {
public:
    virtual ~IView() = default;
    virtual void Render(IConsoleIO& io, const TViewModel& viewModel) = 0;
};

} // namespace mvc
