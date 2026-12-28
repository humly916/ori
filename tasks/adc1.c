#include "bottom.h"
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"
#include "adc.h"

extern osThreadId_t ADCHandle;
uint16_t raw=0;
float volt=0;
volatile float angle_pot=90;


void StartTask04(void *argument){
HAL_ADCEx_Calibration_Start(&hadc1);
 while(1){
  HAL_ADC_Start(&hadc1);
	if(HAL_ADC_PollForConversion(&hadc1,10)==HAL_OK){
	raw=HAL_ADC_GetValue(&hadc1);
	volt=raw*3.3f/4095.0f;
	angle_pot=raw*180.0f/4095.0f;
	}
  vTaskDelay(1);
 }
}