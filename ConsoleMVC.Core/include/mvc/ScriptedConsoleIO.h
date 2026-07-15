#pragma once

#include "mvc/ConsoleIO.h"

#include <deque>
#include <sstream>
#include <string>

namespace mvc {

// Test/demo double for IConsoleIO: input lines are supplied up front and
// consumed in order, all output is captured into a single buffer instead of
// going to a real terminal. Reusable by any project's unit or demo tests.
class ScriptedConsoleIO final : public IConsoleIO {
public:
    explicit ScriptedConsoleIO(std::deque<std::string> scriptedInputs = {})
        : inputs_(std::move(scriptedInputs)) {}

    void Write(const std::string& text) override {
        output_ << text;
    }

    void WriteLine(const std::string& text) override {
        output_ << text << '\n';
    }

    bool ReadLine(std::string& out) override {
        if (inputs_.empty()) {
            return false;
        }
        out = inputs_.front();
        inputs_.pop_front();
        return true;
    }

    // Screen clearing/coloring are visual-only concerns with nothing to
    // assert on in a test transcript, so this double keeps every write
    // (across every "screen") in one flat, inspectable Output() buffer
    // instead of actually erasing it.
    void Clear() override { clearCount_++; }
    void SetColor(Color) override {}
    void ResetColor() override {}

    int ClearCount() const { return clearCount_; }

    void QueueInput(std::string line) {
        inputs_.push_back(std::move(line));
    }

    std::string Output() const {
        return output_.str();
    }

    bool HasPendingInput() const {
        return !inputs_.empty();
    }

private:
    std::deque<std::string> inputs_;
    std::ostringstream output_;
    int clearCount_ = 0;
};

} // namespace mvc
