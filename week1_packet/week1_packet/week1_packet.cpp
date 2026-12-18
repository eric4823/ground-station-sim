#include <cmath>
#include <cstdint>
#include <fstream>
#include <iostream>

#pragma pack(push, 1) // 패딩 없이 바이트를 빈틈없이 배치
struct SensorPacket { //SensorPacket 구조체 정의
	uint16_t header; //패킷 시작 표시 (0xAA55)
	uint32_t seq; // 패킷 번호 (손실 감지용)
	uint32_t timestamp_ms; //시각 ms
	float value; //value 정의
	uint8_t checksum; //앞 바이트들의 합
};
#pragma pack(pop)

uint8_t calcChecksum(const uint8_t* data, size_t len) { //calChecksum 함수 정의
	uint8_t sum = 0; //sum의 값을 0으로 초기화
	for (size_t i = 0; i < len; i++) sum += data[i]; // i번째 바이트를 sum에 더하기
	return sum; //sum값 리턴
}

int main() {
	std::cout << "패킷 크기 : " << sizeof(SensorPacket) << "bytes\n"; // 패킷 크기 바이트값으로 출력

	//1) 패킷을 5개 파일에 저장
	std::ofstream out("packets.bin", std::ios::binary); //packets.bin파일을 쓰기용으로 열기
		for (uint32_t i = 0; i < 5; i++) { //5회 반복
			SensorPacket p{};
			p.header = 0xAA55; //패킷 시작을 0xAA55로 정의
			p.seq = i; //seq값 정의
			p.timestamp_ms = i * 100; //센서 값 측정한 시간 계산, 100ms마다 한번
			p.value = std::sin(i * 0.5f); //sin값 계산
			p.checksum = calcChecksum(reinterpret_cast<uint8_t*>(&p), sizeof(p) - 1); //앞 14바이트의 합을 계산해서 체크섬 칸에 넣음
			out.write(reinterpret_cast<char*>(&p), sizeof(p)); //패킷 p의 15바이트를 그대로 파일에 씀
		}
	out.close();

	//std::fstream f("packets.bin", std::ios::in | std::ios::out | std::ios::binary);
	//f.seekp(20);        // 20번째 바이트로 이동
	//char x = 0x7F;
	//f.write(&x, 1);     // 값을 덮어씀
	//f.close();

	// 2) 파일에서 다시 읽어서 검증
	std::ifstream in("packets.bin", std::ios::binary); //packets.bin 파일을 읽기용으로 열기
	SensorPacket p{};
	while (in.read(reinterpret_cast<char*>(&p), sizeof(p))) { //파일에서 15바이트씩 읽어서 p에 채움. 읽기에 성공하는 동안 while문 반복
		uint8_t expected = calcChecksum(reinterpret_cast<uint8_t*>(&p), sizeof(p) - 1);

		std::cout << "seq = " << p.seq //결과 출력
			<< " value = " << p.value
			<< (expected == p.checksum ? " [OK]" : " [깨짐]") //expected 값과 체크섬 값 비교
			<< "\n";
	}
}
