#pragma once

#include "mvc/Repository.h"

#include <algorithm>
#include <map>

namespace mvc {

// General-purpose in-memory Model implementation. Works for any TEntity that
// exposes `TId GetId() const`. Suitable as a default persistence strategy
// for demos/tests, or as a base to wrap with file/JSON/DB backed storage.
template <typename TEntity, typename TId>
class InMemoryRepository : public IRepository<TEntity, TId> {
public:
    TEntity Add(TEntity entity) override {
        const TId id = entity.GetId();
        items_[id] = entity;
        return entity;
    }

    std::optional<TEntity> FindById(const TId& id) const override {
        auto it = items_.find(id);
        if (it == items_.end()) {
            return std::nullopt;
        }
        return it->second;
    }

    std::vector<TEntity> GetAll() const override {
        std::vector<TEntity> result;
        result.reserve(items_.size());
        for (const auto& [id, entity] : items_) {
            result.push_back(entity);
        }
        return result;
    }

    std::vector<TEntity> Find(const std::function<bool(const TEntity&)>& predicate) const override {
        std::vector<TEntity> result;
        for (const auto& [id, entity] : items_) {
            if (predicate(entity)) {
                result.push_back(entity);
            }
        }
        return result;
    }

    bool Update(const TEntity& entity) override {
        auto it = items_.find(entity.GetId());
        if (it == items_.end()) {
            return false;
        }
        it->second = entity;
        return true;
    }

    bool Remove(const TId& id) override {
        return items_.erase(id) > 0;
    }

    std::size_t Count() const override {
        return items_.size();
    }

private:
    std::map<TId, TEntity> items_;
};

} // namespace mvc
