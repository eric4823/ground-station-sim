# ground-station-sim

센서 데이터를 패킷으로 만들어 전송하고, 수신 측에서 검증·처리하는 **지상국 데이터 처리 시뮬레이터**입니다.
발사체 지상시스템처럼 장비가 보내는 데이터를 받아 처리하는 구조를 C++로 직접 구현하며 학습하는 프로젝트입니다.

## 진행 현황

| 단계 | 내용 | 상태 |
|---|---|---|
| Step 1 | 패킷 구조체 설계, 체크섬 검증 | 완료 |
| Step 2 | UDP 소켓 송수신 | 완료 |
| Step 3 | seq 기반 패킷 손실 감지 | 완료 |
| Step 4 | 데이터 저장과 그래프 | 예정 |

## 학습 노트

- [Step 1: 패킷 구조체와 체크섬](notes/step1_packet.md)
- [Step 2: UDP 송수신](notes/step2_udp.md)
- [Step 3: seq 기반 패킷 손실 감지](notes/step3_loss.md)

## 개발 환경

- Windows, Visual Studio, C++
