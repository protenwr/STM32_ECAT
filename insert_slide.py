import os
import re

file_path = r'Q:\Antigravity_projects\KIM_ECAT\SOEM_Porting_Report.html'

with open(file_path, 'r', encoding='utf-8') as f:
    content = f.read()

new_slide = """
<!-- ======================================= -->
<!-- STEP 14 - 트러블슈팅: 지터 및 모터 튐 문제 해결 -->
<!-- ======================================= -->
<div class="slide">
    <h2>STEP 14. 실전 트러블슈팅: 지터 및 모터 튐(Jerking) 문제 해결</h2>
    <p style="margin-bottom:10px;">모터 구동 중 발생한 통신 지터(Jitter)와 모터 튐 현상을 해결한 과정입니다. 향후 유사한 모션 제어 문제 발생 시 참고하시기 바랍니다.</p>
    
    <div style="display:flex; flex-direction:column; gap:15px; margin-top:20px;">
        <div style="background-color:#161b22; padding:15px; border-left:4px solid #f85149; border-radius:4px;">
            <strong style="color:#f85149;">이슈 1: 1ms 루프 내 과도한 지터 (Jitter Spike > 414us)</strong>
            <p style="margin-top:5px; font-size:0.95rem;">
                <strong>증상:</strong> 이더캣 동기화 주기(1ms)에서 400us 이상의 지터가 불규칙하게 발생하여 PDO 갱신이 지연됨.<br>
                <strong>원인:</strong> <code>ServoSwing</code> 함수 내부에서 <code>printf()</code>를 호출함. UART 전송은 블로킹 동작이므로 1ms 타이머 인터럽트(TIM7) 실행을 심각하게 지연시킴.<br>
                <strong>해결:</strong> 1ms 고주파수 ISR 루틴 내에 존재하는 모든 UART <code>printf</code> 호출을 제거하여 지터를 1us 이하로 안정화시킴.
            </p>
        </div>
        <div style="background-color:#161b22; padding:15px; border-left:4px solid #f0883e; border-radius:4px;">
            <strong style="color:#f0883e;">이슈 2: 물리적 한계를 초과한 명령으로 인한 모터 튐(Jerking)</strong>
            <p style="margin-top:5px; font-size:0.95rem;">
                <strong>증상:</strong> 지터가 1us로 해결되었음에도 불구하고 모터가 심하게 덜컥거리며 회전함.<br>
                <strong>원인:</strong> 목표 회전수를 200바퀴로 늘리기 위해 <code>SWING_AMPLITUDE</code>를 2배로 증가시켰으나, <code>SWING_SPEED = 0.0010</code>을 그대로 두어 발생한 문제. 정현파 제어 특성상 진폭 증가는 곧 속도 증가를 의미하며, 수학적으로 계산 시 모터에 무려 <strong>12,000 RPM</strong>으로 회전하라는 불가능한 명령이 내려지고 있었음 (일반 서보 한계는 약 3,000 RPM).<br>
                <strong>해결:</strong> <code>SWING_SPEED</code> 값을 <code>0.0010</code>에서 <code>0.0002</code>로 5배 낮추어, 모터가 부드럽게 추종할 수 있는 안전한 속도(최대 약 2,400 RPM) 내에서 200바퀴 스윙을 수행하도록 조치함.
            </p>
        </div>
        <div style="background-color:#161b22; padding:15px; border-left:4px solid #58a6ff; border-radius:4px;">
            <strong style="color:#58a6ff;">이슈 3: IDE 인코딩 설정 불일치로 인한 한글 깨짐 (Mojibake)</strong>
            <p style="margin-top:5px; font-size:0.95rem;">
                <strong>증상:</strong> <code>ec_sample.c</code> 등 소스코드의 한글 주석이 <code>?섎뱶...</code> 형태의 외계어로 표시됨.<br>
                <strong>원인:</strong> <code>MS949(EUC-KR)</code> 기반으로 작성된 원본 소스를 <code>UTF-8</code>로 잘못 읽어들인 상태에서 그대로 저장하면서 바이트 매핑이 손상됨.<br>
                <strong>해결:</strong> 파편화된 UTF-8 바이트 패턴을 역추적하여 문맥을 복원한 후, 다시 정상적인 <code>EUC-KR</code> 포맷으로 소스코드 전체를 수동 치환 및 저장 완료.
            </p>
        </div>
    </div>
    
    <div class="slide-num">14 / 14</div>
</div>

"""

marker = '<!-- ======================================= -->\n<!-- 최종'

if marker in content:
    content = content.replace(marker, new_slide + marker)
    content = re.sub(r'(\d+)\s*/\s*\d+</div>', r'\g<1> / 14</div>', content)
    
    with open(file_path, 'w', encoding='utf-8') as f:
        f.write(content)
    print("Update successful")
else:
    print("Marker not found. Attempting regex...")
    marker_alt = '<!-- 최종'
    idx = content.find(marker_alt)
    if idx != -1:
        idx_prev = content.rfind('<!-- ======================================= -->', 0, idx)
        if idx_prev != -1:
            content = content[:idx_prev] + new_slide + content[idx_prev:]
            content = re.sub(r'(\d+)\s*/\s*\d+</div>', r'\g<1> / 14</div>', content)
            with open(file_path, 'w', encoding='utf-8') as f:
                f.write(content)
            print("Update successful with alt marker")
        else:
            print("Could not find insertion point")
    else:
        print("Could not find insertion point at all")
