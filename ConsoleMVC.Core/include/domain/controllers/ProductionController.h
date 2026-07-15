#pragma once

#include "domain/ProductionLine.h"
#include "mvc/Controller.h"

namespace domain::controllers {

// 생산 라인: 현재 생산 중인 시료 및 대기 큐 확인, 생산 완료 처리(진행).
class ProductionController final : public mvc::IController {
public:
    explicit ProductionController(ProductionLine& productionLine);

    std::string GetTitle() const override;
    mvc::Menu BuildMenu() override;

private:
    ProductionLine& productionLine_;

    bool ShowStatus(mvc::IConsoleIO& io);
    bool CompleteCurrent(mvc::IConsoleIO& io);
};

} // namespace domain::controllers
