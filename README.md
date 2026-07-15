# ConsoleMVC — 반도체 시료 생산주문관리 시스템

콘솔 기반 MVC 스켈레톤 PoC. **범용 MVC 프레임워크**(`mvc::`)와 이를 사용한
**반도체 시료 생산주문관리 도메인 구현**(`domain::`)으로 분리되어 있어, `mvc::` 계층은 다른
콘솔 프로젝트에서도 그대로 재사용할 수 있다.

- 요구사항: [`docs/REQUIREMENTS.md`](docs/REQUIREMENTS.md)
- 설계: [`docs/ARCHITECTURE.md`](docs/ARCHITECTURE.md)

## 솔루션 구조

```
ConsoleMVC.slnx
├─ ConsoleMVC.Core/     범용 mvc:: 프레임워크 + domain:: 구현 (StaticLibrary)
│   ├─ include/mvc/     Model(IEntity, IRepository) / View(IView) / Controller(ICommand, Menu, IController)
│   │                   / Application(ConsoleApplication) 인터페이스, InMemoryRepository 기본 구현
│   └─ include/domain/  Sample, Order, OrderService, ProductionLine, Controller/View 구현체
├─ ConsoleMVC/          실행 파일 (main.cpp — composition root)
└─ ConsoleMVC.Tests/    GoogleTest 기반 단위 테스트 + 데모 시나리오 테스트
    ├─ tests/unit/
    └─ tests/demo/
```

## 빌드 & 실행 (Visual Studio)

1. `ConsoleMVC.slnx`를 Visual Studio로 연다 (NuGet 패키지 `gmock`은 `packages/`에 이미 포함되어
   있어 별도 복원이 필요 없다).
2. 시작 프로젝트를 `ConsoleMVC`로 설정하고 `x64 | Debug`로 빌드/실행한다.
3. 테스트는 `ConsoleMVC.Tests`를 실행 파일로 빌드해 직접 실행하거나(Google Test 콘솔 출력),
   Visual Studio의 테스트 탐색기에 Google Test 어댑터를 연결해 실행한다.

### 명령줄 빌드 (참고용)

```powershell
$msbuild = "<VS 설치 경로>\MSBuild\Current\Bin\amd64\MSBuild.exe"
& $msbuild ConsoleMVC.Core\ConsoleMVC.Core.vcxproj -p:Configuration=Debug -p:Platform=x64
& $msbuild ConsoleMVC\ConsoleMVC.vcxproj -p:Configuration=Debug -p:Platform=x64
& $msbuild ConsoleMVC.Tests\ConsoleMVC.Tests.vcxproj -p:Configuration=Debug -p:Platform=x64
& ConsoleMVC.Tests\x64\Debug\ConsoleMVC.Tests.exe
```

## 데모 시나리오

`ConsoleMVC.Tests/tests/demo/DemoScenarioTests.cpp`는 `main.cpp`와 동일하게 실제
`mvc::ConsoleApplication` + 전체 Controller를 조립한 뒤, 실제 터미널 없이 `ScriptedConsoleIO`로
아래 흐름을 키 입력처럼 재현한다.

```
시료 주문(예약) → 주문 승인(재고 부족 → 생산 라인 등록)
  → 생산 완료 처리(PRODUCING → CONFIRMED) → 출고 처리(CONFIRMED → RELEASED) → 모니터링 확인
```

## 다른 프로젝트에서 mvc:: 재사용하기

`ConsoleMVC.Core/include/mvc`(+ `src/mvc`)만 새 프로젝트에 가져와 `mvc/Mvc.h`를 include하면,
새 도메인의 `IEntity`/`IRepository`/`IView`/`IController` 구현만 작성해 `ConsoleApplication`에
등록하는 것으로 동일한 패턴의 콘솔 MVC 앱을 구성할 수 있다. 자세한 내용은
[`docs/ARCHITECTURE.md`](docs/ARCHITECTURE.md#5-다른-프로젝트에서-재사용하는-방법) 참고.
