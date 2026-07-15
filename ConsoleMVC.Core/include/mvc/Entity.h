#pragma once

namespace mvc {

// Base interface every Model in the MVC layer implements. TId is whatever
// key type the concrete entity is looked up by (std::string, int, ...).
template <typename TId>
class IEntity {
public:
    using IdType = TId;

    virtual ~IEntity() = default;
    virtual TId GetId() const = 0;
};

} // namespace mvc
