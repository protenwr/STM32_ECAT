import sys

with open(r'Q:\Antigravity_projects\KIM_ECAT\AISX32_CONTROLLER-Axis32-2.0\H743-robot-banding\Core\Src\Ether\ec_sample.c', 'r', encoding='utf-8') as f:
    content = f.read()

target = """    uint8_t zero = 0;
    uint8_t one = 1;
    uint16_t rx_pdo = 0x1601;
    
    // Clear assignments first
    ecx_SDOwrite(&ctx, slave, 0x1C12, 0, FALSE, sizeof(zero), &zero, EC_TIMEOUTRXM);
    // Assign 0x1601
    ecx_SDOwrite(&ctx, slave, 0x1C12, 1, FALSE, sizeof(rx_pdo), &rx_pdo, EC_TIMEOUTRXM);
    // Enable 1 assignment
    ecx_SDOwrite(&ctx, slave, 0x1C12, 0, FALSE, sizeof(one), &one, EC_TIMEOUTRXM);
    
    printf("[PDO_CFG] Assigned 0x1601 to 0x1C12\\r\\n");"""

replacement = """    uint8_t zero = 0;
    uint8_t one = 1;
    uint16_t rx_pdo = 0x1601;
    uint16_t tx_pdo = 0x1A00;
    
    // Clear assignments first
    ecx_SDOwrite(&ctx, slave, 0x1C12, 0, FALSE, sizeof(zero), &zero, EC_TIMEOUTRXM);
    ecx_SDOwrite(&ctx, slave, 0x1C13, 0, FALSE, sizeof(zero), &zero, EC_TIMEOUTRXM);
    // Assign 0x1601
    ecx_SDOwrite(&ctx, slave, 0x1C12, 1, FALSE, sizeof(rx_pdo), &rx_pdo, EC_TIMEOUTRXM);
    ecx_SDOwrite(&ctx, slave, 0x1C12, 0, FALSE, sizeof(one), &one, EC_TIMEOUTRXM);
    // Assign 0x1A00
    ecx_SDOwrite(&ctx, slave, 0x1C13, 1, FALSE, sizeof(tx_pdo), &tx_pdo, EC_TIMEOUTRXM);
    ecx_SDOwrite(&ctx, slave, 0x1C13, 0, FALSE, sizeof(one), &one, EC_TIMEOUTRXM);
    
    printf("[PDO_CFG] Assigned 0x1601 to 0x1C12 and 0x1A00 to 0x1C13\\r\\n");"""

if target in content:
    content = content.replace(target, replacement)
    with open(r'Q:\Antigravity_projects\KIM_ECAT\AISX32_CONTROLLER-Axis32-2.0\H743-robot-banding\Core\Src\Ether\ec_sample.c', 'w', encoding='utf-8') as f:
        f.write(content)
    print("Success")
else:
    print("Target not found")
