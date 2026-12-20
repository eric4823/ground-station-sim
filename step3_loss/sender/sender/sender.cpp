#include <winsock2.h> //윈도우 소켓 기능
#include <ws2tcpip.h> // inet_pton : 글자 IP를 숫자로 바꾸는함수. 이 함수를 사용하기 위해 사용
#include <iostream> //화면출력 cout 사용
#include "../../common/packet.h" // 송수신이 공유하는 패킷
#include <cmath> //sin 함수 계산을 위해서 사용
#pragma comment(lib, "ws2_32.lib") //소켓 라이브러리 링크

int main() {
	WSADATA wsa; 
	WSAStartup(MAKEWORD(2, 2), &wsa); //소켓 라이브러리 시작

	//소켓 생성 : IPv4, 데이터그램, UDP. 윈도우에서 포트를 자동 배정해주기때문에 sender 코드에서는 bind가 필요하지않음 
	SOCKET sock = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);

	sockaddr_in dest{}; //받는쪽의 주소 정보
	dest.sin_family = AF_INET; //IPv4
	dest.sin_port = htons(9000); //목적지 포트. receiver가 bind한 번호와 같아야 데이터가 도착
	inet_pton(AF_INET, "127.0.0.1", &dest.sin_addr); //글자 "127.0.0.1"을 숫자 형태로 변환해서 저장시킨다

	for (uint32_t i = 0; i < 10; i++) { //패킷 10개를 전송
		if (i == 3 || i == 7) continue; //3번과 7번은 일부러 보내지 않도록 설정. 패킷 손실 시뮬레이션
		SensorPacket p{}; //보낼 패킷
		p.header = 0xAA55; //패킷 시작 표시
		p.seq = i; //패킷 번호 이때 0부터 9까지 생성
		p.timestamp_ms = i * 100; //100ms 간격으로 측정한것처럼 시각을 기록하게한다
		p.value = std::sin(i * 0.5f); //사인파값. 진짜 센서가 없기에 사인파로 가짜 센서값을 만들었다.
		
		//앞 14바이트의 합을 체크섬 칸에 넣는다
		p.checksum = calcChecksum(reinterpret_cast<uint8_t*>(&p), sizeof(p) - 1);

		//패킷 p의 15바이트를 목적지로 보냄. UDP는 보낼때마다 목적지를 적어야한다.
		sendto(sock, reinterpret_cast<char*>(&p), static_cast<int>(sizeof(p)), 0, reinterpret_cast<sockaddr*>(&dest), sizeof(dest));

		std::cout << "전송 seq = " << p.seq << "\n";
		Sleep(100); //100ms 쉰다. 센서가 일정 간격으로 값을 보내는 상황을 구현
	}
	closesocket(sock); //소켓 닫기
	WSACleanup(); //소켓 라이브러리 정리

	
}