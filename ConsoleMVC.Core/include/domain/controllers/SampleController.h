#pragma once

#include "domain/Repositories.h"
#include "mvc/Controller.h"

namespace domain::controllers {

// 시료 관리: 등록 / 목록 조회 / 이름 검색.
class SampleController final : public mvc::IController {
public:
    explicit SampleController(SampleRepository& sampleRepository);

    std::string GetTitle() const override;
    mvc::Menu BuildMenu() override;

private:
    SampleRepository& sampleRepository_;

    bool Register(mvc::IConsoleIO& io);
    bool ListAll(mvc::IConsoleIO& io);
    bool SearchByName(mvc::IConsoleIO& io);
};

} // namespace domain::controllers
