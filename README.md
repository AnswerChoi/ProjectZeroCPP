# ProjectZeroCPP

## Arena Shooter 수동 재장전

탄약이 0일 때 **R**을 누르면 2초 뒤 탄약이 채워지고 HUD가 갱신됩니다. 각 무기의 기존 `MagazineSize`를 사용합니다. 탄약이 남아 있거나 재장전 중이면 R 입력을 무시합니다. 도중에 무기를 바꾸면 재장전이 취소됩니다. AI는 마지막 한 발을 사용한 뒤 자동 충전됩니다.

이 브랜치에는 UE 5.9 템플릿용 C++ 변경분과 로컬 적용 도구가 들어 있습니다. 프로젝트의 원본 소스와 에셋은 PC에 있어야 합니다. 싱글 플레이 기준이며 온라인 서버 동기화는 포함하지 않습니다.

## Windows에서 적용

1. [ApplyReload.html](ApplyReload.html)을 열고 GitHub 우측 상단의 **Download raw file** 버튼으로 저장합니다. 파일 이름이 `.html`로 끝나야 합니다.
2. Visual Studio에서 작업을 저장하고 언리얼 에디터를 닫습니다. 기존 프로젝트의 `Source` 폴더를 프로젝트 바깥에 백업합니다.
3. 저장한 HTML을 Chrome 또는 Edge로 엽니다. **폴더 선택**에서 PC의 `Source/ProjectZeroCPP/Variant_Shooter`를 선택합니다. 브라우저에 폴더 업로드 확인 창이 나타날 수 있습니다. 변환은 브라우저 안에서 실행되며 소스 파일을 서버로 전송하지 않습니다.
4. **수정본 ZIP 저장**을 누르고 별도 위치에 압축을 풉니다. 생성한 `Source` 폴더를 `ProjectZeroCPP.uproject`가 있는 폴더에 복사해 병합합니다. 덮어쓰기 대상은 아래의 기존 파일 네 개입니다.
5. `ProjectZeroCPP.uproject` 우클릭 → **Generate Visual Studio project files**를 선택합니다. Windows 11에서는 **더 많은 옵션 표시**에 있을 수 있습니다. 솔루션을 다시 열고 **Development Editor / Win64**에서 **ProjectZeroCPP** 프로젝트를 빌드합니다.
6. 에디터에서 `Lvl_ArenaShooter`를 열어 플레이합니다.

도구가 멈추면 화면에 나온 위치를 먼저 확인하세요. 기존 자동 충전 코드를 이미 손으로 수정했다면 해당 부분은 템플릿 원본을 기준으로 확인해야 합니다. 다른 작업을 되돌리지 않도록 주의하세요. 이 도구는 일반적인 템플릿 소스 형태를 검사하며 임의의 C++ 코드를 해석하지는 않습니다.

## 생성되는 파일

`Source/ProjectZeroCPP/Variant_Shooter` 기준입니다.

| 파일 | 변경 내용 |
| --- | --- |
| ShooterCharacter.h / .cpp | R 키를 장착 중인 무기의 재장전 요청에 연결 |
| Weapons/ShooterWeapon.h / .cpp | 발사 전 상태 확인, 탄약 차감, 장착 해제 시 타이머 취소 |
| [ManualReload.h](Source/ProjectZeroCPP/Variant_Shooter/ManualReload.h) | 재장전 시간, 탄약 계산과 컴파일 시 검사 |
| [ManualReload.cpp](Source/ProjectZeroCPP/Variant_Shooter/ManualReload.cpp) | 플레이어 입력, 무기별 타이머, HUD 처리 |

HTML 안에 위 C++ 파일 두 개가 포함되어 있습니다. ZIP 적용 시 별도 복사는 필요 없습니다. 기존 파일 네 개의 선언과 호출부도 같이 변경되므로 C++ 파일 두 개만 복사하면 빌드되지 않습니다.

## 플레이 테스트

- 탄약이 남아 있을 때 R을 눌러도 수치가 바뀌지 않는지 확인합니다.
- 마지막 발을 사용한 후 클릭을 계속해도 HUD가 0을 유지하는지 확인합니다.
- R을 여러 번 눌러도 첫 입력으로부터 약 2초 뒤 한 번만 충전되는지 확인합니다. 다시 클릭하면 발사됩니다.
- 재장전 도중 무기를 교체하고 2초 뒤 돌아왔을 때 0이 유지되는지 확인합니다.
- AI가 탄약을 한 번 다 사용한 뒤에도 계속 플레이하는지 확인합니다.

복원하려면 에디터를 닫고 백업한 네 파일을 복구한 뒤 새로 추가된 `ManualReload.h`, `ManualReload.cpp` 두 파일을 프로젝트 바깥으로 옮기고 프로젝트 파일을 다시 생성합니다.
