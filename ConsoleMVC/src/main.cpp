#include "domain/Domain.h"
#include "mvc/Mvc.h"

int main() {
    // Model
    domain::InMemorySampleRepository sampleRepository;
    domain::InMemoryOrderRepository orderRepository;
    domain::ProductionLine productionLine(sampleRepository, orderRepository);
    domain::OrderService orderService(sampleRepository, orderRepository, productionLine);

    // seed a couple of samples so the demo has something to order immediately
    sampleRepository.Add(domain::Sample("S-001", "실리콘 웨이퍼-8인치", 0.5, 0.92, 480));
    sampleRepository.Add(domain::Sample("S-002", "SiC 파워기판-6인치", 0.8, 0.92, 30));

    // Controllers
    auto sampleController = std::make_shared<domain::controllers::SampleController>(sampleRepository);
    auto orderController = std::make_shared<domain::controllers::OrderController>(sampleRepository, orderService);
    auto approvalController = std::make_shared<domain::controllers::ApprovalController>(
        sampleRepository, orderRepository, orderService);
    auto monitoringController = std::make_shared<domain::controllers::MonitoringController>(
        sampleRepository, orderService);
    auto productionController = std::make_shared<domain::controllers::ProductionController>(productionLine);
    auto shipmentController = std::make_shared<domain::controllers::ShipmentController>(
        sampleRepository, orderRepository, orderService);

    // Application (root View/Controller composition)
    mvc::ConsoleApplication app("S-SEMI", "반도체 시료 생산주문관리 시스템");
    app.RegisterController("1", sampleController);
    app.RegisterController("2", orderController);
    app.RegisterController("3", approvalController);
    app.RegisterController("4", monitoringController);
    app.RegisterController("5", productionController);
    app.RegisterController("6", shipmentController);

    mvc::ConsoleIO io;
    app.Run(io);

    return 0;
}
