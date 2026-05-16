/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    stm32f0xx_it.c
  * @brief   Interrupt Service Routines.
  ******************************************************************************
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "stm32f0xx_it.h"
#include "FreeRTOS.h"
#include "task.h"
/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <float.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "eeprom.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN TD */
/////////////////////////////////////////////////////////////////
#define DMA_RX_BUFF_SIZE            400
extern uint8_t dma_rx_buff[DMA_RX_BUFF_SIZE];
extern uint16_t old_pos;
/////////////////////////////////////////////////////////////////
extern int sim_card_flag ;
extern void process_usart_data(const void* data, uint16_t len) ;
extern void usart_transmit_data(const void* data, uint16_t len) ;
extern uint8_t temp_str[3];
extern uint16_t position;
extern uint16_t lenght;
extern int flag_old_pos;
extern int number_change_timer;
/////////////////////////////////////////////////////////////////
#define DMA_RX_BUFF_SIZE_UART2           180    /* DMA buffer size, make it aligned to 2 bytes */
extern uint8_t dma_rx_buff_uart2[DMA_RX_BUFF_SIZE_UART2];
extern uint16_t old_pos_uart2;
extern uint16_t lenght_uart2;
extern uint16_t position_uart2;
/////////////////////////////////////////////////////////////////
extern int counter;
extern int sensor_counter;
extern int counter_download;
extern int counter_response;
extern int counter_response1;
extern int counter_response2;
extern int counter_register;
extern int adc_counter;
extern int second_counter;
extern int second_flag;
extern int menu_time_counter;
extern int warning_counter1,warning_counter2,warning_counter3,warning_counter4,warning_counter5,warning_counter6;
extern int sms_time_counter ;
extern int GSM_data_counter ;
extern int counter_setting_update ;
extern int counter_signal_quality ;
extern int counter_funds ;
extern int counter_GPS ;
extern int network_timeout_counter ;
extern uint32_t system_complete_reset_timer ;
extern uint16_t VirtAddVarTab[NB_OF_VAR];
extern int counter_hi ;
/* USER CODE END TD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/* External variables --------------------------------------------------------*/

/* USER CODE BEGIN EV */

/* USER CODE END EV */

/******************************************************************************/
/*           Cortex-M0 Processor Interruption and Exception Handlers          */ 
/******************************************************************************/
/**
  * @brief This function handles Non maskable interrupt.
  */
void NMI_Handler(void)
{
  /* USER CODE BEGIN NonMaskableInt_IRQn 0 */

  /* USER CODE END NonMaskableInt_IRQn 0 */
  HAL_RCC_NMI_IRQHandler();
  /* USER CODE BEGIN NonMaskableInt_IRQn 1 */

  /* USER CODE END NonMaskableInt_IRQn 1 */
}

/**
  * @brief This function handles Hard fault interrupt.
  */
void HardFault_Handler(void)
{
  /* USER CODE BEGIN HardFault_IRQn 0 */

  /* USER CODE END HardFault_IRQn 0 */
  while (1)
  {
    /* USER CODE BEGIN W1_HardFault_IRQn 0 */
    //Sim800_Power(1);
      //EE_WriteVariable(VirtAddVarTab[40],1 );//for error handling
      SCB->AIRCR = 0x05fa0004;    // System RESET!!
    /* USER CODE END W1_HardFault_IRQn 0 */
  }
}

/**
  * @brief This function handles System tick timer.
  */
void SysTick_Handler(void)
{
  /* USER CODE BEGIN SysTick_IRQn 0 */
  sms_time_counter ++ ;
  menu_time_counter ++;
  counter ++;
  counter_download ++;
  counter_response ++;
  counter_response1 ++;
  counter_response2 ++;
  counter_register ++;
  adc_counter ++;
   second_counter ++ ;
   if(sim_card_flag != 0){
   GSM_data_counter ++ ;
   }
  if (second_counter < 1000){
    second_flag = 0;
  }else if (second_counter >= 1000 && second_counter < 2020){
   second_flag = 1;

  }else if (second_counter >= 2000){
   second_flag = 2;

  }
warning_counter1 ++ ;
warning_counter2 ++ ;
warning_counter3 ++ ;
warning_counter4 ++ ;
warning_counter5 ++ ;
warning_counter6 ++ ;
number_change_timer ++;
sensor_counter ++ ;
counter_setting_update ++ ;
counter_signal_quality ++;
counter_funds ++;
counter_GPS ++ ;
network_timeout_counter ++;
system_complete_reset_timer ++;
   if(sim_card_flag != 0){
counter_hi ++;
   }

  /* USER CODE END SysTick_IRQn 0 */
  HAL_IncTick();
#if (INCLUDE_xTaskGetSchedulerState == 1 )
  if (xTaskGetSchedulerState() != taskSCHEDULER_NOT_STARTED)
  {
#endif /* INCLUDE_xTaskGetSchedulerState */
  xPortSysTickHandler();
#if (INCLUDE_xTaskGetSchedulerState == 1 )
  }
#endif /* INCLUDE_xTaskGetSchedulerState */
  /* USER CODE BEGIN SysTick_IRQn 1 */

  /* USER CODE END SysTick_IRQn 1 */
}

/******************************************************************************/
/* STM32F0xx Peripheral Interrupt Handlers                                    */
/* Add here the Interrupt Handlers for the used peripherals.                  */
/* For the available peripheral interrupt handler names,                      */
/* please refer to the startup file (startup_stm32f0xx.s).                    */
/******************************************************************************/

/**
  * @brief This function handles DMA1 channel 2 and 3 interrupts.
  */
void DMA1_Channel2_3_IRQHandler(void)
{
  /* USER CODE BEGIN DMA1_Channel2_3_IRQn 0 */
            uint16_t pos;
    if (LL_DMA_IsActiveFlag_TC3(DMA1)) {        /* In case of transfer complete flag, process array to the end only */
        pos = 0;
    }else{
        pos = LL_DMA_GetDataLength(DMA1,  LL_DMA_CHANNEL_3);  /* Get remaining data in buffer */
    }
        pos = sizeof(dma_rx_buff) - pos;            /* Get current position in buffer */
    if (LL_DMA_IsActiveFlag_TC3(DMA1)) {        /* Transfer complete */
        LL_DMA_ClearFlag_TC3(DMA1);             /* Clear transfer complete flag */
        old_pos = 0;                            /* Reset old position for next read */
    } else if (LL_DMA_IsActiveFlag_HT3(DMA1)) { /* Half transfer complete */
        LL_DMA_ClearFlag_HT3(DMA1);             /* Clear half transfer flag */
        old_pos = pos;                          /* Remember position for next time */
    }
  /* USER CODE END DMA1_Channel2_3_IRQn 0 */
  
  /* USER CODE BEGIN DMA1_Channel2_3_IRQn 1 */

  /* USER CODE END DMA1_Channel2_3_IRQn 1 */
}

/**
  * @brief This function handles DMA1 channel 4 and 5 interrupts.
  */
void DMA1_Channel4_5_IRQHandler(void)
{
  /* USER CODE BEGIN DMA1_Channel4_5_IRQn 0 */

  /* USER CODE END DMA1_Channel4_5_IRQn 0 */
  
  /* USER CODE BEGIN DMA1_Channel4_5_IRQn 1 */

  /* USER CODE END DMA1_Channel4_5_IRQn 1 */
}

/**
  * @brief This function handles USART1 global interrupt / USART1 wake-up interrupt through EXTI line 25.
  */
void USART1_IRQHandler(void)
{
  /* USER CODE BEGIN USART1_IRQn 0 */
           uint16_t pos;
if (LL_USART_IsActiveFlag_IDLE(USART1)) {
        LL_USART_ClearFlag_IDLE(USART1);
        pos = sizeof(dma_rx_buff) - LL_DMA_GetDataLength(DMA1, LL_DMA_CHANNEL_3);
        position = pos;
        //////
             //osMessagePut(usart_rx_dma_queue_id, 0, 0);
        /////


// In case IDLE line is detected just after DMA HT/TC,
// there is no data to read because DMA HT/TC is triggered before
//Anything to process?
        if ((pos - old_pos) > 0) {

          if(pos> old_pos){
             lenght = pos-old_pos;
          }
          else{
             lenght = (399-old_pos)+pos;
          }

              //process_usart_data(&dma_rx_buff[old_pos], lenght);
        }

              old_pos = pos;
              position = pos;
              LL_DMA_DisableChannel(DMA1, LL_DMA_CHANNEL_3);
              LL_DMA_SetMemoryAddress(DMA1, LL_DMA_CHANNEL_3, (uint32_t)dma_rx_buff);
              LL_DMA_SetDataLength(DMA1, LL_DMA_CHANNEL_3, sizeof(dma_rx_buff));
              LL_DMA_SetPeriphAddress(DMA1, LL_DMA_CHANNEL_3, (uint32_t)&USART1->RDR);
              LL_DMA_EnableChannel(DMA1, LL_DMA_CHANNEL_3);
              old_pos=0;
              //osMessagePut(usart_rx_dma_queue_id, 0, 0);
       }
  /* USER CODE END USART1_IRQn 0 */
  /* USER CODE BEGIN USART1_IRQn 1 */

  /* USER CODE END USART1_IRQn 1 */
}

/**
  * @brief This function handles USART2 global interrupt.
  */
void USART2_IRQHandler(void)
{
  /* USER CODE BEGIN USART2_IRQn 0 */
                uint16_t pos_uart2;
if (LL_USART_IsActiveFlag_IDLE(USART2)) {
        LL_USART_ClearFlag_IDLE(USART2);
        pos_uart2 = sizeof(dma_rx_buff_uart2) - LL_DMA_GetDataLength(DMA1, LL_DMA_CHANNEL_5);
        position_uart2 = pos_uart2;


// In case IDLE line is detected just after DMA HT/TC,
// there is no data to read because DMA HT/TC is triggered before
//Anything to process?
        if ((pos_uart2 - old_pos_uart2) > 0) {

          if(pos_uart2> old_pos_uart2){
             lenght_uart2 = pos_uart2-old_pos_uart2;
          }
          else{
             lenght_uart2 = (399-old_pos_uart2)+pos_uart2;
          }

              //process_usart_data(&dma_rx_buff[old_pos], lenght);
        }

              old_pos_uart2 = pos_uart2;
              position_uart2 = pos_uart2;
              LL_DMA_DisableChannel(DMA1, LL_DMA_CHANNEL_5);
              LL_DMA_SetMemoryAddress(DMA1, LL_DMA_CHANNEL_5, (uint32_t)dma_rx_buff_uart2);
              LL_DMA_SetDataLength(DMA1, LL_DMA_CHANNEL_5, sizeof(dma_rx_buff_uart2));
              LL_DMA_SetPeriphAddress(DMA1, LL_DMA_CHANNEL_5, (uint32_t)&USART2->RDR);
              LL_DMA_EnableChannel(DMA1, LL_DMA_CHANNEL_5);
              old_pos=0;
       }
  /* USER CODE END USART2_IRQn 0 */
  /* USER CODE BEGIN USART2_IRQn 1 */

  /* USER CODE END USART2_IRQn 1 */
}

/* USER CODE BEGIN 1 */

/* USER CODE END 1 */
/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
