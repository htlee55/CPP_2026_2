#pragma once
#include <string>
class ScoreStore {          // 최고 점수 저장 클래스
    std::string path;       // 최고 점수 저장 파일 경로
public:
    explicit ScoreStore(const std::string& file) : path(file) {}    // 생성자, 최고 점수 저장 파일 경로를 전달
    int load() const;               // 최고 점수 불러오기 함수, 구현은 cpp 파일에서
    bool save(int score) const;     // 최고 점수 저장 함수, 구현은 cpp 파일에서
};
