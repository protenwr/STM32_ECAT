#include "config.h"
#include "adc.h"

#define ADC_HANDLE		hadc3

extern ADC_HandleTypeDef ADC_HANDLE;


#define VDDA_APPLI                       ((uint32_t)3300)

uint16_t  Get_IN_Temperture(void);

uint16_t  Get_IN_Temperture(void)
{
	int32_t RAW_Temp;
	uint16_t  temp;
	RAW_Temp = GetAdcValue(ADC_CHANNEL_TEMPSENSOR);

	temp = __HAL_ADC_CALC_TEMPERATURE(VDDA_APPLI, RAW_Temp, LL_ADC_RESOLUTION_16B);

	//HAL_ADC_Stop(&ADC_HANDLE);

	return temp;
}


unsigned int GetAdcValue(unsigned int Channel)
{
	unsigned int adc[2] = {0,};

	int32_t RAW_Temp;
	uint16_t  temp;

	HAL_ADC_Start(&ADC_HANDLE);
    HAL_ADC_PollForConversion(&ADC_HANDLE, 100);

   	adc[0] =  HAL_ADC_GetValue(&ADC_HANDLE);


	HAL_ADC_Start(&ADC_HANDLE);
	HAL_ADC_PollForConversion(&ADC_HANDLE, 100);
	adc[1] = HAL_ADC_GetValue(&ADC_HANDLE);

    if(Channel == ADCx_CHANNEL )
    {
    	 return adc[0];
    }
    else if(Channel == ADC_CHANNEL_TEMPSENSOR )
    {
    	return adc[1];
    }

    return adc;
}
