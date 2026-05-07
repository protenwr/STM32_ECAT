import re

file_path = r'q:\Antigravity_projects\KIM_ECAT\AISX32_CONTROLLER-Axis32-2.0\H743-robot-banding\Core\Src\Ether\ec_sample.c'

with open(file_path, 'r', encoding='euc-kr', errors='ignore') as f:
    content = f.read()

# 1. Update rx_bytes and tx_bytes
content = re.sub(r'uint16_t rx_bytes\s*=\s*11;', 'uint16_t rx_bytes = 13;', content)
content = re.sub(r'uint16_t tx_bytes\s*=\s*27;', 'uint16_t tx_bytes = 12;', content)

# 2. Replace the PDO assignment block
old_block = r"""/\* --- \[CRITICAL PDO ASSIGNMENT\].*?osal_usleep\(50000\);"""
# Note: Since the block spans multiple lines, we need to use DOTALL
new_block = """/* --- [CRITICAL PDO ASSIGNMENT - Zynq Original Custom Map] --- */
    uint8_t zero = 0;
    uint8_t cnt = 0;
    uint32_t entry = 0;
    uint16_t pdo_ptr = 0;

    // Clear assignments first
    sdo_write_log(slave, 0x1C12, 0, 1, &zero);
    sdo_write_log(slave, 0x1C13, 0, 1, &zero);

    // --- Configure 0x1601 (RxPDO) - 13 bytes ---
    pdo_ptr = 0x1601;
    sdo_write_log(slave, pdo_ptr, 0, 1, &zero);
    entry = 0x60400010; sdo_write_log(slave, pdo_ptr, 1, 4, &entry);
    entry = 0x607A0020; sdo_write_log(slave, pdo_ptr, 2, 4, &entry);
    entry = 0x60710010; sdo_write_log(slave, pdo_ptr, 3, 4, &entry);
    entry = 0x60FF0020; sdo_write_log(slave, pdo_ptr, 4, 4, &entry);
    entry = 0x60600008; sdo_write_log(slave, pdo_ptr, 5, 4, &entry);
    cnt = 5; sdo_write_log(slave, pdo_ptr, 0, 1, &cnt);

    // --- Configure 0x1A01 (TxPDO) - 12 bytes ---
    pdo_ptr = 0x1A01;
    sdo_write_log(slave, pdo_ptr, 0, 1, &zero);
    entry = 0x60410010; sdo_write_log(slave, pdo_ptr, 1, 4, &entry);
    entry = 0x60640020; sdo_write_log(slave, pdo_ptr, 2, 4, &entry);
    entry = 0x60770010; sdo_write_log(slave, pdo_ptr, 3, 4, &entry);
    entry = 0x606C0020; sdo_write_log(slave, pdo_ptr, 4, 4, &entry);
    cnt = 4; sdo_write_log(slave, pdo_ptr, 0, 1, &cnt);

    // --- Assign PDOs to SyncManagers ---
    pdo_ptr = 0x1601; cnt = 1;
    sdo_write_log(slave, 0x1C12, 1, 2, &pdo_ptr);
    sdo_write_log(slave, 0x1C12, 0, 1, &cnt);

    pdo_ptr = 0x1A01; cnt = 1;
    sdo_write_log(slave, 0x1C13, 1, 2, &pdo_ptr);
    sdo_write_log(slave, 0x1C13, 0, 1, &cnt);

    // Set mode to 8
    uint8_t op_mode = 8;
    sdo_write_log(slave, 0x6060, 0, 1, &op_mode);

    printf("[PDO_CFG] Custom Zynq PDO Map 0x1601/0x1A01 Configured & Assigned\\r\\n");
    osal_usleep(50000);"""

content = re.sub(old_block, new_block, content, flags=re.DOTALL)

with open(file_path, 'w', encoding='euc-kr', errors='replace') as f:
    f.write(content)

print("Updated ec_sample.c successfully.")
