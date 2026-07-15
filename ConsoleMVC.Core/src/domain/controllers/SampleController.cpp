#include "domain/controllers/SampleController.h"

#include "domain/UiConstants.h"
#include "domain/views/SampleListView.h"
#include "mvc/Color.h"
#include "mvc/Command.h"
#include "mvc/PagedList.h"

#include <algorithm>
#include <cctype>
#include <iomanip>
#include <sstream>

namespace domain::controllers {

namespace {
std::string GenerateSampleId(std::size_t sequence) {
    std::ostringstream oss;
    oss << "S-" << std::setw(3) << std::setfill('0') << sequence;
    return oss.str();
}

std::string ToLower(std::string text) {
    std::transform(text.begin(), text.end(), text.begin(),
                    [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    return text;
}
} // namespace

SampleController::SampleController(SampleRepository& sampleRepository) : sampleRepository_(sampleRepository) {}

std::string SampleController::GetTitle() const {
    return "시료 관리";
}

mvc::Menu SampleController::BuildMenu() {
    mvc::Menu menu(GetTitle());
    menu.AddCommand(std::make_shared<mvc::FunctionCommand>(
        "1", "시료 등록", [this](mvc::IConsoleIO& io) { return Register(io); }));
    menu.AddCommand(std::make_shared<mvc::FunctionCommand>(
        "2", "시료 조회", [this](mvc::IConsoleIO& io) { return ListAll(io); },
        /*requiresPause=*/false));
    menu.AddCommand(std::make_shared<mvc::FunctionCommand>(
        "3", "시료 검색", [this](mvc::IConsoleIO& io) { return SearchByName(io); },
        /*requiresPause=*/false));
    menu.AddCommand(std::make_shared<mvc::FunctionCommand>(
        "0", "뒤로", [](mvc::IConsoleIO&) { return false; }));
    return menu;
}

bool SampleController::Register(mvc::IConsoleIO& io) {
    std::string name;
    io.Write("시료명 > ");
    if (!io.ReadLine(name)) return false;

    std::string avgTimeInput;
    io.Write("평균 생산시간(min/ea) > ");
    if (!io.ReadLine(avgTimeInput)) return false;

    std::string yieldInput;
    io.Write("수율(0~1) > ");
    if (!io.ReadLine(yieldInput)) return false;

    std::string stockInput;
    io.Write("초기 재고 > ");
    if (!io.ReadLine(stockInput)) return false;

    double avgTime = 0.0;
    double yieldRate = 1.0;
    int stock = 0;
    try {
        avgTime = std::stod(avgTimeInput);
        yieldRate = std::stod(yieldInput);
        stock = std::stoi(stockInput);
    } catch (const std::exception&) {
        mvc::WriteColoredLine(io, mvc::Color::Red, "입력 값이 올바르지 않습니다.");
        return true;
    }

    std::string id = GenerateSampleId(sampleRepository_.Count() + 1);
    Sample sample(id, name, avgTime, yieldRate, stock);
    sampleRepository_.Add(sample);

    mvc::WriteColoredLine(io, mvc::Color::BrightGreen, "등록 완료: " + id + " (" + name + ")");
    return true;
}

bool SampleController::ListAll(mvc::IConsoleIO& io) {
    auto samples = sampleRepository_.GetAll();
    mvc::ShowPagedList<Sample>(io, "등록 시료 목록 (총 " + std::to_string(samples.size()) + "종)", samples,
                               kTablePageSize, &domain::views::RenderSampleRow);
    return true;
}

bool SampleController::SearchByName(mvc::IConsoleIO& io) {
    std::string keyword;
    io.Write("검색어 > ");
    if (!io.ReadLine(keyword)) return false;

    std::string needle = ToLower(keyword);
    auto matches = sampleRepository_.Find([&](const Sample& sample) {
        return ToLower(sample.GetName()).find(needle) != std::string::npos;
    });

    mvc::ShowPagedList<Sample>(io, "\"" + keyword + "\" 검색 결과 (" + std::to_string(matches.size()) + "건)",
                               matches, kTablePageSize, &domain::views::RenderSampleRow);
    return true;
}

} // namespace domain::controllers
