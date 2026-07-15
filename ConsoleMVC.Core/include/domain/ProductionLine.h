#pragma once

#include "domain/Repositories.h"

#include <deque>
#include <optional>
#include <string>
#include <vector>

namespace domain {

// One unit of work waiting on (or currently occupying) the production line:
// "생산라인은 부족분을 수율을 고려해 생산한다" — a job represents the shortfall
// of a single approved order that could not be filled from stock alone.
struct ProductionJob {
    std::string orderId;
    std::string sampleId;
    std::string sampleName;
    int shortfall = 0;       // 부족분
    int actualQuantity = 0;  // 실 생산량 = ceil(부족분 / 수율)
    double durationMinutes = 0.0; // 총 생산 시간 = 평균 생산시간 * 실 생산량
};

// Single, FIFO-scheduled production line: only one job is "in progress" at a
// time (per the spec: "하나의 생산 라인은 시료를 하나씩 생산"), the rest wait
// in a queue. ProcessNext() finishes whatever is currently running, restocks
// the sample, transitions the order PRODUCING -> CONFIRMED, and pulls the
// next queued job to the front.
class ProductionLine {
public:
    ProductionLine(SampleRepository& sampleRepository, OrderRepository& orderRepository);

    // Adds a shortfall to the back of the FIFO queue. If nothing is
    // currently running, it immediately becomes the active job.
    void Enqueue(const std::string& orderId, const Sample& sample, int shortfall);

    // Completes the currently active job (if any): grows the sample's stock
    // by the actual production quantity, moves the order to CONFIRMED, and
    // advances the queue. Returns the job that was completed, or nullopt if
    // nothing was running.
    std::optional<ProductionJob> ProcessNext();

    bool HasActiveJob() const;
    std::optional<ProductionJob> GetActiveJob() const;
    std::vector<ProductionJob> GetQueuedJobs() const; // waiting, excludes the active job

private:
    SampleRepository& sampleRepository_;
    OrderRepository& orderRepository_;
    std::deque<ProductionJob> jobs_; // front() is the active job when non-empty

    static int ComputeActualQuantity(int shortfall, double yieldRate);
};

} // namespace domain
