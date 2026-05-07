import re

file_path = r'q:\Antigravity_projects\KIM_ECAT\AISX32_CONTROLLER-Axis32-2.0\H743-robot-banding\Core\Src\Ether\ServoOn.h'

with open(file_path, 'r', encoding='euc-kr', errors='ignore') as f:
    content = f.read()

lines = content.split('\n')

for i in range(len(lines)):
    if 'cite' in lines[i]:
        if 'Servo.h' in lines[i] and 'CEO' in lines[i]:
            pass
        elif '[? ?' in lines[i] or '매' in lines[i]:
            lines[i] = '// --- [상태 머신 매크로] --- [cite: 2026-02-21]'
        elif 'Servo.h' in lines[i]:
            lines[i] = '// Servo.h 대체 [cite: 2026-02-21]'
        elif 'RPi 5' in lines[i]:
            lines[i] = '// [주의] RPi 5 리눅스는 0x64000000 등 물리 주소를 사용합니다. [cite: 2026-02-22]'
        elif 'output_pt' in lines[i]:
            lines[i] = '// 모든 제어는 output_pt[i]->target_pos 를 통해 처리합니다. [cite: 2026-02-21]'
        elif 'SOEM 2.0' in lines[i]:
            lines[i] = '// --- [SOEM 2.0 변환 및 호환성] --- [cite: 2026-02-21]'
    elif '[??' in lines[i] and '경' in lines[i]:
        lines[i] = '// --- [메모리 맵 경고] ---'
    elif 'ServoOn.c' in lines[i] and '구' in lines[i]:
        lines[i] = '// ServoOn.c 에 구현된 함수들입니다.'

new_content = '\n'.join(lines)
with open(file_path, 'w', encoding='euc-kr', errors='replace') as f:
    f.write(new_content)

print("Done fixing ServoOn.h")
