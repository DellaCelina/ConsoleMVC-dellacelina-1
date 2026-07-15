#pragma once

#include <functional>
#include <string>
#include <utility>

namespace mvc {

// A single Controller action bound to a menu key. Concrete commands are how
// Controllers expose their operations to the Menu without the Menu knowing
// anything about the domain.
class ICommand {
public:
    virtual ~ICommand() = default;

    // Key the user types to select this command, e.g. "1", "0".
    virtual std::string GetKey() const = 0;

    // Human readable label shown next to the key in the menu.
    virtual std::string GetLabel() const = 0;

    // Runs the action. Returning false tells the owning Menu to stop its
    // loop (used by "back"/"exit" style commands).
    virtual bool Execute(class IConsoleIO& io) = 0;

    // Whether Menu should pause with a "press enter to continue" prompt
    // after this command runs and asks to stay on the same screen. Leaf
    // actions (register/list/approve/...) default to true so their result
    // is readable before the next screen redraw clears it; commands that
    // just navigate (enter a submenu, go back) should say false so the
    // user isn't asked to confirm twice.
    virtual bool RequiresPause() const { return true; }
};

// Adapts any callable (lambda, function pointer, bound member function) into
// an ICommand so callers rarely need to write a bespoke class per action.
class FunctionCommand final : public ICommand {
public:
    using Action = std::function<bool(class IConsoleIO&)>;

    FunctionCommand(std::string key, std::string label, Action action, bool requiresPause = true)
        : key_(std::move(key)), label_(std::move(label)), action_(std::move(action)), requiresPause_(requiresPause) {}

    std::string GetKey() const override { return key_; }
    std::string GetLabel() const override { return label_; }
    bool Execute(class IConsoleIO& io) override { return action_(io); }
    bool RequiresPause() const override { return requiresPause_; }

private:
    std::string key_;
    std::string label_;
    Action action_;
    bool requiresPause_;
};

} // namespace mvc
