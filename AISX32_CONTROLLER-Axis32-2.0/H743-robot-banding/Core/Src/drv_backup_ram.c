#include "drv_backup_ram.h"

void bkSRAM_Init(void)
{
	HAL_FLASH_Unlock();

    /*DBP : Enable access to Backup domain */
    //HAL_PWR_EnableBkUpAccess();
    __HAL_RCC_BKPRAM_CLK_ENABLE();

    /*BRE : Enable backup regulator
      BRR : Wait for backup regulator to stabilize */

    HAL_PWREx_EnableBkUpReg();
   /*DBP : Disable access to Backup domain */
    //__HAL_RCC_BKPRAM_CLK_DISABLE();
    //HAL_PWR_DisableBkUpAccess();

    HAL_FLASH_Lock();
}

/*
 * #define BKPSRAM_BASE            0x38800000
  HAL_PWR_EnableBkUpAccess();
  __HAL_RCC_BKPRAM_CLK_ENABLE();
  HAL_PWREx_EnableBkUpReg();
  write ½Ã => *(__IO uint8_t *) (BKPSRAM_BASE + offset) = write_data;
  read ½Ã =>   uint8_t read_data = (*(__IO uint8_t *) (BKPSRAM_BASE + offset));
 */

//void bkSRAM_WriteVariable(uint16_t write_adress,uint8_t vall)
//{
//   	HAL_PWR_EnableBkUpAccess();
//    __HAL_RCC_BKPRAM_CLK_ENABLE();
//    HAL_PWREx_EnableBkUpReg();
//	*(__IO uint8_t*)(0x38800000 + write_adress) = vall ;
//}
//void bkSRAM_ReadVariable(uint16_t read_adress, uint16_t* read_data)
//{
//	HAL_PWR_EnableBkUpAccess();
//    __HAL_RCC_BKPRAM_CLK_ENABLE();
//    HAL_PWREx_EnableBkUpReg();
//    *read_data =  *(__IO uint8_t*) (0x38800000 + read_adress);
//}


void bkSRAM_WriteVariable(uint16_t write_adress,uint8_t vall)
{
     //HAL_PWR_EnableBkUpAccess();
   //__HAL_RCC_BKPRAM_CLK_ENABLE();
   *(__IO uint8_t*)(0x38800000 + write_adress) = vall ;
    SCB_CleanDCache_by_Addr((uint32_t *)(0x38800000 + write_adress),8);

    *(__IO uint8_t*)(0x38800000 + write_adress) = vall ;
     SCB_CleanDCache_by_Addr((uint32_t *)(0x38800000 + write_adress),8);
   //__HAL_RCC_BKPRAM_CLK_DISABLE();
   //HAL_PWR_DisableBkUpAccess();
}


void bkSRAM_ReadVariable(uint16_t read_adress, uint8_t* read_data)
{
    //HAL_PWR_EnableBkUpAccess();
	//__HAL_RCC_BKPRAM_CLK_ENABLE();
	*read_data =  *(__IO uint8_t*) (0x38800000 + read_adress);
    //__HAL_RCC_BKPRAM_CLK_DISABLE();
    //HAL_PWR_DisableBkUpAccess();
}



