/**
  ******************************************************************************
  * @file    stm32f0xx_it.c
  * @brief   Interrupt Service Routines.
  ******************************************************************************
  */
/* Includes ------------------------------------------------------------------*/
#include "stm32f0xx_hal.h"
#include "stm32f0xx.h"
#include "stm32f0xx_it.h"

/* USER CODE BEGIN 0 */
#include "eeprom.h"
#include "math.h"
#include "stdio.h"
#include "stdlib.h"
#include "string.h"
#define DMA_RX_BUFF_SIZE            512
extern uint8_t dma_rx_buff[DMA_RX_BUFF_SIZE];
extern uint16_t old_pos;
extern void process_usart_data(const void* data, uint16_t len) ; 
extern void usart_transmit_data(const void* data, uint16_t len) ; 
extern uint8_t temp_str[3];
extern uint16_t position;
extern uint16_t lenght;
extern int flag_old_pos;
/* USER CODE END 0 */

/* External variables --------------------------------------------------------*/
extern ADC_HandleTypeDef hadc;

/******************************************************************************/
/*            Cortex-M0 Processor Interruption and Exception Handlers         */ 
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
    /* USER CODE END W1_HardFault_IRQn 0 */
  }
  /* USER CODE BEGIN HardFault_IRQn 1 */

  /* USER CODE END HardFault_IRQn 1 */
}

/**
* @brief This function handles System service call via SWI instruction.
*/
void SVC_Handler(void)
{
  /* USER CODE BEGIN SVC_IRQn 0 */

  /* USER CODE END SVC_IRQn 0 */
  /* USER CODE BEGIN SVC_IRQn 1 */

  /* USER CODE END SVC_IRQn 1 */
}

/**
* @brief This function handles Pendable request for system service.
*/
void PendSV_Handler(void)
{
  /* USER CODE BEGIN PendSV_IRQn 0 */

  /* USER CODE END PendSV_IRQn 0 */
  /* USER CODE BEGIN PendSV_IRQn 1 */

  /* USER CODE END PendSV_IRQn 1 */
}

/**
* @brief This function handles System tick timer.
*/
void SysTick_Handler(void)
{
  /* USER CODE BEGIN SysTick_IRQn 0 */

  /* USER CODE END SysTick_IRQn 0 */
  HAL_IncTick();
  HAL_SYSTICK_IRQHandler();
  /* USER CODE BEGIN SysTick_IRQn 1 */

  /* USER CODE END SysTick_IRQn 1 */
}

/******************************************************************************/
/* STM32F0xx Peripheral Interrupt Handlers                                     */
/* Add here the Interrupt Handlers for the used peripherals.             */
/* For the available peripheral interrupt handler names,                 */
/* please refer to the startup file (startup_stm32f0xx.s).                    */
/******************************************************************************/

/**
* @brief This function handles DMA1 channel 2 and 3 interrupts.
*/
void DMA1_Channel2_3_IRQHandler(void)
{
  /* USER CODE BEGIN DMA1_Channel2_3_IRQn 0 */
////////////////////////////////////////////////////////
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
//////////////////////////////////////////////////////

  /* USER CODE END DMA1_Channel2_3_IRQn 0 */
  
  /* USER CODE BEGIN DMA1_Channel2_3_IRQn 1 */

  /* USER CODE END DMA1_Channel2_3_IRQn 1 */
}

/**
* @brief This function handles ADC interrupt.
*/
void ADC1_IRQHandler(void)
{
  /* USER CODE BEGIN ADC1_IRQn 0 */

  /* USER CODE END ADC1_IRQn 0 */
  HAL_ADC_IRQHandler(&hadc);
  /* USER CODE BEGIN ADC1_IRQn 1 */

  /* USER CODE END ADC1_IRQn 1 */
}

/**
* @brief This function handles USART1 global interrupt.
*/
void USART1_IRQHandler(void)
{
/* USER CODE BEGIN USART1_IRQn 0 */

  uint16_t pos;
if (LL_USART_IsActiveFlag_IDLE(USART1)) {
        LL_USART_ClearFlag_IDLE(USART1);
        pos = sizeof(dma_rx_buff) - LL_DMA_GetDataLength(DMA1, LL_DMA_CHANNEL_3);
        position = pos;
       
        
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
         
              process_usart_data(&dma_rx_buff[old_pos], lenght);
        }

              old_pos = pos;
              position = pos;
              LL_DMA_DisableChannel(DMA1, LL_DMA_CHANNEL_3);
              LL_DMA_SetMemoryAddress(DMA1, LL_DMA_CHANNEL_3, (uint32_t)dma_rx_buff);
              LL_DMA_SetDataLength(DMA1, LL_DMA_CHANNEL_3, sizeof(dma_rx_buff));
              LL_DMA_SetPeriphAddress(DMA1, LL_DMA_CHANNEL_3, (uint32_t)&USART1->RDR);
              LL_DMA_EnableChannel(DMA1, LL_DMA_CHANNEL_3);
              old_pos=0;
       }


  /* USER CODE END USART1_IRQn 0 */
  /* USER CODE BEGIN USART1_IRQn 1 */

  /* USER CODE END USART1_IRQn 1 */
}

/* USER CODE BEGIN 1 */

/* USER CODE END 1 */
/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
