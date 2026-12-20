#include <winsock2.h> //윈도우 socket 기능
#include <iostream> //cout등 화면 출력
#include "../../common/packet.h" //송수신이 공유하는 패킷
#pragma comment(lib, "ws2_32.lib") //소켓 라이브러리를 공유하라는 지시

int main() {
	WSADATA wsa; //윈도우가 소켓 정보를 채워주게하는 구조체
	WSAStartup(MAKEWORD(2, 2), &wsa); //윈도우에서 소켓을 쓰기 전에 필요한 준비과정

	//소켓 생성. IPv4 주소, 데이터 그램방식, UDP 프로토콜
	SOCKET sock = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP); 

	sockaddr_in addr{}; //주소 정보를 담을 구조체 생성.
	addr.sin_family = AF_INET; //IPv4 주소 체계
	addr.sin_port = htons(9000); // 포트를 9000으로 설정. htons는 내 컴퓨터 순서를 네트워크 순서로 변환
	addr.sin_addr.s_addr = INADDR_ANY; //이 컴퓨터로 오는 패킷은 어느 주소로 오든 받게한다
	
	//bind: 소켓을 9000번 포트에 묶음. 9000번 포트로 오는 패킷이 이 소켓으로 들어오게됨.
	//reinterpret_cast: bind가 받는 일반 주소 타입 (sockaddr*)으로 바꿔서 전달
	bind(sock, reinterpret_cast<sockaddr*>(&addr), sizeof(addr));

	std::cout << "9000번 포트에서 수신 대기중...\n";
	uint32_t nextSeq = 0; //다음에 와야할 seq 번호
	uint32_t lostTotal = 0; //지금까지 빠진 패킷의 수
	while (true) { //패킷을 계속해서 받게하기위해 while(true)로 무한 반복
		SensorPacket p{}; //받은 바이트를 담을 패킷 p를 생성
		
		//패킷이 올때까지 기다렸다가 받음. 받은 바이트를 p에 채우고, 받은 바이트 수를 돌려주게한다
		//nullptr은 보낸 쪽 주소를 받는 자리인데 채울 필요가 없어서 nullptr로 비워둠
		int len = recvfrom(sock, reinterpret_cast<char*>(&p), sizeof(p), 0, nullptr, nullptr);
		if (len == SOCKET_ERROR) break;//소켓 에러가 발생할 경우 발생을 중단시킨다
		if (len != static_cast<int>(sizeof(p))) { //만약 15바이트가 아니면 우리 패킷이 아니라고 판별
			std::cout << "크기가 다른 패킷 (" << len << "바이트)\n";
			continue; //15바이트가 아닌 패킷은 버리고 다음 패킷을 기다리게한다
		}

		//받은 패킷의 앞 14바이트로 체크섬을 다시 계산 (Step1에서 한 방식과 같은 방식으로 계산)
		uint8_t expected = calcChecksum(reinterpret_cast<uint8_t*>(&p), sizeof(p) - 1);
		
		if (expected != p.checksum) { //깨진 패킷은 seq의 값도 믿을수 없으므로 여기서 걸러내게한다
			std::cout << "[깨짐] 체크섬 불일치, 건너뜀\n";
			continue;
		}
		if (p.seq > nextSeq) { //기대한 번호보다 크면 그 사이가 빠진것이다
			uint32_t lost = p.seq - nextSeq;
			lostTotal += lost;
			std::cout << "[손실] seq " << nextSeq << " ~ " << p.seq - 1 << " (" << lost << "개), 누적" << lostTotal << "개\n";
		}
		else if (p.seq < nextSeq) { //기대한 번호보다 작으면 늦게 왔거나 중복되는것이다
			std::cout << "[순서 뒤바뀜/중복] seq = " << p.seq << "\n";
			continue; //nextSeq는 건드리지 않고 다음 패킷으로 넘어감
		}
		std::cout << "seq = " << p.seq << " value = " << p.value << " [OK]\n";
		nextSeq = p.seq + 1; //다음에 와야할 번호를 갱신 시킨다
	}

	closesocket(sock); //소켓 닫기
	WSACleanup(); //소켓 라이브러리 정리
}