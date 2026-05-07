import sys
import re

file_path = r"Q:\Antigravity_projects\KIM_ECAT\AISX32_CONTROLLER-Axis32-2.0\H743-robot-banding\Core\Src\main.c"
try:
    with open(file_path, "r", encoding="euc-kr") as f:
        content = f.read()
except:
    with open(file_path, "r", encoding="utf-8", errors="ignore") as f:
        content = f.read()

if '#include "ec_sample.h"' not in content:
    content = content.replace('/* USER CODE BEGIN Includes */', '/* USER CODE BEGIN Includes */\n#include "ec_sample.h"')

idx1 = content.find("else if (htim->Instance == htim7.Instance)")
if idx1 != -1:
    idx2 = content.find("Led1Off();", idx1)
    if idx2 != -1:
        start_idx = content.find("{", idx1) + 1
        content = content[:start_idx] + "\n\t\tLed1On();\n\t\tec_sample_timer_isr();\n\t}\n\n\t" + content[idx2:]

idx_start = content.find("HAL_TIM_Base_Start_IT(&htim7);")
if idx_start != -1 and "ec_sample_init();" not in content:
    idx_while = content.find("while (1) {", idx_start)
    if idx_while != -1:
        content = content[:idx_while] + "ec_sample_init();\n\n\t" + content[idx_while:]
        
        idx_timedisp = content.find("TimeDisplay();", idx_while)
        if idx_timedisp != -1:
            idx_after_timedisp = idx_timedisp + len("TimeDisplay();")
            content = content[:idx_after_timedisp] + "\n\t\tec_sample_status_check();" + content[idx_after_timedisp:]

with open(file_path, "w", encoding="euc-kr") as f:
    f.write(content)
print("main.c patched.")
