#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "Serial.h"
#include "string.h"
char RxData[100];			//定义用于接收串口数据的变量
// uint8_t Serial_RxFlag;	
int main(void)
{
	/*模块初始化*/
	OLED_Init();		//OLED初始化
	
	/*显示静态字符串*/
	 OLED_ShowString(1, 1, "RxDate:");
	
	/*串口初始化*/
	Serial_Init();		//串口初始化
	
	while (1)
	{
    // 查询的方法
    // if(USART_GetFlagStatus(USART1, USART_FLAG_RXNE) == SET)
		// {
		//   RxData = USART_ReceiveData(USART1);
		//   OLED_ShowHexNum(2, 1, RxData, 2);
    //   Serial_RxFlag = 1;
		// }

  // 蓝牙测试方法
    if (Serial_RxFlag == 1) 
    {
      OLED_ShowString(3, 1, "                ");
      OLED_ShowString(3, 1, Serial_RxPacket);
      
      if (strcmp(Serial_RxPacket, "LED_ON") == 0)
      {
        OLED_ShowString(2, 1, "                ");
		    OLED_ShowString(2, 1, "LED_ON_OK");				
        Serial_SendString("LED_ON_OK\r\n");
      }
      Serial_RxFlag = 0;
    }
    // 中断的方法
		// if (Serial_GetRxFlag() == 1)			//检查串口接收数据的标志位
		// {
		// 	RxData = Serial_GetRxData();		//获取串口接收的数据
		// 	Serial_SendByte(RxData);			//串口将收到的数据回传回去，用于测试
		// 	OLED_ShowHexNum(1, 8, RxData, 2);	//显示串口接收的数据
		// }
	}
}
