/*
 *=============================================================================

 *=============================================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
//
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <ctype.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <netinet/ip.h>
#include <fcntl.h>
#include <errno.h>
#include <net/if.h>
#include <string.h>
#include <sys/types.h>
#include <sys/ioctl.h>
#include <sys/io.h>
#include <linux/rtc.h>
#include <time.h>

#include "bsp.h"


#define  SPI_DELY 120
unsigned char  Seg_Data[]={	 //共阳数码管的编码，并将数据定义在CODE区
							0xc0,/*0*/
					        0xF9,/*1*/
					        0xA4,/*2*/
					        0xB0,/*3*/
					        0x99,/*4*/
					        0x92,/*5*/
					        0x82,/*6*/
					        0xF8,/*7*/
					        0x80,/*8*/
					        0x90,/*9*/				  
					        0x88,/*A*/
					        0x83,/*b*/
					        0xC6,/*C*/
					        0xA1,/*d*/
					        0x86,/*E*/
					        0x8E,/*F*/
							};

unsigned char  Seg_Addr[]={	    //数码管位选编码，控制显示8位中的第几位
							0x01,
							0x02,
							0x04,
							0x08,
							0x10,
							0x20,
							0x40,
							0x80,
							0xFF,//ALL ON
							0x00 //OFF
							};
void numberShow_int(unsigned num)
{
	unsigned char ledbuf[10]={ 0x3f,0x06,0x5b,0x4f,0x66,0x6d,0x7d,0x07,0x7f,0x6f};
	
	unsigned char i,temp;
	
	
	if (num <0 || num >9 ) return;
	
    for( i=0;i<8;i++ )
    {      
		port_write(LED_SPICLK,0); 
		mmdelay(50);//mmdelay(10);
		
		temp = (ledbuf[num]) & (0x80>>i);   // ŽÓµÍÎ»¿ªÊŒ·¢0x01<<i£¬ŽÓžßÎ»¿ªÊŒ·¢ÊÇ0x80>>i
		
		if( 0 == temp )
			port_write(LED_SPIMO, 0);//写0
		else
			port_write(LED_SPIMO, 1);//写1 
		mmdelay(50);//mmdelay(10);
		port_write(LED_SPICLK,1); 	
		mmdelay(SPI_DELY);//mmdelay(10);
	} 
	
}
void LED_7()
{
	signed char number=9;
	while(1)
	{
		if(number<0) number=9;
		printf("number:%d\r\n",number); 
		numberShow_int(number);
		number--;
		mmdelay(6000);
	}
}

/*
SEG_DS   --- GPE0DAT0  数据输入  GPE0DAT1
SEG_SHCP --- GPE0DAT2  数据锁存输入
SEG_STCP --- GPE1DAT4  数据输出
*/
//向HC595发送一个字节
void SEG_Send595OneByte(unsigned char ucData)
{
	unsigned char i;
	
	for(i = 0;i < 8;i++)	 //8位数据依次写入，先写最低位
	{
		//SEG_DS = (ucData & 0x80);	//先读入高位   x&0x80;
		if(ucData & 0x80)
			port_write(DS, 1);//GPE0DAT |= 1<<1;//GPE0_0 
         else
            port_write(DS, 0);//GPE0DAT &= ~(1<<1); //
		 
		port_write(SRCK, 0);//GPE0DAT &= ~(1<<2);
		 uudelay(100);//delay_short(0x200);
		port_write(SRCK, 1);//GPE0DAT |= 1<<2;
		 uudelay(100);//delay_short(0x200);
		port_write(SRCK, 0);//GPE0DAT &= ~(1<<2);   //SHCP引脚的上升沿移入数据
		ucData <<=1;	   //数据左移
	}

}

/*******************************************************
函数功能：在指定位置显示一个数据
参数说明：Data是要显示的数据，Addr是在第几位显示。

Addr取值范围是0~9。
Addr=0~7时，选择的是显示在第几位数码管上;
Addr=8  时，同时选中8位数码管，即打开所有数码管
Addr=9  时，关闭8位数码管

8位数码管，左数依次为第0位，第1位...第7位。

*******************************************************/
 void DisplayOneCharOnAddr(unsigned char Data,unsigned char Addr)
{
		SEG_Send595OneByte(Seg_Addr[Addr]);  //显示在哪一个数码管上
		SEG_Send595OneByte( Seg_Data[Data]);  //显示的数据
		port_write(RCK, 0);//GPE1DAT &= ~(1<<4);
		 uudelay(100);//delay_short(0x1000);
		port_write(RCK, 1);//GPE1DAT |= 1<<4; 		 //STCP引脚的上升沿更新数据
		 uudelay(100);//delay_short(0x1000);
		port_write(RCK, 0);//GPE1DAT &= ~(1<<4);

	
}

void Seg8(void)
{
	// 逆序显示：第0位显示8，第1位显示7，...，第7位显示1
	DisplayOneCharOnAddr(8,0);//Addr=0，选中第0个数码管，显示8
	DisplayOneCharOnAddr(7,1);//Addr=1，选中第1个数码管，显示7
	DisplayOneCharOnAddr(6,2);//Addr=2，选中第2个数码管，显示6
	DisplayOneCharOnAddr(5,3);//Addr=3，选中第3个数码管，显示5
	DisplayOneCharOnAddr(4,4);//Addr=4，选中第4个数码管，显示4
	DisplayOneCharOnAddr(3,5);//Addr=5，选中第5个数码管，显示3
	DisplayOneCharOnAddr(2,6);//Addr=6，选中第6个数码管，显示2
	DisplayOneCharOnAddr(1,7);//Addr=7，选中第7个数码管，显示1
}

int main(int argc, char *argv[])
{
	bsp_init();
	printf("led7 on\r\n");

	while(1)
	{
		Seg8();
	}

	close_port_device();
	return 0;
}


/* end of file */
