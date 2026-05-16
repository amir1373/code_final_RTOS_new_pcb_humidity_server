/* USER CODE BEGIN Header */
/**
******************************************************************************
* @file           : main.c
* @brief          : Main program body
******************************************************************************
******************************************************************************
*/
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "cmsis_os.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <float.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "eeprom.h"
///////////////////
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */


//ADC vars
#define VREFINT_CAL_ADDR ((uint16_t*) ((uint32_t)0x1FFFF7BA))
//const uint16_t *p_vref = (uint16_t *)0x1FFFF7BA; // 2 Byte at this address is VRefInt @3.3V/30?C
//uint32_t VREFINT_CAL_1 , VREF_3V3 = 330000;
//VREFINT_CAL_1  =  *p_vref; // read the value at pointer address
uint32_t VDD ;
uint32_t VDD_Ref_ADC  = 0;
double voltage_refrence = 0;
//uint32_t test_memory = 0;


//ADC vars end
//number of periferials in use for the device
//
uint8_t balance[7];
uint16_t error_handler_bit= 0  ;

//
int update_flag_report = 0 ;
int update_flag_setting_in = 0;
int update_flag_setting_out = 0;
int update_time1 = 40000;
int update_time1_1 = 45000;
int update_time2 = 40000;
int update_time3 = 40000;
int gsm_interval_report_int;
int gsm_interval_hi_int;
int gsm_interval_setting_int = 50000;
int network_timeout_counter = 0;
int timeout_GSM = 360000;
#define DMA_RX_BUFF_SIZE           400  /* DMA buffer size, make it aligned to 2 bytes */
uint8_t dma_rx_buff[DMA_RX_BUFF_SIZE];
#define DMA_RX_BUFF_SIZE_UART2           180   /* DMA buffer size, make it aligned to 2 bytes */
uint8_t dma_rx_buff_uart2[DMA_RX_BUFF_SIZE_UART2];
uint16_t old_pos;
uint16_t lenght;
uint16_t position;
uint16_t old_pos_uart2;
uint16_t lenght_uart2;
uint16_t position_uart2;
int funds=0;
int sign_determine_point = 99 ;
////////////////
uint8_t sms_open_com[26];
//
int sensor_counter = 0;
////
int sim_card_flag = 0;
uint16_t gsm_interval_report;
uint16_t gsm_interval_hi;
int GSM_data_counter = 0;
int signal_quality;
uint8_t gsm_response_signal1[3];
int number_change_timer = 0  ;
int sms_step = 1;
int sms_flag =0;
int sms_time_counter=0;
int warning_counter1=0,warning_counter2=0,warning_counter3=0,warning_counter4=0,
warning_counter5=0,warning_counter6=0;
int warning_flag1=0,warning_flag2=0,warning_flag3=0,
warning_flag4=0,warning_flag5=0,warning_flag6=0,warning_flag11=0,warning_flag12=0;
int warning_response_time = 180000;
int menu_time_counter = 0;
int second_flag = 0;
int second_counter = 0;
int counter = 0;
int counter_download=0;
int counter_response=0;
int counter_response1=0;
int counter_response2=0;
int counter_register = 0;
int adc_counter = 0;
int counter_setting_update = 0;
int send_setting_flag = 0;
int counter_signal_quality = 0;
int counter_funds = 0;
int counter_GPS = 0;
int counter_hi = 0;
////////id & vc
int id_int =0;
int validation_code_int = 0;
// Deployment-specific IDs should be provisioned privately for field use.


////////
uint8_t data_array[186];

uint8_t setting_array[323];
int setting_update_web_flag = 0;

//////////system complete reset variables
uint32_t system_complete_reset_time = 43200000;
uint32_t system_complete_reset_timer = 0;
int init_problem_counter = 0;

/////////

///test variables
int hi_time_flag=0 , report_time_flag=0 , setting_time_flag=0 ,hi_time_inc = 1,report_time_inc = 1;
///

uint8_t ok[3]="OK";
uint8_t hash[2]="#";
uint32_t adc0=0,adc1=0,adc2=0,adc3=0;
/////testing
//RTC_TimeTypeDef time_struct = {0};
int second,hour,minute;
uint8_t second_a[3],hour_a[3],minute_a[3];
int set_hour,set_minute;
////
int menu_terminate_time = 6000;
int gsm_init_result=0;
int gsm_init_result1=0;
int A=1,t=2,up_dash=3,down_dash=4 , F = 5, E = 6 , e = 7 , d = 8 , o = 9 , n= 10 , H = 11  , h = 12 ,  p = 13 , k = 14,C=15,L=17,r=18,s=19;
/////////////////////////////////////////
uint16_t VirtAddVarTab[NB_OF_VAR] = {0x10,0x20,0x30,0x40,0x50,0x60,0x70,0x80,0x90,0xA0,0xB0,0xC0,0xD0,0xE,0xF0,
0x100,0x110,0x120,0x130,0x140,0x150,0x160,0x170,0x180,0x190,0x1A0,0x1B0,0x1C0,
0x1D0,0x1E0,0x1F0,0x200,0x210,0x220,0x230,0x240,0x250,0x260,0x270,0x280,0x290,0x2A0,0x2B0,
0x2C0,0x2D0,0x2E0,0x2F0,0x300,0x310,0x320,0x330,0x340,0x350,0x360,0x370,0x380,0x390,0x3A0,0x3B0,0x3C0,0x3D0,0x3E0,0x3F0,0x400
};
///////////////////////////////////////
uint16_t virginity_bit;
//uint16_t s1m,s1u,s1d,s2m,s2u,s2d,s3m,s3u,s3d,s4m,s4u,s4d,s5m,s5u,s5d,s6m,s6u,s6d,s7m,s7u,s7d,s8m,s8u,s8d,s9m,s9u,s9d,s10m,s10u,s10d;
uint16_t s1m,s1u,s1d,s2m,s2u,s2d,s3m,s3u,s3d,s4m,s4u,s4d,s5m,s5u,s5d;
//uint8_t s1u_bin[33],s1d_bin[33],s2u_bin[33],s2d_bin[33],s3u_bin[33],s3d_bin[33],s4u_bin[33],s4d_bin[33],s5u_bin[33],s5d_bin[33];
//for menu reasons
//int s1m_int,s1u_int,s1d_int,s2m_int,s2u_int,s2d_int,s3m_int,s3u_int,s3d_int,s4m_int,s4u_int,s4d_int,s5m_int,s5u_int,s5d_int,s6m_int,s6u_int,s6d_int,s7m_int,s7u_int,s7d_int,s8m_int,s8u_int,s8d_int,s9m_int,s9u_int,s9d_int,s10m_int,s10u_int,s10d_int;
int s1m_int,s1u_int,s1d_int,s2m_int,s2u_int,s2d_int,s3m_int,s3u_int,s3d_int,s4m_int,s4u_int,s4d_int,s5m_int,s5u_int,s5d_int;

//
uint16_t data_op_mode,sensor_index;
int data_op_mode_int;
uint16_t number_of_sensors,network_provider;
uint16_t phone1_1,phone1_2,phone1_3,phone2_1,phone2_2,phone2_3,phone3_1,phone3_2,phone3_3;
int phone1_1_int,phone1_2_int,phone1_3_int,phone2_1_int,phone2_2_int,phone2_3_int,phone3_1_int,phone3_2_int,phone3_3_int;
uint16_t i1m,i2m,i3m,i4m;
uint16_t temp_cal;
int output_flag1=0,output_flag2=0,output_flag3=0,output_flag4=0,output_flag5=0,output_flag6=0,output_flag7=0,output_flag8=0,output_flag9=0,output_flag10=0,output_flag11=0,output_flag12=0,output_flag13=0,output_flag14=0,output_flag15=0,output_flag16=0;
int menu_counter = 0, tab_counter = 0;
int en_r=0, en_l=0, en_u=0,en_d=0,en_s=0;
int temp_cal_true=0;
int input_flag1=0,input_flag2=0,input_flag3=0,input_flag4=0,input_flag5=0,input_flag6=0,input_flag7=0,input_flag8=0
,input_flag9=0,input_flag10=0,input_flag11=0,input_flag12=0,input_flag13=0,input_flag14=0,input_flag15=0,input_flag16=0;
int input_flag1_F=0,input_flag2_F=0,input_flag3_F=0,input_flag4_F=0,input_flag5_F=0,input_flag6_F=0,input_flag7_F=0,input_flag8_F=0;
/////////////////////////////////////////
//int sensor1=0,sensor2=0,sensor3=0,sensor4=0,sensor5=0,sensor6=0,sensor7=0,sensor8=0,sensor9=0,sensor10=0,sensor11=0,sensor12=0;
int sensor1=0,sensor2=0,sensor3=0,sensor4=0,sensor5=0,sensor6=0;
int sms_result  = 0;
int test_segment=0;
//int sensor_state1 = 0 ,sensor_state2 = 0 ,sensor_state3 = 0 ,sensor_state4 = 0 ,sensor_state5 = 0 ,sensor_state6 = 0 ,sensor_state7 = 0 ,sensor_state8 = 0 ,sensor_state9 = 0 ,sensor_state10 = 0 ,sensor_state11 = 0 ,sensor_state12 = 0 ;
int sensor_state1 = 0 ,sensor_state2 = 0 ,sensor_state3 = 0 ,sensor_state4 = 0 ,sensor_state5 = 0 ,sensor_state6 = 0 ;


struct out_Data
{
  uint8_t id[7];
  uint8_t vc[7];
  uint8_t is[17];
  uint8_t os[17];
  uint8_t s1d[9];
  uint8_t s2d[9];
  uint8_t s3d[9];
  uint8_t s4d[9];
  uint8_t s5d[9];
  uint8_t s6d[9];
  //uint8_t s7d[9];
  //uint8_t s8d[9];
  //uint8_t s9d[9];
  //uint8_t s10d[9];
  //uint8_t s11d[9];
  //uint8_t s12d[9];
  uint8_t w[17];
  
}GSM_DATA;


/* Buffer used for displaying Time */
uint8_t aShowTime[18] = {0};
/* Buffer used for displaying Time */


/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
ADC_HandleTypeDef hadc;

RTC_HandleTypeDef hrtc;

osThreadId Task1Handle;
osThreadId Task2Handle;
osThreadId Task3Handle;
osMutexId Mutex_Data1Handle;
osMutexId Mutex_Data2Handle;
/* USER CODE BEGIN PV */
//osMessageQId usart_rx_dma_queue_id;

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_DMA_Init(void);
static void MX_USART1_UART_Init(void);
static void MX_USART2_UART_Init(void);
static void MX_RTC_Init(void);
static void MX_ADC_Init(int a);
void UiTask(void const * argument);
void GSMTask(void const * argument);
void SensorTask(void const * argument);

/* USER CODE BEGIN PFP */
int GSM_Init(int os);
int Sim800_Power(int os);
int Sim800_Reset(int os);
int Sim800_Reset1(int os) ;
/////////////////////////////making the functions separate so you can work out the time delay
int seven_segment(int a);
int letter_segment(int letter1,int letter2,int letter3,int letter4);
void Device_Init(void);
//
/*
int Open_Warning_SMS(int number_id);
int send_warning_sms(void);
*/
//
///////////////////////////////////////////
//setting time and date funtion
void RTC_SET_TIME_DATE(int hour,int minute){
  RTC_TimeTypeDef sTime = {0};
  //RTC_DateTypeDef sDate = {0};
  sTime.Hours = hour;
  sTime.Minutes = minute;
  sTime.Seconds = 0x0;
  sTime.DayLightSaving = RTC_DAYLIGHTSAVING_NONE;
  sTime.StoreOperation = RTC_STOREOPERATION_RESET;
  if (HAL_RTC_SetTime(&hrtc, &sTime, RTC_FORMAT_BIN) != HAL_OK)
  {
    Error_Handler();
  }
  //sDate.WeekDay = RTC_WEEKDAY_TUESDAY;
  //sDate.Month = RTC_MONTH_JANUARY;
  //sDate.Date = 0x8;
  //sDate.Year = 0x19;
  
  //if (HAL_RTC_SetDate(&hrtc, &sDate, RTC_FORMAT_BCD) != HAL_OK)
  //{
  //   Error_Handler();
  //}
  
  
  
  
}
//setting time and date funtion end
//////////////////////////////////////////
//////////////////////////////////////////
//array to integer function
int myAtoi(char *str){
  int res = 0; // Initialize result
  
  // Iterate through all characters of input string and
  // update result
  for (int i = 0; str[i] != '\0'; ++i)
    res = res*10 + str[i] - '0';
  
  // return result.
  return res;
}
//array to integer function end
/////////////////
/////////////////////////////////////  sending usart data LL usart 2 function
void usart_transmit_data(const void* data, uint16_t len) {
  const uint8_t* b = data;
  while (len--) {
    LL_USART_TransmitData8(USART1, *b++);
    while (!LL_USART_IsActiveFlag_TXE(USART1));
  }
}
/////////////////////////////////////  sending usart data LL usart 2 function end
/////////////////////////////////////  sending usart data LL usart 2 function
void usart_transmit_data1(const void* data, uint16_t len) {
  const uint8_t* b = data;
  while (len--) {
    LL_USART_TransmitData8(USART2, *b++);
    while (!LL_USART_IsActiveFlag_TXE(USART2));
  }
}
/////////////////////////////////////  sending usart data LL usart 2 function
/////////////////////////////////////  getting time function
static void RTC_TimeShow(uint8_t* showtime){
  RTC_DateTypeDef sdatestructureget;
  RTC_TimeTypeDef stimestructureget;
  
  /* Get the RTC current Time */
  HAL_RTC_GetTime(&hrtc, &stimestructureget, RTC_FORMAT_BIN);
  /* Get the RTC current Date */
  HAL_RTC_GetDate(&hrtc, &sdatestructureget, RTC_FORMAT_BIN);
  /* Display time Format : hh:mm:ss */
  sprintf((char*)showtime,"%02d:%02d:%02d,%02d,%02d,%02d",stimestructureget.Hours,
          stimestructureget.Minutes, stimestructureget.Seconds,
          sdatestructureget.Year,sdatestructureget.Month,sdatestructureget.Date);
}
/////////////////////////////////////  getting time function end
////////////////////////////////////  showing time with a dot function
void time_show(int hour,int minute,int second,int point_flag){
  uint16_t  PortA_Data[16] = {0x7,  0x0 ,  0x07, 0x06, 0x0, 0x06, 0x07, 0x02, 0x07,  0x06};
  uint16_t  PortB_Data[16] = {0x403,0x401,0x404,0x405,0x407,0x7,   0x7, 0x401,0x407,0x407,0x4};
  int hour_tens,hour_ones,minute_ones,minute_tens;
  if (hour > 9 ){
    hour_tens = hour / 10 ;
    hour_ones = hour-(hour_tens*10) ;
    HAL_GPIO_WritePin(GPIOA,SEL1_Pin,GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOB,PortB_Data[hour_tens], GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOA,PortA_Data[hour_tens]<<4, GPIO_PIN_SET);
    //HAL_Delay(1);
    osDelay(1);
    HAL_GPIO_WritePin(GPIOA,SEL1_Pin,GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOB,PortB_Data[hour_tens], GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOA,PortA_Data[hour_tens]<<4, GPIO_PIN_RESET);
    //HAL_Delay(1);
    osDelay(1);
    HAL_GPIO_WritePin(GPIOC,SEL2_Pin,GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOB,PortB_Data[hour_ones], GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOA,PortA_Data[hour_ones]<<4, GPIO_PIN_SET);
    if(point_flag == 1){
      HAL_GPIO_WritePin(GPIOC, DP_Pin, GPIO_PIN_SET);
    }
    //HAL_Delay(1);
    osDelay(1);
    HAL_GPIO_WritePin(GPIOC,SEL2_Pin,GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOB,PortB_Data[hour_ones], GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOA,PortA_Data[hour_ones]<<4, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOC, DP_Pin, GPIO_PIN_RESET);
    //HAL_Delay(1);
    osDelay(1);
    
    
  }else{
    // hour_tens = hour / 10 ;
    //hour_ones = hour-(hour_tens*10)
    HAL_GPIO_WritePin(GPIOA,SEL1_Pin,GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOB,PortB_Data[0], GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOA,PortA_Data[0]<<4, GPIO_PIN_SET);
    //HAL_Delay(1);
    osDelay(1);
    HAL_GPIO_WritePin(GPIOA,SEL1_Pin,GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOB,PortB_Data[0], GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOA,PortA_Data[0]<<4, GPIO_PIN_RESET);
    //HAL_Delay(1);
    osDelay(1);
    HAL_GPIO_WritePin(GPIOC,SEL2_Pin,GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOB,PortB_Data[hour], GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOA,PortA_Data[hour]<<4, GPIO_PIN_SET);
    if(point_flag == 1){
      HAL_GPIO_WritePin(GPIOC, DP_Pin, GPIO_PIN_SET);
    }
    //HAL_Delay(1);
    osDelay(1);
    HAL_GPIO_WritePin(GPIOC,SEL2_Pin,GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOB,PortB_Data[hour], GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOA,PortA_Data[hour]<<4, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOC, DP_Pin, GPIO_PIN_RESET);
    //HAL_Delay(1);
    osDelay(1);
  }
  if(minute > 9){
    minute_tens = minute / 10 ;
    minute_ones = minute-(minute_tens*10);
    //selecting the third segment
    HAL_GPIO_WritePin(GPIOF,SEL3_Pin,GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOB,PortB_Data[minute_tens], GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOA,PortA_Data[minute_tens]<<4, GPIO_PIN_SET);
    //HAL_Delay(1);
    osDelay(1);
    HAL_GPIO_WritePin(GPIOF,SEL3_Pin,GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOB,PortB_Data[minute_tens], GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOA,PortA_Data[minute_tens]<<4, GPIO_PIN_RESET);
    //selecting fourth segment
    HAL_GPIO_WritePin(GPIOB,SEL4_Pin,GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOB,PortB_Data[minute_ones], GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOA,PortA_Data[minute_ones]<<4, GPIO_PIN_SET);
    // HAL_Delay(1);
    osDelay(1);
    HAL_GPIO_WritePin(GPIOB,SEL4_Pin,GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOB,PortB_Data[minute_ones], GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOA,PortA_Data[minute_ones]<<4, GPIO_PIN_RESET);
    
    
    
    
  }else{
    //selecting the third segment
    HAL_GPIO_WritePin(GPIOF,SEL3_Pin,GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOB,PortB_Data[0], GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOA,PortA_Data[0]<<4, GPIO_PIN_SET);
    //HAL_Delay(1);
    osDelay(1);
    HAL_GPIO_WritePin(GPIOF,SEL3_Pin,GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOB,PortB_Data[0], GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOA,PortA_Data[0]<<4, GPIO_PIN_RESET);
    //selecting fourth segment
    HAL_GPIO_WritePin(GPIOB,SEL4_Pin,GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOB,PortB_Data[minute], GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOA,PortA_Data[minute]<<4, GPIO_PIN_SET);
    //HAL_Delay(1);
    osDelay(1);
    HAL_GPIO_WritePin(GPIOB,SEL4_Pin,GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOB,PortB_Data[minute], GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOA,PortA_Data[minute]<<4, GPIO_PIN_RESET);
    
    
    
  }
}
////////////////////////////////////  showing time with a dot function end
///////////////////////////////hex to decimal function

//uint32_t test_hex2dec = 0;
int hexstr2dec(uint8_t hexVal[]){
  int len = strlen(hexVal);
  
  // Initializing base value to 1, i.e 16^0
  int base = 1;
  
  int dec_val = 0;
  
  // Extracting characters as digits from last character
  for (int i=len-1; i>=0; i--)
    //for (int i=len-2; i>=0; i--)
  {
    // if character lies in '0'-'9', converting
    // it to integral 0-9 by subtracting 48 from
    // ASCII value.
    if (hexVal[i]>='0' && hexVal[i]<='9')
    {
      dec_val += (hexVal[i] - 48)*base;
      
      // incrementing base by power
      base = base * 16;
    }
    
    // if character lies in 'A'-'F' , converting
    // it to integral 10 - 15 by subtracting 55
    // from ASCII value
    else if (hexVal[i]>='a' && hexVal[i]<='f')
    {
      //dec_val += (hexVal[i] - 55)*base;
      dec_val += (hexVal[i] - 87)*base;
      
      // incrementing base by power
      base = base*16;
    }
  }
  
  return dec_val;
}

///////////////////////////////hex to decimal function end
//////////decimal to binary functions
void dec2bin(int c,uint8_t *buf)
{
  int i = 0;
  for(i = 31; i >= 0; i--){
    if((c & (1 << abs(i-31))) != 0){
      buf[i]='1';
    }else{
      buf[i]='0';
    }
  }
}
///
// this is used for setting updates from the data base

void dec2bin1(uint32_t c1,uint8_t *buf3)
{
  int i5 = 0;
  for(i5 = 31; i5 >= 0; i5--){
    if((c1 & (1 << abs(i5-31))) != 0){
      buf3[i5]='1';
    }else{
      buf3[i5]='0';
    }
  }
}

//////////decimal to binary functions end
////extract sign from a binary number
int exteract_sign(uint8_t *buf_sign) {
  if(buf_sign[0] == '0'){
    memcpy(buf_sign,"0",1);
    return 1;
  }else{
    memcpy(buf_sign,"0",1);
    return -1;
  }
}

////extract sign from a binary number end

////////////////////////////////////
/*
void insert_sign_state(uint8_t *buf,int sign,int state){
// memcpy(buf+2,buf1+2,30) ;
if(sign >= 0){
memcpy(buf,"0",1) ;
  }else if(sign < 0){
memcpy(buf,"1",1);
  }
if(state == 1){
memcpy(buf+1,"1",1);
  }else if(state == 0){
memcpy(buf+1,"0",1) ;
  }
}
*/
////////////////////////////////////
uint32_t bin2int(uint8_t data[]){
  uint32_t result = 0;
  int ones = 0;
  int power_num = 0 ;
  int data_size;
  result = 0;
  data_size  = strlen (data) ;
  for( int z=0; z<=data_size-1; z++ ){
    switch (data[z]){
    case 0x30:
      ones = 0;
      break;
    case 0x31:
      ones = 1;
      break;
    }
    power_num =  (data_size-1)-z ;
    result = result + (ones)*pow(2,power_num) ;
  }
  return result;
}

//

uint16_t bin2int1(uint8_t data1[]){
  uint16_t result1 = 0;
  int ones1 = 0;
  int power_num1 = 0 ;
  int data_size1;
  result1 = 0;
  data_size1  = strlen (data1) ;
  for( int z1=0; z1<=data_size1-1; z1++ ){
    switch (data1[z1]){
    case 0x30:
      ones1 = 0;
      break;
    case 0x31:
      ones1 = 1;
      break;
    }
    power_num1 =  (data_size1-1)-z1 ;
    result1 = result1 + (ones1)*pow(2,power_num1) ;
  }
  return result1;
}

////////////////////////////////////  rand between
/*
int random_number(int lower, int upper, int count) {
int num = (rand() % (upper - lower + 1)) + lower;
return num;
}

// end rand between
*/

//insert sign for setting
//void insert_sign(uint8_t buf1[33],uint8_t *buf,int sign){
//test this function using below variables
//uint8_t test_buffer[33];
//insert sign and and state and make hex and copy to destenation
//uint8_t* temp_data_converted;
/*
void insert_sign(uint8_t *buf2,int sign2){
if(sign2 >= 0){
memcpy(buf2,"0",1) ;
  }else if(sign2 < 0){
memcpy(buf2,"1",1);
  }

}

//end insert sign for setting
*/
/*
void convert_to_hex_sign_setting(uint8_t *buf1,int sign1){
uint8_t temp_bin1[33];
uint32_t temp_int1;
dec2bin1(abs(sign1),temp_bin1);
insert_sign(temp_bin1,sign1)  ;
temp_int1  = bin2int1(temp_bin1);
sprintf(buf1,"%08X",temp_int1) ;


}
*/

////////////////////////////////////////
/*
void convert_to_hex_sign(uint8_t *buf,int sign,int state ,int setting_state ){
uint8_t temp_bin[33];
uint32_t temp_int;
dec2bin(abs(sign),temp_bin);
if(setting_state == 0 ){
insert_sign_state(temp_bin,sign,state);
    }

    else if(setting_state == 1){
insert_sign(temp_bin,sign);
    }
temp_int  = bin2int(temp_bin);
sprintf(buf,"%08X",temp_int) ;


}
*/

//end test this function using below variables



int GSM_get_funds(int provider){
  uint8_t funds_code[24];
  uint8_t *pointer1 = 0;
  uint8_t *pointer2 = 0;
  uint8_t ch  = 'R';
  uint8_t ch1 = ' ';
  int loc1= 0,loc2 = 0,loc1_1= 0,loc2_2=0 ;
  uint8_t funds_response[31];
  uint8_t balance[7];
  
  if(provider == 1){
    sprintf((char*)funds_code,"AT+CUSD=1,\"*140*11#\"\r\n");
    usart_transmit_data(funds_code, strlen(funds_code)-1);
    osDelay(5000);
    memcpy(funds_response,dma_rx_buff+18,30);
    
    pointer1 = strchr(funds_response, ch);
    pointer2 = strchr(funds_response+10, ch1);
    loc1 = pointer1 - funds_response ;
    loc2 = pointer2 - funds_response ;
    loc1_1 = (loc1-1)-(loc2+1) ;
    loc2_2 = loc2+1;
    if(((loc1-1)-(loc2+1)) > 6 ){
      //memset(data_array+141,'9',6) ;
      return atoi("999999") ;
      
    }else{
      if(loc2_2> 0 && loc1_1 > 0){
        memcpy(balance,funds_response+loc2_2,loc1_1)  ;
        return atoi(balance) ;
      }
    }
    
    
  }else if(provider == 2){
    sprintf((char*)funds_code,"AT+CUSD=1,\"*555*1*2#\"\r\n");
    usart_transmit_data(funds_code, strlen(funds_code));
    osDelay(8000);
    osDelay(100);
    memcpy(funds_response,dma_rx_buff+28,30);
    pointer1 = strchr(funds_response, ch);
    pointer2 = strchr(funds_response+12, ch1);
    loc1 = pointer1 - funds_response ;
    loc2 = pointer2 - funds_response ;
    loc1_1 = (loc1-1)-(loc2+1) ;
    loc2_2 = loc2+1;
    if(((loc1-1)-(loc2+1)) > 6 ){
      //memset(data_array+141,'9',6) ;
      return atoi("999999") ;
      
    }else{
      if(loc2_2> 0 && loc1_1 > 0){
        memcpy(balance,funds_response+loc2_2,loc1_1)  ;
        return atoi(balance) ;
      }
    }
    
    
  }else{
    
    
    return 0 ;
  }
  
  
}
//
/*
*/
void GSM_get_location(void){
  int loc1=0,loc2=0,loc3=0,loc4=0 ,loc5 = 0;
  uint8_t location_command[19];
  uint8_t location_response[24];
  uint8_t *pointer1 = 0,*pointer2 = 0;
  uint8_t ch = ',';
  sprintf((char*)location_command,"AT+CIPGSMLOC=1,1\r\n");
  usart_transmit_data(location_command, strlen(location_command)-1);
  /*
  uint8_t location_command[14];
  //AT+CLBS=1,1
  sprintf((char*)location_command,"AT+CLBS=1,1\r\n");
  usart_transmit_data(location_command, strlen(location_command-1));
  */
  osDelay(6000);
  memcpy(location_response,dma_rx_buff+16,23);
  pointer1 = strchr(location_response, ch);
  loc1 = pointer1 - location_response ;
  pointer2 = strchr(location_response+10, ch);
  loc2 = pointer2 - location_response ;
  loc3 =  (loc1- 1);
  loc4 = (loc1+1);
  loc5 = (loc2-(loc1+1));
  if(loc3 > 0 && loc4> 0 && loc5> 0){
    memcpy(data_array+151,location_response,loc3);
    memcpy(data_array+164,location_response+loc4,loc5);
  }
  
}

//
int GSM_SGQ(){
  int signal_quality_f = 0;
  uint8_t gsm_response_signal_q[10];
  uint8_t gsm_response_signal_q1[5];
  usart_transmit_data("AT+CSQ\r\n", 9);
  osDelay(200);
  memcpy(gsm_response_signal_q,dma_rx_buff+2,10);
  memcpy(gsm_response_signal_q1,gsm_response_signal_q,4);
  memcpy(gsm_response_signal1,gsm_response_signal_q+6,2);
  signal_quality_f = myAtoi(gsm_response_signal1);
  return signal_quality_f;
}
//
int gsm_error_counter = 0 ;
//

//

//GSM send data
int GSM_SEND_DATA(int mode){    // needs modifications in initstep 7 and 8
  uint8_t hi_array[19];
  network_timeout_counter = 0;
  ////
  gsm_error_counter = 0 ;
  /////
  int error_return_flag = 0;
  ////////////////////////// putting hi togather
  memcpy(hi_array,hash,1);
  memcpy(hi_array+8,GSM_DATA.id,6);
  memcpy(hi_array+7,hash,1);
  memcpy(hi_array+1,GSM_DATA.vc,6);
  memcpy(hi_array+14,hash,1);
  memcpy(hi_array+17,hash,1);
  memcpy(hi_array+15,"HI",2);
  ///////////////////////////////////////
  uint8_t sapbr[7]="+SAPBR" ;
  uint8_t download[9]="DOWNLOAD";
  uint8_t http_action[12] = "+HTTPACTION" ;
  uint8_t http_read[10]="+HTTPREAD"  ;
  uint8_t http_action_result[4] = "200"  ;
  uint8_t http_action_result1[4] = "601"  ;
  uint8_t http_action_result2[4] = "603"  ;
  uint8_t gsm_response_init[3];
  uint8_t gsm_response_init1[3];
  uint8_t NONE[5] = "None" ;
  uint8_t err6[5] = "err6";
  uint8_t err5[5] = "err5";
  uint8_t err4[5] = "err4";
  uint8_t err3[5] = "err3";
  uint8_t err2[5] = "err2";
  uint8_t err1[5] = "err1";
  uint8_t vc_in[6];
  uint8_t NONE_IN[5];
  int init_step = 0;
  uint8_t COM5[15];
  uint8_t COM6[15];
  uint8_t COM7[14];
  uint8_t COM8[22];
  uint8_t COM10[23];
  uint8_t COM10_1[22];
  uint8_t COM11[18];
  uint8_t COM12[14];
  uint8_t COM13[14];
  uint8_t COM14[80];
  uint8_t COM14_1[90];
  uint8_t COM15[15];
  uint8_t gsm_response_sapbr[31];
  uint8_t gsm_response_sapbr1[4];
  uint8_t gsm_response_sapbr2[7];
  uint8_t gsm_response_download[9];
  uint8_t gsm_response_action_result[4];
  uint8_t gsm_response_http_action[12];
  uint8_t gsm_read[10];
  int sapbr_int;
  int gsm_init_response=0;
  int response_http_flag = 0;
  uint8_t SSL_COM[15] ;
  while(init_step < 10){
    if(network_timeout_counter > timeout_GSM){
      sprintf((char*)COM13,"AT+HTTPTERM\r\n");          //terminates the connection
      usart_transmit_data(COM13, (sizeof(COM13)-1));
      osDelay(50);
      init_step = 10;
      GSM_data_counter = 0;
    }
    ///////////////////////////////////////////////////////
    if(init_step == -1){
      gsm_error_counter = gsm_error_counter + 1  ;
      sprintf((char*)COM5,"AT+SAPBR=1,1\r\n"); //makes a gprs connection
      usart_transmit_data(COM5, (sizeof(COM5)-1));
      osDelay(3000);
      memcpy(gsm_response_init,dma_rx_buff+5,2);
      memcpy(gsm_response_init1,dma_rx_buff+2,2);
      if(strcmp(ok,gsm_response_init)==0 || strcmp(ok,gsm_response_init1)==0){
        init_step = 0;
      }else{
        memset(gsm_response_init, '\0', sizeof(gsm_response_init));
        memset(gsm_response_init1, '\0', sizeof(gsm_response_init1));
        sprintf((char*)COM15,"AT+SAPBR=0,1\r\n");           //disconnects the gprs
        usart_transmit_data(COM15, (sizeof(COM15)-1)) ;
        osDelay(500);
        init_step=-1;
        
      }
    }else if(init_step==0){
      sprintf((char*)COM6,"AT+SAPBR=2,1\r\n");           //checks the connection stat
      usart_transmit_data(COM6, (sizeof(COM6)-1));
      osDelay(500);
      //memcpy(gsm_response_sapbr,dma_rx_buff+2,31);
      //memcpy(gsm_response_sapbr1,gsm_response_sapbr+13,1);
      //memcpy(gsm_response_sapbr2,gsm_response_sapbr,6);
      memcpy(gsm_response_sapbr1,dma_rx_buff+15,1);
      memcpy(gsm_response_sapbr2,dma_rx_buff+2,6);
      
      osDelay(100);
      if(strcmp(sapbr,gsm_response_sapbr2)==0){
        sapbr_int = myAtoi(gsm_response_sapbr1);
        if(sapbr_int!= 0 ){
          init_step=1;
          memset(gsm_response_sapbr, '\0', sizeof(gsm_response_sapbr));
          memset(gsm_response_sapbr1, '\0', sizeof(gsm_response_sapbr1));
          memset(gsm_response_sapbr2, '\0', sizeof(gsm_response_sapbr2));
          memset(gsm_response_init, '\0', sizeof(gsm_response_init));
          memset(gsm_response_init1, '\0', sizeof(gsm_response_init1));
          osDelay(60);
        }else{
          sprintf((char*)COM15,"AT+SAPBR=0,1\r\n");           //disconnects the gprs
          usart_transmit_data(COM15, (sizeof(COM15)-1)) ;
          osDelay(60);
          init_step=-1;
          memset(gsm_response_sapbr, '\0', sizeof(gsm_response_sapbr));
          memset(gsm_response_sapbr1, '\0', sizeof(gsm_response_sapbr1));
          memset(gsm_response_sapbr2, '\0', sizeof(gsm_response_sapbr2));
          memset(gsm_response_init, '\0', sizeof(gsm_response_init));
          memset(gsm_response_init1, '\0', sizeof(gsm_response_init1));
          //  gsm_init_response=GSM_Init(1) ;
        }
      }else{
        memset(gsm_response_sapbr, '\0', sizeof(gsm_response_sapbr));
        memset(gsm_response_sapbr1, '\0', sizeof(gsm_response_sapbr1));
        memset(gsm_response_sapbr2, '\0', sizeof(gsm_response_sapbr2));
        memset(gsm_response_init, '\0', sizeof(gsm_response_init));
        memset(gsm_response_init1, '\0', sizeof(gsm_response_init1));
        sprintf((char*)COM15,"AT+SAPBR=0,1\r\n");           //disconnects the gprs
        usart_transmit_data(COM15, (sizeof(COM15)-1)) ;
        osDelay(500);
        init_step=-1;
      }
    }
    ///////////////////////////////////////////////////////
    else if(init_step==1){
      sprintf((char*)COM7,"AT+HTTPINIT\r\n");                 //initialasez the http
      usart_transmit_data(COM7, (sizeof(COM7)-1));
      osDelay(50);
      memcpy(gsm_response_init,dma_rx_buff+5,2);
      memcpy(gsm_response_init1,dma_rx_buff+2,2);
      if(strcmp(ok,gsm_response_init)==0 || strcmp(ok,gsm_response_init1)==0){
        init_step=2;
      }else{
        init_step = -1;
        osDelay(10);
        memset(gsm_response_init, '\0', sizeof(gsm_response_init));
        memset(gsm_response_init1, '\0', sizeof(gsm_response_init1));
        sprintf((char*)COM13,"AT+HTTPTERM\r\n");          //terminates the connection
        usart_transmit_data(COM13, (sizeof(COM13)-1));
        osDelay(200);
        sprintf((char*)COM15,"AT+SAPBR=0,1\r\n");           //disconnects the gprs
        usart_transmit_data(COM15, (sizeof(COM15)-1)) ;
        osDelay(500);
      }
    }
    ///////////////////////////////////////////////////////
    else if(init_step==2){
      sprintf((char*)COM8,"AT+HTTPPARA=\"CID\",1\r\n");                            //sets the http connection type
      usart_transmit_data(COM8, (sizeof(COM8)-1));
      osDelay(50);
      memcpy(gsm_response_init,dma_rx_buff+5,2);
      memcpy(gsm_response_init1,dma_rx_buff+2,2);
      
      if(strcmp(ok,gsm_response_init)==0 || strcmp(ok,gsm_response_init1)==0){
        init_step=3;
      }else{
        memset(gsm_response_init, '\0', sizeof(gsm_response_init));
        memset(gsm_response_init1, '\0', sizeof(gsm_response_init1));
        sprintf((char*)COM13,"AT+HTTPTERM\r\n");          //terminates the connection
        usart_transmit_data(COM13, (sizeof(COM13)-1));
        osDelay(50);
        sprintf((char*)COM15,"AT+SAPBR=0,1\r\n");           //disconnects the gprs
        usart_transmit_data(COM15, (sizeof(COM15)-1)) ;
        osDelay(500);
        init_step=-1;
      }
    }
    ///////////////////////////////////////////////////////
    else if(init_step==3){
      // Production backend URLs are intentionally not committed in this public release.
      if(mode == 1){
        sprintf((char*)COM14_1,"AT+HTTPPARA=\"URL\",\"https://example.com/parser/get_new_config.php\"\r\n");    //public placeholder
        // Replace example.com with the deployed backend before field use.
        usart_transmit_data(COM14_1, strlen((char*)COM14_1));
      }else if(mode == 2){
        sprintf((char*)COM14,"AT+HTTPPARA=\"URL\",\"https://example.com/parser/set_data.php\"\r\n");     //public placeholder
        // Replace example.com with the deployed backend before field use.
        usart_transmit_data(COM14, strlen((char*)COM14));
      }else if(mode == 3){
        sprintf((char*)COM14_1,"AT+HTTPPARA=\"URL\",\"https://example.com/parser/set_new_config.php\"\r\n");
        // Replace example.com with the deployed backend before field use.
        usart_transmit_data(COM14_1, strlen((char*)COM14_1));
      }
      osDelay(300);
      memcpy(gsm_response_init,dma_rx_buff+5,2);
      memcpy(gsm_response_init1,dma_rx_buff+2,2);
      
      if(strcmp(ok,gsm_response_init)==0 || strcmp(ok,gsm_response_init1)==0){
        sprintf((char*)SSL_COM,"AT+HTTPSSL=1\r\n");
        usart_transmit_data(SSL_COM, (sizeof(SSL_COM)-1));
        osDelay(200);
        init_step=4;
      }else{
        init_step = 1;
        memset(gsm_response_init, '\0', sizeof(gsm_response_init));
        memset(gsm_response_init1, '\0', sizeof(gsm_response_init1));
        sprintf((char*)COM13,"AT+HTTPTERM\r\n");          //terminates the connection
        usart_transmit_data(COM13, (sizeof(COM13)-1));
        osDelay(50);
        sprintf((char*)COM15,"AT+SAPBR=0,1\r\n");           //disconnects the gprs
        usart_transmit_data(COM15, (sizeof(COM15)-1)) ;
        osDelay(500);
      }
    }
    ///////////////////////////////////////////////////////
    else if(init_step==4){
      if(mode == 1){
        sprintf((char*)COM10_1,"AT+HTTPDATA=18,5000\r\n");                         //starts a connection
        usart_transmit_data(COM10_1, (sizeof(COM10_1)-1));
      }else if(mode == 2){
        sprintf((char*)COM10,"AT+HTTPDATA=180,7000\r\n");                         //starts a connection
        usart_transmit_data(COM10, (sizeof(COM10)-1));
      }else if(mode == 3){
        sprintf((char*)COM10,"AT+HTTPDATA=322,9000\r\n");                         //starts a connection
        usart_transmit_data(COM10, (sizeof(COM10)-1));
      }
      
      osDelay(50);
      memcpy(gsm_response_download,dma_rx_buff+2,8);
      osDelay(50);
      if(strcmp(download,gsm_response_download)==0 ){
        init_step=5;
        counter_download = 0;
      }else{
        init_step = 1;
        memset(gsm_response_download, '\0', sizeof(gsm_response_download));
        memset(gsm_response_init, '\0', sizeof(gsm_response_init));
        memset(gsm_response_init1, '\0', sizeof(gsm_response_init1));
        sprintf((char*)COM13,"AT+HTTPTERM\r\n");          //terminates the connection
        usart_transmit_data(COM13, (sizeof(COM13)-1));
        osDelay(50);
        sprintf((char*)COM15,"AT+SAPBR=0,1\r\n");           //disconnects the gprs
        usart_transmit_data(COM15, (sizeof(COM15)-1)) ;
        osDelay(500);
      }
    }
    ///////////////////////////////////////////////////////
    else if(init_step==5){
      if(mode == 1){
        usart_transmit_data(hi_array, sizeof(hi_array));
      }else if(mode == 2){
        usart_transmit_data(data_array, sizeof(data_array));
      }else if(mode == 3){
        usart_transmit_data(setting_array, sizeof(setting_array));
      }
      //usart_transmit_data(data_array, sizeof(data_array));
      while(counter_download < 9000){
        osDelay(1);
      }
      memcpy(gsm_response_init,dma_rx_buff+5,2);
      memcpy(gsm_response_init1,dma_rx_buff+2,2);
      osDelay(300);
      if(strcmp(ok,gsm_response_init)==0 || strcmp(ok,gsm_response_init1)==0){
        init_step=6;
      }else{
        init_step = 1;
        memset(gsm_response_init, '\0', sizeof(gsm_response_init));
        memset(gsm_response_init1, '\0', sizeof(gsm_response_init1));
        sprintf((char*)COM13,"AT+HTTPTERM\r\n");          //terminates the connection
        usart_transmit_data(COM13, (sizeof(COM13)-1));
        osDelay(350);
        sprintf((char*)COM15,"AT+SAPBR=0,1\r\n");           //disconnects the gprs
        usart_transmit_data(COM15, (sizeof(COM15)-1)) ;
        osDelay(500);
      }
    }
    ///////////////////////////////////////////////////////
    else if(init_step==6){
      sprintf((char*)COM11,"AT+HTTPACTION=1\r\n");      //what to do with the data
      usart_transmit_data(COM11, (sizeof(COM11)-1));
      osDelay(1500);
      memset(gsm_response_init, '\0', sizeof(gsm_response_init));
      memset(gsm_response_init1, '\0', sizeof(gsm_response_init1));
      osDelay(500);
      memcpy(gsm_response_init,dma_rx_buff+5,2);
      memcpy(gsm_response_init1,dma_rx_buff+2,2);
      osDelay(10);
      if(strcmp(ok,gsm_response_init)==0 || strcmp(ok,gsm_response_init1)==0){
        counter_response2 = 0;
        osDelay(10);
        while(counter_response2 < 10000){//10000
          osDelay(1);
        }
        memcpy(gsm_response_http_action,dma_rx_buff+2,11);
        memcpy(gsm_response_action_result,dma_rx_buff+17,3);
        osDelay(200);
        if(strcmp(http_action,gsm_response_http_action)==0 && strcmp(http_action_result,gsm_response_action_result)==0 ){
          init_step=7;
          gsm_error_counter = 0;
          network_timeout_counter = network_timeout_counter - 1000 ;
        }else if((strcmp(http_action_result1,gsm_response_action_result)==0 ||strcmp(http_action_result2,gsm_response_action_result)==0 )&& gsm_error_counter > 3 ){
          error_return_flag = 1;
          init_step = 10;
        }else{
          init_step=-1;
          memset(gsm_response_init, '\0', sizeof(gsm_response_init));
          memset(gsm_response_init1, '\0', sizeof(gsm_response_init1));
          //debug wait
          // osDelay(10);
          //
          memset(gsm_response_action_result, '\0', sizeof(gsm_response_action_result));
          memset(gsm_response_http_action, '\0', sizeof(gsm_response_http_action));
          //debug wait
          //osDelay(10);
          //
          sprintf((char*)COM13,"AT+HTTPTERM\r\n");          //terminates the connection
          usart_transmit_data(COM13, (sizeof(COM13)-1));
          osDelay(1000);
          sprintf((char*)COM15,"AT+SAPBR=0,1\r\n");           //disconnects the gprs
          usart_transmit_data(COM15, (sizeof(COM15)-1)) ;
          osDelay(500);
          
          
        }
        
      }else{
        osDelay(4110);
        memcpy(gsm_response_http_action,dma_rx_buff+2,11);
        memcpy(gsm_response_action_result,dma_rx_buff+17,3);
        osDelay(10)  ;
        if((strcmp(http_action_result1,gsm_response_action_result)==0 || strcmp(http_action_result2,gsm_response_action_result)==0 )&& gsm_error_counter > 3   ){
          error_return_flag = 1;
          init_step = 10;
        }else{
          init_step = 1;
          memset(gsm_response_init, '\0', sizeof(gsm_response_init));
          memset(gsm_response_init1, '\0', sizeof(gsm_response_init1));
          sprintf((char*)COM13,"AT+HTTPTERM\r\n");          //terminates the connection
          usart_transmit_data(COM13, (sizeof(COM13)-1));
          osDelay(350);
          sprintf((char*)COM15,"AT+SAPBR=0,1\r\n");           //disconnects the gprs
          usart_transmit_data(COM15, (sizeof(COM15)-1)) ;
          osDelay(500);
        }
      }
    }
    ///////////////////////////////////////////////////////
    else if(init_step==7){
      memset(NONE_IN,'\0',sizeof NONE_IN)   ;
      memset(vc_in,'\0',sizeof vc_in)   ;
      sprintf((char*)COM12,"AT+HTTPREAD\r\n");
      usart_transmit_data(COM12, (sizeof(COM12)-1));
      osDelay(4000);
      memcpy(gsm_response_init,dma_rx_buff+42,2);
      memcpy(gsm_read,dma_rx_buff+2,9);
      osDelay(50);
      //if(strcmp(http_read,gsm_read)==0 && strcmp(ok,gsm_response_init)==0 ){
      if(strcmp(http_read,gsm_read)==0  ){
        memcpy(NONE_IN,dma_rx_buff+16,4);
        memcpy(vc_in,dma_rx_buff+19,6)  ;  // this needs modifications
        init_step=8;
        if(mode == 1){
          if(strcmp(NONE,NONE_IN)== 0 ||strcmp(err6,NONE_IN)== 0 ||strcmp(err5,NONE_IN)== 0 ||strcmp(err4,NONE_IN)== 0
             ||strcmp(err3,NONE_IN)== 0 ||strcmp(err2,NONE_IN)== 0 ||strcmp(err1,NONE_IN)== 0 ){
               // return 0 ;
               response_http_flag = 0 ;
             }else{
               // return 1 ;
               if(strcmp(GSM_DATA.vc, vc_in)==0){
                 response_http_flag = 1 ;
                 memcpy(setting_array,dma_rx_buff+18,322);
               }else{
                 response_http_flag = 0 ;
               }
             }
        }else if(mode == 2){
          
        }else if(mode == 3){
          
        }
        //memcpy(setting_array,dma_rx_buff+17,52);
      }else{
        init_step = 1;
        memset(gsm_read, '\0', sizeof(gsm_read));
        memset(gsm_response_init, '\0', sizeof(gsm_response_init));
        sprintf((char*)COM13,"AT+HTTPTERM\r\n");          //terminates the connection
        usart_transmit_data(COM13, (sizeof(COM13)-1));
        osDelay(350);
      }
      osDelay(350);
    }
    ///////////////////////////////////////////////////////
    else if(init_step==8){
      sprintf((char*)COM13,"AT+HTTPTERM\r\n");          //terminates the connection
      usart_transmit_data(COM13, (sizeof(COM13)-1));
      osDelay(600);
      init_step = 10;
      
    }
    else{
      
      osDelay(300);
      
    }
  }
  if( network_timeout_counter > timeout_GSM){
    return 150;
  }else if(error_return_flag == 1){
    return 10;
    
  }else if(response_http_flag == 1){
    response_http_flag = 0  ;
    return 1;
  }else if(response_http_flag == 0){
    response_http_flag = 0;
    return 0;
  }else if(response_http_flag == 2){
    response_http_flag = 0;
    return 2;
    
  }else{
    return 100;
  }
  
  
}
// GSM send data end

void convert_to_hex_sign(uint8_t *buf_out,int sign,int state ,int setting_state ){
  //struct HEX_DATA dt;
  uint8_t temp_bin[33];
  memset(temp_bin,'\0',sizeof temp_bin);
  uint32_t temp_int;
  //uint8_t output_result[9] ;
  //dec2bin(abs(sign),temp_bin);
  int i = 0;
  for(i = 31; i > -1; i--){
    if((abs(sign) & (1 << abs(i-31))) != 0){
      temp_bin[i]='1';
    }else{
      temp_bin[i]='0';
    }
  }
  if(setting_state == 0 ){
    //insert_sign_state(temp_bin,sign,state);
    if(sign >= 0){
      memcpy(temp_bin,"0",1) ;
    }else if(sign < 0){
      memcpy(temp_bin,"1",1);
    }
    if(state == 1){
      memcpy(temp_bin+1,"1",1);
    }else if(state == 0){
      memcpy(temp_bin+1,"0",1) ;
    }
  }
  
  else if(setting_state == 1){
    //insert_sign(temp_bin,sign);
    if(sign >= 0){
      memcpy(temp_bin,"0",1) ;
    }else if(sign < 0){
      memcpy(temp_bin,"1",1);
    }
  }
  // temp_int  = bin2int(temp_bin);
  uint32_t result = 0;
  int ones = 0;
  int power_num = 0 ;
  int data_size;
  result = 0;
  int z = 0;
  data_size  = strlen (temp_bin) ;
  for( z=0; z<=data_size-1; z++ ){
    switch (temp_bin[z]){
    case 0x30:
      ones = 0;
      break;
    case 0x31:
      ones = 1;
      break;
    }
    power_num =  (data_size-1)-z ;
    result = result + (ones)*pow(2,power_num) ;
  }
  //return result;
  sprintf(buf_out,"%08X",result) ;
  //return dt;
  
  
}
//end test this function using below variables
//uint32_t temp_32bit_num;
// uint16_t temp_16bit_num;
////////////////////////////////////
////////////////////////////////////
void update_eeprom_settings(int s_n){
  uint32_t temp_32bit_num;
  uint16_t temp_16bit_num;
  uint8_t temp_hex_num[9];
  uint8_t temp_bin_num[33];
  int sign_temp_var = 0;
  /////////
  uint8_t mode_temp_var[2];
  int mode_temp_int = 0 ;
  ///////
  //uint8_t phone_number_temp[11];
  uint8_t phone_number_temp1[4];
  uint8_t phone_number_temp2[4];
  uint8_t phone_number_temp3[5];
  int phone_part1_temp, phone_part2_temp,phone_part3_temp;
  //
  uint8_t temp_interval_hi[3];
  uint8_t temp_interval_report[5];
  int temp_interval_hi_int = 0 ,temp_interval_report_int = 0 ;
  //////////
  
  if(s_n >= 1){
    //s1u
    memset(temp_hex_num,'\0',sizeof temp_hex_num);
    memset(temp_bin_num,'\0',sizeof temp_bin_num);
    osDelay(1);
    memcpy(temp_hex_num,setting_array+15,8);
    temp_32bit_num = hexstr2dec(temp_hex_num);
    dec2bin1(temp_32bit_num,temp_bin_num);
    sign_temp_var = exteract_sign(temp_bin_num);
    temp_16bit_num=bin2int1(temp_bin_num);
    if (sign_temp_var == -1){
      temp_16bit_num = temp_16bit_num +100;
      EE_WriteVariable(VirtAddVarTab[4],temp_16bit_num);//s1u
    }else{
      EE_WriteVariable(VirtAddVarTab[4],temp_16bit_num);//s1u
    }
    osDelay(1);
    EE_ReadVariable(VirtAddVarTab[4], &s1u);
    if(s1u > sign_determine_point){
      s1u_int = (s1u - 100)* (-1);
      
    }else{
      s1u_int = s1u;
      
    }
    //s1u end
    //s1d
    memset(temp_hex_num,'\0',sizeof temp_hex_num);
    memset(temp_bin_num,'\0',sizeof temp_bin_num);
    osDelay(1);
    memcpy(temp_hex_num,setting_array+24,8);
    temp_32bit_num = hexstr2dec(temp_hex_num);
    dec2bin1(temp_32bit_num,temp_bin_num);
    sign_temp_var = exteract_sign(temp_bin_num);
    temp_16bit_num=bin2int1(temp_bin_num);
    if (sign_temp_var == -1){
      temp_16bit_num = temp_16bit_num +100;
      EE_WriteVariable(VirtAddVarTab[5],temp_16bit_num);//s1d
    }else{
      EE_WriteVariable(VirtAddVarTab[5],temp_16bit_num);//s1d
    }
    osDelay(1);
    EE_ReadVariable(VirtAddVarTab[5], &s1d);
    if(s1d > sign_determine_point){
      s1d_int = (s1d - 100)* (-1);
      
    }else{
      s1d_int = s1d;
      
    }
    
    //s1d end
    //s1m
    memset(mode_temp_var,'\0',sizeof mode_temp_var);
    osDelay(1);
    memcpy(mode_temp_var,setting_array+33,1);
    mode_temp_int =  hexstr2dec(mode_temp_var);
    EE_WriteVariable(VirtAddVarTab[3],mode_temp_int);//s1m
    osDelay(1);
    EE_ReadVariable(VirtAddVarTab[3], &s1m);
    s1m_int = s1m;
    mode_temp_int = 0 ;
    //s1m end
    
  }
  if(s_n >= 2){
    //s2u
    memset(temp_hex_num,'\0',sizeof temp_hex_num);
    memset(temp_bin_num,'\0',sizeof temp_bin_num);
    osDelay(1);
    memcpy(temp_hex_num,setting_array+35,8);
    temp_32bit_num = hexstr2dec(temp_hex_num);
    dec2bin1(temp_32bit_num,temp_bin_num);
    sign_temp_var = exteract_sign(temp_bin_num);
    temp_16bit_num=bin2int1(temp_bin_num);
    if (sign_temp_var == -1){
      temp_16bit_num = temp_16bit_num +100;
      EE_WriteVariable(VirtAddVarTab[7],temp_16bit_num);//s2u
    }else{
      EE_WriteVariable(VirtAddVarTab[7],temp_16bit_num);//s2u
    }
    osDelay(1);
    
    EE_ReadVariable(VirtAddVarTab[7], &s2u);
    if(s2u > sign_determine_point){
      s2u_int = (s2u - 100)* (-1);
      
    }else{
      s2u_int = s2u;
      
    }
    
    //s2u end
    //s2d
    memset(temp_hex_num,'\0',sizeof temp_hex_num);
    memset(temp_bin_num,'\0',sizeof temp_bin_num);
    osDelay(1);
    memcpy(temp_hex_num,setting_array+44,8);
    temp_32bit_num = hexstr2dec(temp_hex_num);
    dec2bin1(temp_32bit_num,temp_bin_num);
    sign_temp_var = exteract_sign(temp_bin_num);
    temp_16bit_num=bin2int1(temp_bin_num);
    if (sign_temp_var == -1){
      temp_16bit_num = temp_16bit_num +100;
      EE_WriteVariable(VirtAddVarTab[8],temp_16bit_num);//s2d
    }else{
      EE_WriteVariable(VirtAddVarTab[8],temp_16bit_num);//s2d
    }
    osDelay(1);
    EE_ReadVariable(VirtAddVarTab[8], &s2d);
    if(s2d > sign_determine_point){
      s2d_int = (s2d - 100)* (-1);
      
    }else{
      s2d_int = s2d;
      
    }
    
    
    
    
    
    //s2d end
    
    //
    //s2m
    memset(mode_temp_var,'\0',sizeof mode_temp_var);
    osDelay(1);
    memcpy(mode_temp_var,setting_array+53,1);
    mode_temp_int =  hexstr2dec(mode_temp_var);
    EE_WriteVariable(VirtAddVarTab[6],mode_temp_int);//s2m
    osDelay(1);
    EE_ReadVariable(VirtAddVarTab[6], &s2m);
    s2m_int = s2m ;
    mode_temp_int = 0 ;
    //s2m end
    
    
    //
  }
  if(s_n >= 3){
    //s3u
    memset(temp_hex_num,'\0',sizeof temp_hex_num);
    memset(temp_bin_num,'\0',sizeof temp_bin_num);
    osDelay(1);
    memcpy(temp_hex_num,setting_array+55,8);
    temp_32bit_num = hexstr2dec(temp_hex_num);
    dec2bin1(temp_32bit_num,temp_bin_num);
    sign_temp_var = exteract_sign(temp_bin_num);
    temp_16bit_num=bin2int1(temp_bin_num);
    if (sign_temp_var == -1){
      temp_16bit_num = temp_16bit_num +100;
      EE_WriteVariable(VirtAddVarTab[10],temp_16bit_num);//s3u
    }else{
      EE_WriteVariable(VirtAddVarTab[10],temp_16bit_num);//s3u
    }
    osDelay(1);
    EE_ReadVariable(VirtAddVarTab[10], &s3u);
    if(s3u > sign_determine_point){
      s3u_int = (s3u - 100)* (-1);
      
    }else{
      s3u_int = s3u;
      
    }
    
    
    
    //s3u end
    //s3d
    memset(temp_hex_num,'\0',sizeof temp_hex_num);
    memset(temp_bin_num,'\0',sizeof temp_bin_num);
    osDelay(1);
    memcpy(temp_hex_num,setting_array+64,8);
    temp_32bit_num = hexstr2dec(temp_hex_num);
    dec2bin1(temp_32bit_num,temp_bin_num);
    sign_temp_var = exteract_sign(temp_bin_num);
    temp_16bit_num=bin2int1(temp_bin_num);
    if (sign_temp_var == -1){
      temp_16bit_num = temp_16bit_num +100;
      EE_WriteVariable(VirtAddVarTab[11],temp_16bit_num);//s3d
    }else{
      EE_WriteVariable(VirtAddVarTab[11],temp_16bit_num);//s3d
    }
    osDelay(1);
    EE_ReadVariable(VirtAddVarTab[11], &s3d);
    if(s3d > sign_determine_point){
      s3d_int = (s3d - 100)* (-1);
      
    }else{
      s3d_int = s3d;
      
    }
    
    
    
    
    //s3d end
    //
    //s3m
    memset(mode_temp_var,'\0',sizeof mode_temp_var);
    osDelay(1);
    memcpy(mode_temp_var,setting_array+73,1);
    mode_temp_int =  hexstr2dec(mode_temp_var);
    EE_WriteVariable(VirtAddVarTab[9],mode_temp_int);//s3m
    osDelay(1);
    EE_ReadVariable(VirtAddVarTab[9], &s3m);
    s3m_int = s3m  ;
    mode_temp_int = 0 ;
    //s3m end
    
    
    //
  }
  if(s_n >= 4){
    //s4u
    memset(temp_hex_num,'\0',sizeof temp_hex_num);
    memset(temp_bin_num,'\0',sizeof temp_bin_num);
    osDelay(1);
    memcpy(temp_hex_num,setting_array+75,8);
    temp_32bit_num = hexstr2dec(temp_hex_num);
    dec2bin1(temp_32bit_num,temp_bin_num);
    sign_temp_var = exteract_sign(temp_bin_num);
    temp_16bit_num=bin2int1(temp_bin_num);
    if (sign_temp_var == -1){
      temp_16bit_num = temp_16bit_num +100;
      EE_WriteVariable(VirtAddVarTab[13],temp_16bit_num);//s4u
    }else{
      EE_WriteVariable(VirtAddVarTab[13],temp_16bit_num);//s4u
    }
    osDelay(1);
    EE_ReadVariable(VirtAddVarTab[13], &s4u);
    if(s4u > sign_determine_point){
      s4u_int = (s4u - 100)* (-1);
      
    }else{
      s4u_int = s4u;
      
    }
    
    //s4u end
    //s4d
    memset(temp_hex_num,'\0',sizeof temp_hex_num);
    memset(temp_bin_num,'\0',sizeof temp_bin_num);
    osDelay(1);
    memcpy(temp_hex_num,setting_array+84,8);
    temp_32bit_num = hexstr2dec(temp_hex_num);
    dec2bin1(temp_32bit_num,temp_bin_num);
    sign_temp_var = exteract_sign(temp_bin_num);
    temp_16bit_num=bin2int1(temp_bin_num);
    if (sign_temp_var == -1){
      temp_16bit_num = temp_16bit_num +100;
      EE_WriteVariable(VirtAddVarTab[14],temp_16bit_num);//s4d
    }else{
      EE_WriteVariable(VirtAddVarTab[14],temp_16bit_num);//s4d
    }
    osDelay(1);
    
    EE_ReadVariable(VirtAddVarTab[14], &s4d);
    if(s4d > sign_determine_point){
      s4d_int = (s4d - 100)* (-1);
      
    }else{
      s4d_int = s4d;
      
    }
    
    
    
    //s4d end
    
    //
    //s4m
    memset(mode_temp_var,'\0',sizeof mode_temp_var);
    osDelay(1);
    memcpy(mode_temp_var,setting_array+93,1);
    mode_temp_int =  hexstr2dec(mode_temp_var);
    EE_WriteVariable(VirtAddVarTab[12],mode_temp_int);//s4m
    osDelay(1);
    EE_ReadVariable(VirtAddVarTab[12], &s4m);
    s4m_int = s4m  ;
    mode_temp_int = 0 ;
    //s4m end
    
    
    //
  }
  if(s_n >= 5){
    //s5u
    memset(temp_hex_num,'\0',sizeof temp_hex_num);
    memset(temp_bin_num,'\0',sizeof temp_bin_num);
    osDelay(1);
    memcpy(temp_hex_num,setting_array+95,8);
    temp_32bit_num = hexstr2dec(temp_hex_num);
    dec2bin1(temp_32bit_num,temp_bin_num);
    sign_temp_var = exteract_sign(temp_bin_num);
    temp_16bit_num=bin2int1(temp_bin_num);
    if (sign_temp_var == -1){
      temp_16bit_num = temp_16bit_num +100;
      EE_WriteVariable(VirtAddVarTab[16],temp_16bit_num);//s5u
    }else{
      EE_WriteVariable(VirtAddVarTab[16],temp_16bit_num);//s5u
    }
    osDelay(1);
    EE_ReadVariable(VirtAddVarTab[16], &s5u);
    if(s5u > sign_determine_point){
      s5u_int = (s5u - 100)* (-1);
      
    }else{
      s5u_int = s5u;
      
    }
    
    
    
    //s5u end
    //s5d
    memset(temp_hex_num,'\0',sizeof temp_hex_num);
    memset(temp_bin_num,'\0',sizeof temp_bin_num);
    osDelay(1);
    memcpy(temp_hex_num,setting_array+104,8);
    temp_32bit_num = hexstr2dec(temp_hex_num);
    dec2bin1(temp_32bit_num,temp_bin_num);
    sign_temp_var = exteract_sign(temp_bin_num);
    temp_16bit_num=bin2int1(temp_bin_num);
    if (sign_temp_var == -1){
      temp_16bit_num = temp_16bit_num +100;
      EE_WriteVariable(VirtAddVarTab[17],temp_16bit_num);//s5d
    }else{
      EE_WriteVariable(VirtAddVarTab[17],temp_16bit_num);//s5d
    }
    osDelay(1);
    EE_ReadVariable(VirtAddVarTab[17], &s5d);
    if(s5d > sign_determine_point){
      s5d_int = (s5d - 100) * (-1);
      
    }else{
      s5d_int = s5d;
      
    }
    
    
    
    
    //s5d end
    //
    //s5m
    memset(mode_temp_var,'\0',sizeof mode_temp_var);
    osDelay(1);
    memcpy(mode_temp_var,setting_array+113,1);
    mode_temp_int =  hexstr2dec(mode_temp_var);
    EE_WriteVariable(VirtAddVarTab[15],mode_temp_int);//s5m
    osDelay(1);
    EE_ReadVariable(VirtAddVarTab[15], &s5m);
    s5m_int = s5m ;
    mode_temp_int = 0 ;
    //s5m end
    
    
    //
  }
  /*
  if(s_n >= 6){
  //s1u
  memset(temp_hex_num,'\0',sizeof temp_hex_num);
  memset(temp_bin_num,'\0',sizeof temp_bin_num);
  memcpy(temp_hex_num,setting_array+15,8);
  temp_32bit_num = hexstr2dec(temp_hex_num);
  dec2bin1(temp_32bit_num,temp_bin_num);
  sign_temp_var = exteract_sign(temp_bin_num);
  temp_16bit_num=bin2int1(temp_bin_num);
  if (sign_temp_var == -1){
  temp_16bit_num = temp_16bit_num +100;
  EE_WriteVariable(VirtAddVarTab[4],temp_16bit_num);//s1u
}else{
  EE_WriteVariable(VirtAddVarTab[4],temp_16bit_num);//s1u
}
  
  
  //s1u end
  //s1d
  memset(temp_hex_num,'\0',sizeof temp_hex_num);
  memset(temp_bin_num,'\0',sizeof temp_bin_num);
  memcpy(temp_hex_num,setting_array+24,8);
  temp_32bit_num = hexstr2dec(temp_hex_num);
  dec2bin1(temp_32bit_num,temp_bin_num);
  sign_temp_var = exteract_sign(temp_bin_num);
  temp_16bit_num=bin2int1(temp_bin_num);
  if (sign_temp_var == -1){
  temp_16bit_num = temp_16bit_num +100;
  EE_WriteVariable(VirtAddVarTab[5],temp_16bit_num);//s1d
}else{
  EE_WriteVariable(VirtAddVarTab[5],temp_16bit_num);//s1d
}
  
  
  
  
  //s1d end
}
  */
  //////////exteracting phone numbers
  // phone number 1
  memset(phone_number_temp1,'\0',sizeof phone_number_temp1);
  memset(phone_number_temp2,'\0',sizeof phone_number_temp2);
  memset(phone_number_temp3,'\0',sizeof phone_number_temp3);
  osDelay(1);
  memcpy(phone_number_temp1,setting_array+279,3);
  memcpy(phone_number_temp2,setting_array+282,3);
  memcpy(phone_number_temp3,setting_array+285,4);
  phone_part1_temp = atoi(phone_number_temp1)  ;
  phone_part2_temp = atoi(phone_number_temp2)  ;
  phone_part3_temp = atoi(phone_number_temp3)  ;
  EE_WriteVariable(VirtAddVarTab[45],phone_part1_temp );//phone1_1
  osDelay(1);
  EE_WriteVariable(VirtAddVarTab[46],phone_part2_temp);//phone1_2
  osDelay(1);
  EE_WriteVariable(VirtAddVarTab[47],phone_part3_temp );//phone1_3
  osDelay(1);
  phone_part1_temp = 0  ;
  phone_part2_temp = 0  ;
  phone_part3_temp = 0  ;
  // phone number 1 end
  // phone number 2
  memset(phone_number_temp1,'\0',sizeof phone_number_temp1);
  memset(phone_number_temp2,'\0',sizeof phone_number_temp2);
  memset(phone_number_temp3,'\0',sizeof phone_number_temp3);
  osDelay(1);
  memcpy(phone_number_temp1,setting_array+291,3);
  memcpy(phone_number_temp2,setting_array+294,3);
  memcpy(phone_number_temp3,setting_array+297,4);
  phone_part1_temp = atoi(phone_number_temp1)  ;
  phone_part2_temp = atoi(phone_number_temp2)  ;
  phone_part3_temp = atoi(phone_number_temp3)  ;
  EE_WriteVariable(VirtAddVarTab[50],phone_part1_temp );//phone1_1
  osDelay(1);
  EE_WriteVariable(VirtAddVarTab[51],phone_part2_temp);//phone1_2
  osDelay(1);
  EE_WriteVariable(VirtAddVarTab[52],phone_part3_temp );//phone1_3
  osDelay(1);
  phone_part1_temp = 0  ;
  phone_part2_temp = 0  ;
  phone_part3_temp = 0  ;
  
  // phone number 2 end
  // phone number 3
  memset(phone_number_temp1,'\0',sizeof phone_number_temp1);
  memset(phone_number_temp2,'\0',sizeof phone_number_temp2);
  memset(phone_number_temp3,'\0',sizeof phone_number_temp3);
  osDelay(1);
  memcpy(phone_number_temp1,setting_array+303,3);
  memcpy(phone_number_temp2,setting_array+306,3);
  memcpy(phone_number_temp3,setting_array+309,4);
  phone_part1_temp = atoi(phone_number_temp1)  ;
  phone_part2_temp = atoi(phone_number_temp2)  ;
  phone_part3_temp = atoi(phone_number_temp3)  ;
  EE_WriteVariable(VirtAddVarTab[55],phone_part1_temp );//phone1_1
  osDelay(1);
  EE_WriteVariable(VirtAddVarTab[56],phone_part2_temp);//phone1_2
  osDelay(1);
  EE_WriteVariable(VirtAddVarTab[57],phone_part3_temp );//phone1_3
  osDelay(1);
  phone_part1_temp = 0  ;
  phone_part2_temp = 0  ;
  phone_part3_temp = 0  ;
  EE_ReadVariable(VirtAddVarTab[45], &phone1_1);
  EE_ReadVariable(VirtAddVarTab[46], &phone1_2);
  EE_ReadVariable(VirtAddVarTab[47], &phone1_3);
  //EE_ReadVariable(VirtAddVarTab[48], &phone1_acc);
  //EE_ReadVariable(VirtAddVarTab[49], &phone1_pass);
  EE_ReadVariable(VirtAddVarTab[50], &phone2_1);
  EE_ReadVariable(VirtAddVarTab[51], &phone2_2);
  EE_ReadVariable(VirtAddVarTab[52], &phone2_3);
  //EE_ReadVariable(VirtAddVarTab[53], &phone2_acc);
  //EE_ReadVariable(VirtAddVarTab[54], &phone2_pass);
  EE_ReadVariable(VirtAddVarTab[55], &phone3_1);
  EE_ReadVariable(VirtAddVarTab[56], &phone3_2);
  EE_ReadVariable(VirtAddVarTab[57], &phone3_3);
  
  // phone number 3 end
  
  //////////exteracting phone numbers end
  ////// extracting intervals
  // uint8_t temp_interval_hi[3];
  //uint8_t temp_interval_report[5];
  //int temp_interval_hi_int = 0 ,temp_interval_report_int = 0 ;
  memset(temp_interval_hi,'\0',sizeof temp_interval_hi);
  osDelay(5);
  memcpy(temp_interval_hi,setting_array+314,2);
  memcpy(temp_interval_report,setting_array+317,4);
  temp_interval_hi_int = hexstr2dec(temp_interval_hi) ;
  temp_interval_report_int = hexstr2dec(temp_interval_report);
  EE_WriteVariable(VirtAddVarTab[62],temp_interval_report_int); //report interval
  EE_WriteVariable(VirtAddVarTab[63],temp_interval_hi_int ); // hi interval
  osDelay(1);
  EE_ReadVariable(VirtAddVarTab[62], &gsm_interval_report); // report interval
  EE_ReadVariable(VirtAddVarTab[63], &gsm_interval_hi); // hi interval
  
  ////// extracting intervals end
  ///// extracting DOM
  memset(temp_interval_hi,'\0',sizeof temp_interval_hi);
  temp_interval_hi_int = 0;
  memcpy(temp_interval_hi,setting_array+275,2);
  temp_interval_hi_int = hexstr2dec(temp_interval_hi) ;
  EE_WriteVariable(VirtAddVarTab[2],temp_interval_hi_int );//data_op_mode
  osDelay(1);
  EE_ReadVariable(VirtAddVarTab[2], &data_op_mode);
  
  
  
  ///// extracting DOM end
}
//////////////////////////////////convert adc to temp
/*
double resistance = 0 ;
double temp = 0;
double Aa = 0.00076021447 ;
double Bb = 0.00027381013 ;
double Cc = 0.00000009274426173 ;
double channel_voltage= 0 ;
*/
double convert_adc2temp(int adc_val,double ref_vol){
  
  double resistance = 0 ;
  double temp = 0;
  double Aa = 0.00076021447 ;
  double Bb = 0.00027381013 ;
  double Cc = 0.00000009274426173 ;
  double channel_voltage= 0 ;
  
  channel_voltage = (ref_vol) * (((double)adc_val)/4095);
  resistance = 10000 * (1/((3.3/channel_voltage)-1)) ;
  //resistance = 10000 * (1/((3.3/channel_voltage)-1)) ;       //for 2.2 kilo ohm resistor
  //temp = 1/(Aa+(Bb*(log(resistance)))+(Cc*(log((pow(resistance,3)))))) ;
  temp = 1/(Aa+(Bb*(log(resistance)))+(Cc*((pow(log(resistance),3))))) ;
  temp = temp - 273.15 ;
  //return round(temp);
  return temp;
}
double convert_adc2humidity(int adc_val,double ref_vol){
  double adc_correct = 0;
  double voltage0 = 0  ;
  double humidity = 0;
  adc_correct = ((double)adc_val)*1.493;
  voltage0 =((adc_correct/4095)*ref_vol);
  humidity=(voltage0-0.851)/0.03;
  return humidity;
}
///////////////////////////////////
static void MX_USART1_UART_Init(void)
{
  
  /* USER CODE BEGIN USART1_Init 0 */
  
  /* USER CODE END USART1_Init 0 */
  
  LL_USART_InitTypeDef USART_InitStruct = {0};
  
  LL_GPIO_InitTypeDef GPIO_InitStruct = {0};
  
  /* Peripheral clock enable */
  LL_APB1_GRP2_EnableClock(LL_APB1_GRP2_PERIPH_USART1);
  
  LL_AHB1_GRP1_EnableClock(LL_AHB1_GRP1_PERIPH_GPIOA);
  /**USART1 GPIO Configuration
  PA9   ------> USART1_TX
  PA10   ------> USART1_RX
  */
  GPIO_InitStruct.Pin = LL_GPIO_PIN_9;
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
  
  /* USART1_RX Init */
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
  
  /* USART1 interrupt Init */
  NVIC_SetPriority(USART1_IRQn, 0);
  NVIC_EnableIRQ(USART1_IRQn);
  
  /* USER CODE BEGIN USART1_Init 1 */
  
  /* USER CODE END USART1_Init 1 */
  USART_InitStruct.BaudRate = 9600;
  USART_InitStruct.DataWidth = LL_USART_DATAWIDTH_8B;
  USART_InitStruct.StopBits = LL_USART_STOPBITS_1;
  USART_InitStruct.Parity = LL_USART_PARITY_NONE;
  USART_InitStruct.TransferDirection = LL_USART_DIRECTION_TX_RX;
  USART_InitStruct.HardwareFlowControl = LL_USART_HWCONTROL_NONE;
  USART_InitStruct.OverSampling = LL_USART_OVERSAMPLING_16;
  LL_USART_Init(USART1, &USART_InitStruct);
  LL_USART_DisableIT_CTS(USART1);
  LL_USART_EnableOverrunDetect(USART1);
  LL_USART_ConfigAsyncMode(USART1);
  //LL_USART_Enable(USART1);
  LL_USART_EnableIT_IDLE(USART1);
  //LL_USART_ConfigAsyncMode(USART1);
  LL_USART_Enable(USART1);
  LL_USART_EnableDMAReq_RX(USART1);
  LL_DMA_EnableChannel(DMA1, LL_DMA_CHANNEL_3);
  /* USER CODE BEGIN USART1_Init 2 */
  
  /* USER CODE END USART1_Init 2 */
  
}

/**
* @brief USART2 Initialization Function
* @param None
* @retval None
*/
static void MX_USART2_UART_Init(void)
{
  
  /* USER CODE BEGIN USART2_Init 0 */
  
  /* USER CODE END USART2_Init 0 */
  
  LL_USART_InitTypeDef USART_InitStruct = {0};
  
  LL_GPIO_InitTypeDef GPIO_InitStruct = {0};
  
  /* Peripheral clock enable */
  LL_APB1_GRP1_EnableClock(LL_APB1_GRP1_PERIPH_USART2);
  
  LL_AHB1_GRP1_EnableClock(LL_AHB1_GRP1_PERIPH_GPIOA);
  /**USART2 GPIO Configuration
  PA2   ------> USART2_TX
  PA3   ------> USART2_RX
  */
  GPIO_InitStruct.Pin = LL_GPIO_PIN_2;
  GPIO_InitStruct.Mode = LL_GPIO_MODE_ALTERNATE;
  GPIO_InitStruct.Speed = LL_GPIO_SPEED_FREQ_HIGH;
  GPIO_InitStruct.OutputType = LL_GPIO_OUTPUT_PUSHPULL;
  GPIO_InitStruct.Pull = LL_GPIO_PULL_NO;
  GPIO_InitStruct.Alternate = LL_GPIO_AF_1;
  LL_GPIO_Init(GPIOA, &GPIO_InitStruct);
  
  GPIO_InitStruct.Pin = LL_GPIO_PIN_3;
  GPIO_InitStruct.Mode = LL_GPIO_MODE_ALTERNATE;
  GPIO_InitStruct.Speed = LL_GPIO_SPEED_FREQ_HIGH;
  GPIO_InitStruct.OutputType = LL_GPIO_OUTPUT_PUSHPULL;
  GPIO_InitStruct.Pull = LL_GPIO_PULL_NO;
  GPIO_InitStruct.Alternate = LL_GPIO_AF_1;
  LL_GPIO_Init(GPIOA, &GPIO_InitStruct);
  
  /* USART2 DMA Init */
  
  /* USART2_RX Init */
  LL_DMA_SetDataTransferDirection(DMA1, LL_DMA_CHANNEL_5, LL_DMA_DIRECTION_PERIPH_TO_MEMORY);
  
  LL_DMA_SetChannelPriorityLevel(DMA1, LL_DMA_CHANNEL_5, LL_DMA_PRIORITY_LOW);
  
  LL_DMA_SetMode(DMA1, LL_DMA_CHANNEL_5, LL_DMA_MODE_CIRCULAR);
  
  LL_DMA_SetPeriphIncMode(DMA1, LL_DMA_CHANNEL_5, LL_DMA_PERIPH_NOINCREMENT);
  
  LL_DMA_SetMemoryIncMode(DMA1, LL_DMA_CHANNEL_5, LL_DMA_MEMORY_INCREMENT);
  
  LL_DMA_SetPeriphSize(DMA1, LL_DMA_CHANNEL_5, LL_DMA_PDATAALIGN_HALFWORD);
  
  LL_DMA_SetMemorySize(DMA1, LL_DMA_CHANNEL_5, LL_DMA_MDATAALIGN_HALFWORD);
  
  /* USART2 interrupt Init */
  NVIC_SetPriority(USART2_IRQn, 3);
  NVIC_EnableIRQ(USART2_IRQn);
  
  /* USER CODE BEGIN USART2_Init 1 */
  
  /* USER CODE END USART2_Init 1 */
  USART_InitStruct.BaudRate = 9600;
  USART_InitStruct.DataWidth = LL_USART_DATAWIDTH_8B;
  USART_InitStruct.StopBits = LL_USART_STOPBITS_1;
  USART_InitStruct.Parity = LL_USART_PARITY_NONE;
  USART_InitStruct.TransferDirection = LL_USART_DIRECTION_TX_RX;
  USART_InitStruct.HardwareFlowControl = LL_USART_HWCONTROL_NONE;
  USART_InitStruct.OverSampling = LL_USART_OVERSAMPLING_16;
  LL_USART_Init(USART2, &USART_InitStruct);
  LL_USART_DisableIT_CTS(USART2);
  LL_USART_EnableOverrunDetect(USART2);
  LL_USART_ConfigAsyncMode(USART2);
  LL_USART_Enable(USART2);
  /* USER CODE BEGIN USART2_Init 2 */
  USART_InitStruct.BaudRate = 9600;
  USART_InitStruct.DataWidth = LL_USART_DATAWIDTH_8B;
  USART_InitStruct.StopBits = LL_USART_STOPBITS_1;
  USART_InitStruct.Parity = LL_USART_PARITY_NONE;
  USART_InitStruct.TransferDirection = LL_USART_DIRECTION_TX_RX;
  USART_InitStruct.HardwareFlowControl = LL_USART_HWCONTROL_NONE;
  USART_InitStruct.OverSampling = LL_USART_OVERSAMPLING_16;
  LL_USART_Init(USART2, &USART_InitStruct);
  LL_USART_DisableIT_CTS(USART2);
  LL_USART_EnableOverrunDetect(USART2);
  LL_USART_ConfigAsyncMode(USART2);
  LL_USART_EnableIT_IDLE(USART2);
  LL_USART_Enable(USART2);
  LL_USART_EnableDMAReq_RX(USART2);
  LL_DMA_EnableChannel(DMA1, LL_DMA_CHANNEL_5);
  /* USER CODE END USART2_Init 2 */
  
}

//////////////////////////
static void MX_ADC_Init(int a)
{
  
  ADC_ChannelConfTypeDef sConfig;
  
  /**Configure the global features of the ADC (Clock, Resolution, Data Alignment and number of conversion)
  */
  hadc.Instance = ADC1;
  //hadc.Init.ClockPrescaler = ADC_CLOCK_ASYNC_DIV1;
  hadc.Init.ClockPrescaler = ADC_CLOCK_SYNC_PCLK_DIV4  ;
  //hadc.Init.Resolution = ADC_RESOLUTION_10B;
  hadc.Init.Resolution = ADC_RESOLUTION_12B;
  hadc.Init.DataAlign = ADC_DATAALIGN_RIGHT;
  hadc.Init.ScanConvMode = ADC_SCAN_DIRECTION_FORWARD;
  hadc.Init.EOCSelection = ADC_EOC_SINGLE_CONV;
  hadc.Init.LowPowerAutoWait = DISABLE;
  hadc.Init.LowPowerAutoPowerOff = DISABLE;
  hadc.Init.ContinuousConvMode = DISABLE;
  hadc.Init.DiscontinuousConvMode = DISABLE;
  hadc.Init.ExternalTrigConv = ADC_SOFTWARE_START;
  hadc.Init.ExternalTrigConvEdge = ADC_EXTERNALTRIGCONVEDGE_NONE;
  hadc.Init.DMAContinuousRequests = DISABLE;
  hadc.Init.Overrun = ADC_OVR_DATA_PRESERVED;
  // hadc.Instance->DIFSEL = 0;
  if (HAL_ADC_Init(&hadc) != HAL_OK)
  {
    Error_Handler();
  }
  
  /**Configure for the selected ADC regular channel to be converted.
  */
  if(a==0){
    sConfig.Channel = ADC_CHANNEL_0;
    sConfig.Rank = a;
    //sConfig.SamplingTime = ADC_SAMPLETIME_1CYCLE_5;
    //sConfig.SamplingTime =  ADC_SAMPLETIME_13CYCLES_5;
    sConfig.SamplingTime = ADC_SAMPLETIME_28CYCLES_5  ;
    if (HAL_ADC_ConfigChannel(&hadc, &sConfig) != HAL_OK)
    {
      Error_Handler();
    }
  }
  /**Configure for the selected ADC regular channel to be converted.
  */
  if(a==1){
    sConfig.Channel = ADC_CHANNEL_1;
    sConfig.Rank = a;
    sConfig.SamplingTime = ADC_SAMPLETIME_1CYCLE_5;
    // sConfig.SamplingTime =  ADC_SAMPLETIME_13CYCLES_5;
    //sConfig.SamplingTime = ADC_SAMPLETIME_28CYCLES_5  ;
    if (HAL_ADC_ConfigChannel(&hadc, &sConfig) != HAL_OK)
    {
      Error_Handler();
    }
  }
  if(a==2){
    sConfig.Channel = ADC_CHANNEL_2;
    sConfig.Rank = a;
    sConfig.SamplingTime = ADC_SAMPLETIME_1CYCLE_5;
    //sConfig.SamplingTime =  ADC_SAMPLETIME_13CYCLES_5;
    //sConfig.SamplingTime = ADC_SAMPLETIME_28CYCLES_5  ;
    if (HAL_ADC_ConfigChannel(&hadc, &sConfig) != HAL_OK)
    {
      Error_Handler();
    }
  }
  if(a==3){
    sConfig.Channel = ADC_CHANNEL_3;
    sConfig.Rank = a;
    sConfig.SamplingTime = ADC_SAMPLETIME_1CYCLE_5;
    // sConfig.SamplingTime =  ADC_SAMPLETIME_13CYCLES_5;
    //sConfig.SamplingTime = ADC_SAMPLETIME_28CYCLES_5  ;
    if (HAL_ADC_ConfigChannel(&hadc, &sConfig) != HAL_OK)
    {
      Error_Handler();
    }
  }
  if(a==4){
    sConfig.Channel = ADC_CHANNEL_4;
    sConfig.Rank = a;
    sConfig.SamplingTime = ADC_SAMPLETIME_1CYCLE_5;
    //sConfig.SamplingTime =  ADC_SAMPLETIME_13CYCLES_5;
    //sConfig.SamplingTime = ADC_SAMPLETIME_28CYCLES_5  ;
    if (HAL_ADC_ConfigChannel(&hadc, &sConfig) != HAL_OK)
    {
      Error_Handler();
    }
  }
  if(a==5){
    sConfig.Channel = ADC_CHANNEL_5;
    sConfig.Rank = a;
    sConfig.SamplingTime = ADC_SAMPLETIME_1CYCLE_5;
    //sConfig.SamplingTime =  ADC_SAMPLETIME_13CYCLES_5;
    // sConfig.SamplingTime = ADC_SAMPLETIME_28CYCLES_5  ;
    if (HAL_ADC_ConfigChannel(&hadc, &sConfig) != HAL_OK)
    {
      Error_Handler();
    }
  }
  ////////////////////////////////////////////////////////////
  if(a==6){
    sConfig.Channel = ADC_CHANNEL_6;
    sConfig.Rank = a;
    sConfig.SamplingTime = ADC_SAMPLETIME_1CYCLE_5;
    //sConfig.SamplingTime =  ADC_SAMPLETIME_13CYCLES_5;
    //sConfig.SamplingTime = ADC_SAMPLETIME_28CYCLES_5  ;
    if (HAL_ADC_ConfigChannel(&hadc, &sConfig) != HAL_OK)
    {
      Error_Handler();
    }
  }
  //////////////////////////////////////////////////////////
  if(a==7){
    sConfig.Channel = ADC_CHANNEL_7;
    sConfig.Rank = a;
    sConfig.SamplingTime = ADC_SAMPLETIME_1CYCLE_5;
    //sConfig.SamplingTime =  ADC_SAMPLETIME_13CYCLES_5;
    //sConfig.SamplingTime = ADC_SAMPLETIME_28CYCLES_5  ;
    if (HAL_ADC_ConfigChannel(&hadc, &sConfig) != HAL_OK)
    {
      Error_Handler();
    }
  }
  /////////////////////////////////////////////////////////
  if(a==8){
    sConfig.Channel = ADC_CHANNEL_8;
    sConfig.Rank = a;
    sConfig.SamplingTime = ADC_SAMPLETIME_1CYCLE_5;
    //sConfig.SamplingTime =  ADC_SAMPLETIME_13CYCLES_5;
    // sConfig.SamplingTime = ADC_SAMPLETIME_28CYCLES_5  ;
    if (HAL_ADC_ConfigChannel(&hadc, &sConfig) != HAL_OK)
    {
      Error_Handler();
    }
  }
  ////////////////////////////////////////////////////////
  if(a==9){
    sConfig.Channel = ADC_CHANNEL_9;
    sConfig.Rank = a;
    sConfig.SamplingTime = ADC_SAMPLETIME_1CYCLE_5;
    //sConfig.SamplingTime =  ADC_SAMPLETIME_13CYCLES_5;
    // sConfig.SamplingTime = ADC_SAMPLETIME_28CYCLES_5  ;
    if (HAL_ADC_ConfigChannel(&hadc, &sConfig) != HAL_OK)
    {
      Error_Handler();
    }
  }
  //////////////////////////////////////////////////////////
  if(a==10){
    sConfig.Channel = ADC_CHANNEL_10;
    sConfig.Rank = a;
    sConfig.SamplingTime = ADC_SAMPLETIME_1CYCLE_5;
    //sConfig.SamplingTime =  ADC_SAMPLETIME_13CYCLES_5;
    //sConfig.SamplingTime = ADC_SAMPLETIME_28CYCLES_5  ;
    if (HAL_ADC_ConfigChannel(&hadc, &sConfig) != HAL_OK)
    {
      Error_Handler();
    }
  }
  if(a==11){
    sConfig.Channel = ADC_CHANNEL_11;
    sConfig.Rank = a;
    // sConfig.SamplingTime = ADC_SAMPLETIME_1CYCLE_5;
    //sConfig.SamplingTime =  ADC_SAMPLETIME_13CYCLES_5;
    sConfig.SamplingTime = ADC_SAMPLETIME_28CYCLES_5  ;
    if (HAL_ADC_ConfigChannel(&hadc, &sConfig) != HAL_OK)
    {
      Error_Handler();
    }
  }
  if(a==12){
    sConfig.Channel = ADC_CHANNEL_12;
    sConfig.Rank = a;
    //sConfig.SamplingTime = ADC_SAMPLETIME_1CYCLE_5;
    //sConfig.SamplingTime =  ADC_SAMPLETIME_13CYCLES_5;
    sConfig.SamplingTime = ADC_SAMPLETIME_28CYCLES_5 ;
    //  sConfig.SamplingTime =  ADC_SAMPLETIME_239CYCLES_5;
    if (HAL_ADC_ConfigChannel(&hadc, &sConfig) != HAL_OK)
    {
      Error_Handler();
    }
  }
  if(a==13){
    sConfig.Channel = ADC_CHANNEL_13;
    sConfig.Rank = a;
    // sConfig.SamplingTime = ADC_SAMPLETIME_1CYCLE_5;
    //sConfig.SamplingTime =  ADC_SAMPLETIME_13CYCLES_5;
    sConfig.SamplingTime = ADC_SAMPLETIME_28CYCLES_5  ;
    if (HAL_ADC_ConfigChannel(&hadc, &sConfig) != HAL_OK)
    {
      Error_Handler();
    }
  }
  if(a==14){
    sConfig.Channel = ADC_CHANNEL_14;
    sConfig.Rank = a;
    sConfig.SamplingTime = ADC_SAMPLETIME_1CYCLE_5;
    //sConfig.SamplingTime =  ADC_SAMPLETIME_13CYCLES_5;
    //sConfig.SamplingTime = ADC_SAMPLETIME_28CYCLES_5  ;
    if (HAL_ADC_ConfigChannel(&hadc, &sConfig) != HAL_OK)
    {
      Error_Handler();
    }
  }
  if(a==15){
    sConfig.Channel = ADC_CHANNEL_15;
    sConfig.Rank = a;
    //sConfig.SamplingTime = ADC_SAMPLETIME_1CYCLE_5;
    sConfig.SamplingTime =  ADC_SAMPLETIME_13CYCLES_5;
    //sConfig.SamplingTime = ADC_SAMPLETIME_28CYCLES_5  ;
    if (HAL_ADC_ConfigChannel(&hadc, &sConfig) != HAL_OK)
    {
      Error_Handler();
    }
  }
  if(a==16){
    sConfig.Channel = ADC_CHANNEL_16;
    sConfig.Rank = a;
    //sConfig.SamplingTime = ADC_SAMPLETIME_1CYCLE_5;
    sConfig.SamplingTime =  ADC_SAMPLETIME_13CYCLES_5;
    // sConfig.SamplingTime = ADC_SAMPLETIME_28CYCLES_5  ;
    if (HAL_ADC_ConfigChannel(&hadc, &sConfig) != HAL_OK)
    {
      Error_Handler();
    }
  }
  if(a==17){
    sConfig.Channel = ADC_CHANNEL_17;
    sConfig.Rank = a;
    //sConfig.SamplingTime = ADC_SAMPLETIME_1CYCLE_5;
    // sConfig.SamplingTime =  ADC_SAMPLETIME_13CYCLES_5;
    sConfig.SamplingTime = ADC_SAMPLETIME_41CYCLES_5  ;
    if (HAL_ADC_ConfigChannel(&hadc, &sConfig) != HAL_OK)
    {
      Error_Handler();
    }
  }
  
  ////////////////////////////////////////////////////////////
}
/////////////////////////
static void MX_RTC_Init(void)
{
  
  /* USER CODE BEGIN RTC_Init 0 */
  
  /* USER CODE END RTC_Init 0 */
  
  RTC_TimeTypeDef sTime = {0};
  RTC_DateTypeDef sDate = {0};
  
  /* USER CODE BEGIN RTC_Init 1 */
  
  /* USER CODE END RTC_Init 1 */
  /**Initialize RTC Only
  */
  hrtc.Instance = RTC;
  hrtc.Init.HourFormat = RTC_HOURFORMAT_24;
  hrtc.Init.AsynchPrediv = 127;
  hrtc.Init.SynchPrediv = 255;
  hrtc.Init.OutPut = RTC_OUTPUT_DISABLE;
  hrtc.Init.OutPutPolarity = RTC_OUTPUT_POLARITY_HIGH;
  hrtc.Init.OutPutType = RTC_OUTPUT_TYPE_OPENDRAIN;
  if (HAL_RTC_Init(&hrtc) != HAL_OK)
  {
    Error_Handler();
  }
  
  /* USER CODE BEGIN Check_RTC_BKUP */
  
  /* USER CODE END Check_RTC_BKUP */
  
  /**Initialize RTC and set the Time and Date
  */
  //sTime.Hours = 0x0;
  //sTime.Minutes = 0x0;
  //sTime.Seconds = 0x0;
  //sTime.DayLightSaving = RTC_DAYLIGHTSAVING_NONE;
  //sTime.StoreOperation = RTC_STOREOPERATION_RESET;
  //if (HAL_RTC_SetTime(&hrtc, &sTime, RTC_FORMAT_BCD) != HAL_OK)
  //{
  //  Error_Handler();
  //}
  //sDate.WeekDay = RTC_WEEKDAY_SATURDAY;
  //sDate.Month = RTC_MONTH_DECEMBER;
  //sDate.Date = 0x23;
  //sDate.Year = 0x18;
  
  ///if (HAL_RTC_SetDate(&hrtc, &sDate, RTC_FORMAT_BCD) != HAL_OK)
  //{
  // Error_Handler();
  //}
  /* USER CODE BEGIN RTC_Init 2 */
  
  /* USER CODE END RTC_Init 2 */
  
}

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
* @brief  The application entry point.
* @retval int
*/
int main(void)
{
  /* USER CODE BEGIN 1 */
  
  
  
  
  /* USER CODE END 1 */
  
  
  /* MCU Configuration--------------------------------------------------------*/
  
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
  MX_USART2_UART_Init();
  MX_RTC_Init();
  /* USER CODE BEGIN 2 */
  HAL_FLASH_Unlock();
  EE_Init();
  Device_Init();
  
  // EE_ReadVariable(VirtAddVarTab[40], &error_handler_bit); // this is used for error handling remember
  // remember to cut the power to sim800 for a few seconds to make sure it powers of;
  ////
  ////
  HAL_GPIO_WritePin(LM2576_RESET_GPIO_Port, LM2576_RESET_Pin, GPIO_PIN_RESET);
  HAL_Delay(4000);
  HAL_GPIO_WritePin(LM2576_RESET_GPIO_Port, LM2576_RESET_Pin, GPIO_PIN_SET);
  HAL_Delay(4000);
  //HAL_GPIO_WritePin(GPIOB, LM2576_RESET_Pin, GPIO_PIN_RESET);
  //HAL_Delay(2000);
  //HAL_GPIO_WritePin(GPIOB, LM2576_RESET_Pin, GPIO_PIN_SET);
  //HAL_Delay(2000);
  ////  lm2596 power cut end
  /*
  if(error_handler_bit == 0){
  gsm_init_result = Sim800_Power(0); // comment for diagnoses & uncomment for network run
  HAL_Delay(100);
  gsm_init_result=GSM_Init(0);        // comment for diagnoses & uncomment for network run
  HAL_Delay(2000);
  GSM_data_counter = 0;
}else if(error_handler_bit == 1){
  gsm_init_result = Sim800_Power(0); // comment for diagnoses & uncomment for network run
  HAL_Delay(1000);
  gsm_init_result = Sim800_Power(0); // comment for diagnoses & uncomment for network run
  HAL_Delay(100);
  gsm_init_result=GSM_Init(0);        // comment for diagnoses & uncomment for network run
  HAL_Delay(2000);
  GSM_data_counter = 0;
  error_handler_bit = 0 ;
  EE_WriteVariable(VirtAddVarTab[40],error_handler_bit );//for error handling
  
  
  
}
  */
  gsm_init_result = Sim800_Power(0); // comment for diagnoses & uncomment for network run
  HAL_Delay(100);
  gsm_init_result=GSM_Init(0);        // comment for diagnoses & uncomment for network run
  HAL_Delay(2000);
  GSM_data_counter = 0;
  counter_hi = 0;
  system_complete_reset_timer = 0 ;
  counter_GPS = 0;
  counter_signal_quality = 0;
  counter_funds = 0;
  ////just for test
  
  ////end just for test
  
  // RTC_SET_TIME_DATE();
  //
  
  // HAL_Delay(100);
  
  /* USER CODE END 2 */
  
  /* Create the mutex(es) */
  /* definition and creation of Mutex_Data1 */
  osMutexDef(Mutex_Data1);
  Mutex_Data1Handle = osMutexCreate(osMutex(Mutex_Data1));
  
  /* definition and creation of Mutex_Data2 */
  osMutexDef(Mutex_Data2);
  Mutex_Data2Handle = osMutexCreate(osMutex(Mutex_Data2));
  
  /* USER CODE BEGIN RTOS_MUTEX */
  /* add mutexes, ... */
  /* USER CODE END RTOS_MUTEX */
  
  /* USER CODE BEGIN RTOS_SEMAPHORES */
  /* add semaphores, ... */
  /* USER CODE END RTOS_SEMAPHORES */
  
  /* USER CODE BEGIN RTOS_TIMERS */
  /* start timers, add new ones, ... */
  /* USER CODE END RTOS_TIMERS */
  
  /* USER CODE BEGIN RTOS_QUEUES */
  /* add queues, ... */
  /* USER CODE END RTOS_QUEUES */
  
  /* Create the thread(s) */
  /* definition and creation of Task1 */
  osThreadDef(Task1, UiTask, osPriorityNormal, 0, 192);
  Task1Handle = osThreadCreate(osThread(Task1), NULL);
  
  /* definition and creation of Task2 */
  osThreadDef(Task2, GSMTask, osPriorityIdle, 0, 256);
  Task2Handle = osThreadCreate(osThread(Task2), NULL);
  
  /* definition and creation of Task3 */
  osThreadDef(Task3, SensorTask, osPriorityIdle, 0, 192);
  Task3Handle = osThreadCreate(osThread(Task3), NULL);
  
  /* USER CODE BEGIN RTOS_THREADS */
  
  /* add threads, ... */
  /* USER CODE END RTOS_THREADS */
  
  /* Start scheduler */
  osKernelStart();
  
  /* We should never get here as control is now taken by the scheduler */
  
  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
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
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};
  RCC_PeriphCLKInitTypeDef PeriphClkInit = {0};
  
  /** Configure LSE Drive Capability 
  */
  HAL_PWR_EnableBkUpAccess();
  __HAL_RCC_LSEDRIVE_CONFIG(RCC_LSEDRIVE_HIGH);
  /** Initializes the CPU, AHB and APB busses clocks 
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI14|RCC_OSCILLATORTYPE_HSE
    |RCC_OSCILLATORTYPE_LSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.LSEState = RCC_LSE_ON;
  RCC_OscInitStruct.HSI14State = RCC_HSI14_ON;
  RCC_OscInitStruct.HSI14CalibrationValue = 16;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL3;
  RCC_OscInitStruct.PLL.PREDIV = RCC_PREDIV_DIV1;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }
  /** Initializes the CPU, AHB and APB busses clocks 
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
    |RCC_CLOCKTYPE_PCLK1;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  
  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_1) != HAL_OK)
  {
    Error_Handler();
  }
  PeriphClkInit.PeriphClockSelection = RCC_PERIPHCLK_USART1|RCC_PERIPHCLK_RTC;
  PeriphClkInit.Usart1ClockSelection = RCC_USART1CLKSOURCE_PCLK1;
  PeriphClkInit.RTCClockSelection = RCC_RTCCLKSOURCE_LSE;
  if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInit) != HAL_OK)
  {
    Error_Handler();
  }
  /** Enables the Clock Security System 
  */
  HAL_RCC_EnableCSS();
}


/** 
* Enable DMA controller clock
*/
static void MX_DMA_Init(void) 
{
  
  /* Init with LL driver */
  /* DMA controller clock enable */
  LL_AHB1_GRP1_EnableClock(LL_AHB1_GRP1_PERIPH_DMA1);
  
  /* DMA interrupt init */
  /* DMA1_Channel2_3_IRQn interrupt configuration */
  NVIC_SetPriority(DMA1_Channel2_3_IRQn, 3);
  NVIC_EnableIRQ(DMA1_Channel2_3_IRQn);
  /* DMA1_Channel4_5_IRQn interrupt configuration */
  NVIC_SetPriority(DMA1_Channel4_5_IRQn, 3);
  NVIC_EnableIRQ(DMA1_Channel4_5_IRQn);
  
}

/**
* @brief GPIO Initialization Function
* @param None
* @retval None
*/
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  
  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOF_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();
  __HAL_RCC_GPIOD_CLK_ENABLE();
  
  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOA, USART2_DIR_Pin|E_Pin|A_Pin|D_Pin 
                    |SEL1_Pin|RELAY4_Pin|ALARM_PIN_Pin, GPIO_PIN_RESET);
  
  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(SEL3_GPIO_Port, SEL3_Pin, GPIO_PIN_RESET);
  
  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOC, DP_Pin|SEL2_Pin|TAB3_Pin|RELAY2_Pin 
                    |RELAY3_Pin, GPIO_PIN_RESET);
  
  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, C_Pin|F_Pin|G_Pin|B_Pin 
                    |SEL4_Pin|RELAY1_Pin|LEFT_KEY_Pin|TAB1_Pin 
                      |TAB2_Pin|POWER_KEY_SIM_Pin, GPIO_PIN_RESET);
  
  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(LM2576_RESET_GPIO_Port, LM2576_RESET_Pin, GPIO_PIN_SET);
  
  /*Configure GPIO pins : UP_KEY_Pin SET_KEY_Pin RIGHT_KEY_Pin */
  GPIO_InitStruct.Pin = UP_KEY_Pin|SET_KEY_Pin|RIGHT_KEY_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLDOWN;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);
  
  /*Configure GPIO pins : USART2_DIR_Pin E_Pin A_Pin D_Pin 
  SEL1_Pin RELAY4_Pin ALARM_PIN_Pin */
  GPIO_InitStruct.Pin = USART2_DIR_Pin|E_Pin|A_Pin|D_Pin 
    |SEL1_Pin|RELAY4_Pin|ALARM_PIN_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
  
  /*Configure GPIO pin : SEL3_Pin */
  GPIO_InitStruct.Pin = SEL3_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(SEL3_GPIO_Port, &GPIO_InitStruct);
  
  /*Configure GPIO pin : DOWN_KEY_Pin */
  GPIO_InitStruct.Pin = DOWN_KEY_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLDOWN;
  HAL_GPIO_Init(DOWN_KEY_GPIO_Port, &GPIO_InitStruct);
  
  /*Configure GPIO pins : DP_Pin SEL2_Pin TAB3_Pin RELAY2_Pin 
  RELAY3_Pin */
  GPIO_InitStruct.Pin = DP_Pin|SEL2_Pin|TAB3_Pin|RELAY2_Pin 
    |RELAY3_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);
  
  /*Configure GPIO pins : C_Pin F_Pin G_Pin B_Pin 
  SEL4_Pin RELAY1_Pin TAB1_Pin TAB2_Pin 
  LM2576_RESET_Pin POWER_KEY_SIM_Pin */
  GPIO_InitStruct.Pin = C_Pin|F_Pin|G_Pin|B_Pin 
    |SEL4_Pin|RELAY1_Pin|TAB1_Pin|TAB2_Pin 
      |LM2576_RESET_Pin|POWER_KEY_SIM_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
  
  /*Configure GPIO pin : LEFT_KEY_Pin */
  GPIO_InitStruct.Pin = LEFT_KEY_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_PULLDOWN;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(LEFT_KEY_GPIO_Port, &GPIO_InitStruct);
  
  /*Configure GPIO pins : PA8 PA12 */
  GPIO_InitStruct.Pin = GPIO_PIN_8|GPIO_PIN_12;
  GPIO_InitStruct.Mode = GPIO_MODE_ANALOG;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
  
  /*Configure GPIO pins : PF6 PF7 */
  GPIO_InitStruct.Pin = GPIO_PIN_6|GPIO_PIN_7;
  GPIO_InitStruct.Mode = GPIO_MODE_ANALOG;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOF, &GPIO_InitStruct);
  
  /*Configure GPIO pins : PC10 PC11 PC12 */
  GPIO_InitStruct.Pin = GPIO_PIN_10|GPIO_PIN_11|GPIO_PIN_12;
  GPIO_InitStruct.Mode = GPIO_MODE_ANALOG;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);
  
  /*Configure GPIO pin : DETECT2_Pin */
  GPIO_InitStruct.Pin = DETECT2_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(DETECT2_GPIO_Port, &GPIO_InitStruct);
  
  /*Configure GPIO pin : DETECT1_Pin */
  GPIO_InitStruct.Pin = DETECT1_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(DETECT1_GPIO_Port, &GPIO_InitStruct);
  
  /*Configure GPIO pins : PB4 PB8 PB9 */
  GPIO_InitStruct.Pin = GPIO_PIN_4|GPIO_PIN_8|GPIO_PIN_9;
  GPIO_InitStruct.Mode = GPIO_MODE_ANALOG;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
  
  /*Configure GPIO pin : DETECT3_Pin */
  GPIO_InitStruct.Pin = DETECT3_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(DETECT3_GPIO_Port, &GPIO_InitStruct);
  
}

/* USER CODE BEGIN 4 */
////////////////////////////////////////// initializing the sim800 function
int GSM_Init(int os){
  int init_step=0 ;
  uint8_t COM4[32];
  uint8_t COM5[15];
  uint8_t COM6[15];
  uint8_t COM15[15];
  ///////////////////////////////
  uint8_t gsm_response_error[6];
  uint8_t gsm_response_init[3];
  uint8_t gsm_response_init1[3];
  ///////////////////////////////
  uint8_t gsm_response_registration[11];
  ///////////////////////////////
  uint8_t gsm_response_signal_q[10];
  uint8_t gsm_response_signal_q1[5];
  //uint8_t gsm_response_signal1[3];
  ///////////////////////////////
  uint8_t gsm_response_sapbr[31];
  uint8_t gsm_response_sapbr1[4];
  uint8_t gsm_response_sapbr2[7];
  ///////////////////////////////
  uint8_t creg[11] = "+CREG: 0,1" ;
  uint8_t creg1[11] = "+CREG: 0,5";
  ///////////////////////////////
  uint8_t csq[5]=  "+CSQ";
  ///////////////////////////////
  uint8_t sapbr[7]="+SAPBR" ;
  uint8_t error[6]="ERROR";
  ///////////////////////////////
  int csq_int;
  ///////////////////////////////
  int sapbr_int;
  int reset_response=0;
  int reg_response = 0;
  if(os == 0){
    HAL_GPIO_WritePin(GPIOF,SEL3_Pin,GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOA,SEL1_Pin,GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOB,SEL4_Pin,GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOC,SEL2_Pin,GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOB,0x405, GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOA,0x06<<4, GPIO_PIN_SET);
  }
  ///////////////////////////////
  usart_transmit_data("AT\r\n", 4);
  if(os == 0){
    HAL_Delay(500);
  }
  else{
    osDelay(500);
  }
  
  while(init_step<11){
    ///////init seven segment
    
    /////////////////////
    if(init_step==0){
      usart_transmit_data("AT\r\n", 4);
      //  HAL_Delay(200);//500
      if(os == 0){
        HAL_Delay(200);//500
      }
      else{
        osDelay(200);
      }
      memcpy(gsm_response_init,dma_rx_buff+5,2);
      memcpy(gsm_response_init1,dma_rx_buff+2,2);
      if(strcmp(ok,gsm_response_init)==0 || strcmp(ok,gsm_response_init1)==0 ){
        init_step=1;
      }else{
        init_step = 0;
        memset(gsm_response_init, '\0', sizeof(gsm_response_init));
        memset(gsm_response_init1, '\0', sizeof(gsm_response_init1));
      }
    }
    //////////////////////
    if(init_step==1){
      usart_transmit_data("AT\r\n", 4);
      //HAL_Delay(200);//500
      if(os == 0){
        HAL_Delay(200);//500
      }
      else{
        osDelay(200);
      }
      memcpy(gsm_response_init,dma_rx_buff+5,2);
      memcpy(gsm_response_init1,dma_rx_buff+2,2);
      if(strcmp(ok,gsm_response_init)==0 || strcmp(ok,gsm_response_init1)==0){
        init_step=2;
      }else{
        init_step = 1;
        memset(gsm_response_init, '\0', sizeof(gsm_response_init));
        memset(gsm_response_init1, '\0', sizeof(gsm_response_init1));
      }
    }
    ///////////////////////
    if(init_step==2){
      usart_transmit_data("AT\r\n", 4);
      //HAL_Delay(200); //500
      if(os == 0){
        HAL_Delay(200);//500
      }
      else{
        osDelay(200);
      }
      memcpy(gsm_response_init,dma_rx_buff+5,2);
      memcpy(gsm_response_init1,dma_rx_buff+2,2);
      if(strcmp(ok,gsm_response_init)==0 || strcmp(ok,gsm_response_init1)==0){
        init_step=3;
      }else{
        init_step = 2;
        memset(gsm_response_init, '\0', sizeof(gsm_response_init));
        memset(gsm_response_init1, '\0', sizeof(gsm_response_init1));
      }
    }
    ///////////////////////
    if(init_step==3){
      usart_transmit_data("ATE0\r\n", 6);
      // HAL_Delay(200);//500
      if(os == 0){
        HAL_Delay(200);//500
      }
      else{
        osDelay(200);
      }
      memcpy(gsm_response_init,dma_rx_buff+2,2);
      memcpy(gsm_response_init1,dma_rx_buff+5,2);
      if(strcmp(ok,gsm_response_init)==0 || strcmp(ok,gsm_response_init1)==0){
        init_step=4;
      }else{
        init_step = 3;
        memset(gsm_response_init, '\0', sizeof(gsm_response_init));
        memset(gsm_response_init1, '\0', sizeof(gsm_response_init1));
      }
    }
    ///////////////////////
    if(init_step ==4){
      memset(gsm_response_error, '\0', sizeof(gsm_response_error));
      usart_transmit_data("AT+CCID\r\n", 9);
      // HAL_Delay(300);//500
      if(os == 0){
        HAL_Delay(300);//500
      }
      else{
        osDelay(300);
      }
      memcpy(gsm_response_error,dma_rx_buff+2,5);
      if(os == 0){
        HAL_Delay(2);//500
      }
      else{
        osDelay(2);
      }// HAL_Delay(1);
      if(strcmp(error,gsm_response_error)==0){
        sim_card_flag = 0 ;
        init_step = 11;
        
        
        
      }else{
        sim_card_flag = 1 ;
        init_step =5;
      }
    }
    ///////////////////////
    if(init_step==5){
      usart_transmit_data("AT+CREG?\r\n", 10);
      //HAL_Delay(1000); //1500
      if(os == 0){
        HAL_Delay(1000);//500
      }
      else{
        osDelay(1000);
      }
      memcpy(gsm_response_registration,dma_rx_buff+2,10);
      if(strcmp(creg,gsm_response_registration)==0 || strcmp(creg1,gsm_response_registration)==0){
        init_step=6;
      }else{
        if(reg_response <20){
          reg_response ++ ;
          //  HAL_Delay(500);
          if(os == 0){
            HAL_Delay(500);//500
          }
          else{
            osDelay(500);
          }
          init_step = 3;
          memset(gsm_response_init, '\0', sizeof(gsm_response_init));
          memset(gsm_response_init1, '\0', sizeof(gsm_response_init1));
          memset(gsm_response_registration, '\0', sizeof(gsm_response_registration));
        }else{
          reg_response = 0;
          init_step = 1;
          memset(gsm_response_registration, '\0', sizeof(gsm_response_registration));
          memset(gsm_response_init, '\0', sizeof(gsm_response_init));
          memset(gsm_response_init1, '\0', sizeof(gsm_response_init1));
          reset_response=Sim800_Reset1(os);
        }
      }
    }
    ///////////////////////
    if(init_step==6){
      usart_transmit_data("AT+CSQ\r\n", 9);
      // HAL_Delay(200);//
      if(os == 0){
        HAL_Delay(200);//500
      }
      else{
        osDelay(200);
      }
      memcpy(gsm_response_signal_q,dma_rx_buff+2,10);
      memcpy(gsm_response_signal_q1,gsm_response_signal_q,4);
      memcpy(gsm_response_signal1,gsm_response_signal_q+6,2);
      csq_int = myAtoi(gsm_response_signal1);
      if(strcmp((char *)csq,gsm_response_signal_q)==0 || csq_int > 2 ){
        usart_transmit_data("AT+CSMP=17,167,0,0\r\n",20);
        //HAL_Delay(200);//500
        if(os == 0){
          HAL_Delay(200);//500
        }
        else{
          osDelay(200);
        }
        init_step=7;
      }else{
        init_step = 3;
        memset(gsm_response_registration, '\0', sizeof(gsm_response_registration));
        memset(gsm_response_signal_q, '\0', sizeof(gsm_response_signal_q));
        memset(gsm_response_signal_q1, '\0', sizeof(gsm_response_signal_q1));
        memset(gsm_response_signal1, '\0', sizeof(gsm_response_signal1));
      }
    }
    ////////////////////////////////////////////////////
    if(init_step==7){
      usart_transmit_data("AT+CMGF=1\r\n", 11);
      // HAL_Delay(200);//500
      if(os == 0){
        HAL_Delay(200);//500
      }
      else{
        osDelay(200);
      }
      memcpy(gsm_response_init,dma_rx_buff+5,2);
      memcpy(gsm_response_init1,dma_rx_buff+2,2);
      if(strcmp(ok,gsm_response_init)==0 || strcmp(ok,gsm_response_init1)==0){
        usart_transmit_data("AT+CNMI=1,2,0,0,0\r\n",19);
        //   HAL_Delay(200);//500
        if(os == 0){
          HAL_Delay(200);//500
        }
        else{
          osDelay(200);
        }
        init_step=8;
      }else{
        init_step = 5;
        memset(gsm_response_init, '\0', sizeof(gsm_response_init));
        memset(gsm_response_init1, '\0', sizeof(gsm_response_init1));
      }
    }
    ////////////////////////////////////////////////////
    if(init_step==8){
      //HAL_Delay(100);
      if(os == 0){
        HAL_Delay(100);//500
      }
      else{
        osDelay(100);
      }
      sprintf((char*)COM4,"AT+SAPBR=3,1,\"Contype\",\"GPRS\"\r\n");
      //sets the connection type to gprs
      usart_transmit_data(COM4, (sizeof(COM4)-1));
      // HAL_Delay(500);
      if(os == 0){
        HAL_Delay(500);//500
      }
      else{
        osDelay(500);
      }
      memcpy(gsm_response_init,dma_rx_buff+5,2);
      memcpy(gsm_response_init1,dma_rx_buff+2,2);
      if(strcmp(ok,gsm_response_init)==0 || strcmp(ok,gsm_response_init1)==0){
        init_step=11;
        HAL_GPIO_WritePin(GPIOF,SEL3_Pin,GPIO_PIN_RESET);
        HAL_GPIO_WritePin(GPIOA,SEL1_Pin,GPIO_PIN_RESET);
        HAL_GPIO_WritePin(GPIOB,SEL4_Pin,GPIO_PIN_RESET);
        HAL_GPIO_WritePin(GPIOC,SEL2_Pin,GPIO_PIN_RESET);
        HAL_GPIO_WritePin(GPIOB,0x407, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(GPIOA,0x07<<4, GPIO_PIN_RESET);
      }else{
        init_step = 8;
        memset(gsm_response_init, '\0', sizeof(gsm_response_init));
        memset(gsm_response_init1, '\0', sizeof(gsm_response_init1));
      }
    }
    ///////////////////////////////////////////////////////
    if(init_step==9){
      if(init_problem_counter > 40){
        SCB->AIRCR = 0x05fa0004;    // System RESET!!
      }
      sprintf((char*)COM5,"AT+SAPBR=1,1\r\n"); //makes a gprs connection
      usart_transmit_data(COM5, (sizeof(COM5)-1));
      //HAL_Delay(3000);
      if(os == 0){
        HAL_Delay(3000);//500
      }
      else{
        osDelay(3000);
      }
      memcpy(gsm_response_init,dma_rx_buff+5,2);
      memcpy(gsm_response_init1,dma_rx_buff+2,2);
      if(strcmp(ok,gsm_response_init)==0 || strcmp(ok,gsm_response_init1)==0){
        init_step=10;
      }else{
        init_step = 7;
        sprintf((char*)COM15,"AT+SAPBR=0,1\r\n");           //disconnects the gprs
        usart_transmit_data(COM15, (sizeof(COM15)-1)) ;
        // HAL_Delay(500);
        if(os == 0){
          HAL_Delay(500);//500
        }
        else{
          osDelay(500);
        }
        memset(gsm_response_init, '\0', sizeof(gsm_response_init));
        memset(gsm_response_init1, '\0', sizeof(gsm_response_init1));
      }
    }
    ///////////////////////////////////////////////////////
    if(init_step==10){
      sprintf((char*)COM6,"AT+SAPBR=2,1\r\n");           //checks the connection stat
      usart_transmit_data(COM6, (sizeof(COM6)-1));
      //HAL_Delay(2000);
      if(os == 0){
        HAL_Delay(2000);//500
      }
      else{
        osDelay(2000);
      }
      memcpy(gsm_response_sapbr,dma_rx_buff+2,31);
      memcpy(gsm_response_sapbr1,gsm_response_sapbr+13,1);
      memcpy(gsm_response_sapbr2,gsm_response_sapbr,6);
      if(strcmp(sapbr,gsm_response_sapbr2)==0){
        sapbr_int = myAtoi(gsm_response_sapbr1);
        if(sapbr_int!= 0 ){
          HAL_GPIO_WritePin(GPIOF,SEL3_Pin,GPIO_PIN_RESET);
          HAL_GPIO_WritePin(GPIOA,SEL1_Pin,GPIO_PIN_RESET);
          HAL_GPIO_WritePin(GPIOB,SEL4_Pin,GPIO_PIN_RESET);
          HAL_GPIO_WritePin(GPIOC,SEL2_Pin,GPIO_PIN_RESET);
          HAL_GPIO_WritePin(GPIOB,0x407, GPIO_PIN_RESET);
          HAL_GPIO_WritePin(GPIOA,0x07<<4, GPIO_PIN_RESET);
          init_step=11;
        }else{
          sprintf((char*)COM15,"AT+SAPBR=0,1\r\n");           //disconnects the gprs
          usart_transmit_data(COM15, (sizeof(COM15)-1)) ;
          // HAL_Delay(350);
          if(os == 0){
            HAL_Delay(350);//500
          }
          else{
            osDelay(350);
          }
          init_problem_counter ++ ;
          init_step=8;
        }
      }else{
        init_problem_counter ++ ;
        memset(gsm_response_sapbr, '\0', sizeof(gsm_response_sapbr));
        memset(gsm_response_sapbr1, '\0', sizeof(gsm_response_sapbr1));
        memset(gsm_response_sapbr2, '\0', sizeof(gsm_response_sapbr2));
        sprintf((char*)COM15,"AT+SAPBR=0,1\r\n");           //disconnects the gprs
        usart_transmit_data(COM15, (sizeof(COM15)-1)) ;
        //HAL_Delay(350);
        if(os == 0){
          HAL_Delay(350);//500
        }
        else{
          osDelay(350);
        }
        init_step=8;
      }
    }
    ///////////////////////////////////////////////////////
    
    counter = 0;
    
  }
  return 1;
}
////////////////////////////////////////// initializing the sim800 function end
//////////////////////////////////////////  turning the sim800 on function
int Sim800_Power(int os){
  
  uint8_t sms_ready[10]="SMS Ready";
  uint8_t power_resoponse[10];
  if(os == 0){
    HAL_GPIO_WritePin(GPIOF,SEL3_Pin,GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOA,SEL1_Pin,GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOB,SEL4_Pin,GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOC,SEL2_Pin,GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOB,0x403, GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOA,0x7<<4, GPIO_PIN_SET);
    
  }
  HAL_GPIO_WritePin(GPIOB,POWER_KEY_SIM_Pin, GPIO_PIN_SET);
  if(os == 0){
    HAL_Delay(1500);
  }else{
    osDelay(1500);
  }
  if(os == 0){
    HAL_GPIO_WritePin(GPIOF,SEL3_Pin,GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOA,SEL1_Pin,GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOB,SEL4_Pin,GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOC,SEL2_Pin,GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOB,0x407, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOA,0x07<<4, GPIO_PIN_RESET);
  }
  HAL_GPIO_WritePin(GPIOB,POWER_KEY_SIM_Pin, GPIO_PIN_RESET)  ;
  if(os == 0){
    HAL_Delay(1500);
  }else{
    osDelay(1500);
  }
  if(os == 0){
    HAL_GPIO_WritePin(GPIOF,SEL3_Pin,GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOA,SEL1_Pin,GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOB,SEL4_Pin,GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOC,SEL2_Pin,GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOB,0x401, GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOA,0x0<<4, GPIO_PIN_SET);
  }
  usart_transmit_data("AT\r\n", 4);
  if(os == 0){
    HAL_Delay(5000);
  }else{
    osDelay(5000);
  }
  if(os == 0){
    HAL_GPIO_WritePin(GPIOF,SEL3_Pin,GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOA,SEL1_Pin,GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOB,SEL4_Pin,GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOC,SEL2_Pin,GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOB,0x407, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOA,0x07<<4, GPIO_PIN_RESET);
  }
  memcpy(power_resoponse,dma_rx_buff+2,9);
  if(os == 0){
    HAL_Delay(1500);
  }else{
    osDelay(1500);
  }
  if(os == 0){
    HAL_GPIO_WritePin(GPIOF,SEL3_Pin,GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOA,SEL1_Pin,GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOB,SEL4_Pin,GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOC,SEL2_Pin,GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOB,0x404, GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOA,0x07<<4, GPIO_PIN_SET);
  }
  if(os == 0){
    HAL_Delay(200);
  }else{
    osDelay(200);
  }
  if(os == 0){
    HAL_GPIO_WritePin(GPIOF,SEL3_Pin,GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOA,SEL1_Pin,GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOB,SEL4_Pin,GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOC,SEL2_Pin,GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOB,0x407, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOA,0x07<<4, GPIO_PIN_RESET);
  }
  if(strcmp(sms_ready,power_resoponse)==0 ){
    return 1;
    
  }else{
    return 0 ;
  }
}
//////////////////////////////////////////  turning the sim800 on function end
//////////////////////////////////////////
//////////////////////////////////////////////  resetting sim800 function
int Sim800_Reset(int os){
  int gsm_init_result;
  HAL_GPIO_WritePin(GPIOB,POWER_KEY_SIM_Pin, GPIO_PIN_SET);
  //HAL_Delay(1500);
  if(os == 0){
    HAL_Delay(1500);
  }else{
    osDelay(1500);
  }
  HAL_GPIO_WritePin(GPIOB,POWER_KEY_SIM_Pin, GPIO_PIN_RESET)  ;
  //HAL_Delay(1500);
  if(os == 0){
    HAL_Delay(1500);
  }else{
    osDelay(1500);
  }
  gsm_init_result = Sim800_Power(os);
  gsm_init_result = GSM_Init(os);
  return 0;
}
//////////////////////////////////////////////  resetting sim800 function end
/////////////////////////////////////////////  resetting sim800 function1
int Sim800_Reset1(int os){
  int gsm_init_result;
  HAL_GPIO_WritePin(GPIOB,POWER_KEY_SIM_Pin, GPIO_PIN_SET);
  if(os == 0){
    HAL_Delay(1500);
  }else{
    osDelay(1500);
  }
  HAL_GPIO_WritePin(GPIOB,POWER_KEY_SIM_Pin, GPIO_PIN_RESET)  ;
  if(os == 0){
    HAL_Delay(1500);
  }else{
    osDelay(1500);
  }
  gsm_init_result = Sim800_Power(os);
  
  
  return 0;
}
//////////////////////////////////////////////  resetting sim800 function1   end
/////////////////////////////////////////   showing numbers on the seven segment function
int seven_segment(int a){
  int number_abs,ones,tens,hundreds,tousands;
  /////                   0     1     2     3     4     5     6     7      8       9
  uint16_t  PortA_Data[16] = {0x7,  0x0 ,  0x07, 0x06, 0x0, 0x06, 0x07, 0x02, 0x07,  0x06};
  uint16_t  PortB_Data[16] = {0x403,0x401,0x404,0x405,0x407,0x7,   0x7, 0x401,0x407,0x407,0x4};
  
  HAL_GPIO_WritePin(GPIOF,SEL3_Pin,GPIO_PIN_RESET);
  HAL_GPIO_WritePin(GPIOA,SEL1_Pin,GPIO_PIN_RESET);
  HAL_GPIO_WritePin(GPIOB,SEL4_Pin,GPIO_PIN_RESET);
  HAL_GPIO_WritePin(GPIOC,SEL2_Pin,GPIO_PIN_RESET);
  
  if(a < -99 && a > -1000){ // -100,-999
    // taking the number apart
    number_abs = abs(a);
    hundreds = number_abs / 100 ;
    tens = (number_abs - (hundreds*100))/10 ;
    ones = (number_abs - ((hundreds*100)+(tens*10)));
    
    //////////////////////////
    
    //selecting the first segment
    HAL_GPIO_WritePin(GPIOA,SEL1_Pin,GPIO_PIN_SET);
    //HAL_Delay(1);
    osDelay(1);
    HAL_GPIO_WritePin(GPIOB,PortB_Data[10], GPIO_PIN_SET);
    //HAL_Delay(1);
    osDelay(1);
    HAL_GPIO_WritePin(GPIOA,SEL1_Pin,GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOB,PortB_Data[10], GPIO_PIN_RESET);
    
    ////////////////////////////////////////////////////////
    
    //selecting the second segment
    HAL_GPIO_WritePin(GPIOC,SEL2_Pin,GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOB,PortB_Data[hundreds], GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOA,PortA_Data[hundreds]<<4, GPIO_PIN_SET);
    //HAL_Delay(1);
    osDelay(1);
    HAL_GPIO_WritePin(GPIOC,SEL2_Pin,GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOB,PortB_Data[hundreds], GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOA,PortA_Data[hundreds]<<4, GPIO_PIN_RESET);
    //selecting the third segment
    HAL_GPIO_WritePin(GPIOF,SEL3_Pin,GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOB,PortB_Data[tens], GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOA,PortA_Data[tens]<<4, GPIO_PIN_SET);
    //HAL_Delay(1);
    osDelay(1);
    HAL_GPIO_WritePin(GPIOF,SEL3_Pin,GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOB,PortB_Data[tens], GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOA,PortA_Data[tens]<<4, GPIO_PIN_RESET);
    //selecting fourth segment
    HAL_GPIO_WritePin(GPIOB,SEL4_Pin,GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOB,PortB_Data[ones], GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOA,PortA_Data[ones]<<4, GPIO_PIN_SET);
    //HAL_Delay(1);
    osDelay(1);
    HAL_GPIO_WritePin(GPIOB,SEL4_Pin,GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOB,PortB_Data[ones], GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOA,PortA_Data[ones]<<4, GPIO_PIN_RESET);
    //HAL_Delay(1);
    
  }else if(a < -9 && a > -100 ){ //-99
    number_abs = abs(a);
    tens = number_abs / 10 ;
    ones = (number_abs - (tens*10)) ;
    //selecting the first segment
    HAL_GPIO_WritePin(GPIOA,SEL1_Pin,GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOB,PortB_Data[10], GPIO_PIN_SET);
    // HAL_Delay(1);
    osDelay(1);
    HAL_GPIO_WritePin(GPIOA,SEL1_Pin,GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOB,PortB_Data[10], GPIO_PIN_RESET);
    //selecting the third segment
    HAL_GPIO_WritePin(GPIOF,SEL3_Pin,GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOB,PortB_Data[tens], GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOA,PortA_Data[tens]<<4, GPIO_PIN_SET);
    //HAL_Delay(1);
    osDelay(1);
    HAL_GPIO_WritePin(GPIOF,SEL3_Pin,GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOB,PortB_Data[tens], GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOA,PortA_Data[tens]<<4, GPIO_PIN_RESET);
    //selecting fourth segment
    HAL_GPIO_WritePin(GPIOB,SEL4_Pin,GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOB,PortB_Data[ones], GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOA,PortA_Data[ones]<<4, GPIO_PIN_SET);
    //HAL_Delay(1);
    osDelay(1);
    HAL_GPIO_WritePin(GPIOB,SEL4_Pin,GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOB,PortB_Data[ones], GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOA,PortA_Data[ones]<<4, GPIO_PIN_RESET);
    
    
  }else if(a <0 && a > -10 ){ //-9
    number_abs = abs(a);
    ones = number_abs ;
    //selecting the first segment
    HAL_GPIO_WritePin(GPIOF,SEL3_Pin,GPIO_PIN_SET);
    //   HAL_Delay(1);
    osDelay(1);
    HAL_GPIO_WritePin(GPIOB,PortB_Data[10], GPIO_PIN_SET);
    //HAL_Delay(1);
    osDelay(1);
    HAL_GPIO_WritePin(GPIOF,SEL3_Pin,GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOB,PortB_Data[10], GPIO_PIN_RESET);
    //selecting fourth segment
    HAL_GPIO_WritePin(GPIOB,SEL4_Pin,GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOB,PortB_Data[ones], GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOA,PortA_Data[ones]<<4, GPIO_PIN_SET);
    //HAL_Delay(1);
    osDelay(1);
    HAL_GPIO_WritePin(GPIOB,SEL4_Pin,GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOB,PortB_Data[ones], GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOA,PortA_Data[ones]<<4, GPIO_PIN_RESET);
    
    
    
  }else if(a >=0 && a < 10 ){ //9
    
    
    //selecting fourth segment
    HAL_GPIO_WritePin(GPIOB,SEL4_Pin,GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOB,PortB_Data[a], GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOA,PortA_Data[a]<<4, GPIO_PIN_SET);
    //HAL_Delay(1);
    osDelay(1);
    HAL_GPIO_WritePin(GPIOB,PortB_Data[a], GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOA,PortA_Data[a]<<4, GPIO_PIN_RESET);
    //HAL_Delay(1);
    osDelay(1);
    
    
    
    
    
  }else if(a  > 9 && a < 100){ //99
    tens = a / 10 ;
    ones = (a - (tens*10)) ;
    //selecting the third segment
    HAL_GPIO_WritePin(GPIOF,SEL3_Pin,GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOB,PortB_Data[tens], GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOA,PortA_Data[tens]<<4, GPIO_PIN_SET);
    //HAL_Delay(1);
    osDelay(1);
    HAL_GPIO_WritePin(GPIOF,SEL3_Pin,GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOB,PortB_Data[tens], GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOA,PortA_Data[tens]<<4, GPIO_PIN_RESET);
    //selecting fourth segment
    HAL_GPIO_WritePin(GPIOB,SEL4_Pin,GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOB,PortB_Data[ones], GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOA,PortA_Data[ones]<<4, GPIO_PIN_SET);
    //HAL_Delay(1);
    osDelay(1);
    HAL_GPIO_WritePin(GPIOB,SEL4_Pin,GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOB,PortB_Data[ones], GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOA,PortA_Data[ones]<<4, GPIO_PIN_RESET);
    //HAL_Delay(1);
    osDelay(1);
    
  } else if(a >  99 && a < 1000){//999
    // taking the number apart
    number_abs = abs(a);
    hundreds = number_abs / 100 ;
    tens = (number_abs - (hundreds*100))/10 ;
    ones = (number_abs - ((hundreds*100)+(tens*10)));
    
    //////////////////////////
    //selecting the second segment
    HAL_GPIO_WritePin(GPIOC,SEL2_Pin,GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOB,PortB_Data[hundreds], GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOA,PortA_Data[hundreds]<<4, GPIO_PIN_SET);
    //HAL_Delay(1);
    osDelay(1);
    HAL_GPIO_WritePin(GPIOC,SEL2_Pin,GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOB,PortB_Data[hundreds], GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOA,PortA_Data[hundreds]<<4, GPIO_PIN_RESET);
    //selecting the third segment
    HAL_GPIO_WritePin(GPIOF,SEL3_Pin,GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOB,PortB_Data[tens], GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOA,PortA_Data[tens]<<4, GPIO_PIN_SET);
    //HAL_Delay(1);
    osDelay(1);
    HAL_GPIO_WritePin(GPIOF,SEL3_Pin,GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOB,PortB_Data[tens], GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOA,PortA_Data[tens]<<4, GPIO_PIN_RESET);
    //selecting fourth segment
    HAL_GPIO_WritePin(GPIOB,SEL4_Pin,GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOB,PortB_Data[ones], GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOA,PortA_Data[ones]<<4, GPIO_PIN_SET);
    //HAL_Delay(1);
    osDelay(1);
    HAL_GPIO_WritePin(GPIOB,SEL4_Pin,GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOB,PortB_Data[ones], GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOA,PortA_Data[ones]<<4, GPIO_PIN_RESET);
    
    
    
    
  }else if(a> 999 && a<10000){//9999
    
    // taking the number apart
    number_abs = abs(a);
    tousands = number_abs / 1000 ;
    hundreds = (number_abs -(tousands*1000))/100 ;
    tens = (number_abs - ((hundreds*100)+(tousands*1000)))/10 ;
    ones = (number_abs - ((hundreds*100)+(tens*10)+(tousands*1000)));
    
    //////////////////////////
    //selecting the first segment
    HAL_GPIO_WritePin(GPIOA,SEL1_Pin,GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOB,PortB_Data[tousands], GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOA,PortA_Data[tousands]<<4, GPIO_PIN_SET);
    //HAL_Delay(1);
    osDelay(1);
    HAL_GPIO_WritePin(GPIOA,SEL1_Pin,GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOB,PortB_Data[tousands], GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOA,PortA_Data[tousands]<<4, GPIO_PIN_RESET);
    //selecting the second segment
    HAL_GPIO_WritePin(GPIOC,SEL2_Pin,GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOB,PortB_Data[hundreds], GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOA,PortA_Data[hundreds]<<4, GPIO_PIN_SET);
    //HAL_Delay(1);
    osDelay(1);
    HAL_GPIO_WritePin(GPIOC,SEL2_Pin,GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOB,PortB_Data[hundreds], GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOA,PortA_Data[hundreds]<<4, GPIO_PIN_RESET);
    //selecting the third segment
    HAL_GPIO_WritePin(GPIOF,SEL3_Pin,GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOB,PortB_Data[tens], GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOA,PortA_Data[tens]<<4, GPIO_PIN_SET);
    //HAL_Delay(1);
    osDelay(1);
    HAL_GPIO_WritePin(GPIOF,SEL3_Pin,GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOB,PortB_Data[tens], GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOA,PortA_Data[tens]<<4, GPIO_PIN_RESET);
    //selecting fourth segment
    HAL_GPIO_WritePin(GPIOB,SEL4_Pin,GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOB,PortB_Data[ones], GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOA,PortA_Data[ones]<<4, GPIO_PIN_SET);
    //HAL_Delay(1);
    osDelay(1);
    HAL_GPIO_WritePin(GPIOB,SEL4_Pin,GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOB,PortB_Data[ones], GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOA,PortA_Data[ones]<<4, GPIO_PIN_RESET);
    
    
    
  }
  
  
  return 1 ;
}
/////////////////////////////////////////   showing numbers on the seven segment function end
//////////////////////////////////////////    showing letter on the seven segment function
int letter_segment(int letter1,int letter2,int letter3,int letter4){
  // int A=1,t=2,up_dash=3,down_dash=4 , F = 5, E = 6 , e = 7 , d = 8 , o = 9 , n= 10 , H = 11  , h = 12 ,  p = 13 , k = 1,C=15,mid_dash = 16,L=17;
  uint16_t  PortA_Data[20] = {0x0,0x03 ,0x05, 0x02, 0x04, 0x03, 0x07,  0x07, 0x05,   0x05,0x01, 0x1 ,0x01, 0x03, 0x01,0x07,0x00,0x5,0x01,0x06 };
  uint16_t  PortB_Data[20] = {0x0,0x407, 0x6, 0x0,  0x0,   0x6, 0x6, 0x406, 0x405,  0x05, 0x5 ,0x407,0x07,0x406,0x406,0x2,0x04,0x2,0x06,0x7};
  //                           0     1     2   3      4        5    6     7    8       9    10    11   12   13     14   15   16
  HAL_GPIO_WritePin(GPIOF,SEL3_Pin,GPIO_PIN_RESET);
  HAL_GPIO_WritePin(GPIOA,SEL1_Pin,GPIO_PIN_RESET);
  HAL_GPIO_WritePin(GPIOB,SEL4_Pin,GPIO_PIN_RESET);
  HAL_GPIO_WritePin(GPIOC,SEL2_Pin,GPIO_PIN_RESET);
  if (letter1 != 0){
    HAL_GPIO_WritePin(GPIOA,SEL1_Pin,GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOB,PortB_Data[letter1], GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOA,PortA_Data[letter1]<<4, GPIO_PIN_SET);
    HAL_Delay(1);
    HAL_GPIO_WritePin(GPIOA,SEL1_Pin,GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOB,PortB_Data[letter1], GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOA,PortA_Data[letter1]<<4, GPIO_PIN_RESET);
    //HAL_Delay(1);
    osDelay(1);
    
  }
  if (letter2 !=0){
    HAL_GPIO_WritePin(GPIOC,SEL2_Pin,GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOB,PortB_Data[letter2], GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOA,PortA_Data[letter2]<<4, GPIO_PIN_SET);
    HAL_Delay(1);
    HAL_GPIO_WritePin(GPIOC,SEL2_Pin,GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOB,PortB_Data[letter2], GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOA,PortA_Data[letter2]<<4, GPIO_PIN_RESET);
    //HAL_Delay(1);
    osDelay(1);
    
    
  }
  if (letter3 !=0){
    HAL_GPIO_WritePin(GPIOF,SEL3_Pin,GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOB,PortB_Data[letter3], GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOA,PortA_Data[letter3]<<4, GPIO_PIN_SET);
    HAL_Delay(1);
    HAL_GPIO_WritePin(GPIOF,SEL3_Pin,GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOB,PortB_Data[letter3], GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOA,PortA_Data[letter3]<<4, GPIO_PIN_RESET);
    //HAL_Delay(1);
    osDelay(1);
    
    
  }
  
  if (letter4 !=0){
    HAL_GPIO_WritePin(GPIOB,SEL4_Pin,GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOB,PortB_Data[letter4], GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOA,PortA_Data[letter4]<<4, GPIO_PIN_SET);
    //HAL_Delay(1);
    osDelay(1);
    HAL_GPIO_WritePin(GPIOB,SEL4_Pin,GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOB,PortB_Data[letter4], GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOA,PortA_Data[letter4]<<4, GPIO_PIN_RESET);
    //HAL_Delay(1);
    osDelay(1);
    
    
  }
  
  return 1 ;
  
  
  
  
  
}
//////////////////////////////////////////    showing letter on the seven segment function  end
////////////////////////////////////////////
//device and eeprom init function
void Device_Init(void){
  // uint32_t s1u_int1,s1d_int1,s2u_int1,s2d_int1,s3u_int1,s3d_int1,s4u_int1,s4d_int1,s5u_int1,s5d_int1;
  // uint8_t s1m_hex[2],s1u_hex[9],s1d_hex[9],s2m_hex[2],s2u_hex[9],s2d_hex[9],s3m_hex[2],s3u_hex[9],s3d_hex[9],s4m_hex[2],s4u_hex[9],s4d_hex[9],s5m_hex[2],s5u_hex[9],s5d_hex[9];
  EE_ReadVariable(VirtAddVarTab[0], &virginity_bit);//reading fisrt boot
  if(virginity_bit!=1 ){
    EE_WriteVariable(VirtAddVarTab[0],1 );//virginity_bit
    EE_WriteVariable(VirtAddVarTab[1],1 );//sensor_index
    EE_WriteVariable(VirtAddVarTab[2],1 );//data_op_mode
    EE_WriteVariable(VirtAddVarTab[3],0 );//s1m
    EE_WriteVariable(VirtAddVarTab[4],30 );//s1u
    EE_WriteVariable(VirtAddVarTab[5],20 );//s1d
    EE_WriteVariable(VirtAddVarTab[6],0 );//s2m
    EE_WriteVariable(VirtAddVarTab[7],30 );//s2u
    EE_WriteVariable(VirtAddVarTab[8],20 );//s2d
    EE_WriteVariable(VirtAddVarTab[9],10 );//s3m
    EE_WriteVariable(VirtAddVarTab[10],1 );//s3u
    EE_WriteVariable(VirtAddVarTab[11],1 );//s3d
    EE_WriteVariable(VirtAddVarTab[12],0 );//s4m
    EE_WriteVariable(VirtAddVarTab[13],1 );//s4u
    EE_WriteVariable(VirtAddVarTab[14],1 );//s4d
    EE_WriteVariable(VirtAddVarTab[15],0 );//s5m
    EE_WriteVariable(VirtAddVarTab[16],1 );//s5u
    EE_WriteVariable(VirtAddVarTab[17],1 );//s5d
    /*
    EE_WriteVariable(VirtAddVarTab[18],0 );//s6m
    EE_WriteVariable(VirtAddVarTab[19],1 );//s6u
    EE_WriteVariable(VirtAddVarTab[20],1 );//s6d
    EE_WriteVariable(VirtAddVarTab[21],0 );//s7m
    EE_WriteVariable(VirtAddVarTab[22],1 );//s7u
    EE_WriteVariable(VirtAddVarTab[23],1 );//s7d
    EE_WriteVariable(VirtAddVarTab[24],0 );//s8m
    EE_WriteVariable(VirtAddVarTab[25],1 );//s8u
    EE_WriteVariable(VirtAddVarTab[26],1 );//s8d
    EE_WriteVariable(VirtAddVarTab[27],0 );//s9m
    EE_WriteVariable(VirtAddVarTab[28],1 );//s9u
    EE_WriteVariable(VirtAddVarTab[29],1 );//s9d
    EE_WriteVariable(VirtAddVarTab[30],0 );//s10m
    EE_WriteVariable(VirtAddVarTab[31],1 );//s10u
    EE_WriteVariable(VirtAddVarTab[32],1 );//s10d
    */
    EE_WriteVariable(VirtAddVarTab[33],0 );//i1m
    //EE_WriteVariable(VirtAddVarTab[34],1 );//i1
    //EE_WriteVariable(VirtAddVarTab[35],1 );//i1
    EE_WriteVariable(VirtAddVarTab[36],0 );//i2m
    //EE_WriteVariable(VirtAddVarTab[37],1 );//i2
    //EE_WriteVariable(VirtAddVarTab[38],1 );//i2
    EE_WriteVariable(VirtAddVarTab[39],0 );//i3m
    //EE_WriteVariable(VirtAddVarTab[40],1 );//i3   //this is used for  error handling remember
    //EE_WriteVariable(VirtAddVarTab[41],1 );//i3
    //EE_WriteVariable(VirtAddVarTab[42],0 );//i4m
    EE_WriteVariable(VirtAddVarTab[43],40000 );//setting inteval
    EE_WriteVariable(VirtAddVarTab[44],0 );//temp_cal
    EE_WriteVariable(VirtAddVarTab[45],916 );//phone1_1
    EE_WriteVariable(VirtAddVarTab[46],920 );//phone1_2
    EE_WriteVariable(VirtAddVarTab[47],7118 );//phone1_3
    EE_WriteVariable(VirtAddVarTab[48],10);//phone1_acc
    EE_WriteVariable(VirtAddVarTab[49],1111 );//phone1_pass
    EE_WriteVariable(VirtAddVarTab[50],913 );//phone2_1
    EE_WriteVariable(VirtAddVarTab[51],707 );//phone2_2
    EE_WriteVariable(VirtAddVarTab[52],8708 ); //phone2_3
    EE_WriteVariable(VirtAddVarTab[53],10 );//phone2_acc
    EE_WriteVariable(VirtAddVarTab[54],2222 );//phone2_pass
    EE_WriteVariable(VirtAddVarTab[55],913 );//phone3_1
    EE_WriteVariable(VirtAddVarTab[56],353 );//phone3_2
    EE_WriteVariable(VirtAddVarTab[57],7774 );//phone3_3
    EE_WriteVariable(VirtAddVarTab[58],10 );//phone3_acc
    EE_WriteVariable(VirtAddVarTab[59],3333 );//phone3_pass
    EE_WriteVariable(VirtAddVarTab[60],2 );//network_provider
    EE_WriteVariable(VirtAddVarTab[61],2 );//number_of_sensors
    EE_WriteVariable(VirtAddVarTab[62],240); //report interval
    EE_WriteVariable(VirtAddVarTab[63],120 ); // hi interval
  }
  ///////////////////////////////////////////
  EE_ReadVariable(VirtAddVarTab[0], &virginity_bit);
  EE_ReadVariable(VirtAddVarTab[1], &sensor_index);
  EE_ReadVariable(VirtAddVarTab[2], &data_op_mode);
  EE_ReadVariable(VirtAddVarTab[3], &s1m);
  EE_ReadVariable(VirtAddVarTab[4], &s1u);
  EE_ReadVariable(VirtAddVarTab[5], &s1d);
  EE_ReadVariable(VirtAddVarTab[6], &s2m);
  EE_ReadVariable(VirtAddVarTab[7], &s2u);
  EE_ReadVariable(VirtAddVarTab[8], &s2d);
  EE_ReadVariable(VirtAddVarTab[9], &s3m);
  EE_ReadVariable(VirtAddVarTab[10], &s3u);
  EE_ReadVariable(VirtAddVarTab[11], &s3d);
  EE_ReadVariable(VirtAddVarTab[12], &s4m);
  EE_ReadVariable(VirtAddVarTab[13], &s4u);
  EE_ReadVariable(VirtAddVarTab[14], &s4d);
  EE_ReadVariable(VirtAddVarTab[15], &s5m);
  EE_ReadVariable(VirtAddVarTab[16], &s5u);
  EE_ReadVariable(VirtAddVarTab[17], &s5d);
  /*
  EE_ReadVariable(VirtAddVarTab[18], &s6m);
  EE_ReadVariable(VirtAddVarTab[19], &s6u);
  EE_ReadVariable(VirtAddVarTab[20], &s6d);
  EE_ReadVariable(VirtAddVarTab[21], &s7m);
  EE_ReadVariable(VirtAddVarTab[22], &s7u);
  EE_ReadVariable(VirtAddVarTab[23], &s7d);
  EE_ReadVariable(VirtAddVarTab[24], &s8m);
  EE_ReadVariable(VirtAddVarTab[25], &s8u);
  EE_ReadVariable(VirtAddVarTab[26], &s8d);
  EE_ReadVariable(VirtAddVarTab[27], &s9m);
  EE_ReadVariable(VirtAddVarTab[28], &s9u);
  EE_ReadVariable(VirtAddVarTab[29], &s9d);
  EE_ReadVariable(VirtAddVarTab[30], &s10m);
  EE_ReadVariable(VirtAddVarTab[31], &s10u);
  EE_ReadVariable(VirtAddVarTab[32], &s10d);
  */
  EE_ReadVariable(VirtAddVarTab[33], &i1m);
  // EE_ReadVariable(VirtAddVarTab[34], &i1);
  // EE_ReadVariable(VirtAddVarTab[35], &i1);
  EE_ReadVariable(VirtAddVarTab[36], &i2m);
  // EE_ReadVariable(VirtAddVarTab[37], &i2);
  //EE_ReadVariable(VirtAddVarTab[38], &i2);
  EE_ReadVariable(VirtAddVarTab[39], &i3m);
  // EE_ReadVariable(VirtAddVarTab[40], &i3); // this is used for error handling remember
  //EE_ReadVariable(VirtAddVarTab[41], &i3);
  //EE_ReadVariable(VirtAddVarTab[42], &i4m);
  // EE_ReadVariable(VirtAddVarTab[43], &gsm_interval_setting);//setting interval
  EE_ReadVariable(VirtAddVarTab[44], &temp_cal);
  EE_ReadVariable(VirtAddVarTab[45], &phone1_1);
  EE_ReadVariable(VirtAddVarTab[46], &phone1_2);
  EE_ReadVariable(VirtAddVarTab[47], &phone1_3);
  //EE_ReadVariable(VirtAddVarTab[48], &phone1_acc);
  //EE_ReadVariable(VirtAddVarTab[49], &phone1_pass);
  EE_ReadVariable(VirtAddVarTab[50], &phone2_1);
  EE_ReadVariable(VirtAddVarTab[51], &phone2_2);
  EE_ReadVariable(VirtAddVarTab[52], &phone2_3);
  //EE_ReadVariable(VirtAddVarTab[53], &phone2_acc);
  //EE_ReadVariable(VirtAddVarTab[54], &phone2_pass);
  EE_ReadVariable(VirtAddVarTab[55], &phone3_1);
  EE_ReadVariable(VirtAddVarTab[56], &phone3_2);
  EE_ReadVariable(VirtAddVarTab[57], &phone3_3);
  //EE_ReadVariable(VirtAddVarTab[58], &phone3_acc);
  //EE_ReadVariable(VirtAddVarTab[59], &phone3_pass);
  EE_ReadVariable(VirtAddVarTab[60], &network_provider);
  EE_ReadVariable(VirtAddVarTab[61], &number_of_sensors);
  EE_ReadVariable(VirtAddVarTab[62], &gsm_interval_report); // report interval
  EE_ReadVariable(VirtAddVarTab[63], &gsm_interval_hi); // hi interval
  
  ///////////////making of the data array
  sprintf(GSM_DATA.id, "%06d", id_int);
  sprintf(GSM_DATA.vc, "%06d", validation_code_int);
  /////////////////////////////putting hash to separate the data
  memcpy(data_array,hash,1);
  memcpy(data_array+7,hash,1);
  memcpy(data_array+14,hash,1);
  memcpy(data_array+17,hash,1);
  memcpy(data_array+22,hash,1);
  memcpy(data_array+27,hash,1);
  memcpy(data_array+32,hash,1);
  //sensors
  memcpy(data_array+41,hash,1);
  memcpy(data_array+50,hash,1);
  memcpy(data_array+59,hash,1);
  memcpy(data_array+68,hash,1);
  memcpy(data_array+77,hash,1);
  memcpy(data_array+86,hash,1);
  memcpy(data_array+95,hash,1);
  memcpy(data_array+104,hash,1);
  memcpy(data_array+113,hash,1);
  memcpy(data_array+122,hash,1);
  memcpy(data_array+131,hash,1);
  memcpy(data_array+140,hash,1);
  memcpy(data_array+147,hash,1);
  memcpy(data_array+150,hash,1);
  memcpy(data_array+163,hash,1);//lat
  memcpy(data_array+176,hash,1);//long
  memcpy(data_array+178,hash,1);//operator
  ////////////////////////////////inserting data into the array
  memcpy(data_array+1,GSM_DATA.vc,6);
  memcpy(data_array+8,GSM_DATA.id,6);
  ///
  memcpy(data_array+15,"01",2);
  ////////////////making of the setting _array
  memcpy(setting_array+1,GSM_DATA.vc,6);
  memcpy(setting_array+8,GSM_DATA.id,6);
  memcpy(setting_array,hash,1);  //first hash
  memcpy(setting_array+7,hash,1);//validation code
  memcpy(setting_array+14,hash,1);// id
  memcpy(setting_array+23,hash,1);//s1u
  memcpy(setting_array+32,hash,1);//s1d
  memcpy(setting_array+34,hash,1);//s1m
  memcpy(setting_array+43,hash,1);//s2u
  memcpy(setting_array+52,hash,1);//s2d
  memcpy(setting_array+54,hash,1);// s2m
  memcpy(setting_array+63,hash,1);//s3u
  memcpy(setting_array+72,hash,1);//s3d
  memcpy(setting_array+74,hash,1);//s3m
  memcpy(setting_array+83,hash,1);//s4u
  memcpy(setting_array+92,hash,1);//s4d
  memcpy(setting_array+94,hash,1);//s4m
  memcpy(setting_array+103,hash,1);//s5u
  memcpy(setting_array+112,hash,1);//s5d
  memcpy(setting_array+114,hash,1);//s5m
  memcpy(setting_array+123,hash,1);//s6u
  memcpy(setting_array+132,hash,1);//s6d
  memcpy(setting_array+134,hash,1);//s6m
  memcpy(setting_array+143,hash,1);//s7u
  memcpy(setting_array+152,hash,1);//s7d
  memcpy(setting_array+154,hash,1);//s7m
  memcpy(setting_array+163,hash,1);//s8u
  memcpy(setting_array+172,hash,1);//s8d
  memcpy(setting_array+174,hash,1);//s8m
  memcpy(setting_array+183,hash,1);//s9u
  memcpy(setting_array+192,hash,1);//s9d
  memcpy(setting_array+194,hash,1);//s9m
  memcpy(setting_array+203,hash,1);//s10u
  memcpy(setting_array+212,hash,1);//s10d
  memcpy(setting_array+214,hash,1);//s10m
  memcpy(setting_array+223,hash,1); //s11u
  memcpy(setting_array+232,hash,1);//s11d
  memcpy(setting_array+234,hash,1);//s11m
  memcpy(setting_array+243,hash,1);//s12u
  memcpy(setting_array+252,hash,1);//s12d
  memcpy(setting_array+254,hash,1);//s12m
  memcpy(setting_array+274,hash,1);//time and date
  memcpy(setting_array+277,hash,1);//dom
  memcpy(setting_array+289,hash,1);//phone1
  memcpy(setting_array+301,hash,1);//phone 2
  memcpy(setting_array+313,hash,1);//phone 3
  memcpy(setting_array+316,hash,1);//hi interval
  memcpy(setting_array+321,hash,1);//interval
  
  /////////////////
  if(s1u > sign_determine_point){
    s1u_int = (s1u - 100)* (-1);
    
  }else{
    s1u_int = s1u;
    
  }
  if(s1d > sign_determine_point){
    s1d_int = (s1d - 100)* (-1);
    
  }else{
    s1d_int = s1d;
    
  }
  if(s2u > sign_determine_point){
    s2u_int = (s2u - 100)* (-1);
    
  }else{
    s2u_int = s2u;
    
  }
  if(s2d > sign_determine_point){
    s2d_int = (s2d - 100)* (-1);
    
  }else{
    s2d_int = s2d;
    
  }
  if(s3u > sign_determine_point){
    s3u_int = (s3u - 100)* (-1);
    
  }else{
    s3u_int = s3u;
    
  }
  if(s3d > sign_determine_point){
    s3d_int = (s3d - 100)* (-1);
    
  }else{
    s3d_int = s3d;
    
  }
  if(s4u > sign_determine_point){
    s4u_int = (s4u - 100)* (-1);
    
  }else{
    s4u_int = s4u;
    
  }
  if(s4d > sign_determine_point){
    s4d_int = (s4d - 100)* (-1);
    
  }else{
    s4d_int = s4d;
    
  }
  if(s5u > sign_determine_point){
    s5u_int = (s5u - 100)* (-1);
    
  }else{
    s5u_int = s5u;
    
  }
  if(s5d > sign_determine_point){
    s5d_int = (s5d - 100) * (-1);
    
  }else{
    s5d_int = s5d;
    
  }
  
  
  ////////////////
  //s6m_int = s6m;
  //s6u_int = s6u;
  //s6d_int = s6d;
  data_op_mode_int = data_op_mode ;
  //gsm_interval_hi_int = 1000 *  gsm_interval_hi;
  //gsm_interval_report_int =1000 * gsm_interval_report;
  gsm_interval_hi_int =   gsm_interval_hi;
  gsm_interval_report_int =  gsm_interval_report;
  memset(data_array+151,'0',12);
  memset(data_array+164,'0',12);
  memset(data_array+141,'0',6);
  counter_funds = 0;
  counter_GPS = 0;
  
  
  
  
  ////////////////making of the setting _array   end
  
  if(temp_cal>=0 && temp_cal <= 5){
    temp_cal_true =  temp_cal ;
  }else if(temp_cal >5 && temp_cal <= 10 ){
    temp_cal_true = 5- temp_cal ;
    
  }
  
}
//device and eeprom init function end
//commented sms functions
/*
//////////////////////////////////////////////  open sms
int Open_Warning_SMS(int number_id){
uint8_t phone_num_part1[4];
uint8_t phone_num_part2[4];
uint8_t phone_num_part3[5];
uint8_t phone_number[11];
// uint8_t sms_open_com[24];
//sprintf((char *)phone_number
//sprintf((char*)sms_open_com,"AT+CMGS=\"09000000000\"\r\n");
if(number_id == 1){
//sprintf((char*)sms_open_com,"AT+CMGS=\"+980000000000\"\r\n");//public placeholder
sprintf((char*)sms_open_com,"AT+CMGS=\"+98%d%d%d\"\r\n",phone1_1,phone1_2,phone1_3);
   }else if(number_id == 2){
sprintf((char*)sms_open_com,"AT+CMGS=\"+980000000000\"\r\n");//public placeholder
//sprintf((char*)sms_open_com,"AT+CMGS=\"+98%d%d%d\"\r\n",phone2_1,phone2_2,phone2_3);
uint8_t phone_number_temp[11];

   }else if(number_id == 3){
sprintf((char*)sms_open_com,"AT+CMGS=\"+980000000000\"\r\n");//public placeholder
//sprintf((char*)sms_open_com,"AT+CMGS=\"+98%d%d%d\"\r\n",phone3_1,phone3_2,phone3_3);

   } else if(number_id == 4){
sprintf((char*)sms_open_com,"AT+CMGS=\"+980000000000\"\r\n");

   }
usart_transmit_data(sms_open_com, (sizeof(sms_open_com)-1));



return 1;




}
//open sms  end
//////////////////////////////////////////////
int send_warning_sms(void){ // send sms
uint8_t sms_data_line1[15];
uint8_t sms_data_line2[14];
int ctrlz = 26;
uint8_t ctrlz_u[2];
sprintf((char *)ctrlz_u,"%c",ctrlz) ;

sprintf((char *) sms_data_line1,"temp warning\r\n")   ;
sprintf((char *) sms_data_line2,"temp: %d\r\n",sensor1) ;
usart_transmit_data(sms_data_line1, (sizeof(sms_data_line1)-1));
//HAL_Delay(5);
osDelay(5);
usart_transmit_data(sms_data_line2, (sizeof(sms_data_line2)-1));
//HAL_Delay(5);
osDelay(5);
usart_transmit_data(ctrlz_u,1);
//HAL_Delay(5);
osDelay(5);
return 1;





}
// send sms  end
*/
//commented sms functions end
//////////////////////////////////////////////
/* USER CODE END 4 */

/* USER CODE BEGIN Header_UiTask */
/**
* @brief  Function implementing the Task1 thread.
* @param  argument: Not used
* @retval None
*/
/* USER CODE END Header_UiTask */
void UiTask(void const * argument)
{
  
  
  
  
  
  
  /* USER CODE BEGIN 5 */
  /// uint32_t s1u_int1,s1d_int1,s2u_int1,s2d_int1,s3u_int1,s3d_int1,s4u_int1,s4d_int1,s5u_int1,s5d_int1;
  uint8_t s1m_hex[2],s1u_hex[9],s1d_hex[9],s2m_hex[2],s2u_hex[9],s2d_hex[9],s3m_hex[2],s3u_hex[9],s3d_hex[9],s4m_hex[2],s4u_hex[9],s4d_hex[9],s5m_hex[2],s5u_hex[9],s5d_hex[9];
  int setting_update_flag = 0;
  uint8_t interval_report_hex[5],interval_hi_hex[3];
  uint8_t phone_number_temp[12];
  /* Infinite loop */
  for(;;)
  {
    
    //HAL_GPIO_WritePin(GPIOC,RELAY2_Pin , GPIO_PIN_SET);
    //  HAL_GPIO_WritePin(GPIOC,RELAY3_Pin, GPIO_PIN_SET);
    // HAL_GPIO_WritePin(GPIOA,RELAY4_Pin, GPIO_PIN_SET);
    //HAL_GPIO_WritePin(GPIOB,RELAY1_Pin, GPIO_PIN_SET);  
    
    if(setting_update_flag == 0 && (en_u == 1 || en_d == 1)){
      setting_update_flag = 1 ;
      counter_setting_update = 0;
      send_setting_flag = 0;
    }
    
    if(setting_update_flag == 1 && counter_setting_update  > gsm_interval_setting_int  && setting_update_web_flag  == 0){
      setting_update_flag = 0;
      counter_setting_update  =  0;
      ////
      
      
      memcpy(setting_array+1,GSM_DATA.vc,6);
      memcpy(setting_array+8,GSM_DATA.id,6);
      memcpy(setting_array,hash,1);  //first hash
      memcpy(setting_array+7,hash,1);//validation code
      memcpy(setting_array+14,hash,1);// id
      memcpy(setting_array+23,hash,1);//s1u
      memcpy(setting_array+32,hash,1);//s1d
      memcpy(setting_array+34,hash,1);//s1m
      /*
      memcpy(setting_array+43,hash,1);//s2u
      memcpy(setting_array+52,hash,1);//s2d
      
      memcpy(setting_array+54,hash,1);// s2m
      memcpy(setting_array+63,hash,1);//s3u
      memcpy(setting_array+72,hash,1);//s3d
      memcpy(setting_array+74,hash,1);//s3m
      memcpy(setting_array+83,hash,1);//s4u
      memcpy(setting_array+92,hash,1);//s4d
      memcpy(setting_array+94,hash,1);//s4m
      memcpy(setting_array+103,hash,1);//s5u
      memcpy(setting_array+112,hash,1);//s5d
      memcpy(setting_array+114,hash,1);//s5m
      memcpy(setting_array+123,hash,1);//s6u
      memcpy(setting_array+132,hash,1);//s6d
      memcpy(setting_array+134,hash,1);//s6m
      */
      
      ////
      
      //s1
      //s1u
      convert_to_hex_sign(s1u_hex,s1u_int,0,1) ;
      memcpy(setting_array+15,s1u_hex,8);
      //s1u end
      //s1d
      convert_to_hex_sign(s1d_hex,s1d_int,0,1) ;
      memcpy(setting_array+24,s1d_hex,8);
      //s1d end
      //s1m
      sprintf(s1m_hex,"%X",s1m) ;
      memcpy(setting_array+33,s1m_hex,1);
      //s1m end
      //s1 end
      //s2
      //s2u
      convert_to_hex_sign(s2u_hex,s2u_int,0,1) ;
      memcpy(setting_array+35,s2u_hex,8);
      //s2u end
      //s2d
      convert_to_hex_sign(s2d_hex,s2d_int,0,1) ;
      memcpy(setting_array+44,s2d_hex,8);
      //s2d end
      //s2m
      sprintf(s2m_hex,"%X",s2m) ;
      memcpy(setting_array+53,s2m_hex,1);
      //s2m end
      //s2 end
      //s3
      //s3u
      convert_to_hex_sign(s3u_hex,s3u_int,0,1) ;
      memcpy(setting_array+55,s3u_hex,8);
      //s3u end
      //s3d
      convert_to_hex_sign(s3d_hex,s3d_int,0,1) ;
      memcpy(setting_array+64,s3d_hex,8);
      //s3d end
      //s3m
      sprintf(s3m_hex,"%X",s3m) ;
      memcpy(setting_array+73,s3m_hex,1);
      //s3m end
      //s3 end
      //s4
      //s4u
      convert_to_hex_sign(s4u_hex,s4u_int,0,1) ;
      memcpy(setting_array+75,s4u_hex,8);
      //s4u end
      //s4d
      convert_to_hex_sign(s4d_hex,s4d_int,0,1) ;
      memcpy(setting_array+84,s4d_hex,8);
      //s4d end
      //s4m
      sprintf(s4m_hex,"%X",s4m) ;
      memcpy(setting_array+93,s4m_hex,1);
      //s4m end
      //s4 end
      //s5
      //s5u
      convert_to_hex_sign(s5u_hex,s5u_int,0,1) ;
      memcpy(setting_array+95,s5u_hex,8);
      //s5u end
      //s5d
      convert_to_hex_sign(s5d_hex,s5d_int,0,1) ;
      memcpy(setting_array+104,s5d_hex,8);
      //s5d end
      //s5m
      sprintf(s5m_hex,"%X",s5m) ;
      memcpy(setting_array+113,s5m_hex,1);
      //s5m end
      //s5 end
      //intervals
      sprintf(interval_report_hex,"%04X",gsm_interval_report) ;
      sprintf(interval_hi_hex,"%02X",gsm_interval_hi) ;
      memcpy(setting_array+317,interval_report_hex,4);
      memcpy(setting_array+314,interval_hi_hex,2);
      //intervals end
      //phone numbers
      memset(phone_number_temp,'\0',12);
      osDelay(5);
      sprintf((char*)phone_number_temp,"0%d%d%d",phone1_1,phone1_2,phone1_3);
      osDelay(5);
      memcpy(setting_array+278,phone_number_temp,11);
      osDelay(5);
      memset(phone_number_temp,'\0',12);
      osDelay(5);
      sprintf((char*)phone_number_temp,"0%d%d%d",phone2_1,phone2_2,phone2_3);
      osDelay(5);
      memcpy(setting_array+290,phone_number_temp,11);
      osDelay(5);
      memset(phone_number_temp,'\0',12);
      osDelay(5);
      sprintf((char*)phone_number_temp,"0%d%d%d",phone3_1,phone3_2,phone3_3);
      osDelay(5);
      memcpy(setting_array+302,phone_number_temp,11);
      osDelay(5);
      
      // phone numbers end
      send_setting_flag = 1;
    }
    
    
    if(input_flag1_F==1 || input_flag2_F==1){
      HAL_GPIO_WritePin(GPIOC,RELAY2_Pin , GPIO_PIN_SET);
    }else if(input_flag1_F==0 && input_flag2_F==0 ){
      HAL_GPIO_WritePin(GPIOC,RELAY2_Pin , GPIO_PIN_RESET);
    }
    /////
        if(input_flag1_F==1 ){
      warning_flag11 = 1;
    }else if(input_flag1_F==0 ){
      warning_flag11 = 0;
    }
    
        if( input_flag2_F==1){
      warning_flag12 = 1;
    }else if( input_flag2_F==0 ){
      warning_flag12 = 0;
    }
    
    ////////////sensor1 logical oporators
    if(s1m == 0){
      warning_counter1 = 0;
      warning_flag1 = 0 ;
      HAL_GPIO_WritePin(GPIOC,RELAY3_Pin,GPIO_PIN_RESET);  //up left relay
      output_flag1 = 0;
      // HAL_Delay(1);
      
      
    }else if(s1m == 2){
      if(sensor1<s1u_int || sensor1 > s1d_int && warning_flag1 == 0){
        warning_counter1 = 0;
        warning_flag1 = 1 ;
        HAL_GPIO_WritePin(GPIOC,RELAY3_Pin,GPIO_PIN_SET);  //up left relay
        output_flag1 = 1;
        
      }else if(sensor1>s1u_int && sensor1 < s1d_int){
        warning_flag1 = 0 ;
        HAL_GPIO_WritePin(GPIOC,RELAY3_Pin,GPIO_PIN_RESET);  //up left relay
        output_flag1 = 0;
      }
      
    }else if(s1m == 1){
      if((sensor1>s1u_int && warning_flag1 == 0 ) || (sensor1 < s1d_int && warning_flag1 == 0 )){
        //if(sensor1>s1u  && warning_flag1 == 0 ){
        warning_counter1 = 0;
        warning_flag1 = 1 ;
        HAL_GPIO_WritePin(GPIOC,RELAY3_Pin,GPIO_PIN_SET);  //up left relay
        output_flag1 = 1;
        // HAL_Delay(1);
        
      }else if(sensor1<=s1u_int && sensor1 > s1d_int ){
        warning_flag1 = 0 ;
        HAL_GPIO_WritePin(GPIOC,RELAY3_Pin,GPIO_PIN_RESET);  //up left relay
        output_flag1 = 0;
        // HAL_Delay(1);
      }
      
    } else if(s1m == 3){
      if(sensor1 >= s1u_int ){
        //relay_flag1 = 0 ; // turns the cooler on
        warning_flag1 =0 ;
        HAL_GPIO_WritePin(GPIOC,RELAY3_Pin,GPIO_PIN_RESET);  //up left relay 
        output_flag1 = 0;
      }else if(sensor1 < s1d_int ){
        //relay_flag1 = 1 ; // turns the cooler off
        HAL_GPIO_WritePin(GPIOC,RELAY3_Pin,GPIO_PIN_SET);  //up left relay 
        warning_flag1 = 1 ;
        output_flag1 = 1;
      }
      
    }else if(s1m == 4){ // for winter
      if(sensor1 >= s1u_int ){
        warning_flag1 = 1 ;
        // turns the heater off
        HAL_GPIO_WritePin(GPIOC,RELAY3_Pin,GPIO_PIN_SET);  //up left relay 
        output_flag1 = 1;
      }else if(sensor1 < s1d_int ){
        warning_flag1 = 0 ;
        // turns the heater on
        HAL_GPIO_WritePin(GPIOC,RELAY3_Pin,GPIO_PIN_RESET);  //up left relay 
        output_flag1 = 0;
        
      }
      
    }else if(s1m == 5){//at will oporation
      HAL_GPIO_WritePin(GPIOC,RELAY3_Pin,GPIO_PIN_SET);  //up left relay 
      output_flag1 = 1;  
      
      
    }
    else{
      // relay_flag1 = 0;
      warning_counter1 = 0;
      warning_flag1 = 0 ;
      HAL_GPIO_WritePin(GPIOC,RELAY3_Pin,GPIO_PIN_RESET);  //up left relay
      output_flag1 = 0;
      osDelay(1);
      
    }
    ////////////sensor1 logical oporators end
    
    ////////////sensor2 logical oporators
    if(s2m == 0){
      warning_counter2 = 0;
      warning_flag2 = 0 ;
      osDelay(1);
      HAL_GPIO_WritePin(GPIOB,RELAY1_Pin,GPIO_PIN_RESET);
      //HAL_GPIO_WritePin(GPIOC,RELAY3_Pin,GPIO_PIN_RESET);  //up left relay
      output_flag2 = 0;
      
      
    }else if(s2m == 2){
      if(sensor2<s2u_int || sensor2 > s2d_int && warning_flag2 == 0){
        warning_counter2 = 0;
        warning_flag2 = 1 ;
        //HAL_GPIO_WritePin(GPIOC,RELAY3_Pin,GPIO_PIN_SET);  //up left relay
        output_flag1 = 1;
        
      }else if(sensor2>s2u_int && sensor2 < s2d_int){
        warning_flag2 = 0 ;
        // HAL_GPIO_WritePin(GPIOC,RELAY3_Pin,GPIO_PIN_RESET);  //up left relay
        output_flag1 = 0;
      }
      
    }else if(s2m == 1){
      if((sensor2>s2u_int && warning_flag2 == 0 ) || (sensor2 < s2d_int && warning_flag2 == 0 )){
        if(sensor2>s2u_int  && warning_flag2 == 0 ){
          warning_counter2 = 0;
          warning_flag2 = 1 ;
          //HAL_GPIO_WritePin(GPIOC,RELAY3_Pin,GPIO_PIN_SET);  //up left relay
          output_flag1 = 1;
          osDelay(1);
          
        }else if(sensor2<=s2u_int && sensor2 > s2d_int ){
          warning_flag2 = 0 ;
          osDelay(1);
          // HAL_GPIO_WritePin(GPIOC,RELAY3_Pin,GPIO_PIN_RESET);  //up left relay
          output_flag1 = 0;
        }
        
      }else if(sensor2<=s2u_int && sensor2 > s2d_int ){
        warning_flag2 = 0 ;
        //HAL_GPIO_WritePin(GPIOC,RELAY3_Pin,GPIO_PIN_RESET);  //up left relay
        //output_flag1 = 0;
        // HAL_Delay(1);
      }
    }else if(s2m == 3){ //for summer
      if(sensor2 >= s2u_int ){
        warning_flag2 = 0 ;
        // turns the cooler on
        HAL_GPIO_WritePin(GPIOB,RELAY1_Pin,GPIO_PIN_RESET);
        output_flag2 = 0;
      }else if(sensor2 < s2d_int ){
        warning_flag2 = 1 ;
        // turns the cooler off
        HAL_GPIO_WritePin(GPIOB,RELAY1_Pin,GPIO_PIN_SET);              
        output_flag2 = 1;
      }
      
    }else if(s2m == 4){ // for winter
      if(sensor2 >= s2u_int ){
        warning_flag2 = 1 ;
        // turns the heater off
        HAL_GPIO_WritePin(GPIOB,RELAY1_Pin,GPIO_PIN_SET);
        output_flag2 = 1;
      }else if(sensor2 < s2d_int ){
        warning_flag2 = 0 ;
        // turns the heater on
        HAL_GPIO_WritePin(GPIOB,RELAY1_Pin,GPIO_PIN_RESET);
        output_flag2 = 0;
        
      }
      
    }else if(s2m == 5){// at will oporation
      HAL_GPIO_WritePin(GPIOB,RELAY1_Pin,GPIO_PIN_SET);
      output_flag2 = 1;  
      
      
    }
    else{
      warning_counter2 = 0;
      warning_flag2 = 0 ;
      osDelay(1);
      HAL_GPIO_WritePin(GPIOB,RELAY1_Pin,GPIO_PIN_RESET);
      output_flag2 = 0;
      
    }
    
    ////////////sensor2 logical oporators end
    
    ////////////sensor3 logical oporators
    if(number_of_sensors >= 3){
      
      if(s3m == 0){
        warning_counter3 = 0;
        warning_flag3 = 0 ;
        osDelay(1);
        //HAL_GPIO_WritePin(GPIOC,RELAY3_Pin,GPIO_PIN_RESET);  //up left relay
        // output_flag1 = 0;
        
        
      }else if(s3m == 2){
        if(sensor3<s3u_int || sensor3 > s3d_int && warning_flag3 == 0){
          warning_counter3 = 0;
          warning_flag3 = 1 ;
          //HAL_GPIO_WritePin(GPIOC,RELAY3_Pin,GPIO_PIN_SET);  //up left relay
          //output_flag1 = 1;
          
        }else if(sensor3>s3u_int && sensor3 < s3d_int){
          warning_flag3 = 0 ;
          //  HAL_GPIO_WritePin(GPIOC,RELAY3_Pin,GPIO_PIN_RESET);  //up left relay
          //output_flag1 = 0;
        }
        
      }else if(s3m == 1){
        if((sensor3>s3u_int && warning_flag3 == 0 ) || (sensor3 < s3d_int && warning_flag3 == 0 )){
          if(sensor3>s3u_int  && warning_flag3 == 0 ){
            warning_counter3 = 0;
            warning_flag3 = 1 ;
            //HAL_GPIO_WritePin(GPIOC,RELAY3_Pin,GPIO_PIN_SET);  //up left relay
            // output_flag1 = 1;
            osDelay(1);
            
          }else if(sensor3<=s3u_int && sensor3 > s3d_int ){
            warning_flag3 = 0 ;
            osDelay(1);
            // HAL_GPIO_WritePin(GPIOC,RELAY3_Pin,GPIO_PIN_RESET);  //up left relay
            // output_flag1 = 0;
          }
          
        }
      }else{
        warning_counter3 = 0;
        warning_flag3 = 0 ;
        osDelay(1);
        // HAL_GPIO_WritePin(GPIOC,RELAY3_Pin,GPIO_PIN_RESET);  //up left relay
        //output_flag1 = 0;
        
      }
      
    }
    ////////////sensor3 logical oporators end
    
    ////////////sensor4logical oporators
    if(number_of_sensors >= 4){
      
      if(s4m == 0){
        warning_counter4 = 0;
        warning_flag4 = 0 ;
        osDelay(1);
        // HAL_GPIO_WritePin(GPIOC,RELAY3_Pin,GPIO_PIN_RESET);  //up left relay
        //output_flag1 = 0;
        
        
      }else if(s4m == 2){
        if(sensor4<s4u_int || sensor4 > s4d_int && warning_flag4 == 0){
          warning_counter4 = 0;
          warning_flag4 = 1 ;
          // HAL_GPIO_WritePin(GPIOC,RELAY3_Pin,GPIO_PIN_SET);  //up left relay
          //output_flag1 = 1;
          
        }else if(sensor4>s4u_int && sensor4 < s4d_int){
          warning_flag4 = 0 ;
          // HAL_GPIO_WritePin(GPIOC,RELAY3_Pin,GPIO_PIN_RESET);  //up left relay
          //output_flag1 = 0;
        }
        
      }else if(s4m == 1){
        if((sensor4>s4u_int && warning_flag4 == 0 ) || (sensor4 < s4d_int && warning_flag4 == 0 )){
          if(sensor4>s4u_int  && warning_flag4 == 0 ){
            warning_counter4 = 0;
            warning_flag4= 1 ;
            osDelay(1);
            //HAL_GPIO_WritePin(GPIOC,RELAY3_Pin,GPIO_PIN_SET);  //up left relay
            //output_flag1 = 1;
            
          }else if(sensor4<=s4u_int && sensor4 > s4d_int ){
            warning_flag4 = 0 ;
            osDelay(1);
            // HAL_GPIO_WritePin(GPIOC,RELAY3_Pin,GPIO_PIN_RESET);  //up left relay
            ///output_flag1 = 0;
          }
          
        }
      }else{
        warning_counter4 = 0;
        warning_flag4 = 0 ;
        osDelay(1);
        // HAL_GPIO_WritePin(GPIOC,RELAY3_Pin,GPIO_PIN_RESET);  //up left relay
        // output_flag1 = 0;
        
      }
      
    }
    ////////////sensor4logical oporators end
    
    ////////////sensor5logical oporators
    if(number_of_sensors >= 5){
      
      if(s5m == 0){
        warning_counter5 = 0;
        warning_flag5 = 0 ;
        osDelay(1);
        
        
      }else if(s5m == 2){
        if(sensor5<s5u_int || sensor5 > s5d_int && warning_flag5 == 0){
          warning_counter5 = 0;
          warning_flag5 = 1 ;
          
        }else if(sensor5>s5u_int && sensor5 < s5d_int){
          warning_flag5 = 0 ;
        }
        
      }else if(s5m == 1){
        if((sensor5>s5u_int && warning_flag5 == 0 ) || (sensor5 < s5d_int && warning_flag5 == 0 )){
          if(sensor5>s5u_int  && warning_flag5 == 0 ){
            warning_counter5 = 0;
            warning_flag5= 1 ;
            osDelay(1);
            
          }else if(sensor4<=s5u_int && sensor5 > s5d_int ){
            warning_flag5 = 0 ;
            osDelay(1);
          }
          
        }
      }else{
        warning_counter5 = 0;
        warning_flag5 = 0 ;
        osDelay(1);
        
      }
    }
    ////////////sensor5 logical oporators end
    
    /*
    /////////////////////////////sending first sms
    if(warning_counter1 > warning_response_time && warning_flag1 == 1 && sms_flag == 0 && sms_step == 1 && sim_card_flag == 1){
    sms_result=Open_Warning_SMS(sms_step);
    sms_time_counter = 0;
    sms_flag = 1;
    
  }
    
    
    if(warning_counter1 > warning_response_time && warning_flag1 == 1 && sms_flag == 1 && sms_time_counter > 60 && sms_step == 1 && sim_card_flag == 1){
    warning_counter1 = 0;
    sms_flag = 0 ;
    sms_result=send_warning_sms();
    sms_time_counter =0;
    sms_step = 2;
    number_change_timer = 0;
    
    
  }
    /////////////////////////////////sending second sms
    if(number_change_timer > 10000 && warning_flag1 == 1 && sms_flag == 0 && sms_step == 2 && sim_card_flag == 1){
    sms_result=Open_Warning_SMS(sms_step);
    sms_time_counter = 0;
    sms_flag = 1;
    
  }
    if(warning_flag1 == 1 && sms_flag == 1 && sms_time_counter > 60 && sms_step == 2 && sim_card_flag == 1){
    warning_counter1 = 0;
    sms_flag = 0 ;
    sms_result=send_warning_sms();
    sms_time_counter =0;
    sms_step = 3;
    number_change_timer = 0;
    
  }
    /////////////////////////////////sending third sms
    if(number_change_timer > 10000 && warning_flag1 == 1 && sms_flag == 0 && sms_step == 3 && sim_card_flag == 1){
    sms_result=Open_Warning_SMS(sms_step);
    sms_time_counter = 0;
    sms_flag = 1;
    
  }
    if(warning_flag1 == 1 && sms_flag == 1 && sms_time_counter > 60 && sms_step == 3 && sim_card_flag == 1){
    warning_counter1 = 0;
    sms_flag = 0 ;
    sms_result=send_warning_sms();
    sms_time_counter =0;
    number_change_timer = 0;
    sms_step = 1;
    warning_response_time = 1800000;
    
  }
    */
    
    
    /////////////////////////////////////////////
    //HAL_GPIO_WritePin(GPIOB,RELAY1_Pin,GPIO_PIN_SET);
    // HAL_GPIO_WritePin(GPIOC,RELAY2_Pin,GPIO_PIN_SET);
    //HAL_GPIO_WritePin(GPIOC,RELAY3_Pin,GPIO_PIN_SET);  //up left relay
    //HAL_GPIO_WritePin(GPIOA,RELAY4_Pin,GPIO_PIN_SET);
    ////////////////////////////////////////////////////////////moving between the tabs
    if(HAL_GPIO_ReadPin(GPIOC, RIGHT_KEY_Pin)==1 && en_r == 0){
      en_r = 1;
    }
    if(HAL_GPIO_ReadPin(GPIOC, RIGHT_KEY_Pin)==0 && en_r == 1){
      menu_time_counter = 0;
      en_r = 0;
      tab_counter= tab_counter + 1 ;
      menu_counter = 0;
      if (tab_counter>2){
        tab_counter = 0;
      }
    }
    
    if(HAL_GPIO_ReadPin(GPIOB,LEFT_KEY_Pin)==1 && en_l == 0){
      en_l = 1;
    }
    if(HAL_GPIO_ReadPin(GPIOB,LEFT_KEY_Pin)==0 && en_l == 1){
      menu_time_counter = 0;
      en_l = 0;
      tab_counter =tab_counter - 1 ;
      menu_counter = 0;
      if(tab_counter<0){
        tab_counter = 2 ;
      }
    }
    ////////////////////////////////////////////////////////////
    ///////////////////////////////////////////////////////////changing the settting
    if(HAL_GPIO_ReadPin(GPIOC,SET_KEY_Pin)==1 && en_s == 0){
      en_s = 1;
    }
    if(HAL_GPIO_ReadPin(GPIOC,SET_KEY_Pin)==0 && en_s == 1){
      menu_time_counter = 0;
      en_s = 0;
      menu_counter= menu_counter+1 ;
      if(tab_counter == 0 && menu_counter > 2){
        menu_counter = 0;
        
        
      }else if(tab_counter ==1 && menu_counter > 5){
        menu_counter = 0;
        
      }else if(tab_counter ==2 && menu_counter > 3){
        menu_counter = 0;
        
        
      }
    }
    ///////////////////////////////////////////////////////////////first tab
    if(tab_counter == 0){
      HAL_GPIO_WritePin(GPIOC,TAB3_Pin,GPIO_PIN_RESET) ;
      HAL_GPIO_WritePin(GPIOB,TAB1_Pin,GPIO_PIN_SET);
      HAL_GPIO_WritePin(GPIOB,TAB2_Pin,GPIO_PIN_RESET);
      //////////////////////////////////////////////normal view tab one
      if (menu_counter== 0){
        if(sensor_index==1 ){
          test_segment = seven_segment(sensor1);
        }else if(sensor_index == 2){
          test_segment = seven_segment(sensor2);
        }else if(sensor_index == 3){
          test_segment = seven_segment(sensor3);
        }else if(sensor_index == 4){
          test_segment = seven_segment(sensor4);
        }else if(sensor_index == 5){
          test_segment = seven_segment(sensor5);
        }
        /*
        else if(sensor_index == 6){
        test_segment = seven_segment(sensor6);
      }else if(sensor_index == 7){
        test_segment = seven_segment(sensor7);
      }else if(sensor_index == 8){
        test_segment = seven_segment(sensor8);
      }else if(sensor_index == 9){
        test_segment = seven_segment(sensor9);
      }else if(sensor_index == 10){
        test_segment = seven_segment(sensor10);
      }
        */else if(sensor_index == 11){
          test_segment = seven_segment(input_flag1);
        }else if(sensor_index == 12){
          test_segment = seven_segment(input_flag2);
        }
        /////////////////////////////////////////////setting one
      }else if(menu_counter == 1){
        if(menu_time_counter > menu_terminate_time){
          menu_counter = 0;
        }
        test_segment = letter_segment(s,n,0,0);
        test_segment = seven_segment(sensor_index);
        if(HAL_GPIO_ReadPin(GPIOC,UP_KEY_Pin) ==1 &&en_u == 0){
          en_u = 1 ;
        }else if(HAL_GPIO_ReadPin(GPIOC,UP_KEY_Pin) ==0 &&en_u == 1) {
          menu_time_counter = 0;
          en_u = 0;
          sensor_index = sensor_index +1;
          if(sensor_index>number_of_sensors && sensor_index < 11){
            sensor_index = 11 ;
          }
          if(sensor_index > 12 ){
            sensor_index = 12 ;
          }
          EE_WriteVariable(VirtAddVarTab[1],sensor_index );
        }
        if(HAL_GPIO_ReadPin(DOWN_KEY_GPIO_Port,DOWN_KEY_Pin) == 1 && en_d == 0) {
          en_d = 1 ;
        }else if (HAL_GPIO_ReadPin(DOWN_KEY_GPIO_Port,DOWN_KEY_Pin) ==0 && en_d == 1){
          menu_time_counter = 0;
          en_d = 0;
          sensor_index = sensor_index -1;
          if(sensor_index>number_of_sensors && sensor_index < 11){
            
            sensor_index = number_of_sensors;
          }
          if(sensor_index < 1 ){
            sensor_index = 1 ;
            
          }
          EE_WriteVariable(VirtAddVarTab[1],sensor_index );
          
        }
        /////////////////////////////////////////////////////////////////setting two
      }else if(menu_counter == 2){
        if(menu_time_counter > menu_terminate_time){
          menu_counter = 0;
        }
        test_segment = letter_segment(n,s,0,0);
        test_segment = seven_segment(number_of_sensors);
        if(HAL_GPIO_ReadPin(GPIOC,UP_KEY_Pin) ==1 &&en_u == 0){
          en_u = 1 ;
        }else if(HAL_GPIO_ReadPin(GPIOC,UP_KEY_Pin) ==0 &&en_u == 1) {
          menu_time_counter = 0;
          en_u = 0;
          number_of_sensors = number_of_sensors +1;
          if(number_of_sensors > 14 ){
            number_of_sensors = 14 ;
            
          }
          EE_WriteVariable(VirtAddVarTab[61],number_of_sensors );
        }
        if(HAL_GPIO_ReadPin(DOWN_KEY_GPIO_Port,DOWN_KEY_Pin) == 1 && en_d == 0) {
          en_d = 1 ;
        }else if (HAL_GPIO_ReadPin(DOWN_KEY_GPIO_Port,DOWN_KEY_Pin) ==0 && en_d == 1){
          menu_time_counter = 0;
          en_d = 0;
          number_of_sensors = number_of_sensors -1;
          if(number_of_sensors < 2 ){
            number_of_sensors = 2 ;
            
          }
          EE_WriteVariable(VirtAddVarTab[61],number_of_sensors );
          
        }
        
      }
      /////////////////////////////////////////////////////////////////////second tab
      
    }else if(tab_counter == 1){
      if(menu_counter == 0){
        HAL_GPIO_WritePin(GPIOC,TAB3_Pin,GPIO_PIN_RESET) ;
        HAL_GPIO_WritePin(GPIOB,TAB1_Pin,GPIO_PIN_RESET);
        HAL_GPIO_WritePin(GPIOB,TAB2_Pin,GPIO_PIN_SET);
        RTC_TimeShow(aShowTime);
        memcpy(hour_a,aShowTime,2);
        memcpy(minute_a,aShowTime+3,2);
        memcpy(second_a,aShowTime+6,2);
        hour = atoi(hour_a);
        minute = atoi(minute_a);
        second = atoi(second_a);
        set_hour = hour;
        set_minute= minute ;
        if(second_flag ==0){
          time_show(hour,minute,second,0);
        }else if(second_flag ==1){
          time_show(hour,minute,second,1);
        }else if(second_flag == 2){
          time_show(hour,minute,second,0);
          second_flag = 0;
          second_counter = 0 ;
        }
        //////////////////////hour set menu
      }else if (menu_counter == 1){
        if(menu_time_counter > menu_terminate_time){
          menu_counter = 0;
        }
        //set_hour = hour ;
        test_segment = letter_segment(H,d,0,0);
        test_segment = seven_segment(set_hour);
        if(HAL_GPIO_ReadPin(GPIOC,UP_KEY_Pin) ==1 &&en_u == 0){
          en_u = 1 ;
        }else if(HAL_GPIO_ReadPin(GPIOC,UP_KEY_Pin) ==0 &&en_u == 1) {
          menu_time_counter = 0;
          en_u = 0;
          set_hour = set_hour +1;
          if(set_hour > 23 ){
            set_hour = 0 ;
          }
          
        }
        if(HAL_GPIO_ReadPin(DOWN_KEY_GPIO_Port,DOWN_KEY_Pin) == 1 && en_d == 0) {
          en_d = 1 ;
        }else if (HAL_GPIO_ReadPin(DOWN_KEY_GPIO_Port,DOWN_KEY_Pin) ==0 && en_d == 1){
          menu_time_counter = 0;
          en_d = 0;
          set_hour = set_hour -1;
          if(set_hour < 0 ){
            set_hour = 23 ;
            
          }
          //  uint8_t hour_hex,minute_hex ;
          //uint8_t hour_str[3],minute_str[3];
          //sprintf("%02X",1) ;
          //sprintf(hour_str, "%02X", set_hour);
          RTC_SET_TIME_DATE(set_hour,set_hour);
          //RTC_SET_TIME_DATE((char *)set_hour,(char *)set_minute);
          
        }
        ///////////////////
      }else if (menu_counter == 2){
        if(menu_time_counter > menu_terminate_time){
          menu_counter = 0;
        }
        //set_minute = minute;
        test_segment = letter_segment(d,d,0,0);
        test_segment = seven_segment(set_minute);
        if(HAL_GPIO_ReadPin(GPIOC,UP_KEY_Pin) ==1 &&en_u == 0){
          en_u = 1 ;
        }else if(HAL_GPIO_ReadPin(GPIOC,UP_KEY_Pin) ==0 &&en_u == 1) {
          menu_time_counter = 0;
          en_u = 0;
          set_minute = set_minute +1;
          if(set_minute > 59 ){
            set_minute = 0 ;
          }
          
        }
        if(HAL_GPIO_ReadPin(DOWN_KEY_GPIO_Port,DOWN_KEY_Pin) == 1 && en_d == 0) {
          en_d = 1 ;
        }else if (HAL_GPIO_ReadPin(DOWN_KEY_GPIO_Port,DOWN_KEY_Pin) ==0 && en_d == 1){
          menu_time_counter = 0;
          en_d = 0;
          set_minute = set_minute -1;
          if(set_minute < 0 ){
            set_minute = 59 ;
            
          }
          
        }
        RTC_SET_TIME_DATE(set_hour,set_minute);
        ///////////////////
      }else if(menu_counter == 3){
        if(menu_time_counter > menu_terminate_time){
          menu_counter = 0;
        }
        
        if(sensor_index ==1){
          
          if(s1d > sign_determine_point){
            s1d_int = (s1d - 100 )* -1 ;
          }else if(s1d<sign_determine_point){
            s1d_int = s1d;
          }
          test_segment = letter_segment(L,0,0,0);
          test_segment = seven_segment(s1d_int);
          if(HAL_GPIO_ReadPin(GPIOC,UP_KEY_Pin) ==1 &&en_u == 0){
            en_u = 1;
          }else if(HAL_GPIO_ReadPin(GPIOC,UP_KEY_Pin) ==0 &&en_u == 1) {
            menu_time_counter = 0;
            en_u = 0;
            s1d_int = s1d_int +1;
            if(s1d_int > sign_determine_point ){
              s1d_int = -30 ;
            }
            if(s1d_int > 0){
              s1d=s1d_int;
            }else if(s1d_int < 0){
              s1d = (abs(s1d_int)) + 100 ;
            }
            EE_WriteVariable(VirtAddVarTab[5],s1d );  //s1d
          }
          
          if(HAL_GPIO_ReadPin(DOWN_KEY_GPIO_Port,DOWN_KEY_Pin) == 1 && en_d == 0) {
            en_d = 1 ;
          }else if (HAL_GPIO_ReadPin(DOWN_KEY_GPIO_Port,DOWN_KEY_Pin) ==0 && en_d == 1){
            menu_time_counter = 0;
            en_d = 0;
            s1d_int = s1d_int -1;
            if(s1d_int < -30){
              s1d_int = sign_determine_point ;
              
            }
            
            if(s1d_int > 0){
              s1d=s1d_int;
            }else if(s1d_int < 0){
              s1d = (abs(s1d_int)) + 100 ;
            }
            
            EE_WriteVariable(VirtAddVarTab[5],s1d );//s1d
          }
          
        }else if(sensor_index == 2){
          if(s2d > sign_determine_point){
            s2d_int = (s2d - 100 )* -1 ;
          }else if(s2d<sign_determine_point){
            s2d_int = s2d;
          }
          test_segment = letter_segment(L,0,0,0);
          test_segment = seven_segment(s2d_int);
          if(HAL_GPIO_ReadPin(GPIOC,UP_KEY_Pin) ==1 &&en_u == 0){
            en_u = 1 ;
          }else if(HAL_GPIO_ReadPin(GPIOC,UP_KEY_Pin) ==0 &&en_u == 1) {
            en_u = 0;
            s2d_int = s2d_int +1;
            if(s2d_int > sign_determine_point ){
              s2d_int = -30 ;
            }
            if(s2d_int > 0){
              s2d=s2d_int;
            }else if(s2d_int < 0){
              s2d = (abs(s2d_int)) + 100 ;
            }
            EE_WriteVariable(VirtAddVarTab[8],s2d );//s1d
          }
          
          if(HAL_GPIO_ReadPin(DOWN_KEY_GPIO_Port,DOWN_KEY_Pin) == 1 && en_d == 0) {
            en_d = 1 ;
          }else if (HAL_GPIO_ReadPin(DOWN_KEY_GPIO_Port,DOWN_KEY_Pin) ==0 && en_d == 1){
            en_d = 0;
            s2d_int = s2d_int -1;
            if(s2d_int < -30 ){
              s2d_int = sign_determine_point ;
              
            }
            if(s2d_int > 0){
              s2d=s2d_int;
            }else if(s2d_int < 0){
              s2d = (abs(s2d_int)) + 100 ;
            }
            EE_WriteVariable(VirtAddVarTab[8],s2d );//s1d
          }
          
          
        }else if(sensor_index == 3){
          if(s3d > sign_determine_point){
            s3d_int = (s3d - 100 )* -1 ;
          }else if(s3d<sign_determine_point){
            s3d_int = s3d;
          }
          test_segment = letter_segment(L,0,0,0);
          test_segment = seven_segment(s3d_int);
          if(HAL_GPIO_ReadPin(GPIOC,UP_KEY_Pin) ==1 &&en_u == 0){
            en_u = 1 ;
          }else if(HAL_GPIO_ReadPin(GPIOC,UP_KEY_Pin) ==0 &&en_u == 1) {
            en_u = 0;
            s3d_int = s3d_int +1;
            if(s3d_int > sign_determine_point ){
              s3d_int = -30 ;
            }
            if(s3d_int > 0){
              s3d=s3d_int;
            }else if(s3d_int < 0){
              s3d = (abs(s3d_int)) + 100 ;
            }
            EE_WriteVariable(VirtAddVarTab[11],s3d );//s1d
          }
          
          if(HAL_GPIO_ReadPin(DOWN_KEY_GPIO_Port,DOWN_KEY_Pin) == 1 && en_d == 0) {
            en_d = 1 ;
          }else if (HAL_GPIO_ReadPin(DOWN_KEY_GPIO_Port,DOWN_KEY_Pin) ==0 && en_d == 1){
            en_d = 0;
            s3d_int = s3d_int -1;
            if(s3d_int < -30 ){
              s3d_int = sign_determine_point ;
              
            }
            if(s3d_int > 0){
              s3d=s3d_int;
            }else if(s3d_int < 0){
              s3d = (abs(s3d_int)) + 100 ;
            }
            EE_WriteVariable(VirtAddVarTab[11],s3d );//s1d
          }
          
        }else if(sensor_index == 4){
          if(s4d > sign_determine_point){
            s4d_int = (s4d - 100 )* -1 ;
          }else if(s4d<sign_determine_point){
            s4d_int = s4d;
          }
          test_segment = letter_segment(L,0,0,0);
          test_segment = seven_segment(s4d_int);
          if(HAL_GPIO_ReadPin(GPIOC,UP_KEY_Pin) ==1 &&en_u == 0){
            en_u = 1 ;
          }else if(HAL_GPIO_ReadPin(GPIOC,UP_KEY_Pin) ==0 &&en_u == 1) {
            en_u = 0;
            s4d_int = s4d_int +1;
            if(s4d_int > sign_determine_point ){
              s4d_int = -30 ;
            }
            if(s4d_int > 0){
              s4d=s4d_int;
            }else if(s4d_int < 0){
              s4d = (abs(s4d_int)) + 100 ;
            }
            EE_WriteVariable(VirtAddVarTab[14],s4d );//s1d
          }
          
          if(HAL_GPIO_ReadPin(DOWN_KEY_GPIO_Port,DOWN_KEY_Pin) == 1 && en_d == 0) {
            en_d = 1 ;
          }else if (HAL_GPIO_ReadPin(DOWN_KEY_GPIO_Port,DOWN_KEY_Pin) ==0 && en_d == 1){
            en_d = 0;
            s4d_int = s4d_int -1;
            if(s4d_int < -30 ){
              s4d_int = sign_determine_point ;
              
            }
            if(s4d_int > 0){
              s4d=s4d_int;
            }else if(s4d_int < 0){
              s4d = (abs(s4d_int)) + 100 ;
            }
            EE_WriteVariable(VirtAddVarTab[14],s4d );//s1d
          }
          
        }else if(sensor_index == 5){
          if(s5d > sign_determine_point){
            s5d_int = (s5d - 100 )* -1 ;
          }else if(s5d<sign_determine_point){
            s5d_int = s5d;
          }
          test_segment = letter_segment(L,0,0,0);
          test_segment = seven_segment(s5d_int);
          if(HAL_GPIO_ReadPin(GPIOC,UP_KEY_Pin) ==1 &&en_u == 0){
            en_u = 1 ;
          }else if(HAL_GPIO_ReadPin(GPIOC,UP_KEY_Pin) ==0 &&en_u == 1) {
            en_u = 0;
            s5d_int = s5d_int +1;
            if(s5d_int > sign_determine_point ){
              s5d_int = -30 ;
            }
            if(s5d_int > 0){
              s5d=s5d_int;
            }else if(s5d_int < 0){
              s5d = (abs(s5d_int)) + 100 ;
            }
            EE_WriteVariable(VirtAddVarTab[17],s5d );//s1d
          }
          
          if(HAL_GPIO_ReadPin(DOWN_KEY_GPIO_Port,DOWN_KEY_Pin) == 1 && en_d == 0) {
            en_d = 1 ;
          }else if (HAL_GPIO_ReadPin(DOWN_KEY_GPIO_Port,DOWN_KEY_Pin) ==0 && en_d == 1){
            en_d = 0;
            s5d_int = s5d_int -1;
            if(s5d_int < -30){
              s5d_int = sign_determine_point ;
              
            }
            if(s5d_int > 0){
              s5d=s5d_int;
            }else if(s5d_int < 0){
              s5d = (abs(s5d_int)) + 100 ;
            }
            EE_WriteVariable(VirtAddVarTab[17],s5d );//s1d
          }
          
        }
        /*
        else if(sensor_index == 6){
        s6d_int  = s6d ;
        test_segment = letter_segment(L,0,0,0);
        test_segment = seven_segment(s6d_int);
        if(HAL_GPIO_ReadPin(GPIOC,UP_KEY_Pin) ==1 &&en_u == 0){
        en_u = 1 ;
      }else if(HAL_GPIO_ReadPin(GPIOC,UP_KEY_Pin) ==0 &&en_u == 1) {
        en_u = 0;
        s6d_int = s6d_int +1;
        if(s6d_int > 60 ){
        s6d_int = 0 ;
      }
        s6d = s6d_int ;
        EE_WriteVariable(VirtAddVarTab[20],s6d );//s1d
      }
        
        if(HAL_GPIO_ReadPin(DOWN_KEY_GPIO_Port,DOWN_KEY_Pin) == 1 && en_d == 0) {
        en_d = 1 ;
      }else if (HAL_GPIO_ReadPin(DOWN_KEY_GPIO_Port,DOWN_KEY_Pin) ==0 && en_d == 1){
        en_d = 0;
        s6d_int = s6d_int -1;
        if(s6d_int < 0 ){
        s6d_int = 60 ;
        
      }
        s6d = s6d_int ;
        EE_WriteVariable(VirtAddVarTab[20],s6d );//s1d
      }
        
      }else if(sensor_index == 7){
        s7d_int = s7d;
        test_segment = letter_segment(L,0,0,0);
        test_segment = seven_segment(s7d_int);
        if(HAL_GPIO_ReadPin(GPIOC,UP_KEY_Pin) ==1 &&en_u == 0){
        en_u = 1 ;
      }else if(HAL_GPIO_ReadPin(GPIOC,UP_KEY_Pin) ==0 &&en_u == 1) {
        en_u = 0;
        s7d_int = s7d_int +1;
        if(s7d_int > 60 ){
        s7d_int = 0 ;
      }
        s7d = s7d_int ;
        EE_WriteVariable(VirtAddVarTab[23],s7d );//s1d
      }
        
        if(HAL_GPIO_ReadPin(DOWN_KEY_GPIO_Port,DOWN_KEY_Pin) == 1 && en_d == 0) {
        en_d = 1 ;
      }else if (HAL_GPIO_ReadPin(DOWN_KEY_GPIO_Port,DOWN_KEY_Pin) ==0 && en_d == 1){
        en_d = 0;
        s7d_int = s7d_int -1;
        if(s7d_int < 0 ){
        s7d_int = 60 ;
        
      }
        s7d = s7d_int ;
        EE_WriteVariable(VirtAddVarTab[23],s7d );//s1d
      }
        
      }else if(sensor_index == 8){
        s8d_int = s8d ;
        test_segment = letter_segment(L,0,0,0);
        test_segment = seven_segment(s8d_int);
        if(HAL_GPIO_ReadPin(GPIOC,UP_KEY_Pin) ==1 &&en_u == 0){
        en_u = 1 ;
      }else if(HAL_GPIO_ReadPin(GPIOC,UP_KEY_Pin) ==0 &&en_u == 1) {
        en_u = 0;
        s8d_int = s8d_int +1;
        if(s8d_int > 60 ){
        s8d_int = 0 ;
      }
        s8d = s8d_int;
        EE_WriteVariable(VirtAddVarTab[26],s8d );//s1d
      }
        
        if(HAL_GPIO_ReadPin(DOWN_KEY_GPIO_Port,DOWN_KEY_Pin) == 1 && en_d == 0) {
        en_d = 1 ;
      }else if (HAL_GPIO_ReadPin(DOWN_KEY_GPIO_Port,DOWN_KEY_Pin) ==0 && en_d == 1){
        en_d = 0;
        s8d_int = s8d_int -1;
        if(s8d_int < 0 ){
        s8d_int = 60 ;
        
      }
        s8d = s8d_int;
        EE_WriteVariable(VirtAddVarTab[26],s8d );//s1d
      }
        
      }else if(sensor_index == 9){
        s9d_int = s9d ;
        test_segment = letter_segment(L,0,0,0);
        test_segment = seven_segment(s9d_int);
        if(HAL_GPIO_ReadPin(GPIOC,UP_KEY_Pin) ==1 &&en_u == 0){
        en_u = 1 ;
      }else if(HAL_GPIO_ReadPin(GPIOC,UP_KEY_Pin) ==0 &&en_u == 1) {
        en_u = 0;
        s9d_int = s9d_int +1;
        if(s9d_int > 60 ){
        s9d_int = 0 ;
      }
        s9d = s9d_int;
        EE_WriteVariable(VirtAddVarTab[29],s9d );//s1d
      }
        
        if(HAL_GPIO_ReadPin(DOWN_KEY_GPIO_Port,DOWN_KEY_Pin) == 1 && en_d == 0) {
        en_d = 1 ;
      }else if (HAL_GPIO_ReadPin(DOWN_KEY_GPIO_Port,DOWN_KEY_Pin) ==0 && en_d == 1){
        en_d = 0;
        s9d_int = s9d_int -1;
        if(s9d_int < 0 ){
        s9d_int = 60 ;
        
      }
        s9d = s9d_int;
        EE_WriteVariable(VirtAddVarTab[29],s9d );//s1d
      }
        
      }else if(sensor_index == 10){
        s10d_int = s10d;
        test_segment = letter_segment(L,0,0,0);
        test_segment = seven_segment(s10d_int);
        if(HAL_GPIO_ReadPin(GPIOC,UP_KEY_Pin) ==1 &&en_u == 0){
        en_u = 1 ;
      }else if(HAL_GPIO_ReadPin(GPIOC,UP_KEY_Pin) ==0 &&en_u == 1) {
        en_u = 0;
        s10d_int = s10d_int +1;
        if(s10d_int > 60 ){
        s10d_int = 0 ;
      }
        s10d = s10d_int ;
        EE_WriteVariable(VirtAddVarTab[32],s10d );//s1d
      }
        
        if(HAL_GPIO_ReadPin(DOWN_KEY_GPIO_Port,DOWN_KEY_Pin) == 1 && en_d == 0) {
        en_d = 1 ;
      }else if (HAL_GPIO_ReadPin(DOWN_KEY_GPIO_Port,DOWN_KEY_Pin) ==0 && en_d == 1){
        en_d = 0;
        s10d_int = s10d_int -1;
        if(s10d_int < 0 ){
        s10d_int = 60 ;
        
      }
        s10d = s10d_int ;
        EE_WriteVariable(VirtAddVarTab[32],s10d );//s1d
      }
        
        
      }
        */
        else if(sensor_index == 11 || sensor_index == 12){
          
          menu_counter = 5;
        }
        
        
        
        
      }else if(menu_counter == 4){
        if(menu_time_counter > menu_terminate_time){
          menu_counter = 0;
        }
        if(sensor_index ==1){
          if(s1u > sign_determine_point){
            s1u_int = (s1u - 100 )* -1 ;
          }else if(s1u<sign_determine_point){
            s1u_int = s1u;
          }
          test_segment = letter_segment(H,0,0,0);
          test_segment = seven_segment(s1u_int);
          if(HAL_GPIO_ReadPin(GPIOC,UP_KEY_Pin) ==1 &&en_u == 0){
            en_u = 1 ;
          }else if(HAL_GPIO_ReadPin(GPIOC,UP_KEY_Pin) ==0 &&en_u == 1) {
            menu_time_counter = 0;
            en_u = 0;
            s1u_int = s1u_int +1;
            if(s1u_int > sign_determine_point ){
              s1u_int = -30 ;
            }
            if(s1u_int > 0){
              s1u=s1u_int;
            }else if(s1u_int < 0){
              s1u = (abs(s1u_int)) + 100 ;
            }
            EE_WriteVariable(VirtAddVarTab[4],s1u );//s1u
          }
          
          if(HAL_GPIO_ReadPin(DOWN_KEY_GPIO_Port,DOWN_KEY_Pin) == 1 && en_d == 0) {
            en_d = 1 ;
          }else if (HAL_GPIO_ReadPin(DOWN_KEY_GPIO_Port,DOWN_KEY_Pin) ==0 && en_d == 1){
            en_d = 0;
            s1u_int = s1u_int -1;
            if(s1u_int < -30 ){
              s1u_int = sign_determine_point ;
              
            }
            if(s1u_int > 0){
              s1u=s1u_int;
            }else if(s1u_int < 0){
              s1u = (abs(s1u_int)) + 100 ;
            }
            EE_WriteVariable(VirtAddVarTab[4],s1u );//s1u
          }
          
        }else if(sensor_index == 2){
          if(s2u > sign_determine_point){
            s2u_int = (s2u - 100 )* -1 ;
          }else if(s2u<sign_determine_point){
            s2u_int = s2u;
          }
          test_segment = letter_segment(H,0,0,0);
          test_segment = seven_segment(s2u_int);
          if(HAL_GPIO_ReadPin(GPIOC,UP_KEY_Pin) ==1 &&en_u == 0){
            en_u = 1 ;
          }else if(HAL_GPIO_ReadPin(GPIOC,UP_KEY_Pin) ==0 &&en_u == 1) {
            menu_time_counter = 0;
            en_u = 0;
            s2u_int = s2u_int +1;
            if(s2u_int > sign_determine_point ){
              s2u_int = -30 ;
            }
            if(s2u_int > 0){
              s2u=s2u_int;
            }else if(s2u_int < 0){
              s2u = (abs(s2u_int)) + 100 ;
            }
            EE_WriteVariable(VirtAddVarTab[7],s2u );//s1u
          }
          
          if(HAL_GPIO_ReadPin(DOWN_KEY_GPIO_Port,DOWN_KEY_Pin) == 1 && en_d == 0) {
            en_d = 1 ;
          }else if (HAL_GPIO_ReadPin(DOWN_KEY_GPIO_Port,DOWN_KEY_Pin) ==0 && en_d == 1){
            en_d = 0;
            s2u_int = s2u_int -1;
            if(s2u_int < -30 ){
              s2u_int = sign_determine_point ;
              
            }
            if(s2u_int > 0){
              s2u=s2u_int;
            }else if(s2u_int < 0){
              s2u = (abs(s2u_int)) + 100 ;
            }
            EE_WriteVariable(VirtAddVarTab[7],s2u );//s1u
          }
          
        }else if(sensor_index == 3){
          if(s3u > sign_determine_point){
            s3u_int = (s3u - 100 )* -1 ;
          }else if(s3u<sign_determine_point){
            s3u_int = s3u;
          }
          test_segment = letter_segment(H,0,0,0);
          test_segment = seven_segment(s3u_int);
          if(HAL_GPIO_ReadPin(GPIOC,UP_KEY_Pin) ==1 &&en_u == 0){
            en_u = 1 ;
          }else if(HAL_GPIO_ReadPin(GPIOC,UP_KEY_Pin) ==0 &&en_u == 1) {
            menu_time_counter = 0;
            en_u = 0;
            s3u_int = s3u_int +1;
            if(s3u_int > sign_determine_point ){
              s3u_int = -30 ;
            }
            if(s3u_int > 0){
              s3u=s3u_int;
            }else if(s3u_int < 0){
              s3u = (abs(s3u_int)) + 100 ;
            }
            EE_WriteVariable(VirtAddVarTab[10],s3u );//s1u
          }
          
          if(HAL_GPIO_ReadPin(DOWN_KEY_GPIO_Port,DOWN_KEY_Pin) == 1 && en_d == 0) {
            en_d = 1 ;
          }else if (HAL_GPIO_ReadPin(DOWN_KEY_GPIO_Port,DOWN_KEY_Pin) ==0 && en_d == 1){
            menu_time_counter = 0;
            en_d = 0;
            s3u_int = s3u_int -1;
            if(s3u_int < -30 ){
              s3u_int = sign_determine_point ;
              
            }
            if(s3u_int > 0){
              s3u=s3u_int;
            }else if(s3u_int < 0){
              s3u = (abs(s3u_int)) + 100 ;
            }
            EE_WriteVariable(VirtAddVarTab[10],s3u );//s1u
          }
          
        }else if(sensor_index == 4){
          if(s4u > sign_determine_point){
            s4u_int = (s4u - 100 )* -1 ;
          }else if(s4u<sign_determine_point){
            s4u_int = s4u;
          }
          test_segment = letter_segment(H,0,0,0);
          test_segment = seven_segment(s4u_int);
          if(HAL_GPIO_ReadPin(GPIOC,UP_KEY_Pin) ==1 &&en_u == 0){
            en_u = 1 ;
          }else if(HAL_GPIO_ReadPin(GPIOC,UP_KEY_Pin) ==0 &&en_u == 1) {
            menu_time_counter = 0;
            en_u = 0;
            s4u_int = s4u_int +1;
            if(s4u_int > sign_determine_point ){
              s4u_int = -30 ;
            }
            if(s4u_int > 0){
              s4u=s4u_int;
            }else if(s4u_int < 0){
              s4u = (abs(s4u_int)) + 100 ;
            }
            EE_WriteVariable(VirtAddVarTab[13],s4u );//s1u
          }
          
          if(HAL_GPIO_ReadPin(DOWN_KEY_GPIO_Port,DOWN_KEY_Pin) == 1 && en_d == 0) {
            en_d = 1 ;
          }else if (HAL_GPIO_ReadPin(DOWN_KEY_GPIO_Port,DOWN_KEY_Pin) ==0 && en_d == 1){
            menu_time_counter = 0;
            en_d = 0;
            s4u_int = s4u_int -1;
            if(s4u_int < -30 ){
              s4u_int = sign_determine_point ;
              
            }
            if(s4u_int > 0){
              s4u=s4u_int;
            }else if(s4u_int < 0){
              s4u = (abs(s4u_int)) + 100 ;
            }
            EE_WriteVariable(VirtAddVarTab[13],s4u );//s1u
          }
          
        }else if(sensor_index == 5){
          if(s5u > sign_determine_point){
            s5u_int = (s5u - 100 )* -1 ;
          }else if(s5u<sign_determine_point){
            s5u_int = s5u;
          }
          test_segment = letter_segment(H,0,0,0);
          test_segment = seven_segment(s5u_int);
          if(HAL_GPIO_ReadPin(GPIOC,UP_KEY_Pin) ==1 &&en_u == 0){
            en_u = 1 ;
          }else if(HAL_GPIO_ReadPin(GPIOC,UP_KEY_Pin) ==0 &&en_u == 1) {
            menu_time_counter = 0;
            en_u = 0;
            s5u_int = s5u_int +1;
            if(s5u_int > sign_determine_point ){
              s5u_int = -30 ;
            }
            if(s5u_int > 0){
              s5u=s5u_int;
            }else if(s5u_int < 0){
              s5u = (abs(s5u_int)) + 100 ;
            }
            EE_WriteVariable(VirtAddVarTab[16],s5u );//s1u
          }
          
          if(HAL_GPIO_ReadPin(DOWN_KEY_GPIO_Port,DOWN_KEY_Pin) == 1 && en_d == 0) {
            en_d = 1 ;
          }else if (HAL_GPIO_ReadPin(DOWN_KEY_GPIO_Port,DOWN_KEY_Pin) ==0 && en_d == 1){
            menu_time_counter = 0;
            en_d = 0;
            s5u_int = s5u_int -1;
            if(s5u_int < -30 ){
              s5u_int = sign_determine_point ;
              
            }
            if(s5u_int > 0){
              s5u=s5u_int;
            }else if(s5u_int < 0){
              s5u = (abs(s5u_int)) + 100 ;
            }
            EE_WriteVariable(VirtAddVarTab[16],s5u );//s1u
          }
          
        }
        /*
        else if(sensor_index == 6){
        s6u_int = s6u;
        test_segment = letter_segment(H,0,0,0);
        test_segment = seven_segment(s6u_int);
        if(HAL_GPIO_ReadPin(GPIOC,UP_KEY_Pin) ==1 &&en_u == 0){
        en_u = 1 ;
      }else if(HAL_GPIO_ReadPin(GPIOC,UP_KEY_Pin) ==0 &&en_u == 1) {
        menu_time_counter = 0;
        en_u = 0;
        s6u_int = s6u_int +1;
        if(s6u_int > 60 ){
        s6u_int = 0 ;
      }
        s6u = s6u_int;
        EE_WriteVariable(VirtAddVarTab[19],s6u );//s1u
      }
        
        if(HAL_GPIO_ReadPin(DOWN_KEY_GPIO_Port,DOWN_KEY_Pin) == 1 && en_d == 0) {
        en_d = 1 ;
      }else if (HAL_GPIO_ReadPin(DOWN_KEY_GPIO_Port,DOWN_KEY_Pin) ==0 && en_d == 1){
        menu_time_counter = 0;
        en_d = 0;
        s6u_int = s6u_int -1;
        if(s6u_int < 0 ){
        s6u_int = 60 ;
        
      }
        s6u = s6u_int;
        EE_WriteVariable(VirtAddVarTab[19],s6u );//s1u
      }
      }else if(sensor_index == 7){
        s7u_int   =  s7u ;
        test_segment = letter_segment(H,0,0,0);
        test_segment = seven_segment(s7u_int);
        if(HAL_GPIO_ReadPin(GPIOC,UP_KEY_Pin) ==1 &&en_u == 0){
        en_u = 1 ;
      }else if(HAL_GPIO_ReadPin(GPIOC,UP_KEY_Pin) ==0 &&en_u == 1) {
        menu_time_counter = 0;
        en_u = 0;
        s7u_int = s7u_int +1;
        if(s7u_int > 60 ){
        s7u_int = 0 ;
      }
        s7u =  s7u_int ;
        EE_WriteVariable(VirtAddVarTab[22],s7u );//s1u
      }
        
        if(HAL_GPIO_ReadPin(DOWN_KEY_GPIO_Port,DOWN_KEY_Pin) == 1 && en_d == 0) {
        en_d = 1 ;
      }else if (HAL_GPIO_ReadPin(DOWN_KEY_GPIO_Port,DOWN_KEY_Pin) ==0 && en_d == 1){
        menu_time_counter = 0;
        en_d = 0;
        s7u_int = s7u_int -1;
        if(s7u_int < 0 ){
        s7u_int = 60 ;
        
      }
        s7u   =  s7u_int ;
        EE_WriteVariable(VirtAddVarTab[22],s7u );//s1u
      }
      }else if(sensor_index == 8){
        s8u_int  = s8u;
        test_segment = letter_segment(H,0,0,0);
        test_segment = seven_segment(s8u_int);
        if(HAL_GPIO_ReadPin(GPIOC,UP_KEY_Pin) ==1 &&en_u == 0){
        en_u = 1 ;
      }else if(HAL_GPIO_ReadPin(GPIOC,UP_KEY_Pin) ==0 &&en_u == 1) {
        menu_time_counter = 0;
        en_u = 0;
        s8u_int = s8u_int +1;
        if(s8u_int > 60 ){
        s8u_int = 0 ;
      }
        s8u = s8u_int;
        EE_WriteVariable(VirtAddVarTab[25],s8u );//s1u
      }
        
        if(HAL_GPIO_ReadPin(DOWN_KEY_GPIO_Port,DOWN_KEY_Pin) == 1 && en_d == 0) {
        en_d = 1 ;
      }else if (HAL_GPIO_ReadPin(DOWN_KEY_GPIO_Port,DOWN_KEY_Pin) ==0 && en_d == 1){
        menu_time_counter = 0;
        en_d = 0;
        s8u_int = s8u_int -1;
        if(s8u_int < 0 ){
        s8u_int = 60 ;
        
      }
        s8u  = s8u_int;
        EE_WriteVariable(VirtAddVarTab[25],s8u );//s1u
      }
      }else if(sensor_index == 9){
        s9u_int = s9u ;
        test_segment = letter_segment(H,0,0,0);
        test_segment = seven_segment(s9u_int);
        if(HAL_GPIO_ReadPin(GPIOC,UP_KEY_Pin) ==1 &&en_u == 0){
        en_u = 1 ;
      }else if(HAL_GPIO_ReadPin(GPIOC,UP_KEY_Pin) ==0 &&en_u == 1) {
        menu_time_counter = 0;
        en_u = 0;
        s9u_int = s9u_int +1;
        if(s9u_int > 60 ){
        s9u_int = 0 ;
      }
        s9u = s9u_int ;
        EE_WriteVariable(VirtAddVarTab[28],s9u );//s1u
      }
        
        if(HAL_GPIO_ReadPin(DOWN_KEY_GPIO_Port,DOWN_KEY_Pin) == 1 && en_d == 0) {
        en_d = 1 ;
      }else if (HAL_GPIO_ReadPin(DOWN_KEY_GPIO_Port,DOWN_KEY_Pin) ==0 && en_d == 1){
        menu_time_counter = 0;
        en_d = 0;
        s9u_int = s9u_int -1;
        if(s9u_int < 0 ){
        s9u_int = 60 ;
        
      }
        s9u = s9u_int ;
        EE_WriteVariable(VirtAddVarTab[28],s9u );//s1u
      }
      }else if(sensor_index == 10){
        s10u_int = s10u ;
        test_segment = letter_segment(H,0,0,0);
        test_segment = seven_segment(s10u_int);
        if(HAL_GPIO_ReadPin(GPIOC,UP_KEY_Pin) ==1 &&en_u == 0){
        en_u = 1 ;
      }else if(HAL_GPIO_ReadPin(GPIOC,UP_KEY_Pin) ==0 &&en_u == 1) {
        menu_time_counter = 0;
        en_u = 0;
        s10u_int = s10u_int +1;
        if(s10u_int > 60 ){
        s10u_int = 0 ;
      }
        s10u = s10u_int ;
        EE_WriteVariable(VirtAddVarTab[31],s10u );//s1u
      }
        
        if(HAL_GPIO_ReadPin(DOWN_KEY_GPIO_Port,DOWN_KEY_Pin) == 1 && en_d == 0) {
        en_d = 1 ;
      }else if (HAL_GPIO_ReadPin(DOWN_KEY_GPIO_Port,DOWN_KEY_Pin) ==0 && en_d == 1){
        menu_time_counter = 0;
        en_d = 0;
        s10u_int = s10u_int -1;
        if(s10u_int < 0 ){
        s10u_int = 60 ;
        
      }
        s10u = s10u_int ;
        EE_WriteVariable(VirtAddVarTab[31],s10u );//s1u
      }
      }
        */
        else if(sensor_index == 11 || sensor_index == 12){
          
          menu_counter = 5;
        }
        
        
        
        
      }else if(menu_counter == 5){
        if(menu_time_counter > menu_terminate_time){
          menu_counter = 0;
        }
        if(sensor_index ==1){
          s1m_int = s1m ;
          test_segment = letter_segment(C,0,0,0);
          test_segment = seven_segment(s1m_int);
          if(HAL_GPIO_ReadPin(GPIOC,UP_KEY_Pin) ==1 &&en_u == 0){
            en_u = 1 ;
          }else if(HAL_GPIO_ReadPin(GPIOC,UP_KEY_Pin) ==0 &&en_u == 1) {
            menu_time_counter = 0;
            en_u = 0;
            s1m_int = s1m_int +1;
            if(s1m_int > 5 ){
              s1m_int = 0 ;
            }
            s1m = s1m_int ;
            EE_WriteVariable(VirtAddVarTab[3],s1m );//s1m
          }
          
          if(HAL_GPIO_ReadPin(DOWN_KEY_GPIO_Port,DOWN_KEY_Pin) == 1 && en_d == 0) {
            en_d = 1 ;
          }else if (HAL_GPIO_ReadPin(DOWN_KEY_GPIO_Port,DOWN_KEY_Pin) ==0 && en_d == 1){
            menu_time_counter = 0;
            en_d = 0;
            s1m_int = s1m_int -1;
            if(s1m_int < 0 ){
              s1m_int = 5 ;
              
            }
            s1m = s1m_int ;
            EE_WriteVariable(VirtAddVarTab[3],s1m );//s1m
          }
          
          
        }else if(sensor_index == 2){
          s2m_int = s2m;
          test_segment = letter_segment(C,0,0,0);
          test_segment = seven_segment(s2m_int);
          if(HAL_GPIO_ReadPin(GPIOC,UP_KEY_Pin) ==1 &&en_u == 0){
            en_u = 1 ;
          }else if(HAL_GPIO_ReadPin(GPIOC,UP_KEY_Pin) ==0 &&en_u == 1) {
            menu_time_counter = 0;
            en_u = 0;
            s2m_int = s2m_int +1;
            if(s2m_int > 5 ){
              s2m_int = 0;
            }
            s2m = s2m_int;
            EE_WriteVariable(VirtAddVarTab[6],s2m );//s1m
          }
          
          if(HAL_GPIO_ReadPin(DOWN_KEY_GPIO_Port,DOWN_KEY_Pin) == 1 && en_d == 0) {
            en_d = 1 ;
          }else if (HAL_GPIO_ReadPin(DOWN_KEY_GPIO_Port,DOWN_KEY_Pin) ==0 && en_d == 1){
            menu_time_counter = 0;
            en_d = 0;
            s2m_int = s2m_int -1;
            if(s2m_int < 0 ){
              s2m_int = 5 ;
              
              
            }
            s2m = s2m_int;
            EE_WriteVariable(VirtAddVarTab[6],s2m );//s1m
          }
        }else if(sensor_index == 3){
          s3m_int = s3m;
          test_segment = letter_segment(C,0,0,0);
          test_segment = seven_segment(s3m_int);
          if(HAL_GPIO_ReadPin(GPIOC,UP_KEY_Pin) ==1 &&en_u == 0){
            en_u = 1 ;
          }else if(HAL_GPIO_ReadPin(GPIOC,UP_KEY_Pin) ==0 &&en_u == 1) {
            menu_time_counter = 0;
            en_u = 0;
            s3m_int = s3m_int +1;
            if(s3m_int > 5 ){
              s3m_int = 0 ;
            }
            s3m = s3m_int;
            EE_WriteVariable(VirtAddVarTab[9],s3m );//s1m
          }
          
          if(HAL_GPIO_ReadPin(DOWN_KEY_GPIO_Port,DOWN_KEY_Pin) == 1 && en_d == 0) {
            en_d = 1 ;
          }else if (HAL_GPIO_ReadPin(DOWN_KEY_GPIO_Port,DOWN_KEY_Pin) ==0 && en_d == 1){
            menu_time_counter = 0;
            en_d = 0;
            s3m_int = s3m_int -1;
            if(s3m_int < 0 ){
              s3m_int = 4 ;
              
            }
            s3m = s3m_int;
            EE_WriteVariable(VirtAddVarTab[9],s3m );//s1m
          }
          
        }else if(sensor_index == 4){
          s4m_int = s4m;
          test_segment = letter_segment(C,0,0,0);
          test_segment = seven_segment(s4m_int);
          if(HAL_GPIO_ReadPin(GPIOC,UP_KEY_Pin) ==1 &&en_u == 0){
            en_u = 1 ;
          }else if(HAL_GPIO_ReadPin(GPIOC,UP_KEY_Pin) ==0 &&en_u == 1) {
            menu_time_counter = 0;
            en_u = 0;
            s4m_int = s4m_int +1;
            if(s4m_int > 4 ){
              s4m_int = 0 ;
            }
            s4m = s4m_int;
            EE_WriteVariable(VirtAddVarTab[12],s4m );//s1m
          }
          
          if(HAL_GPIO_ReadPin(DOWN_KEY_GPIO_Port,DOWN_KEY_Pin) == 1 && en_d == 0) {
            en_d = 1 ;
          }else if (HAL_GPIO_ReadPin(DOWN_KEY_GPIO_Port,DOWN_KEY_Pin) ==0 && en_d == 1){
            menu_time_counter = 0;
            en_d = 0;
            s4m_int = s4m_int -1;
            if(s4m_int < 0 ){
              s4m_int = 4 ;
              
            }
            s4m = s4m_int;
            EE_WriteVariable(VirtAddVarTab[12],s4m );//s1m
          }
          
        }else if(sensor_index == 5){
          s5m_int = s5m;
          test_segment = letter_segment(C,0,0,0);
          test_segment = seven_segment(s5m_int);
          if(HAL_GPIO_ReadPin(GPIOC,UP_KEY_Pin) ==1 &&en_u == 0){
            en_u = 1 ;
          }else if(HAL_GPIO_ReadPin(GPIOC,UP_KEY_Pin) ==0 &&en_u == 1) {
            menu_time_counter = 0;
            en_u = 0;
            s5m_int = s5m_int +1;
            if(s5m_int > 60 ){
              s5m_int = 0 ;
            }
            s5m = s5m_int;
            EE_WriteVariable(VirtAddVarTab[15],s5m );//s1m
          }
          
          if(HAL_GPIO_ReadPin(DOWN_KEY_GPIO_Port,DOWN_KEY_Pin) == 1 && en_d == 0) {
            en_d = 1 ;
          }else if (HAL_GPIO_ReadPin(DOWN_KEY_GPIO_Port,DOWN_KEY_Pin) ==0 && en_d == 1){
            menu_time_counter = 0;
            en_d = 0;
            s5m_int = s5m_int -1;
            if(s5m_int < 0 ){
              s5m_int = 60 ;
              
            }
            s5m = s5m_int;
            EE_WriteVariable(VirtAddVarTab[15],s5m );//s1m
          }
          
        }
        /*
        else if(sensor_index == 6){
        s6m_int = s6m ;
        test_segment = letter_segment(C,0,0,0);
        test_segment = seven_segment(s6m_int);
        if(HAL_GPIO_ReadPin(GPIOC,UP_KEY_Pin) ==1 &&en_u == 0){
        en_u = 1 ;
      }else if(HAL_GPIO_ReadPin(GPIOC,UP_KEY_Pin) ==0 &&en_u == 1) {
        menu_time_counter = 0;
        en_u = 0;
        s6m_int = s6m_int +1;
        if(s6m_int > 60 ){
        s6m_int = 0 ;
      }
        s6m = s6m_int ;
        EE_WriteVariable(VirtAddVarTab[18],s6m );//s1m
      }
        
        if(HAL_GPIO_ReadPin(DOWN_KEY_GPIO_Port,DOWN_KEY_Pin) == 1 && en_d == 0) {
        en_d = 1 ;
      }else if (HAL_GPIO_ReadPin(DOWN_KEY_GPIO_Port,DOWN_KEY_Pin) ==0 && en_d == 1){
        menu_time_counter = 0;
        en_d = 0;
        s6m_int = s6m_int -1;
        if(s6m_int < 0 ){
        s6m_int = 60 ;
        
      }
        s6m = s6m_int ;
        EE_WriteVariable(VirtAddVarTab[18],s6m );//s1m
      }
        
      }else if(sensor_index == 7){
        s7m_int = s7m ;
        test_segment = letter_segment(C,0,0,0);
        test_segment = seven_segment(s7m_int);
        if(HAL_GPIO_ReadPin(GPIOC,UP_KEY_Pin) ==1 &&en_u == 0){
        en_u = 1 ;
      }else if(HAL_GPIO_ReadPin(GPIOC,UP_KEY_Pin) ==0 &&en_u == 1) {
        menu_time_counter = 0;
        en_u = 0;
        s7m_int = s7m_int +1;
        if(s7m_int > 60 ){
        s7m_int = 0 ;
      }
        s7m = s7m_int ;
        EE_WriteVariable(VirtAddVarTab[21],s7m );//s1m
      }
        
        if(HAL_GPIO_ReadPin(DOWN_KEY_GPIO_Port,DOWN_KEY_Pin) == 1 && en_d == 0) {
        en_d = 1 ;
      }else if (HAL_GPIO_ReadPin(DOWN_KEY_GPIO_Port,DOWN_KEY_Pin) ==0 && en_d == 1){
        menu_time_counter = 0;
        en_d = 0;
        s7m_int = s7m_int -1;
        if(s7m_int < 0 ){
        s7m_int = 60 ;
        
      }
        s7m = s7m_int ;
        EE_WriteVariable(VirtAddVarTab[21],s7m );//s1m
      }
        
        
      }else if(sensor_index == 8){
        s8m_int = s8m ;
        test_segment = letter_segment(C,0,0,0);
        test_segment = seven_segment(s8m_int);
        if(HAL_GPIO_ReadPin(GPIOC,UP_KEY_Pin) ==1 &&en_u == 0){
        en_u = 1 ;
      }else if(HAL_GPIO_ReadPin(GPIOC,UP_KEY_Pin) ==0 &&en_u == 1) {
        menu_time_counter = 0;
        en_u = 0;
        s8m_int = s8m_int +1;
        if(s8m_int > 60 ){
        s8m_int = 0 ;
      }
        s8m = s8m_int ;
        EE_WriteVariable(VirtAddVarTab[24],s8m );//s1m
      }
        
        if(HAL_GPIO_ReadPin(DOWN_KEY_GPIO_Port,DOWN_KEY_Pin) == 1 && en_d == 0) {
        en_d = 1 ;
      }else if (HAL_GPIO_ReadPin(DOWN_KEY_GPIO_Port,DOWN_KEY_Pin) ==0 && en_d == 1){
        menu_time_counter = 0;
        en_d = 0;
        s8m_int = s8m_int -1;
        if(s8m_int < 0 ){
        s8m_int = 60 ;
        
      }
        s8m = s8m_int ;
        EE_WriteVariable(VirtAddVarTab[24],s8m );//s1m
      }
        
      }else if(sensor_index == 9){
        s9m_int = s9m ;
        test_segment = letter_segment(C,0,0,0);
        test_segment = seven_segment(s9m_int);
        if(HAL_GPIO_ReadPin(GPIOC,UP_KEY_Pin) ==1 &&en_u == 0){
        en_u = 1 ;
      }else if(HAL_GPIO_ReadPin(GPIOC,UP_KEY_Pin) ==0 &&en_u == 1) {
        menu_time_counter = 0;
        en_u = 0;
        s9m_int = s9m_int +1;
        if(s9m_int > 60 ){
        s9m_int = 0 ;
      }
        s9m = s9m_int ;
        EE_WriteVariable(VirtAddVarTab[27],s9m );//s1m
      }
        
        if(HAL_GPIO_ReadPin(DOWN_KEY_GPIO_Port,DOWN_KEY_Pin) == 1 && en_d == 0) {
        en_d = 1 ;
      }else if (HAL_GPIO_ReadPin(DOWN_KEY_GPIO_Port,DOWN_KEY_Pin) ==0 && en_d == 1){
        menu_time_counter = 0;
        en_d = 0;
        s9m_int = s9m_int -1;
        if(s9m_int < 0 ){
        s9m_int = 60 ;
        
      }
        s9m = s9m_int ;
        EE_WriteVariable(VirtAddVarTab[27],s9m );//s1m
      }
        
      }else if(sensor_index == 10){
        s10m_int = s10m ;
        test_segment = letter_segment(C,0,0,0);
        test_segment = seven_segment(s10m_int) ;
        if(HAL_GPIO_ReadPin(GPIOC,UP_KEY_Pin) ==1 &&en_u == 0){
        en_u = 1 ;
      }else if(HAL_GPIO_ReadPin(GPIOC,UP_KEY_Pin) ==0 &&en_u == 1) {
        menu_time_counter = 0;
        en_u = 0;
        s10m_int = s10m_int +1;
        if(s10m_int > 60 ){
        s10m_int = 0 ;
      }
        s10m = s10m_int ;
        EE_WriteVariable(VirtAddVarTab[30],s10m );//s1m
      }
        
        if(HAL_GPIO_ReadPin(DOWN_KEY_GPIO_Port,DOWN_KEY_Pin) == 1 && en_d == 0) {
        en_d = 1 ;
      }else if (HAL_GPIO_ReadPin(DOWN_KEY_GPIO_Port,DOWN_KEY_Pin) ==0 && en_d == 1){
        menu_time_counter = 0;
        en_d = 0;
        s10m_int = s10m_int -1;
        if(s10m_int < 0 ){
        s10m_int = 60 ;
        
      }
        s10m = s10m_int ;
        EE_WriteVariable(VirtAddVarTab[30],s10m );//s1m
      }
        
        
        
      }
        */
        else if(sensor_index == 11){
          test_segment = letter_segment(C,0,0,0);
          test_segment = seven_segment(i1m);
          if(HAL_GPIO_ReadPin(GPIOC,UP_KEY_Pin) ==1 &&en_u == 0){
            en_u = 1 ;
          }else if(HAL_GPIO_ReadPin(GPIOC,UP_KEY_Pin) ==0 &&en_u == 1) {
            menu_time_counter = 0;
            en_u = 0;
            i1m = i1m +1;
            if(i1m > 60 ){
              i1m = 0 ;
            }
            EE_WriteVariable(VirtAddVarTab[33],i1m );//s1m
          }
          
          if(HAL_GPIO_ReadPin(DOWN_KEY_GPIO_Port,DOWN_KEY_Pin) == 1 && en_d == 0) {
            en_d = 1 ;
          }else if (HAL_GPIO_ReadPin(DOWN_KEY_GPIO_Port,DOWN_KEY_Pin) ==0 && en_d == 1){
            menu_time_counter = 0;
            en_d = 0;
            i1m = i1m -1;
            if(i1m < 1 ){
              i1m = 60 ;
              
            }
            EE_WriteVariable(VirtAddVarTab[33],i1m );//s1m
          }
          
        }else if(sensor_index == 12){
          test_segment = letter_segment(C,0,0,0);
          test_segment = seven_segment(i2m);
          if(HAL_GPIO_ReadPin(GPIOC,UP_KEY_Pin) ==1 &&en_u == 0){
            en_u = 1 ;
          }else if(HAL_GPIO_ReadPin(GPIOC,UP_KEY_Pin) ==0 &&en_u == 1) {
            menu_time_counter = 0;
            en_u = 0;
            i2m = i2m +1;
            if(i2m > 60 ){
              i2m = 0 ;
            }
            EE_WriteVariable(VirtAddVarTab[36],i2m );//s1m
          }
          
          if(HAL_GPIO_ReadPin(DOWN_KEY_GPIO_Port,DOWN_KEY_Pin) == 1 && en_d == 0) {
            en_d = 1 ;
          }else if (HAL_GPIO_ReadPin(DOWN_KEY_GPIO_Port,DOWN_KEY_Pin) ==0 && en_d == 1){
            menu_time_counter = 0;
            en_d = 0;
            i2m = i2m -1;
            if(i2m < 1 ){
              i2m = 60 ;
              
            }
            EE_WriteVariable(VirtAddVarTab[36],i2m );//s1m
          }
          
        }
        
        
        
        
      }
      
      
      ///////////////////////////////////////////////////////////////////////third tab
    }else if(tab_counter == 2){
      HAL_GPIO_WritePin(GPIOC,TAB3_Pin,GPIO_PIN_SET) ;
      HAL_GPIO_WritePin(GPIOB,TAB1_Pin,GPIO_PIN_RESET);
      HAL_GPIO_WritePin(GPIOB,TAB2_Pin,GPIO_PIN_RESET);
      if(menu_counter == 0){
        if(menu_time_counter > menu_terminate_time){
          menu_counter = 0;
        }
        // signal_quality = atoi(gsm_response_signal1);
        // signal_quality = signal_quality * 3.255 ;
        if(sim_card_flag == 1){
          test_segment = seven_segment(signal_quality);
        }else if(sim_card_flag == 0){
          test_segment = letter_segment(n,o,0,0);
          
        }
      }else if(menu_counter == 1){
        if(menu_time_counter > menu_terminate_time){
          menu_counter = 0;
        }
        test_segment = letter_segment(C,e,0,0);
        test_segment = seven_segment(data_op_mode);
        if(HAL_GPIO_ReadPin(GPIOC,UP_KEY_Pin) ==1 &&en_u == 0){
          en_u = 1 ;
        }else if(HAL_GPIO_ReadPin(GPIOC,UP_KEY_Pin) ==0 &&en_u == 1) {
          menu_time_counter = 0;
          en_u = 0;
          data_op_mode = data_op_mode +1;
          if(data_op_mode > 5 ){
            data_op_mode = 0 ;
          }
          EE_WriteVariable(VirtAddVarTab[2],data_op_mode );//s1m
        }
        
        if(HAL_GPIO_ReadPin(DOWN_KEY_GPIO_Port,DOWN_KEY_Pin) == 1 && en_d == 0) {
          en_d = 1 ;
        }else if (HAL_GPIO_ReadPin(DOWN_KEY_GPIO_Port,DOWN_KEY_Pin) ==0 && en_d == 1){
          menu_time_counter = 0;
          en_d = 0;
          data_op_mode = data_op_mode -1;
          if(data_op_mode < 1 ){
            data_op_mode = 5 ;
            
          }
          EE_WriteVariable(VirtAddVarTab[2],data_op_mode );//s1m
        }
        
      }else if(menu_counter == 2){
        if(menu_time_counter > menu_terminate_time){
          menu_counter = 0;
        }
        test_segment = letter_segment(o,e,0,0);
        test_segment = seven_segment(network_provider);
        if(HAL_GPIO_ReadPin(GPIOC,UP_KEY_Pin) ==1 &&en_u == 0){
          en_u = 1 ;
        }else if(HAL_GPIO_ReadPin(GPIOC,UP_KEY_Pin) ==0 &&en_u == 1) {
          menu_time_counter = 0;
          en_u = 0;
          network_provider = network_provider +1;
          if(network_provider > 3 ){
            network_provider = 0 ;
          }
          EE_WriteVariable(VirtAddVarTab[60],network_provider );//s1m
        }
        
        if(HAL_GPIO_ReadPin(DOWN_KEY_GPIO_Port,DOWN_KEY_Pin) == 1 && en_d == 0) {
          en_d = 1 ;
        }else if (HAL_GPIO_ReadPin(DOWN_KEY_GPIO_Port,DOWN_KEY_Pin) ==0 && en_d == 1){
          menu_time_counter = 0;
          en_d = 0;
          network_provider = network_provider -1;
          if(network_provider < 1 ){
            network_provider = 3 ;
            
          }
          EE_WriteVariable(VirtAddVarTab[60],network_provider );//s1m
        }
      }else if(menu_counter == 3){
        if(menu_time_counter > menu_terminate_time){
          menu_counter = 0;
        }
        test_segment = letter_segment(C,C,0,0);
        if(temp_cal>=0 && temp_cal <= 5){
          temp_cal_true =  temp_cal ;
        }else if(temp_cal >5 && temp_cal <= 10 ){
          temp_cal_true = 5- temp_cal;
          
        }
        test_segment = seven_segment(temp_cal_true);
        if(HAL_GPIO_ReadPin(GPIOC,UP_KEY_Pin) ==1 &&en_u == 0){
          en_u = 1 ;
        }else if(HAL_GPIO_ReadPin(GPIOC,UP_KEY_Pin) ==0 &&en_u == 1) {
          menu_time_counter = 0;
          en_u = 0;
          temp_cal = temp_cal +1;
          if(temp_cal > 10 ){
            temp_cal = 0 ;
          }
          EE_WriteVariable(VirtAddVarTab[44],temp_cal );//s1m
        }
        
        if(HAL_GPIO_ReadPin(DOWN_KEY_GPIO_Port,DOWN_KEY_Pin) == 1 && en_d == 0) {
          en_d = 1 ;
        }else if (HAL_GPIO_ReadPin(DOWN_KEY_GPIO_Port,DOWN_KEY_Pin) ==0 && en_d == 1){
          menu_time_counter = 0;
          en_d = 0;
          temp_cal = temp_cal -1;
          if(temp_cal < 0 ){
            temp_cal = 10 ;
            
          }
          EE_WriteVariable(VirtAddVarTab[44],temp_cal );//s1m
        }
        
        
        
        
      }else if(menu_counter == 4){
        if(menu_time_counter > menu_terminate_time){
          menu_counter = 0;
        }
        
        test_segment = letter_segment(C,d,0,0);
        test_segment = seven_segment(temp_cal_true);
        
      }
    }
    
  }
  /* USER CODE END 5 */ 
}

/* USER CODE BEGIN Header_GSMTask */
/**
* @brief Function implementing the Task2 thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_GSMTask */
void GSMTask(void const * argument)
{
  /* USER CODE BEGIN GSMTask */
  
  //int hi_time_flag=0 , report_time_flag=0 , setting_time_flag=0 ,hi_time_inc = 1,report_time_inc = 1;
  int setting_return_flag = 0,report_return_flag = 0 , setting2_return_flag= 0;
  int no_good_var = 0 ;
  uint8_t signal_qual_hex[3];
  uint8_t service_prov[2];
  
  /* Infinite loop */
  for(;;)
  {
    
    /*
    //// Asking for Setting
    if(GSM_data_counter >= (hi_time_inc*(gsm_interval_hi*1000)) && hi_time_flag == 0)  {
    
    hi_time_flag = 1 ;
    hi_time_inc ++;
  }
    if(hi_time_flag == 1){
    // mode 1 is hi
    setting_update_web_flag  = 1 ;
    setting_return_flag = GSM_SEND_DATA(1);
    hi_time_flag = 0 ;
    if(setting_return_flag == 1){
    update_eeprom_settings(number_of_sensors);
  } else if(setting_return_flag == 10 || setting_return_flag == 150 ){
    no_good_var =   Sim800_Reset(1) ;
    
  }
    setting_update_web_flag  = 0;
    osDelay(2000);
    
  }
    //// Asking for Setting End
    ////Putting Data to Web Server
    if(GSM_data_counter >= (report_time_inc*(gsm_interval_report*1000)) && report_time_flag == 0){
    report_time_flag = 1 ;
    report_time_inc ++;
  }
    if(report_time_flag == 1){
    //mode 2 is report
    report_return_flag = GSM_SEND_DATA(2);
    report_time_flag = 0 ;
    GSM_data_counter = 0 ;
    hi_time_inc = 0;
    report_time_inc = 0;
    update_flag_report = 0;
    if(report_return_flag == 10 || report_return_flag == 150){
    no_good_var =   Sim800_Reset(1) ;
    
  }
    osDelay(2000);
    
  }
    ////Putting Data to Web Server End
    */
    
    //// Asking for Setting
    if(counter_hi >= (gsm_interval_hi*1000) && hi_time_flag == 0 && report_time_flag == 0 )  {
      
      hi_time_flag = 1 ;
      
    }
    if(hi_time_flag == 1){
      // mode 1 is hi
      setting_update_web_flag  = 1 ;
      setting_return_flag = GSM_SEND_DATA(1);
      hi_time_flag = 0 ;
      counter_hi = 0 ;
      if(setting_return_flag == 1){
        update_eeprom_settings(number_of_sensors);
        send_setting_flag = 1;
      } else if(setting_return_flag == 10 || setting_return_flag == 150 ){
        no_good_var =   Sim800_Reset(1) ;
        
      }
      setting_update_web_flag  = 0;
      osDelay(2000);
      
    }
    //// Asking for Setting End
    ////Putting Data to Web Server
    if(GSM_data_counter >= (gsm_interval_report*1000) && report_time_flag == 0 && hi_time_flag == 0 ){
      report_time_flag = 1 ;
    }
    if(report_time_flag == 1){
      //mode 2 is report
      report_return_flag = GSM_SEND_DATA(2);
      report_time_flag = 0 ;
      GSM_data_counter = 0 ;
      update_flag_report = 0;
      input_flag1_F=0;
      input_flag2_F=0;   
      input_flag3_F=0;   
      if(report_return_flag == 10 || report_return_flag == 150){
        no_good_var =   Sim800_Reset(1) ;
        
      }
      osDelay(2000);
      
    }
    ////Putting Data to Web Server End
    ////Sending Setting Data from Device
    if(send_setting_flag == 1 ){
      //mode 3 is setting
      setting2_return_flag = GSM_SEND_DATA(3);
      send_setting_flag = 0 ;
      counter_setting_update =0;
      if(setting2_return_flag == 10 || setting2_return_flag == 150 ){
        no_good_var =   Sim800_Reset(1) ;
        
      }
      
      osDelay(2000);
      
    }
    ////Sending Setting Data from Device End
    
    //get_phone_number();
    //osDelay(5000);
    
    
    /////
    ////Funds Reading
    if(counter_funds > 300000 && report_time_flag == 0 && hi_time_flag == 0 && send_setting_flag == 0 )   {
      funds =  GSM_get_funds(network_provider);
      sprintf(balance,"%06X",funds);
      memcpy(data_array+141,balance,6);
      
      counter_funds = 0;
    }
    ////Funds Reading End
    ////GPS Reading
    if(counter_GPS > 600000  && report_time_flag == 0 && hi_time_flag == 0 && send_setting_flag == 0 ){//done
      GSM_get_location();
      counter_GPS = 0;
    }
    ////GPS Reading End
    ////Signal Quality Reading
    if(counter_signal_quality > 180000  && report_time_flag == 0 && hi_time_flag == 0 && send_setting_flag == 0)   {
      signal_quality = GSM_SGQ();
      signal_quality = signal_quality * 3.255 ;
      sprintf(signal_qual_hex,"%02X",signal_quality);
      memcpy(data_array+148,signal_qual_hex,2);
      sprintf(service_prov,"%01x",network_provider) ;
      memcpy(data_array+177,service_prov,1);
      counter_signal_quality = 0;
      
      
    }
    ////Signal Quality Reading End
    /////System Complete Reset
    if(system_complete_reset_timer > system_complete_reset_time){
      system_complete_reset_timer = 0  ;
      // no_good_var = Sim800_Power(1);
      // osDelay(1000);
      SCB->AIRCR = 0x05fa0004;    // System RESET!!
      
    }
    /////System Complete Reset End
    osDelay(1);
    /* USER CODE END GSMTask */
  }
}

/* USER CODE BEGIN Header_SensorTask */
/**
* @brief Function implementing the Task3 thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_SensorTask */
void SensorTask(void const * argument)
{
  /* USER CODE BEGIN SensorTask */
  uint32_t i_s_dec = 0 ;
  uint8_t i_s_hex[5];
  uint32_t o_s_dec = 0 ;
  uint8_t o_s_hex[5];
  uint8_t w_s_dec = 0;
  uint8_t w_s_hex[5] ;
  //uint8_t sensor1_bin[33],sensor2_bin[33],sensor3_bin[33],sensor4_bin[33],sensor5_bin[33],sensor6_bin[33],sensor7_bin[33],sensor8_bin[33],sensor9_bin[33],sensor10_bin[33],sensor11_bin[33],sensor12_bin[33];
  //uint8_t sensor1_bin[33],sensor2_bin[33],sensor3_bin[33],sensor4_bin[33],sensor5_bin[33];
  //uint8_t sensor1_bin1[33],sensor2_bin1[33],sensor3_bin1[33],sensor4_bin1[33],sensor5_bin1[33],sensor6_bin1[33],sensor7_bin1[33],sensor8_bin1[33],sensor9_bin1[33],sensor10_bin1[33],sensor11_bin1[33],sensor12_bin1[33];
  //uint8_t sensor1_bin1[33],sensor2_bin1[33],sensor3_bin1[33],sensor4_bin1[33],sensor5_bin1[33];
  //uint32_t sensor1_int=0,sensor2_int=0,sensor3_int=0,sensor4_int=0,sensor5_int=0,sensor6_int=0,sensor7_int=0,sensor8_int=0,sensor9_int=0,sensor10_int=0,sensor11_int=0,sensor12_int=0;
  //uint32_t sensor1_int=0,sensor2_int=0,sensor3_int=0,sensor4_int=0,sensor5_int=0;
  /* Infinite loop */
  for(;;)
  {
    ///just for test
    // test_memory = (* VREFINT_CAL_ADDR);
    //
    
    if(GSM_data_counter <(gsm_interval_report*1000)){
      
      if(sensor_counter > 1000 && sensor_counter < 1100){
        input_flag3 = HAL_GPIO_ReadPin(GPIOB,DETECT3_Pin);
        if(input_flag3== 1){
          input_flag3_F=1;
        }
        input_flag2 = HAL_GPIO_ReadPin(DETECT2_GPIO_Port,DETECT2_Pin);
        if(input_flag2== 1){
          input_flag2_F=1;    
        }  
        input_flag1 = HAL_GPIO_ReadPin(GPIOB,DETECT1_Pin);
        if(input_flag1 == 1){
          input_flag1_F=1;
        }  
        
      } else if(sensor_counter >2000 && sensor_counter < 2100){//refrence voltage
        MX_ADC_Init(17);
        HAL_ADC_Start(&hadc);
        if (HAL_ADC_PollForConversion(&hadc, HAL_MAX_DELAY) == HAL_OK)
        {
          VDD_Ref_ADC = HAL_ADC_GetValue(&hadc);
        }
        HAL_ADC_Stop(&hadc);
        HAL_ADC_DeInit(&hadc);
        osDelay(10);
        VDD =  3300 * (*VREFINT_CAL_ADDR) /VDD_Ref_ADC ;
        voltage_refrence = ((double)VDD) / 1000 ;
        voltage_refrence = 3.34 ;
        
      }
      else if(sensor_counter >2110 && sensor_counter < 2200){//sensor 2
        MX_ADC_Init(13);
        HAL_ADC_Start(&hadc);
        if (HAL_ADC_PollForConversion(&hadc, HAL_MAX_DELAY) == HAL_OK)
        {
          adc1 = HAL_ADC_GetValue(&hadc);
        }
        HAL_ADC_Stop(&hadc);
        HAL_ADC_DeInit(&hadc);
        sensor2  = (int)convert_adc2temp(adc1,voltage_refrence) ;
        // sensor2  = (int)convert_adc2humidity(adc1,voltage_refrence) ;
        if(sensor2 < 110 && sensor2 > -30){
          sensor_state2 = 1 ;
        }else{
          sensor_state2 = 0 ;
        }
        if(sensor_state2 == 0){
          sensor2 = 0 ;
          
        }
      }
      else if(sensor_counter >2210 && sensor_counter < 2300){
        if(number_of_sensors >= 3){
          MX_ADC_Init(0);
          HAL_ADC_Start(&hadc);
          if (HAL_ADC_PollForConversion(&hadc, HAL_MAX_DELAY) == HAL_OK)
          {
            adc2 = HAL_ADC_GetValue(&hadc);
          }
          HAL_ADC_Stop(&hadc);
          HAL_ADC_DeInit(&hadc);
          osDelay(10);
          sensor3 = (int)convert_adc2humidity(adc2,voltage_refrence) ;
          //  sensor3  = (int)convert_adc2temp(adc2,voltage_refrence) ;
          // if(sensor3 < 110 && sensor3 > -30){
          if(sensor3 < 130 && sensor3 > -10){
            sensor_state3 = 1 ;
          }else{
            sensor_state3 = 0 ;
          }
          if(sensor_state3 == 0){
            sensor3 = 0 ;
            
          }
        }
      }
      else if(sensor_counter >2310 && sensor_counter < 2400 ){
        if(number_of_sensors >= 4){
          MX_ADC_Init(11);
          HAL_ADC_Start(&hadc);
          if (HAL_ADC_PollForConversion(&hadc, HAL_MAX_DELAY) == HAL_OK)
          {
            adc3 = HAL_ADC_GetValue(&hadc);
          }
          HAL_ADC_Stop(&hadc);
          HAL_ADC_DeInit(&hadc);
          osDelay(10);
          sensor4  = convert_adc2temp(adc3,voltage_refrence)  ;
          //  sensor4 = (int)convert_adc2humidity(adc3,voltage_refrence) ;
          if(sensor4 < 110 && sensor4 > -30){
            sensor_state4 = 1 ;
          }else{
            sensor_state4 = 0 ;
          }
          if(sensor_state4 == 0){
            sensor4 = 0 ;
            
          }
        }
      }else if(sensor_counter > 2410){
        ////
        MX_ADC_Init(12);
        // HAL_ADCEx_Calibration_Start(&hadc);
        osDelay(100);
        HAL_ADC_Start(&hadc);
        if (HAL_ADC_PollForConversion(&hadc, HAL_MAX_DELAY) == HAL_OK)
        {
          adc0= HAL_ADC_GetValue(&hadc);
        }
        HAL_ADC_Stop(&hadc);
        HAL_ADC_DeInit(&hadc);
        osDelay(10);
        sensor1  = (int)convert_adc2temp(adc0,voltage_refrence)  ;
        if(sensor1 < 110 && sensor1 > -30){
          sensor_state1 = 1 ;
        }else{
          sensor_state1 = 0 ;
        }
        if(sensor_state1 == 0){
          sensor1 = 0 ;
          
        }
        
        ////
        sensor_counter = 0;
        //
        
      }
      
      if(update_flag_report == 0 &&( GSM_data_counter > update_time1 && GSM_data_counter < update_time1_1)){
        //warning states
        GSM_DATA.w[15] =warning_flag1+0x30 ;
        GSM_DATA.w[14] =warning_flag2+0x30 ;
        GSM_DATA.w[13] =warning_flag3+0x30;
        GSM_DATA.w[12] =warning_flag4+0x30 ;
        GSM_DATA.w[11]= warning_flag5+0x30;
        GSM_DATA.w[10]= warning_flag6+0x30 ;
        //
        GSM_DATA.w[9] = warning_flag11+0x30  ;
        GSM_DATA.w[8] = warning_flag12+0x30  ;
        GSM_DATA.w[7] = 0+0x30  ;
        GSM_DATA.w[6] = 0+0x30 ;
        GSM_DATA.w[5] = 0+0x30;
        GSM_DATA.w[4] = 0+0x30 ;
        GSM_DATA.w[3] = 0+0x30 ;
        GSM_DATA.w[2] = 0+0x30 ;
        GSM_DATA.w[1] = 0+0x30 ;
        GSM_DATA.w[0] = 0+0x30 ;
        //
        w_s_dec = bin2int(GSM_DATA.w) ;
        sprintf(w_s_hex,"%04X",w_s_dec);
        memcpy(data_array+28,w_s_hex,4);
        //warning states end
        //input states
        GSM_DATA.is[15] =input_flag1_F+0x30 ;
        GSM_DATA.is[14] =input_flag2_F+0x30 ;
        GSM_DATA.is[13] =input_flag3_F+0x30;
        GSM_DATA.is[12] =input_flag4_F+0x30 ;
        GSM_DATA.is[11]= input_flag5_F+0x30;
        GSM_DATA.is[10]= input_flag6_F+0x30 ;
        GSM_DATA.is[9] = input_flag7_F+0x30  ;
        GSM_DATA.is[8] = input_flag8_F+0x30  ;
        GSM_DATA.is[7] = input_flag9+0x30  ;
        GSM_DATA.is[6] = input_flag10+0x30 ;
        GSM_DATA.is[5] = input_flag11+0x30;
        GSM_DATA.is[4] = input_flag12+0x30 ;
        GSM_DATA.is[3] = input_flag13+0x30 ;
        GSM_DATA.is[2] = input_flag14+0x30 ;
        GSM_DATA.is[1] = input_flag15+0x30 ;
        GSM_DATA.is[0] = input_flag16+0x30 ;
        i_s_dec = bin2int(GSM_DATA.is) ;
        sprintf(i_s_hex,"%04X",i_s_dec);
        memcpy(data_array+18,i_s_hex,4);
        //input states end
        //output states
        GSM_DATA.os[15] =output_flag1+0x30 ;
        GSM_DATA.os[14] =output_flag2+0x30 ;
        GSM_DATA.os[13] =output_flag3+0x30 ;
        GSM_DATA.os[12] =output_flag4+0x30 ;
        GSM_DATA.os[11]= output_flag5+0x30 ;
        GSM_DATA.os[10]= output_flag6+0x30 ;
        GSM_DATA.os[9] = output_flag7+0x30 ;
        GSM_DATA.os[8] = output_flag8+0x30  ;
        GSM_DATA.os[7] = output_flag9+0x30 ;
        GSM_DATA.os[6] = output_flag10+0x30 ;
        GSM_DATA.os[5] = output_flag11+0x30;
        GSM_DATA.os[4] = output_flag12+0x30;
        GSM_DATA.os[3] = output_flag13+0x30;
        GSM_DATA.os[2] = output_flag14+0x30 ;
        GSM_DATA.os[1] = output_flag15+0x30;
        GSM_DATA.os[0] = output_flag16+0x30;
        o_s_dec = bin2int(GSM_DATA.os) ;
        sprintf(o_s_hex,"%04X",o_s_dec);
        memcpy(data_array+23,o_s_hex,4);
        //output states
        //sensors //
        //sensor1
        //sensor1 = -10;
        convert_to_hex_sign(GSM_DATA.s1d,sensor1,sensor_state1,0);
        memcpy(data_array+33,GSM_DATA.s1d,8);
        //sensor1 end
        //sensor2
        convert_to_hex_sign(GSM_DATA.s2d,sensor2,sensor_state2,0);
        memcpy(data_array+42,GSM_DATA.s2d,8);
        //sensor2 end
        //sensor3
        
        
        if(number_of_sensors >= 3){
          convert_to_hex_sign(GSM_DATA.s3d,sensor3,sensor_state3,0);
          memcpy(data_array+51,GSM_DATA.s3d,8);
        } else{
          memset(data_array+51, '\0', 8);
        }
        //sensor3 end
        
        //sensor4
        if(number_of_sensors >= 4){
          
          convert_to_hex_sign(GSM_DATA.s4d,sensor4,sensor_state4,0);
          memcpy(data_array+60,GSM_DATA.s4d,8);
          
        }else{
          memset(data_array+60, '\0', 8);
        }
        //sensor4 end
        
        //sensor5
        if(number_of_sensors >= 5){
          convert_to_hex_sign(GSM_DATA.s5d,sensor5,sensor_state5,0);
          memcpy(data_array+69,GSM_DATA.s5d,8);
        }else{
          memset(data_array+69, '\0', 8);
        }
        //sensor5 end
        
        
        /*
        //sensor6
        if(number_of_sensors >= 6){
        sprintf(GSM_DATA.s6d,"%08X",sensor6_int) ;
        memcpy(data_array+78,GSM_DATA.s6d,8);
      }else{
        memset(data_array+78, '\0', 8);
      }
        //sensor6 end
        
        //sensor7
        if(number_of_sensors >= 7){
        dec2bin(abs(sensor7),sensor7_bin);
        insert_sign_state(sensor7_bin,sensor7_bin1,sensor7,sensor_state7);
        sensor7_int  = bin2int(sensor7_bin1);
        sprintf(GSM_DATA.s7d,"%08X",sensor7_int) ;
        memcpy(data_array+87,GSM_DATA.s7d,8);
      }else{
        memset(data_array+87, '\0', 8);
      }
        //sensor7 end
        
        //sensor8
        if(number_of_sensors >= 8){
        dec2bin(abs(sensor8),sensor8_bin);
        insert_sign_state(sensor8_bin,sensor8_bin1,sensor8,sensor_state8);
        sensor8_int  = bin2int(sensor8_bin1);
        sprintf(GSM_DATA.s8d,"%08X",sensor8_int) ;
        memcpy(data_array+96,GSM_DATA.s8d,8);
      }else{
        memset(data_array+96, '\0', 8);
      }
        //sensor8 end
        
        //sensor9
        if(number_of_sensors >= 9){
        dec2bin(abs(sensor9),sensor9_bin);
        insert_sign_state(sensor9_bin,sensor9_bin1,sensor9,sensor_state9);
        sensor9_int  = bin2int(sensor9_bin1);
        sprintf(GSM_DATA.s9d,"%08X",sensor9_int) ;
        memcpy(data_array+105,GSM_DATA.s9d,8);
      }else{
        memset(data_array+105, '\0', 8);
      }
        //sensor9 end
        //sensor10
        if(number_of_sensors >= 10){
        dec2bin(abs(sensor10),sensor10_bin);
        insert_sign_state(sensor10_bin,sensor10_bin1,sensor10,sensor_state10);
        sensor10_int  = bin2int(sensor10_bin1);
        sprintf(GSM_DATA.s10d,"%08X",sensor10_int) ;
        memcpy(data_array+114,GSM_DATA.s10d,8);
      }else{
        memset(data_array+114, '\0', 8);
      }
        //sensor10 end
        //sensor11
        if(number_of_sensors >= 11){
        
        dec2bin(abs(sensor11),sensor11_bin);
        insert_sign_state(sensor11_bin,sensor11_bin1,sensor11,sensor_state11);
        sensor11_int  = bin2int(sensor11_bin1);
        sprintf(GSM_DATA.s11d,"%08X",sensor11_int) ;
        memcpy(data_array+123,GSM_DATA.s11d,8);
      }else{
        memset(data_array+123, '\0', 8);
      }
        //sensor11 end
        //sensor12
        if(number_of_sensors >= 12){
        dec2bin(abs(sensor12),sensor12_bin);
        insert_sign_state(sensor12_bin,sensor12_bin1,sensor12,sensor_state12);
        sensor12_int  = bin2int(sensor12_bin1);
        sprintf(GSM_DATA.s12d,"%08X",sensor12_int) ;
        memcpy(data_array+132,GSM_DATA.s12d,8);
      }else{
        memset(data_array+132, '\0', 8);
      }
        //sensor12 end
        */
        
        //sensors end
        osDelay(50);
        update_flag_report = 1;
        
      }
      
    }
    
    osDelay(1);
  }
  /* USER CODE END SensorTask */
}


/**
* @brief  This function is executed in case of error occurrence.
* @retval None
*/
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  //gsm_init_result = Sim800_Power(1);
  // SCB->AIRCR = 0x05fa0004;    // System RESET!!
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
void assert_failed(char *file, uint32_t line)
{ 
  /* USER CODE BEGIN 6 */
  // SCB->AIRCR = 0x05fa0004;    // System RESET!!
  /* User can add his own implementation to report the file name and line number,
  tex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
