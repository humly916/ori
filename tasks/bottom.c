#include "bottom.h"
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"

extern osThreadId_t bottomHandle;
volatile uint8_t mod=0;

void anniu(void *argument){
uint8_t last=GPIO_PIN_SET;
uint8_t now;	
 while(1){
 now=HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_1);
  if(last==GPIO_PIN_SET&&now==GPIO_PIN_RESET){
	vTaskDelay(20);
	 if(HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_1)==GPIO_PIN_RESET){
    mod++;
		if(mod==3){
		mod=0; 
		}
		while(HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_1)==GPIO_PIN_RESET){
		vTaskDelay(20);
		}
	 }
	}
	last=now;
	 vTaskDelay(1);
 }
 
}