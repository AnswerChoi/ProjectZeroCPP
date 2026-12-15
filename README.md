# ProjectZero · 블루프린트로 R키 재장전 만들기

PC에 있는 **ProjectZero** 블루프린트 프로젝트에서 시작하세요. C++ 버전인 `ProjectZeroCPP`와 기존 GitHub 브랜치는 그대로 두면 됩니다. 이 브랜치의 파일은 에디터에 붙여넣는 노드 텍스트입니다. `Content` 폴더에 복사하거나 임포트하는 파일이 아닙니다.

## 1. R키부터 확인하기

1. `ProjectZero.uproject`를 열고 콘텐츠 드로어에서 `Variant_Shooter → Lvl_ArenaShooter`를 엽니다. 프로젝트가 없다면 **게임 → 1인칭 → Arena Shooter → 블루프린트**로 새 프로젝트를 만드세요.
2. `Variant_Shooter → Blueprints → BP_ShooterCharacter`의 **이벤트 그래프**를 엽니다. 이미 R 키보드 이벤트가 있으면 그 이벤트를 재사용합니다.
3. [01-Character-R.txt](Blueprint/01-Character-R.txt)를 열고 GitHub의 **Copy raw file** 버튼으로 전체를 복사하세요. 이벤트 그래프 빈 곳을 클릭한 뒤 **Ctrl+V**를 누릅니다.
4. 컴파일 후 저장하고 플레이하세요. R을 누르면 **R input OK**가 표시됩니다. 수동으로 만들려면 키보드 이벤트 **R**의 **Pressed**를 **Print String**에 연결하고 In String에 같은 문구를 넣으세요.

## 2. 기존 탄약 변수 찾기

프로젝트를 백업한 뒤 진행하세요. 콘텐츠 드로어에서 `Weapons`를 열거나 **Ctrl+Shift+F**로 모든 블루프린트에서 `Update Weapon HUD`, `Current Bullets`, `Magazine Size`를 검색하세요. 기존 탄약 차감과 HUD 갱신이 들어 있는 공통 부모 블루프린트에서 작업합니다. 자식 에셋만 보이면 **클래스 세팅 → 부모 클래스**를 확인하세요.

아래 두 이름은 C++ 템플릿을 참고한 자리표시자입니다. 실제 정수 변수 이름이 다르면 붙여넣기 전 텍스트 편집기에서 모두 바꾸거나, 붙여넣은 뒤 기존 변수의 Get / Set 노드로 교체하세요. 이름이 일치하지 않는다는 메시지가 뜨면 같은 역할의 변수를 새로 만들지 마세요.

| 자리표시자 | 연결할 기존 변수 |
|---|---|
| CurrentBullets | 현재 HUD에 표시하는 남은 탄약 수 |
| MagazineSize | 무기별 최대 탄약 수 |

## 3. 재장전 이벤트 연결하기

[02-Weapon-Reload.txt](Blueprint/02-Weapon-Reload.txt)를 복사해 위에서 찾은 공통 부모의 **이벤트 그래프**에 한 번만 붙여넣으세요. 세 개의 빨간 커스텀 이벤트가 생성됩니다. 아래 표는 붙여넣기가 안 될 때 직접 만들 수 있는 연결 순서입니다.

| 커스텀 이벤트 | 연결 순서 |
|---|---|
| `PZ_RequestReload` | Branch에서 남은 탄약이 0인지 확인 → True 쪽에서 Is Timer Active by Function Name을 조건으로 두 번째 Branch → **False**에서 Set Timer by Function Name |
| `PZ_FinishReload` | Branch에서 남은 탄약이 여전히 0인지 확인 → True에서 현재 탄약을 최대치로 설정 → **기존 HUD 갱신 호출을 복제해 연결** |
| `PZ_CancelReload` | Clear Timer by Function Name |

타이머 노드 세 개의 **Object**는 모두 **Self**, **Function Name**은 모두 `PZ_FinishReload`입니다. Set Timer의 **Time**은 `2.0`, **Looping**은 꺼 둡니다. 이벤트 이름에 숫자가 붙었다면 타이머의 이름과 일치시켜야 합니다. 무기 장착 해제 이벤트에서 `PZ_CancelReload`를 호출하세요. 기존 HUD 노드에는 현재 탄약과 최대치를 원래 순서대로 연결합니다. 컴파일하고 저장하세요.

## 4. 기존 자동 충전과 R키 연결하기

1. 기존 탄약 차감 직후 0일 때 바로 최대치로 되돌리는 경로에 **소유 Pawn → Is Player Controlled → Branch**를 넣습니다. 플레이어는 0을 유지하고 AI는 기존 자동 충전을 실행합니다. 두 경로 모두 HUD를 갱신하세요.
2. [03-Weapon-Guard.txt](Blueprint/03-Weapon-Guard.txt)를 실제로 매 발 실행되는 기존 그래프에 붙여넣습니다. 발사체 생성과 효과보다 앞에서 기존 흰색 실행선을 Branch 입력에 연결합니다. **True**는 기존 흐름, **False**는 기존 연사 중지 처리로 연결합니다. 조건은 `CurrentBullets > 0`입니다. 재장전 중에는 탄약을 0으로 유지합니다.
3. `BP_ShooterCharacter`로 돌아가 1단계의 Print String을 분리합니다. 기존 발사 입력에서 쓰는 **현재 장착 무기 참조**를 가져옵니다. R의 **Pressed → Is Valid(장착 무기) → PZ Request Reload** 순서로 연결합니다. Target은 같은 장착 무기입니다. 참조가 Actor 타입이라면 유효성 확인 후 위 공통 부모로 Cast하고 호출합니다.
4. 컴파일하고 저장합니다. 위 세 그래프는 PC의 기존 에셋과 수동 연결이 필요합니다. 에디터 버전에 따라 노드가 깨지면 해당 노드를 우클릭해 **Refresh Nodes**를 실행하거나 표의 순서로 다시 만드세요.

## 플레이 확인

- 탄약이 남았을 때 R을 눌러도 숫자가 변하지 않습니다.
- 0이 되면 클릭을 유지해도 추가로 소모되지 않습니다.
- R을 여러 번 눌러도 첫 입력에서 약 2초 후에 딱 한 번 HUD가 최대치로 바뀝니다.
- 재장전 중 다른 무기를 장착했다가 돌아오면 이전 탄약은 0입니다.
- AI는 기존처럼 탄약을 자동으로 채웁니다.

이 예제는 로컬 플레이 기준입니다. 실제 UE 에디터에서의 붙여넣기와 플레이 테스트는 아직 진행하지 못했습니다.
