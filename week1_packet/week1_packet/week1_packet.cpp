#include <cmath>
#include <cstdint>
#include <fstream>
#include <iostream>

#pragma pack(push, 1) // 패딩 없이 바이트를 빈틈없이 배치
struct SensorPacket {
	uint16_t header; //패킷 시작 표시 (0xAA55)
	uint32_t seq; // 패킷 번호 (손실 감지용)
	uint32_t timestamp_ms; //시각 ms
	float value;
	uint8_t checksum; //앞 바이트들의 합
};
#pragma pack(pop)

uint8_t calcChecksum(const uint8_t* data, size_t len) {
	uint8_t sum = 0;
	for (size_t i = 0; i < len; i++) sum += data[i];
	return sum;
}

int main() {
	std::cout << "패킷 크기: " << sizeof(SensorPacket) << "bytes\n";

	//1) 패킷을 5개 파일에 저장
	std::ofstream out("packets.bin", std::ios::binary);
		for (uint32_t i = 0; i < 5; i++) {
			SensorPacket p{};
			p.header = 0xAA55;
			p.seq = i;
			p.timestamp_ms = i * 100;
			p.value = std::sin(i * 0.5f);
			p.checksum = calcChecksum(reinterpret_cast<uint8_t*>(&p), sizeof(p) - 1);
			out.write(reinterpret_cast<char*>(&p), sizeof(p));
		}
	out.close();

	// 2) 파일에서 다시 읽어서 검증
	std::ifstream in("packets.bin", std::ios::binary);
	SensorPacket p{};
	while (in.read(reinterpret_cast<char*>(&p), sizeof(p))) {
		uint8_t expected = calcChecksum(reinterpret_cast<uint8_t*>(&p), sizeof(p) - 1);

		std::cout << "seq=" << p.seq
			<< "value=" << p.value
			<< (expected == p.checksum ? " [OK]" : " [깨짐]")
			<< "\n";
	}
}
