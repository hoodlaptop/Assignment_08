# Assignment 08 - 다형성을 활용한 객체지향 프로그래밍

Unreal Engine 5 기반의 3D 플랫포머 게임 프로젝트입니다.
인터페이스 기반 아이템 시스템, 멀티 레벨 진행, HUD/메뉴 UI, 그리고 다양한 기믹을 구현했습니다.

---

## 프로젝트 개요

플레이어가 맵을 탐험하며 코인을 수집하고, 스타를 모아 문을 열어 다음 스테이지로 진행하는 게임입니다.
장애물을 피하고, 아이템을 활용하며, 대포 등의 기믹을 통해 맵을 이동합니다.

---

## 구현 내용

### 1. 멀티 레벨 시스템

- **3단계 레벨 전환** 구조를 `TaskGameState`와 `TaskGameInstance`로 관리합니다.
- `TaskGameInstance`에 `TotalScore`와 `CurrentLevelIndex`를 저장하여 레벨 간 데이터를 유지합니다.
- 각 레벨에서 코인을 모두 수집하거나 스타를 모두 모으면 다음 레벨로 이동합니다.
- `LevelMapNames` 배열로 레벨별 맵 이름을 데이터로 관리합니다.

**관련 클래스:**
- `ATaskGameState` : 레벨 진행, 스코어, 웨이브 제어
- `UTaskGameInstance` : 레벨 간 점수/인덱스 유지
- `ATaskGameMode` : 기본 Pawn, Controller, GameState 설정

### 2. 인터페이스 기반 아이템 시스템

`IItemInterface`를 정의하고, `ABaseItem`에서 공통 로직(충돌, 메쉬, 파괴)을 구현한 뒤 각 아이템이 상속받아 고유 효과를 구현합니다.

| 아이템 | 클래스 | 효과 |
|---|---|---|
| 코인 | `ACoinItem` | 점수 획득 |
| 대형 코인 | `ABigCoinItem` | 높은 점수 획득 |
| 소형 코인 | `ASmallCoinItem` | 낮은 점수 획득 |
| 힐링 아이템 | `AHealingItem` | 체력 회복 |
| 지뢰 | `AMineItem` | 일정 시간 후 폭발, 범위 내 데미지 |
| 스타 | `AStarItem` | 수집 시 연결된 문(DoorBlock) 개방 + 다음 스타 스폰 |

**다형성 활용:**
- `IItemInterface` : `OnItemOverlap`, `OnItemEndOverlap`, `ActivateItem`, `GetItemType` 정의
- `ABaseItem` : 공통 컴포넌트(Scene, Collision, Mesh) 및 오버랩 바인딩
- 각 아이템 클래스에서 `ActivateItem()`만 오버라이드하여 고유 동작 구현

### 3. 랜덤 스폰 시스템

- `ASpawnVolume` : BoxComponent 영역 내 랜덤 위치에 아이템 스폰
- `FItemSpawnRow` (DataTable) 기반으로 아이템 종류와 확률을 데이터로 관리
- 레벨 시작 시 `StartLevel()`에서 설정된 수만큼 아이템을 일괄 스폰

### 4. 스타 & 문 시스템

- `AStarItem` : 회전 + 부유 애니메이션이 있는 수집 아이템
- `ADoorBlock` : `LinckedStarIndex`로 특정 스타와 연결, 해당 스타 수집 시 문 개방(Destroy)
- `TaskGameState`에서 `OnStarCollected()` → 연결된 문 열기 → 다음 스타 스폰 순서로 진행
- 모든 스타 수집 시 레벨 클리어

### 5. 캐릭터 시스템

- `ATaskCharacter` : Enhanced Input 기반 이동, 점프, 달리기, 시점 조작, 상호작용
- 체력 시스템 (MaxHealth / CurrentHealth), TakeDamage 오버라이드
- 머리 위 3D 위젯(`UWidgetComponent`)으로 HP 표시
- 사망 시 `OnDeath()` → `GameState::OnGameOver()` 호출

### 6. UI/UX

- **HUD** (`WBP_HUD`) : 점수, 경과 시간, 현재 스테이지 표시
  - `TaskGameState::UpdateHUD()`에서 0.1초 간격 타이머로 실시간 갱신
- **메인 메뉴** (`WBP_MainMenu`) : 시작/재시작 버튼, 게임오버 시 애니메이션 재생 및 총 점수 표시
- **3D 위젯** : 캐릭터 머리 위 HP 텍스트 (Screen Space)

### 7. 장애물 - 스플라인 오브

- `ASplineObr` : 스플라인 경로를 따라 왕복 이동하는 장애물
- 접촉 시 플레이어에게 데미지 적용 (`ApplyDamage`)
- `bReverseAtEnd` 옵션으로 왕복/순환 선택 가능
- 에디터에서 스플라인 경로, 이동 속도, 데미지 조절 가능

### 8. 대포 기믹 (마리오64 스타일)

플레이어가 대포에 가까이 가서 상호작용(E키)하면 대포에 탑승하는 기믹입니다.

**동작 흐름:**
1. 대포 근처에서 E키 → 캐릭터가 사라지고 대포 카메라로 전환
2. 마우스로 발사 방향 조준 (상하좌우)
3. E키 다시 누르면 조준 방향으로 캐릭터 발사, 카메라 복원

**구현 내용:**
- `ACannonActor` : 대포 액터
  - `BarrelPivot` (포신 회전 기준), `CannonCamera` (탑승 시 카메라)
  - `EnterCannon()` : 캐릭터 숨김, 이동 비활성화, 카메라 전환
  - `AimCannon()` : 마우스 입력으로 Pitch/Yaw 조준
  - `FireCannon()` : 포신 Forward 방향으로 `LaunchCharacter()`, 캐릭터 복원
  - 에디터에서 발사 세기, 조준 감도, 상하 각도 제한 조절 가능
- `ATaskCharacter`의 상호작용 로직 :
  - `CurrentCannon`이 없으면 → 근처 대포에 탑승
  - `CurrentCannon`이 있으면 → 발사
  - 탑승 중에는 Look 입력이 대포 조준으로 전환, Move 입력 무시

---

## 클래스 구조

```
ATaskGameMode
  ├─ DefaultPawn: ATaskCharacter
  ├─ PlayerController: ATaskPlayerController
  └─ GameState: ATaskGameStateBase

IItemInterface (인터페이스)
  └─ ABaseItem
       ├─ ACoinItem
       │    ├─ ABigCoinItem
       │    └─ ASmallCoinItem
       ├─ AHealingItem
       ├─ AMineItem
       └─ AStarItem

ASpawnVolume (랜덤 스폰)
ADoorBlock (스타 연동 문)
ASplineObr (스플라인 장애물)
ACannonActor (대포 기믹)
UTaskGameInstance (레벨 간 데이터)
```

---

## 조작법

| 키 | 동작 |
|---|---|
| WASD | 이동 |
| Space | 점프 |
| Shift | 달리기 |
| 마우스 | 시점 조작 / 대포 조준 |
| E | 상호작용 (대포 탑승/발사) |

---

## 기술 스택

- Unreal Engine 5
- C++
- Enhanced Input System
- UMG (UI)
- DataTable 기반 아이템 스폰
