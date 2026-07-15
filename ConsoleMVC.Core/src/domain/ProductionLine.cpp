#include "domain/ProductionLine.h"

#include <cmath>

namespace domain {

ProductionLine::ProductionLine(SampleRepository& sampleRepository, OrderRepository& orderRepository)
    : sampleRepository_(sampleRepository), orderRepository_(orderRepository) {}

int ProductionLine::ComputeActualQuantity(int shortfall, double yieldRate) {
    if (yieldRate <= 0.0) {
        return shortfall;
    }
    return static_cast<int>(std::ceil(static_cast<double>(shortfall) / yieldRate));
}

void ProductionLine::Enqueue(const std::string& orderId, const Sample& sample, int shortfall) {
    ProductionJob job;
    job.orderId = orderId;
    job.sampleId = sample.GetId();
    job.sampleName = sample.GetName();
    job.shortfall = shortfall;
    job.actualQuantity = ComputeActualQuantity(shortfall, sample.GetYieldRate());
    job.durationMinutes = sample.GetAvgProductionTimeMinutes() * job.actualQuantity;

    jobs_.push_back(std::move(job));
}

std::optional<ProductionJob> ProductionLine::ProcessNext() {
    if (jobs_.empty()) {
        return std::nullopt;
    }

    ProductionJob job = jobs_.front();
    jobs_.pop_front();

    auto sample = sampleRepository_.FindById(job.sampleId);
    if (sample.has_value()) {
        sample->AddStock(job.actualQuantity - job.shortfall);
        sampleRepository_.Update(*sample);
    }

    auto order = orderRepository_.FindById(job.orderId);
    if (order.has_value()) {
        order->SetStatus(OrderStatus::Confirmed);
        orderRepository_.Update(*order);
    }

    return job;
}

bool ProductionLine::HasActiveJob() const {
    return !jobs_.empty();
}

std::optional<ProductionJob> ProductionLine::GetActiveJob() const {
    if (jobs_.empty()) {
        return std::nullopt;
    }
    return jobs_.front();
}

std::vector<ProductionJob> ProductionLine::GetQueuedJobs() const {
    std::vector<ProductionJob> result;
    for (std::size_t i = 1; i < jobs_.size(); ++i) {
        result.push_back(jobs_[i]);
    }
    return result;
}

} // namespace domain
