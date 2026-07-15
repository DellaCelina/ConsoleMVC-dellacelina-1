# 설계 문서 — 범용 콘솔 MVC 프레임워크 & 도메인 구현

## 1. 목표

`docs/REQUIREMENTS.md`의 반도체 시료 생산주문관리 시스템을 구현하되, **Model/View/Controller
인터페이스 자체는 이 도메인에 종속되지 않도록** 설계하여 다른 콘솔 프로젝트에서도 재사용할 수 있게
한다. 이를 위해 솔루션을 두 층으로 나눈다.

```
ConsoleMVC.Core            (StaticLibrary)
├─ include/mvc/…  src/mvc/…      ← 범용 MVC 프레임워크 (도메인 지식 없음)
└─ include/domain/…  src/domain/…  ← 반도체 시료 도메인 구현 (mvc:: 를 사용)

ConsoleMVC                 (Application)
└─ src/main.cpp             ← Composition Root: 구체 타입을 조립해 실행

ConsoleMVC.Tests           (Application, GoogleTest)
└─ tests/unit/…  tests/demo/…  ← 단위 테스트 + 데모 시나리오 테스트
```

`mvc::` 네임스페이스는 새 프로젝트를 시작할 때 `domain/` 폴더만 새로 작성하면 그대로 재사용할 수
있도록 만들어졌다 (`include/mvc/Mvc.h` 하나만 include).

## 2. mvc:: 프레임워크

### 2.1 Model — `IEntity<TId>` / `IRepository<TEntity, TId>`

```cpp
template <typename TId>
class IEntity { virtual TId GetId() const = 0; };

template <typename TEntity, typename TId>
class IRepository {
    virtual TEntity Add(TEntity entity) = 0;
    virtual std::optional<TEntity> FindById(const TId&) const = 0;
    virtual std::vector<TEntity> GetAll() const = 0;
    virtual std::vector<TEntity> Find(predicate) const = 0;
    virtual bool Update(const TEntity&) = 0;
    virtual bool Remove(const TId&) = 0;
    virtual std::size_t Count() const = 0;
};
```

`IEntity`는 저장 가능한 모든 도메인 객체가 구현하는 최소 계약(고유 ID)이다. `IRepository`는
영속성 전략(메모리/파일/JSON/DB)을 감춘 CRUD 계약이며, 저장 방식이 바뀌어도 Controller/View는
전혀 영향을 받지 않는다.

`InMemoryRepository<TEntity, TId>`는 `std::map` 기반 기본 구현으로, PoC/데모/테스트에 바로 쓸 수
있다. 실제 파일 기반 영속성이 필요하면 같은 인터페이스를 구현하는 `FileRepository<T,Id>` 등을
추가하기만 하면 되고, `domain::SampleRepository`/`domain::OrderRepository` 타입 별칭만 그 구현으로
바꿔주면 나머지 코드는 수정할 필요가 없다 (DataPersistence PoC에서 재사용 가능한 지점).

### 2.2 View — `IView<TViewModel>`

```cpp
template <typename TViewModel>
class IView { virtual void Render(IConsoleIO&, const TViewModel&) = 0; };
```

화면마다 필요한 데이터만 담은 뷰모델(`std::vector<Sample>`, `MonitoringViewModel` 등)을 렌더링한다.
View는 도메인 엔티티를 직접 몰라도 되고(뷰모델만 알면 됨), Controller가 Repository → 뷰모델 변환을
담당한다.

콘솔 입출력은 `IConsoleIO` 인터페이스 뒤로 숨긴다. 실 구현은 `ConsoleIO`(std::cin/cout), 테스트/데모용
구현은 `ScriptedConsoleIO`(입력을 미리 큐에 넣고 출력을 문자열로 캡처)이다. 이 덕분에 View/Controller
로직을 실제 터미널 없이도 검증할 수 있다.

### 2.3 Controller — `ICommand` / `Menu` / `IController`

- `ICommand`: 메뉴 키 하나에 대응하는 동작 한 개 (`GetKey`, `GetLabel`, `Execute`)
- `FunctionCommand`: 람다를 `ICommand`로 감싸는 어댑터 (매번 클래스를 만들 필요 없음)
- `Menu`: `ICommand` 목록을 등록받아 "키) 라벨" 화면을 그리고, 입력을 받아 dispatch하는 범용 루프.
  커맨드가 `false`를 반환하면 루프를 종료한다 (뒤로가기/종료).
- `IController`: 자신의 `Menu`를 구성(`BuildMenu`)하고 실행(`Run`)하는 화면 단위. 구체 Controller는
  Repository/Service를 주입받아 커맨드 안에서 사용한다.

### 2.4 Application — `IApplication` / `ConsoleApplication`

`ConsoleApplication`은 여러 `IController`를 루트 메뉴 하나로 묶어주는 호스트다. `main.cpp`는
Repository/Service/Controller를 생성해 등록하고 `Run()`만 호출하면 된다 (Composition Root 패턴).

```
main.cpp
  └─ ConsoleApplication.Run(io)
       └─ 루트 Menu → 각 Controller.Run(io) → 해당 Controller의 하위 Menu
```

## 3. domain:: 구현 (반도체 시료 생산주문관리)

| 계층 | 파일 | 설명 |
|---|---|---|
| Model | `domain/Sample.h`, `domain/Order.h`, `domain/OrderStatus.h` | `mvc::IEntity` 구현체 |
| Model | `domain/Repositories.h` | `SampleRepository`/`OrderRepository` 타입 별칭 + 기본 in-memory 구현 |
| Model(서비스) | `domain/OrderService.h/.cpp` | 주문 상태 전이 규칙 (승인/거절/출고, 재고 계산) |
| Model(생산) | `domain/ProductionLine.h/.cpp` | FIFO 생산 큐, 수율 기반 실생산량 계산 |
| View | `domain/views/*.h` | 시료 목록/주문 목록/모니터링/생산라인 화면 렌더링 |
| Controller | `domain/controllers/*.h/.cpp` | 메뉴별 화면 흐름 (`mvc::IController` 구현) |

`OrderService`는 상태 기계 규칙을 한 곳에 모아, Controller가 Repository를 직접 조작하며 규칙을
중복 구현하지 않도록 한다:

- `PlaceOrder`: 시료 존재 여부/수량 검증 후 `RESERVED` 주문 생성
- `ApproveOrder`: 재고 비교 → 충분하면 즉시 `CONFIRMED`(재고 차감), 부족하면 `PRODUCING` +
  `ProductionLine::Enqueue`
- `RejectOrder`: `RESERVED -> REJECTED`
- `ShipOrder`: `CONFIRMED -> RELEASED`
- `CountOrdersByStatus` / `GetInventoryLevel`: 모니터링 화면을 위한 읽기 전용 집계

`ProductionLine`은 "하나의 생산 라인은 시료를 하나씩 생산한다"는 제약을 `std::deque`의 `front()`를
"현재 작업"으로 취급하는 방식으로 구현했다 (FIFO). `ProcessNext()`가 현재 작업을 완료 처리하면
자동으로 다음 대기 작업이 앞으로 온다.

## 4. 테스트 전략

- **단위 테스트** (`tests/unit/`): `mvc::InMemoryRepository`, `mvc::Menu`+`ScriptedConsoleIO`,
  `domain::OrderService`(승인/거절/출고/모니터링 집계), `domain::ProductionLine`(수율 ceil 계산,
  FIFO 순서)을 각각 독립적으로 검증한다.
- **데모 시나리오 테스트** (`tests/demo/DemoScenarioTests.cpp`): `main.cpp`와 동일하게 실제
  `ConsoleApplication` + 모든 Controller를 조립한 뒤, `ScriptedConsoleIO`로 예약 → 재고 부족 승인 →
  생산 완료 → 출고 → 모니터링까지 전체 메뉴 흐름을 실제 키 입력처럼 주입해 end-to-end로 검증한다.
  실제 콘솔 없이도 "전체 시스템이 함께 동작하는지"를 보여주는 회귀 테스트 역할을 한다.

## 5. 다른 프로젝트에서 재사용하는 방법

1. `ConsoleMVC.Core/include/mvc`, `ConsoleMVC.Core/src/mvc` 폴더를 새 프로젝트에 복사(또는 이 프로젝트를
   라이브러리로 참조)한다.
2. 새 도메인의 Model(`IEntity` 구현), Repository(`IRepository` 구현 또는 `InMemoryRepository` 재사용),
   View(`IView<TViewModel>` 구현), Controller(`IController` 구현)를 작성한다.
3. `main.cpp`에서 `mvc::ConsoleApplication`에 Controller들을 등록하고 `Run()`을 호출한다.

도메인 규칙이 바뀌어도 `mvc::` 계층은 손대지 않는다 — 이것이 이 리포지토리를 "MVC 스켈레톤"으로
제출하는 이유다.
