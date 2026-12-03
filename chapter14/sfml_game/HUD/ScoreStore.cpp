#include "ScoreStore.hpp"
#include <fstream>
int ScoreStore::load() const {                  // 최고 점수 불러오기 함수
	std::ifstream in(path);                     // 파일을 읽기 모드로 열기
    int score = 0;
	if (!(in >> score) || score < 0) return 0;  // 파일에서 점수를 읽음, 읽   오지 못했거나 음수이면 0 반환
	std::string extra;                          // 파일에 추가 데이터가 있는지 확인
	if (in >> extra) return 0;                  // 파일에 추가 데이터가 있으면 0 반환
    return score;
}
bool ScoreStore::save(int score) const {        // 최고 점수 저장 함수
	std::ofstream out(path);                    // 파일을 쓰기 모드로 열기
	if (!out) return false;                     // 파일 열기 실패 시 false 반환
	out << score << '\n';						// 점수를 파일에 저장
	out.close();								// 파일 닫기
    return !out.fail();                        // 파일 저장 성공 여부 반환
}
