HUD + 사운드 확장
- HUD 버전에서 Game.hpp, Game.cpp 수정, SoundManager.hpp/.cpp 신규 추가.
- 프로젝트 속성 > 링커 > 입력 > 추가 종속성에 Debug는 sfml-audio-d.lib

발사 → fire.wav, 
적 격추 → destroy.wav, 
플레이어 직접 충돌 → hit.wav. 
적이 화면 아래로 통과할 때는 생명만 감소하며 충돌음은 없음.

WAV 3개는 이 예제를 위해 합성한 효과음입니다. 
같은 효과음이 재생 중 다시 호출되면 처음부터 재생되며, 
서로 다른 효과음은 동시에 재생될 수 있습니다.

├── Game.hpp            ← 수정
├── Game.cpp            ← 수정

├── SoundManager.hpp    ← 신규
├── SoundManager.cpp    ← 신규

