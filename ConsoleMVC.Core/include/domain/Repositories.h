#pragma once

#include "domain/Order.h"
#include "domain/Sample.h"
#include "mvc/InMemoryRepository.h"
#include "mvc/Repository.h"

namespace domain {

using SampleRepository = mvc::IRepository<Sample, std::string>;
using OrderRepository = mvc::IRepository<Order, std::string>;

// Default in-memory storage strategy, swappable for a file/JSON/DB backed
// implementation of the same interfaces without touching controllers.
using InMemorySampleRepository = mvc::InMemoryRepository<Sample, std::string>;
using InMemoryOrderRepository = mvc::InMemoryRepository<Order, std::string>;

} // namespace domain
