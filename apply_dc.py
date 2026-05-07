import re

file_path = r'q:\Antigravity_projects\KIM_ECAT\AISX32_CONTROLLER-Axis32-2.0\H743-robot-banding\Core\Src\Ether\ec_sample.c'

with open(file_path, 'r', encoding='euc-kr', errors='ignore') as f:
    content = f.read()

# 1. Add manualstatechange
if 'ctx.manualstatechange = 1;' not in content:
    content = content.replace(
        'if (!ecx_init(&ctx, "st_eth")) { printf("Init failed\\n"); return; }',
        'if (!ecx_init(&ctx, "st_eth")) { printf("Init failed\\n"); return; }\n\n    // [ZYNQ DC] 강제 상태 전환 방지 (수동 PDO 맵핑 및 DC 제어를 위한 필수 권한 획득)\n    ctx.manualstatechange = 1;\n'
    )

# 2. Add ecx_dcsync0
if 'ecx_dcsync0' not in content:
    content = content.replace(
        'ecx_configdc(&ctx); // Enable DC for CSP mode',
        'ecx_configdc(&ctx); // Enable DC for CSP mode\n\n    // [ZYNQ DC] 모든 슬레이브의 DC Sync0 인터럽트 명시적 하드웨어 활성화 (1ms 주기)\n    for (int i = 1; i <= ec_slavecount; i++) {\n        ecx_dcsync0(&ctx, i, TRUE, cycletime, 0);\n    }'
    )

# 3. Replace SAFE_OP transition
old_safe_op = r"""ec_slave\[0\]\.state = EC_STATE_SAFE_OP;
\s*ecx_writestate\(&ctx, 0\);

\s*for \(int i = 1; i <= ec_slavecount; i\+\+\) \{
\s*ecx_statecheck\(&ctx, i, EC_STATE_SAFE_OP, 3000000\);
\s*\}"""

new_safe_op = """// [ZYNQ DC] 통신 권한을 PDI로 넘기고 하드웨어 레지스터(ALCTL) 직접 제어를 통한 SAFE-OP 진입
    for (int i = 1; i <= ec_slavecount; i++) {
        // EEPROM에서 PDI(Process Data Interface)로 제어 권한 전환 (DC 필수 조건)
        ecx_eeprom2pdi(&ctx, i);

        // 하드웨어 레지스터에 직접 SAFE-OP 상태 강제 기록
        ecx_FPWRw(&ctx.port, ec_slave[i].configadr, ECT_REG_ALCTL, htoes(EC_STATE_SAFE_OP), EC_TIMEOUTRET3);
    }
    
    // SAFE-OP 상태 도달 대기
    ecx_statecheck(&ctx, 0, EC_STATE_SAFE_OP, EC_TIMEOUTSTATE);"""

content = re.sub(old_safe_op, new_safe_op, content, flags=re.MULTILINE)

with open(file_path, 'w', encoding='euc-kr', errors='replace') as f:
    f.write(content)

print("Applied ZYNQ DC 11-step logic successfully.")
