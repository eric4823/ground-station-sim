#pragma once //이 파일이 한번만 포함되게 막음. 여러곳에서 include 하더라도 구조체가 중복 정의 되는 에러방지
#include <cstddef> //size_t를 쓰기위해 사용
#include <cstdint> // uint8_t, uint16_t, uint32_t를 쓰기위해 사용

#pragma pack(push,1) // 현재 정렬 설정을 저장하고, 필드를 1바이트 단위로 정렬하도록 설정
struct SensorPacket{   // SensorPacket 구조체 정의
    uint16_t header; // 패킷 시작 표시 (0xAA55)
    uint32_t seq; // 패킷 번호
    uint32_t timestamp_ms; // 시각
    float value; //센서 값
    uint8_t checksum; // 체크섬
};
#pragma pack(pop) // 저장된 원래 정렬 설정으로 복원

static_assert(sizeof(SensorPacket)==15,"SensorPacket must be 15 bytes"); //컴파일 할 때 구조체 크기 확인. 15바이트가 아니면 에러 발생

// data부터 len바이트를 전부 더해서 1파이트 체크섬으로 만드는 함수 작성
inline uint8_t calcChecksum(const uint8_t* data, size_t len){ // 체크섬 계산 함수
    uint8_t sum =0; // 체크섬 초기화
    for(size_t i = 0; i <len; i++)sum+=data[i]; // 데이터 길이만큼 반복하면서 각 바이트를 더함
    return sum; //계산된 sum 값 반환
}