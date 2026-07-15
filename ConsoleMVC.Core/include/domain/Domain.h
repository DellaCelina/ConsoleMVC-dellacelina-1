#pragma once

// Umbrella header for the 반도체 시료 생산주문관리 demo domain, built on top
// of the general-purpose mvc:: framework (see mvc/Mvc.h).

#include "domain/Order.h"
#include "domain/OrderService.h"
#include "domain/OrderStatus.h"
#include "domain/ProductionLine.h"
#include "domain/Repositories.h"
#include "domain/Sample.h"
#include "domain/UiConstants.h"

#include "domain/controllers/ApprovalController.h"
#include "domain/controllers/MonitoringController.h"
#include "domain/controllers/OrderController.h"
#include "domain/controllers/ProductionController.h"
#include "domain/controllers/SampleController.h"
#include "domain/controllers/ShipmentController.h"

#include "domain/views/MonitoringView.h"
#include "domain/views/OrderListView.h"
#include "domain/views/ProductionLineView.h"
#include "domain/views/SampleListView.h"
