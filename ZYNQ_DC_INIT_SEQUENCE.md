# Zynq Original Distributed Clock (DC) Initialization Sequence

이 문서는 과거 Zynq(Linux) 환경에서 완벽하게 동작했던 EtherCAT DC(Distributed Clocks) 초기화 시퀀스인 `ecatbringup` 함수의 구조를 분석하여 기록한 문서입니다. 향후 STM32 또는 다른 플랫폼으로 SOEM을 포팅할 때, **절대 누락되어서는 안 될 핵심 순서**를 담고 있습니다.

## ?? 완벽한 DC 동기화를 위한 핵심 11단계 시퀀스

1. **NIC 초기화 (`ecx_init`)**: 네트워크 인터페이스를 바인딩합니다.
2. **수동 상태 전환 플래그 설정 (`ctx.manualstatechange = 1;`)**: 
   - SOEM이 내부적으로 상태를 Safe-OP로 강제 전환하는 것을 막고, 사용자가 직접 SDO(PDO 매핑)를 설정할 수 있는 권한을 얻습니다. (매우 중요)
3. **슬레이브 스캔 (`ecx_config_init`)**: 연결된 슬레이브의 기본 정보를 읽어옵니다.
4. **PRE-OP 강제 전환 및 확인 (`ecx_writestate` & `ecx_statecheck`)**:
   - 모든 슬레이브가 확실히 `PRE-OP` 상태인지 확인합니다. PDO 매핑은 오직 PRE-OP에서만 가능합니다.
5. **수동 PDO 매핑 (`smart_auto_pdo_config`)**:
   - SDO 통신(`ecx_SDOwrite`)을 통해 0x1601(RxPDO)과 0x1A01(TxPDO) 내부 오브젝트를 직접 매핑하고, 0x1C12 / 0x1C13에 할당합니다.
6. **IO 맵핑 (`ecx_config_map_group`)**:
   - 내부 메모리 버퍼(`IOmap`)에 슬레이브의 데이터 공간을 할당합니다.
7. **DC(Distributed Clock) 활성화 (`ecx_configdc` & `ecx_dcsync0`)**:
   - 모든 슬레이브의 DC 기능 및 Sync0 인터럽트를 활성화하고, `cycletime`(예: 1,000,000 ns = 1ms)을 설정합니다.
8. **PDI 전환 (`ecx_eeprom2pdi`)**:
   - 슬레이브의 제어 권한을 EEPROM에서 PDI(Process Data Interface)로 넘깁니다. DC 동기화에 필수적인 권한 전환 과정입니다.
9. **SAFE-OP 수동 전환 (`ecx_FPWRw` & `ecx_statecheck`)**:
   - `ECT_REG_ALCTL` 레지스터에 직접 `EC_STATE_SAFE_OP`를 기록하여 SAFE-OP로 진입시킵니다.
10. **?? [가장 중요] DC 안정화 펌핑 (DC Sync Lock) ??**:
    - **OP 모드로 진입하기 전, 루프를 1000번(약 1초) 돌리며 강제로 프레임을 송수신**합니다.
    - `ecx_receive_processdata()` -> `ec_sync()` -> `ecx_send_processdata()` -> `1ms 대기`
    - 이 과정이 없으면 OP 진입 시 슬레이브 내부 클럭이 마스터와 틀어져 있어 즉시 AL Status 에러(Sync Error)가 발생하며 통신이 끊어집니다.
11. **OP 진입 (`EC_STATE_OPERATIONAL`)**:
    - DC 클럭이 완벽히 동기화된 상태에서 비로소 OP 상태로 전환을 요청하고, `ecx_statecheck`로 최종 확인합니다.

---

> ?? **주의사항 (AI Context)**
> 이 시퀀스는 어떠한 코드 리팩토링이나 최적화 과정에서도 **절대 생략되거나 순서가 뒤바뀌어서는 안 됩니다.** 특히 `10단계: DC 안정화 펌핑`은 모터의 Jitter 억제 및 OP 진입 성공 여부를 결정짓는 가장 핵심적인 루틴입니다. 미래에 코드를 수정할 일이 생기더라도 반드시 이 시퀀스를 교차 검증하십시오.
