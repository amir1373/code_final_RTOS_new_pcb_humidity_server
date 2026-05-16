/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "stm32f0xx_hal.h"

/* USER CODE BEGIN Includes */
#include "eeprom.h"
#include "math.h"
#include "stdio.h"
#include "stdlib.h"
#include "string.h"
/* USER CODE END Includes */

/* Private variables ---------------------------------------------------------*/
ADC_HandleTypeDef hadc;

CRC_HandleTypeDef hcrc;

/* USER CODE BEGIN PV */
/* Private variables ---------------------------------------------------------*/
////////////////////////////////////////////////////////
#define DMA_RX_BUFF_SIZE           512    /* DMA buffer size, make it aligned to 2 bytes */
uint8_t dma_rx_buff[DMA_RX_BUFF_SIZE];
///////////////////////////////////////////////////////
#define command_ping            0xFA
#define command_add             0xFB
#define command_rst             0xFC
#define command_cal             0xFD
//////////////////////////////////////////////////////
uint8_t payload[264];
uint16_t old_pos;
uint16_t lenght;
int adc_counter=0,temp = 0;
uint32_t adc0=0;
float  nchannel12;
float  nn;
uint8_t temp_str[3];
int temp_ones;
int temp_tens;
int temp_con;
uint16_t position;
uint8_t prefix[3],suffix[3],masteradd[3],slaveadd[3],command[3],command_value1[3],command_value2[3],CRCL[3],CRCH[3],ping_add[3],ping_lenght[3],crc_check[14];
uint16_t crc16[5];
uint16_t VirtAddVarTab[NB_OF_VAR] = {0x5555,0x0010,0x0020,0x0030,0x0040,0x0050,0x0060,0x0070,0x0080,0x0090,0x0100,0x0110,0x0120};
uint16_t virginity_bit,node_add;
uint8_t prefix_check[3]="84",suffix_check[3]="85",lenght_str[3],master_add_check[3]="64";
//unsigned char   command_ping = 0xFA,command_add=0xFB,command_rst=0xFC,command_cal=0xFD;
uint8_t node_add_check[3];
int flag_old_pos;
int prefix_ok=0,suffix_ok=0,ping_ok=0,crc_ok=0,command_ok=0,master_ok=0,lenght_ok=0,check_ok=0;
int error_code = 0 , prefix_error =10 , suffix_error = 20 ,crc_error=30,master_error = 40,lenght_error = 50 , command_error = 60,sensor_error1 = 70,sensor_error2 = 71,sensor_error3 = 72,sensor_error4 = 73,address_error = 80,no_error = 90; 
uint16_t crc_cal;
uint8_t crcl_check,crch_check;
int error_bit=0;
unsigned char crcl_hex,crch_hex,command_hex,command_value1_hex,command_value2_hex;
uint32_t size_crc_check;
////////////////////////////////////////address variables//////////////////////////
uint8_t address_payload[3];



///////////////////////////////////////////////////////////////////////////////////
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_DMA_Init(void);
static void MX_USART1_UART_Init(void);
static void MX_ADC_Init(void);
static void MX_CRC_Init(void);
static void MX_NVIC_Init(void);

/* USER CODE BEGIN PFP */
/* Private function prototypes -----------------------------------------------*/
///////////////////////////////////////////////////////////////////////////////////
void process_usart_data(const void* data, uint16_t len) ;  
///////////////////////////////////////////////////////////////////////////////////




void HAL_SYSTICK_Callback(void){
adc_counter ++;
}
///////////////////////////////////////////////////////////////////////////////////



///////////////////////////////////////////////////////////////////////////////////
char int2char(int i){//integer to char
  char b;
  switch(i){
   case 0:
    b = 48;
    break;
  case 1:
    b=49;
    break;
  case 2:
    b=50;
    break;
  case 3:
    b=51;
    break;
    
  case 4:
    b=52;
    break;
  case 5:
    b=53;
    break;
  case 6:
    b=54;
    break;
  case 7:
    b=55;
    break;
  case 8 :
    b=56;
    break;
  case 9:
    b=57;
    break;
   }
  return b;
  
  
  
}
///////////////////////////////////////////////////////////////




//////////////////////////////////////////////////////////////
void usart_transmit_data(const void* data, uint16_t len);
/////////////////////////////////////////////////////////////



////////////////////////////////////////////////////////////
void int2hexstr(int number,uint8_t *buf){//int to hex string conversion *note that you have to null terminate the string yourself outside the function
  int i;
for (i = 0; i < 8; i++) {
    buf[7 - i] = number% 16;
    number /= 16;

    if (number == 0){
        break;
    }
}

if (i == 8){
    i--;
}
int j;
for (j = 0; j <= i; j++){
    buf[j] = buf[(8-1) - i + j];
}
for (j = i + 1; j < 8; j++){
    buf[j] = 0;
}
for (j = 0; j < 8; j++)
    if (buf[j] < 10)
        buf[j] += '0';
    else
        buf[j] += 'a' - 10;
  
    


}
/////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////
void Device_Init(void){//to init the device
 EE_ReadVariable(VirtAddVarTab[0], &virginity_bit);//reading fisrt boot
 
 if(virginity_bit!=1){//first boot or reset
   EE_WriteVariable(VirtAddVarTab[0],1 );//virginity bit
   EE_WriteVariable(VirtAddVarTab[1],20 );//defult address
   
 }else{
 EE_ReadVariable(VirtAddVarTab[0], &virginity_bit);//reading fisrt boot
 EE_ReadVariable(VirtAddVarTab[1], &node_add);//reading add
 }

  EE_ReadVariable(VirtAddVarTab[0], &virginity_bit);//reading fisrt boot
  EE_ReadVariable(VirtAddVarTab[1], &node_add);//reading fisrt boot
int2hexstr((int)node_add,address_payload);
address_payload[2] = '\0';//null termination
 
}
/////////////////////////////////////////////////////////////


////////////////////////////////////////////////////////////
uint8_t parse_char(char c){//array to hex function
    if ('0' <= c && c <= '9') return c - '0';
    if ('a' <= c && c <= 'f') return 10 + c - 'a';
    if ('A' <= c && c <= 'F') return 10 + c - 'A';

    abort();
}
///////////////////////////////////////////////////////////


//////////////////////////////////////////////////////////
unsigned char* hexstr_to_char(const char* hexstr){
    size_t len = strlen(hexstr);
    if(len % 2 != 0)
        return NULL;
    size_t final_len = len / 2;
    unsigned char* chrs = (unsigned char*)malloc((final_len+1) * sizeof(*chrs));
    for (size_t i=0, j=0; j<final_len; i+=2, j++)
        chrs[j] = (hexstr[i] % 32 + 9) % 25 * 16 + (hexstr[i+1] % 32 + 9) % 25;
    chrs[final_len] = '\0';
    return chrs;
}
//////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////
void BinToHex (const unsigned char * buff, int length, char * output, int outLength){
    char binHex[] = "0123456789ABCDEF";

    if (!output || outLength < 4) return;
    *output = '\0';

    if (!buff || length <= 0 || outLength <= 2 * length)
    {
        memcpy(output, "ERR", 4);
        return;
    }

    for (; length > 0; --length, outLength -= 2)
    {
        unsigned char byte = *buff++;

        *output++ = binHex[(byte >> 4) & 0x0F];
        *output++ = binHex[byte & 0x0F];
    }
    if (outLength-- <= 0) return;
    *output++ = '\0';
}

//////////////////////////////////////////////////////
void send_data(int error_code_local ,unsigned char command_hex_local,unsigned char command_value1_hex_local,unsigned char command_value2_hex_local){
  EE_ReadVariable(VirtAddVarTab[1], &node_add);//reading add
  if(error_code !=90){
    error_bit= 1 ;
  }else{
    error_bit=0;
 
  
  }
     
    if(command_hex == command_ping){
      check_ok = 1 ;
      
      
    }else if(command_hex == command_add){
      check_ok = 2;
    }else if(command_hex == command_rst){
      
      check_ok = 3;
    }else if(command_hex == command_cal){
      
      check_ok = 4;
    }else{
      
      check_ok = 0;
    
    }
  

  
  ///////////////making the payload///////////////////
  memcpy(payload,prefix_check,sizeof (prefix_check));
  memcpy(payload+2,address_payload,sizeof (address_payload)); 
  memcpy(payload+4,masteradd,sizeof (masteradd));  
  
  
  
  
  
  
}



/////////////////////////////////////////////////////////////////////////////////////
/* USER CODE END PFP */

/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  *
  * @retval None
  */
int main(void)
{
  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration----------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_DMA_Init();
  MX_USART1_UART_Init();
  MX_ADC_Init();
  MX_CRC_Init();

  /* Initialize interrupts */
  MX_NVIC_Init();
  /* USER CODE BEGIN 2 */
  HAL_FLASH_Unlock();
  EE_Init();
  Device_Init();
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    if (adc_counter > 1000 && adc_counter <1050){
      adc_counter = 0;
     HAL_ADC_Start(&hadc);
      if (HAL_ADC_PollForConversion(&hadc, HAL_MAX_DELAY) == HAL_OK)
{
        adc0 = HAL_ADC_GetValue(&hadc);
} 
HAL_ADC_Stop(&hadc);
nchannel12=adc0;
    if ( nchannel12> 784){
      nchannel12= 784;
    }
    if (nchannel12>300){
    nchannel12=nchannel12*10;
    nn=nchannel12/106;
    nchannel12=73-nn;
    temp = (int)nchannel12;
    }
    else if (nchannel12<49){
    nchannel12=49;
    nchannel12=nchannel12+170;
    nchannel12=21700/nchannel12;
        temp =(int) nchannel12;
    }
    temp_con = (temp / 10)*10 ; 
    temp_str[1]=int2char(temp-temp_con);
    temp_str[0]=int2char(temp_con/10);
      
    }
  /* USER CODE END WHILE */

  /* USER CODE BEGIN 3 */

  }
  /* USER CODE END 3 */

}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{

  RCC_OscInitTypeDef RCC_OscInitStruct;
  RCC_ClkInitTypeDef RCC_ClkInitStruct;
  RCC_PeriphCLKInitTypeDef PeriphClkInit;

    /**Initializes the CPU, AHB and APB busses clocks 
    */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI14|RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.HSI14State = RCC_HSI14_ON;
  RCC_OscInitStruct.HSI14CalibrationValue = 16;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL3;
  RCC_OscInitStruct.PLL.PREDIV = RCC_PREDIV_DIV1;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    _Error_Handler(__FILE__, __LINE__);
  }

    /**Initializes the CPU, AHB and APB busses clocks 
    */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_1) != HAL_OK)
  {
    _Error_Handler(__FILE__, __LINE__);
  }

  PeriphClkInit.PeriphClockSelection = RCC_PERIPHCLK_USART1;
  PeriphClkInit.Usart1ClockSelection = RCC_USART1CLKSOURCE_PCLK1;
  if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInit) != HAL_OK)
  {
    _Error_Handler(__FILE__, __LINE__);
  }

    /**Enables the Clock Security System 
    */
  HAL_RCC_EnableCSS();

    /**Configure the Systick interrupt time 
    */
  HAL_SYSTICK_Config(HAL_RCC_GetHCLKFreq()/1000);

    /**Configure the Systick 
    */
  HAL_SYSTICK_CLKSourceConfig(SYSTICK_CLKSOURCE_HCLK);

  /* SysTick_IRQn interrupt configuration */
  HAL_NVIC_SetPriority(SysTick_IRQn, 0, 0);
}

/**
  * @brief NVIC Configuration.
  * @retval None
  */
static void MX_NVIC_Init(void)
{
  /* ADC1_IRQn interrupt configuration */
  HAL_NVIC_SetPriority(ADC1_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(ADC1_IRQn);
  /* DMA1_Channel2_3_IRQn interrupt configuration */
  NVIC_SetPriority(DMA1_Channel2_3_IRQn, 0);
  NVIC_EnableIRQ(DMA1_Channel2_3_IRQn);
  /* USART1_IRQn interrupt configuration */
  NVIC_SetPriority(USART1_IRQn, 0);
  NVIC_EnableIRQ(USART1_IRQn);
}

/* ADC init function */
static void MX_ADC_Init(void)
{

  ADC_ChannelConfTypeDef sConfig;

    /**Configure the global features of the ADC (Clock, Resolution, Data Alignment and number of conversion) 
    */
  hadc.Instance = ADC1;
  hadc.Init.ClockPrescaler = ADC_CLOCK_ASYNC_DIV1;
  hadc.Init.Resolution = ADC_RESOLUTION_10B;
  hadc.Init.DataAlign = ADC_DATAALIGN_RIGHT;
  hadc.Init.ScanConvMode = ADC_SCAN_DIRECTION_FORWARD;
  hadc.Init.EOCSelection = ADC_EOC_SINGLE_CONV;
  hadc.Init.LowPowerAutoWait = DISABLE;
  hadc.Init.LowPowerAutoPowerOff = DISABLE;
  hadc.Init.ContinuousConvMode = ENABLE;
  hadc.Init.DiscontinuousConvMode = DISABLE;
  hadc.Init.ExternalTrigConv = ADC_SOFTWARE_START;
  hadc.Init.ExternalTrigConvEdge = ADC_EXTERNALTRIGCONVEDGE_NONE;
  hadc.Init.DMAContinuousRequests = ENABLE;
  hadc.Init.Overrun = ADC_OVR_DATA_OVERWRITTEN;
  if (HAL_ADC_Init(&hadc) != HAL_OK)
  {
    _Error_Handler(__FILE__, __LINE__);
  }

    /**Configure for the selected ADC regular channel to be converted. 
    */
  sConfig.Channel = ADC_CHANNEL_9;
  sConfig.Rank = ADC_RANK_CHANNEL_NUMBER;
  sConfig.SamplingTime = ADC_SAMPLETIME_7CYCLES_5;
  if (HAL_ADC_ConfigChannel(&hadc, &sConfig) != HAL_OK)
  {
    _Error_Handler(__FILE__, __LINE__);
  }

}

/* CRC init function */
static void MX_CRC_Init(void)
{

  hcrc.Instance = CRC;
  hcrc.Init.DefaultPolynomialUse = DEFAULT_POLYNOMIAL_ENABLE;
  hcrc.Init.DefaultInitValueUse = DEFAULT_INIT_VALUE_ENABLE;
  hcrc.Init.InputDataInversionMode = CRC_INPUTDATA_INVERSION_NONE;
  hcrc.Init.OutputDataInversionMode = CRC_OUTPUTDATA_INVERSION_DISABLE;
  hcrc.InputDataFormat = CRC_INPUTDATA_FORMAT_HALFWORDS;
  if (HAL_CRC_Init(&hcrc) != HAL_OK)
  {
    _Error_Handler(__FILE__, __LINE__);
  }

  if (HAL_CRCEx_Init(&hcrc) != HAL_OK)
  {
    _Error_Handler(__FILE__, __LINE__);
  }

}

/* USART1 init function */
static void MX_USART1_UART_Init(void)
{

  LL_USART_InitTypeDef USART_InitStruct;

  LL_GPIO_InitTypeDef GPIO_InitStruct;

  /* Peripheral clock enable */
  LL_APB1_GRP2_EnableClock(LL_APB1_GRP2_PERIPH_USART1);
  
  /**USART1 GPIO Configuration  
  PA2   ------> USART1_TX
  PA10   ------> USART1_RX 
  */
  GPIO_InitStruct.Pin = LL_GPIO_PIN_2;
  GPIO_InitStruct.Mode = LL_GPIO_MODE_ALTERNATE;
  GPIO_InitStruct.Speed = LL_GPIO_SPEED_FREQ_HIGH;
  GPIO_InitStruct.OutputType = LL_GPIO_OUTPUT_PUSHPULL;
  GPIO_InitStruct.Pull = LL_GPIO_PULL_NO;
  GPIO_InitStruct.Alternate = LL_GPIO_AF_1;
  LL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  GPIO_InitStruct.Pin = LL_GPIO_PIN_10;
  GPIO_InitStruct.Mode = LL_GPIO_MODE_ALTERNATE;
  GPIO_InitStruct.Speed = LL_GPIO_SPEED_FREQ_HIGH;
  GPIO_InitStruct.OutputType = LL_GPIO_OUTPUT_PUSHPULL;
  GPIO_InitStruct.Pull = LL_GPIO_PULL_NO;
  GPIO_InitStruct.Alternate = LL_GPIO_AF_1;
  LL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /* USART1 DMA Init */
    LL_DMA_SetDataTransferDirection(DMA1, LL_DMA_CHANNEL_3, LL_DMA_DIRECTION_PERIPH_TO_MEMORY);
    LL_DMA_SetChannelPriorityLevel(DMA1, LL_DMA_CHANNEL_3, LL_DMA_PRIORITY_LOW);
    LL_DMA_SetMode(DMA1, LL_DMA_CHANNEL_3, LL_DMA_MODE_CIRCULAR);
    LL_DMA_SetPeriphIncMode(DMA1, LL_DMA_CHANNEL_3, LL_DMA_PERIPH_NOINCREMENT);
    LL_DMA_SetMemoryIncMode(DMA1, LL_DMA_CHANNEL_3, LL_DMA_MEMORY_INCREMENT);
    LL_DMA_SetPeriphSize(DMA1, LL_DMA_CHANNEL_3, LL_DMA_PDATAALIGN_BYTE);
    LL_DMA_SetMemorySize(DMA1, LL_DMA_CHANNEL_3, LL_DMA_MDATAALIGN_BYTE);
    LL_DMA_SetMemoryAddress(DMA1, LL_DMA_CHANNEL_3, (uint32_t)dma_rx_buff);
    LL_DMA_SetDataLength(DMA1, LL_DMA_CHANNEL_3, sizeof(dma_rx_buff));
    LL_DMA_SetPeriphAddress(DMA1, LL_DMA_CHANNEL_3, (uint32_t)&USART1->RDR);
  //////////////////////////////////////////////////////////////////
    USART_InitStruct.BaudRate = 115200;
    USART_InitStruct.DataWidth = LL_USART_DATAWIDTH_8B;
    USART_InitStruct.StopBits = LL_USART_STOPBITS_1;
    USART_InitStruct.Parity = LL_USART_PARITY_NONE;
    USART_InitStruct.TransferDirection = LL_USART_DIRECTION_TX_RX;
    USART_InitStruct.HardwareFlowControl = LL_USART_HWCONTROL_NONE;
    USART_InitStruct.OverSampling = LL_USART_OVERSAMPLING_16;
    LL_USART_Init(USART1, &USART_InitStruct);
    LL_USART_DisableOverrunDetect(USART1);
    LL_USART_EnableIT_IDLE(USART1);
    LL_USART_ConfigAsyncMode(USART1);
    LL_USART_Enable(USART1);
    LL_USART_EnableDMAReq_RX(USART1);
    LL_DMA_EnableChannel(DMA1, LL_DMA_CHANNEL_3);
    //LL_DMA_EnableIT_TC(DMA1, LL_DMA_CHANNEL_3);
    //LL_DMA_EnableIT_HT(DMA1, LL_DMA_CHANNEL_3);
}

/** 
  * Enable DMA controller clock
  */
static void MX_DMA_Init(void) 
{
  /* Init with LL driver */
  /* DMA controller clock enable */
  LL_AHB1_GRP1_EnableClock(LL_AHB1_GRP1_PERIPH_DMA1);

}

/** Configure pins as 
        * Analog 
        * Input 
        * Output
        * EVENT_OUT
        * EXTI
*/
static void MX_GPIO_Init(void)
{

  GPIO_InitTypeDef GPIO_InitStruct;

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOF_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(DIR_GPIO_Port, DIR_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin : DIR_Pin */
  GPIO_InitStruct.Pin = DIR_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(DIR_GPIO_Port, &GPIO_InitStruct);

}

/* USER CODE BEGIN 4 */


///////////////////////////////////////////////////////////
void process_usart_data(const void* data, uint16_t len) {
    const uint8_t* in_data = data; //input data
    strncpy(prefix, (char const *)in_data,2);
        if (strcmp(prefix,prefix_check)==0 ){ //extracting prefix and cheking it to the source
  prefix_ok=1;
  error_code = no_error;
  strncpy(suffix, (char const *)in_data+(len-2),2);//extracting suffix and cheking it to the sourc
        }else{ // if comparison is not the same return error 1
          
         prefix_ok=0; 
          error_code = prefix_error;
        }
        
        
        
        
        
    if(prefix_ok == 1 && strcmp(suffix,suffix_check)==0){ // checking suffix to the source
    
    strncpy(ping_add, (char const *)in_data+4, 2);  // extracting ping address
    suffix_ok=1;
     error_code = no_error;
    }else{// if comparison is not the same return error 2
      suffix_ok=0;
       error_code = suffix_error;
    }
    
    
    
    
    
    if(suffix_ok == 1 && strcmp(ping_add,address_payload)==0){//comparing  ping add
    
    strncpy(masteradd, (char const *)in_data+2, 2);
    ping_ok=1;
      error_code = no_error;
    // if this sensor is pinged then extract the rest of the data
    strncpy(ping_lenght, (char const *)in_data+6, 2);
    strncpy(command, (char const *)in_data+8, 2);
    strncpy(command_value1, (char const *)in_data+10, 2);
    strncpy(command_value2, (char const *)in_data+12, 2);
    strncpy(CRCL, (char const *)in_data+14, 2);
    strncpy(CRCH, (char const *)in_data+16, 2);
    //creating an array to produce checksum
    
    memcpy(crc_check,prefix,sizeof (prefix));
    memcpy(crc_check+2,masteradd,sizeof (masteradd));
    memcpy(crc_check+4,ping_add,sizeof (ping_add));
    memcpy(crc_check+6,ping_lenght,sizeof (ping_lenght));
    memcpy(crc_check+8,command,sizeof (command));
    memcpy(crc_check+10,command_value1,sizeof (command_value1));
    memcpy(crc_check+12,command_value2,sizeof (command_value2));
    size_crc_check = sizeof(crc_check);
crc_cal=HAL_CRC_Calculate(&hcrc,(uint32_t*)crc_check, size_crc_check);
//crc_cal=HAL_CRC_Calculate(&hcrc,*crc_check, size_crc_check);
crcl_check = (uint8_t)((crc_cal & 0xFF00) >> 8);
crch_check =(uint8_t)(crc_cal & 0x00FF);
crcl_hex  = parse_char(CRCL[0]) * 0x10 + parse_char(CRCL[1]);
crch_hex  = parse_char(CRCH[0]) * 0x10 + parse_char(CRCH[1]);
command_hex  = parse_char(command[0]) * 0x10 + parse_char(command[1]);
command_value1_hex  = parse_char(command_value1[0]) * 0x10 + parse_char(command_value1[1]);
command_value2_hex  = parse_char(command_value2[0]) * 0x10 + parse_char(command_value2[1]);
if(crcl_hex == crcl_check && crch_hex == crch_check){
  crc_ok = 1;
  error_code = no_error;
  send_data(error_code ,command_hex,command_value1_hex,command_value2_hex );//responding to master
}
else{
   crc_ok= 0;
   error_code = crc_error;
     send_data(error_code ,command_hex,command_value1_hex,command_value2_hex );//responding to master
}



    }else{// if comparison is not the same return error 3
     ping_ok=0; 
     error_code = address_error;
    }






}
//////////////////////////////////////////////////////////



/////////////////////////////////////////////////////////
void usart_transmit_data(const void* data, uint16_t len) {
    const uint8_t* b = data;
    while (len--) {
        LL_USART_TransmitData8(USART1, *b++);
        while (!LL_USART_IsActiveFlag_TXE(USART1));
    }
}
////////////////////////////////////////////////////////



/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @param  file: The file name as string.
  * @param  line: The line in file as a number.
  * @retval None
  */
void _Error_Handler(char *file, int line)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  while(1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t* file, uint32_t line)
{ 
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     tex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */

/**
  * @}
  */

/**
  * @}
  */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
