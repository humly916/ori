#include "bottom.h"
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"
#include "light.h"

extern osThreadId_t lighgtHandle;

void StartTask03(void *argument){
 while(1){
  if(mod==0){
  HAL_GPIO_TogglePin(GPIOB,GPIO_PIN_0);
  vTaskDelay(500);		
  }
	else if(mod==1){
	HAL_GPIO_WritePin(GPIOB,GPIO_PIN_0,GPIO_PIN_SET);
	vTaskDelay(20);
	}
	else if(mod==2){
	HAL_GPIO_TogglePin(GPIOB,GPIO_PIN_0);
  vTaskDelay(100);
	}
	else{
		vTaskDelay(20);
	}
 }
}