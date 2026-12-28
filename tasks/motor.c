#include "bottom.h"
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"
#include "adc1.h"
#include "uart1.h"
#include "tim.h"

extern osThreadId_t motorHandle;

void StartTask05(void *argument){
 static float cur=1500;
 HAL_TIM_PWM_Start(&htim1,TIM_CHANNEL_1);
 __HAL_TIM_SET_COMPARE(&htim1,TIM_CHANNEL_1,1500);
while(1){
float ccr=1500;
 if(mod==0){
 ccr=1500;
 }
 if(mod==1){
 ccr=500+angle_pot*2000.0f/180.0f;
 }
 if(mod==2){
 ccr=500+target_angle*2000.0f/180.0f;
	 }
  __HAL_TIM_SET_COMPARE(&htim1,TIM_CHANNEL_1,(uint32_t)(ccr));
 vTaskDelay(1);
 }
}