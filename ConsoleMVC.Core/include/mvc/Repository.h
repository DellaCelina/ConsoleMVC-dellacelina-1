#pragma once

#include <functional>
#include <optional>
#include <vector>

namespace mvc {

// Generic persistence-agnostic Model contract. Any storage strategy
// (in-memory, file, JSON, database, ...) can be swapped in behind this
// interface without the Controller/View layers knowing about it.
template <typename TEntity, typename TId>
class IRepository {
public:
    virtual ~IRepository() = default;

    virtual TEntity Add(TEntity entity) = 0;
    virtual std::optional<TEntity> FindById(const TId& id) const = 0;
    virtual std::vector<TEntity> GetAll() const = 0;
    virtual std::vector<TEntity> Find(const std::function<bool(const TEntity&)>& predicate) const = 0;
    virtual bool Update(const TEntity& entity) = 0;
    virtual bool Remove(const TId& id) = 0;
    virtual std::size_t Count() const = 0;
};

} // namespace mvc
