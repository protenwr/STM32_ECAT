# STM32 EtherCAT (SOEM) 포팅 진행 상태 및 규약 인수인계서

이 문서는 이전 AI 세션에서 진행된 작업 내역, **시행착오(Trial & Error) 리스트**, 그리고 새롭게 확립된 **프로젝트 룰 및 규약**을 정리하여 새로운 AI 세션에서 문맥을 끊김 없이 이어가기 위한 인수인계 문서입니다.

## ? 1. 새롭게 확립된 프로젝트 룰 및 규약 (Rules & Protocols)
- **인코딩 표준 (EUC-KR):** 프로젝트 내 모든 소스 파일(`.c`, `.h`)과 문서는 반드시 **EUC-KR**로 작성되어야 합니다.
- **VS Code 설정:** 최상위 및 하위 폴더의 `.vscode/settings.json`에 `files.encoding: euckr` 규칙이 적용되어 있으므로, 새로운 파일을 생성할 때도 반드시 이 규칙을 따릅니다.
- **상태 기계 제어:** 상태 전환은 SOEM 내부 자동화에 의존하지 않고, Zynq/Jetson 방식처럼 철저하게 **하드웨어 직접 제어 및 수동 전환(Manual State Change)**을 원칙으로 합니다.
- **버전 관리:** 작업 단위가 끝날 때마다 반드시 `push_STM32_ECAT.bat`를 통해 GitHub 리포지토리(`protenwr/STM32_ECAT`)에 백업합니다.

## ?? 2. 모터 구동을 위한 시행착오 및 해결 리스트 (Jetson/Zynq 기반)
과거 Zynq 및 Jetson 리눅스 환경에서 모터를 안정적으로 구동하기 위해 겪었던 시행착오와 그 해결책을 STM32에 모두 적용했습니다.

1. **Jitter 및 통신 끊김 현상 (Cache 문제):**
   - *문제:* D-Cache 활성화 시 SOEM Mailbox와 DMA 간의 데이터 불일치로 이더캣 프레임이 손실됨.
   - *해결:* Zynq의 `Xil_DCacheDisable()`을 본따, STM32에서도 `SCB_CleanInvalidateDCache()`, `SCB_DisableDCache()`를 호출하여 D-Cache를 완전히 끄는 규약 확립.
2. **중국산 서보 드라이브 호환성 문제 (LWR/LRD vs LRW):**
   - *문제:* 특정 서보 드라이브(중국산 등)가 LRW 명령을 무시하거나 에러를 뿜음.
   - *해결:* `ec_slave[i].blockLRW = 1;`을 강제 설정하여 개별 LWR/LRD 패킷으로 분리 전송하도록 규약화.
3. **PDO 매핑 불일치로 인한 CSP 모드 실패:**
   - *문제:* 기본 매핑으로 OP 진입 후 속도/토크 제어가 불가능함.
   - *해결:* Zynq 원본 로직을 분석하여 `13 byte (RxPDO: 0x1601)` / `12 byte (TxPDO: 0x1A01)` 수동 맵핑(`pdo_def.h`) 구조체로 롤백.
4. **DC(Distributed Clock) 동기화 실패 및 Slave Mode 0 Fallback:**
   - *문제:* OP 모드 전환 직전 클럭이 흔들려 슬레이브가 에러를 뱉고 PRE-OP로 튕김.
   - *해결:* Jetson 리눅스 `ecatbringup`의 11단계 시퀀스 적용. 
     - `ctx.manualstatechange = 1;`
     - `ecx_dcsync0(&ctx, i, TRUE, cycletime, 0);`
     - `ecx_eeprom2pdi` & `ecx_FPWRw`(ALCTL)을 통한 완벽한 하드웨어 상태 제어 및 STM32 TIM7 하드웨어 타이머 비동기 펌핑.

## ? 3. 지금까지 완료된 작업 (현재 상태)
- Zynq 오리지널 PDO 맵핑 및 제어 변수(`target_torque`, `target_vel` 등) 복원 완료.
- 완벽한 DC 동기화 11단계 시퀀스를 `ec_sample.c`에 100% 이식 완료.
- EUC-KR 인코딩 전면 표준화 완료 및 GitHub 백업 완료.

---

## ? 4. 다음 세션(새 채팅)에서 진행할 다음 목표 (Next Steps)
1. **실장 테스트 (하드웨어 연결):** 펌웨어를 보드에 올리고, 디버그 콘솔에서 모든 슬레이브가 에러 없이 `OPERATIONAL(OP)` 모드로 진입하는지 확인합니다.
2. **모터 회전 및 제어 테스트 (`ServoOn.c`):** 13/12바이트 PDO 구조체가 제대로 맵핑되어, 실제 CSP 모드에서 모터 구동 및 Jitter 방어가 잘 이루어지는지 모니터링합니다.

> **AI 챗봇 사용 안내:** 새 대화창을 여신 후, **"프로젝트 루트의 `README_ECAT_PORTING_STATUS.md` 파일을 읽고 상태를 파악한 뒤, 하드웨어 통신 테스트를 이어서 진행하자"**라고 말씀하시면 됩니다!
