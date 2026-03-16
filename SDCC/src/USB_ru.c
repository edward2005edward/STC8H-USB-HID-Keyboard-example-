/*---------------------------------------------------------------------*/
/* --- STC MCU Limited ------------------------------------------------*/
/* --- STC 1T Series MCU Demo Programme -------------------------------*/
/* --- Mobile: (86)13922805190 ----------------------------------------*/
/* --- Fax: 86-0513-55012956,55012947,55012969 ------------------------*/
/* --- Tel: 86-0513-55012928,55012929,55012966 ------------------------*/
/* --- Web: www.STCMCU.com --------------------------------------------*/
/* --- Web: www.STCMCUDATA.com  ---------------------------------------*/
/* --- QQ:  800003751 -------------------------------------------------*/
/*Если вы хотите использовать этот код в своей программе, укажите в программе, что вы использовали данные и программу STC.      */
/*---------------------------------------------------------------------*/
/************* Описание функций **************

Этот пример написан и протестирован на основе  STC8H8K64U в качестве основного управляющего чипа.

Настройка USB как устройства HID-клавиатуры;

Клавиши сканирования строк и столбцов 4*4 порта P2 имитируются как маленькие клавиши клавиатуры,
и пользователи могут изменять код клавиши для определения других функциональных клавиш;

Поддержка составных клавиш, таких как CTRL + ALT + DEL, и может распознавать до 3 клавиш, нажатых одновременно;

Использование порта P6 для отображения состояния индикатора клавиатуры, например,
P00 соответствует индикатору NumLock, P01 соответствует индикатору CapsLock...

При загрузке выберите тактовую частоту 24 МГц (пользователи могут изменять частоту самостоятельно).
******************************************/

//   lsusb -v -d 34bf:f003




typedef unsigned char BYTE;
typedef unsigned int  WORD;
typedef unsigned long DWORD;

#include <at89x51.h>

#define MAIN_Fosc       24000000L   // Тактовая частота

#define   _nop_()    __asm nop __endasm

#define   togle_led   P0_3 =!P0_3

#define KeyIO P2   //Порт P2 используется как строка и столбец матрицы ключей

#define Timer0_Reload   (65536 -(MAIN_Fosc / 1000))       //Частота прерывания таймера_0, 1000 раз/сек

#define IRC48MCR        (*(BYTE volatile __xdata *)0xfe07)
#define RSTFLAG         (*(BYTE volatile __xdata *)0xfe09)
#define MCLKOCR         (*(BYTE volatile __xdata *)0xfe05)
#define CLKSEL          (*(unsigned char volatile __xdata *)0xfe00)
#define XOSCCR          (*(unsigned char volatile __xdata *)0xfe03)


//================== SFR STC8H8K64U  ===============================

__sfr  __at 0xA6  VRTRIM    ;
__sfr  __at 0x9f  IRTRIM   ;
__sfr  __at 0x9d  IRCBAND  ;


__sfr  __at 0xD6    TH2       ;
__sfr  __at 0xD7    TL2       ;
__sfr  __at 0x8F    INT_CLKO  ;
__sfr  __at 0x8E    AUXR      ;
__sfr  __at 0xA2    AUXR1     ;
__sfr  __at 0xA2    P_SW1     ;
__sfr  __at 0x9A    S2CON     ;
__sfr  __at 0x9B    S2BUF     ;

__sfr  __at 0xAF    IE2;    

__sfr  __at 0xDC    USBCLK ;
__sfr  __at 0xEC    USBDAT ;
__sfr  __at 0xF4    USBCON ;
__sfr  __at 0xFC    USBADR ;
__sfr  __at 0xBA    P_SW2  ;
__sfr  __at 0x91    P1M1   ;
__sfr  __at 0x92    P1M0   ;
__sfr  __at 0x93    P0M1   ;
__sfr  __at 0x94    P0M0   ;
__sfr  __at 0x95    P2M1   ;
__sfr  __at 0x96    P2M0   ;
__sfr  __at 0xb1    P3M1   ;
__sfr  __at 0xb2    P3M0   ;
__sfr  __at 0xb3    P4M1   ;
__sfr  __at 0xb4    P4M0   ;
__sfr  __at 0xc9    P5M1   ;
__sfr  __at 0xca    P5M0   ;

__sfr  __at 0xCB    P6M1   ;
__sfr  __at 0xCC    P6M0   ;
__sfr  __at 0xE1    P7M1   ;
__sfr  __at 0xE2    P7M0   ;


__sfr __at 0xC0     P4   ;
__sfr __at 0xC8     P5   ;
__sfr __at 0xE8     P6   ;
__sfr __at 0xF8     P7   ;


//========================================================================

#define FADDR 0
#define POWER 1
#define INTRIN1 2
#define EP5INIF 0x20
#define EP4INIF 0x10
#define EP3INIF 0x08
#define EP2INIF 0x04
#define EP1INIF 0x02
#define EP0IF 0x01
#define INTROUT1 4
#define EP5OUTIF 0x20
#define EP4OUTIF 0x10
#define EP3OUTIF 0x08
#define EP2OUTIF 0x04
#define EP1OUTIF 0x02
#define INTRUSB 6
#define SOFIF 0x08
#define RSTIF 0x04
#define RSUIF 0x02
#define SUSIF 0x01
#define INTRIN1E 7
#define EP5INIE 0x20
#define EP4INIE 0x10
#define EP3INIE 0x08
#define EP2INIE 0x04
#define EP1INIE 0x02
#define EP0IE 0x01
#define INTROUT1E 9
#define EP5OUTIE 0x20
#define EP4OUTIE 0x10
#define EP3OUTIE 0x08
#define EP2OUTIE 0x04
#define EP1OUTIE 0x02
#define INTRUSBE 11
#define SOFIE 0x08
#define RSTIE 0x04
#define RSUIE 0x02
#define SUSIE 0x01
#define FRAME1 12
#define FRAME2 13
#define INDEX 14
#define INMAXP 16
#define CSR0 17
#define SSUEND 0x80
#define SOPRDY 0x40
#define SDSTL 0x20
#define SUEND 0x10
#define DATEND 0x08
#define STSTL 0x04
#define IPRDY 0x02
#define OPRDY 0x01
#define INCSR1 17
#define INCLRDT 0x40
#define INSTSTL 0x20
#define INSDSTL 0x10
#define INFLUSH 0x08
#define INUNDRUN 0x04
#define INFIFONE 0x02
#define INIPRDY 0x01
#define INCSR2 18
#define INAUTOSET 0x80
#define INISO 0x40
#define INMODEIN 0x20
#define INMODEOUT 0x00
#define INENDMA 0x10
#define INFCDT 0x08
#define OUTMAXP 19
#define OUTCSR1 20
#define OUTCLRDT 0x80
#define OUTSTSTL 0x40
#define OUTSDSTL 0x20
#define OUTFLUSH 0x10
#define OUTDATERR 0x08
#define OUTOVRRUN 0x04
#define OUTFIFOFUL 0x02
#define OUTOPRDY 0x01
#define OUTCSR2 21
#define OUTAUTOCLR 0x80
#define OUTISO 0x40
#define OUTENDMA 0x20
#define OUTDMAMD 0x10
#define COUNT0 22
#define OUTCOUNT1 22
#define OUTCOUNT2 23
#define FIFO0 32
#define FIFO1 33
#define FIFO2 34
#define FIFO3 35
#define FIFO4 36
#define FIFO5 37
#define UTRKCTL 48
#define UTRKSTS 49
#define EPIDLE 0
#define EPSTATUS 1
#define EPDATAIN 2
#define EPDATAOUT 3

#define EPSTALL 0xff

#define GET_STATUS 0x00
#define CLEAR_FEATURE 0x01
#define SET_FEATURE 0x03
#define SET_ADDRESS 0x05
#define GET_DESCRIPTOR 0x06
#define SET_DESCRIPTOR 0x07
#define GET_CONFIG 0x08
#define SET_CONFIG 0x09
#define GET_INTERFACE 0x0A
#define SET_INTERFACE 0x0B
#define SYNCH_FRAME 0x0C
#define GET_REPORT 0x01
#define GET_IDLE 0x02
#define GET_PROTOCOL 0x03
#define SET_REPORT 0x09
#define SET_IDLE 0x0A
#define SET_PROTOCOL 0x0B
#define DESC_DEVICE 0x01
#define DESC_CONFIG 0x02
#define DESC_STRING 0x03
#define DESC_HIDREPORT 0x22
#define STANDARD_REQUEST 0x00
#define CLASS_REQUEST 0x20
#define VENDOR_REQUEST 0x40
#define REQUEST_MASK 0x60

typedef struct
{
	BYTE bmRequestType;
	BYTE bRequest;
	BYTE wValueL;
	BYTE wValueH;
	BYTE wIndexL;
	BYTE wIndexH;
	BYTE wLengthL;
	BYTE wLengthH;
}SETUP;

typedef struct
{
	BYTE bStage;
	WORD wResidue;
	BYTE *pData;
}EP0STAGE;


SETUP Setup;
EP0STAGE Ep0Stage;
BYTE __xdata HidFreature[64];
BYTE __xdata HidInput[64];
BYTE __xdata HidOutput[64];





__bit B_1ms; //Флаг 1ms

WORD cnt50ms;

WORD KeyCode; //Код клавиши, 16 состояний клавиши

WORD OldKeyCode; //Старое состояние кода клавиши

WORD NewKeyCode; //Новое состояние кода клавиши

WORD KeyHoldTime; //Время удержания клавиши

__bit KeyChangeTemp;

__bit KeyChangeFlag; //Состояние клавиши обновлено (флаг загрузки через USB)


BYTE __code DEVICEDESC[18] =
{
	0x12, //bLength(18);
	0x01, //bDescriptorType(Device);
	0x00,0x02, //bcdUSB(2.00);
	0x00, //bDeviceClass(0);
	0x00, //bDeviceSubClass0);
	0x00, //bDeviceProtocol(0);
	0x40, //bMaxPacketSize0(64);
	0x54,0x53, //idVendor(5354);
	0x80,0x44, //idProduct(4480);
	0x00,0x01, //bcdDevice(1.00);
	0x01, //iManufacturer(1);
	0x02, //iProduct(2);
	0x03, //iSerialNumber(3);
	0x01, //bNumConfigurations(1);
};

BYTE __code CONFIGDESC[41] =
{
	0x09, //bLength(9);
	0x02, //bDescriptorType(Configuration);
	0x29,0x00, //wTotalLength(41);
	0x01, //bNumInterfaces(1);
	0x01, //bConfigurationValue(1);
	0x00, //iConfiguration(0);
	0xa0, //bmAttributes(BUSPower);
	0xc8, //MaxPower(400mA);
	
	0x09, //bLength(9);
	0x04, //bDescriptorType(Interface);
	0x00, //bInterfaceNumber(0);
	0x00, //bAlternateSetting(0);
	0x02, //bNumEndpoints(2);
	0x03, //bInterfaceClass(HID);
	0x01, //bInterfaceSubClass(1);
	0x01, //bInterfaceProtocol(1);
	0x00, //iInterface(0);
	
	0x09, //bLength(9);
	0x21, //bDescriptorType(HID);
	0x01,0x10, //bcdHID(1.01);
	0x00, //bCountryCode(0);
	0x01, //bNumDescriptors(1);
	0x22, //bDescriptorType(HID Report);
	0x3f,0x00, //wDescriptorLength(63);
	0x07, //bLength(7);
	0x05, //bDescriptorType(Endpoint);
	0x81, //bEndpointAddress(EndPoint1 as IN);
	0x03, //bmAttributes(Interrupt);
	0x40,0x00, //wMaxPacketSize(64);
	0x0a, //bInterval(10ms);
	0x07, //bLength(7);
	0x05, //bDescriptorType(Endpoint);
	0x01, //bEndpointAddress(EndPoint1 as OUT);
	0x03, //bmAttributes(Interrupt);
	0x40,0x00, //wMaxPacketSize(64);
	0x0a, //bInterval(10ms);
};

BYTE __code HIDREPORTDESC[63] =
{
	0x05, 0x01,    // USAGE_PAGE (Generic Desktop)
	0x09, 0x06,    // USAGE (Keyboard)
	0xa1, 0x01,    // COLLECTION (Application)
	0x05, 0x07,    //   USAGE_PAGE (Keyboard)
	0x19, 0xe0,    //   USAGE_MINIMUM (Keyboard LeftControl)
	0x29, 0xe7,    //   USAGE_MAXIMUM (Keyboard Right GUI)
	0x15, 0x00,    //   LOGICAL_MINIMUM (0)
	0x25, 0x01,    //   LOGICAL_MAXIMUM (1)
	0x75, 0x01,    //   REPORT_SIZE (1)
	0x95, 0x08,    //   REPORT_COUNT (8)
	0x81, 0x02,    //   INPUT (Data,Var,Abs)
	0x95, 0x01,    //   REPORT_COUNT (1)
	0x75, 0x08,    //   REPORT_SIZE (8)
	0x81, 0x03,    //   INPUT (Cnst,Var,Abs)
	0x95, 0x05,    //   REPORT_COUNT (5)
	0x75, 0x01,    //   REPORT_SIZE (1)
	0x05, 0x08,    //   USAGE_PAGE (LEDs)
	0x19, 0x01,    //   USAGE_MINIMUM (Num Lock)
	0x29, 0x05,    //   USAGE_MAXIMUM (Kana)
	0x91, 0x02,    //   OUTPUT (Data,Var,Abs)
	0x95, 0x01,    //   REPORT_COUNT (1)
	0x75, 0x03,    //   REPORT_SIZE (3)
	0x91, 0x03,    //   OUTPUT (Cnst,Var,Abs)
	0x95, 0x06,    //   REPORT_COUNT (6)
	0x75, 0x08,    //   REPORT_SIZE (8)
	0x15, 0x00,    //   LOGICAL_MINIMUM (0)
	0x25, 0xFF,    //   LOGICAL_MAXIMUM (255)
	0x05, 0x07,    //   USAGE_PAGE (Keyboard)
	0x19, 0x00,    //   USAGE_MINIMUM (Reserved (no event indicated))
	0x29, 0x65,    //   USAGE_MAXIMUM (Keyboard Application)
	0x81, 0x00,    //   INPUT (Data,Ary,Abs)
	0xc0           // END_COLLECTION
};

BYTE __code LANGIDDESC[4] =
{
	0x04,0x03,
	0x09,0x04,
};

BYTE __code MANUFACTDESC[8] =
{
	0x08,0x03,
	'S',0,
	'T',0,
	'C',0,
};

BYTE __code PRODUCTDESC[30] =
{
	0x1e,0x03,
	'S',0,
	'T',0,
	'C',0,
	' ',0,
	'U',0,
	'S',0,
	'B',0,
	' ',0,
	'D',0,
	'e',0,
	'v',0,
	'i',0,
	'c',0,
	'e',0,
};
//========================================================================
/***************************************************** 
Программа сканирования ключей строк и столбцов
 
   Y     P24      P25      P26      P27
          |        |        |        |
X         |        |        |        |
P20 ----  (0) ---- (4) ---- (8) ---- (C) ----
          |        |        |        |
P21 ----  (1) ---- (5) ---- (9) ---- (D) ----
          |        |        |        |
P22 ----  (2) ---- (6) ---- (A) ---- (E)----
          |        |        |        |
P23 ----  (3) ---- (7) ---- (B) ---- (F) ----
          |        |        |        |
******************************************************/ 

BYTE __code KeyBoardCode[16] = {

    0xFF, //(0): Левая клавиша Ctrl
    0xFF, //(1): Левая клавиша ALT
    0x39, //(2): CAPS Lock
    0x53, //(3): NUM Lock

    0x62, //(4): клавиша 0
    0x59, //(5): клавиша 1
    0x5A, //(6): клавиша 2
    0x5B, //(7): клавиша 3

    0x5C, //(8): клавиша 4
    0x5D, //(9): клавиша 5
    0x5E, //(A): клавиша 6
    0x5F, //(B): клавиша 7

    0x60, //(C): клавиша 8
    0x61, //(D): клавиша 9
    0x2A, //(E): клавиша BACK SPACE 
    0x58, //(F): клавиша Enter
};



BYTE __code SetReport22[8] = {0x21,0x09,0x00,0x02,0x00,0x00,0x01,0x00};

void UsbInit();
BYTE ReadReg(BYTE addr);
void WriteReg(BYTE addr, BYTE dat);
BYTE ReadFifo(BYTE fifo, BYTE *pdat);
void WriteFifo(BYTE fifo, BYTE *pdat, BYTE cnt);
void Timer0_Config(WORD tReload);
void KeyScan(void);
void SendKeyStatus(void);

void usb_isr() __interrupt 25;
void timer0 (void) __interrupt 1;

//========================================================================
/******************** Main function **************************/
void main()
{
	BYTE i;

    P0M1 = 0x00; P0M0 = 0x00; //Установить квазидвунаправленный порт
    P1M1 = 0x00; P1M0 = 0x00; //Установить квазидвунаправленный порт
    P2M1 = 0x00; P2M0 = 0x00; //Установить квазидвунаправленный порт
    P3M1 = 0x00; P3M0 = 0x00; //Установить квазидвунаправленный порт
    P4M1 = 0x00; P4M0 = 0x00; //Установить квазидвунаправленный порт
    P5M1 = 0x00; P5M0 = 0x00; //Установить квазидвунаправленный порт
    P6M1 = 0x00; P6M0 = 0x00; //Установить квазидвунаправленный порт
    P7M1 = 0x00; P7M0 = 0x00; //Установить квазидвунаправленный порт


	Timer0_Config(Timer0_Reload);
	UsbInit();
	EA = 1;

   for(i=0;i<8;i++)
  {
	 HidInput[i]=0;
	}

	P3_7 = 0;      //Включите светодиодный индикатор питания порта P3.
	while (1)
	{
		if(B_1ms)   //1мс до
		{
			B_1ms = 0;
		
			if(++cnt50ms >= 30)     //Сканирование строк и столбцов клавиатуры каждые 30 мс.
			{
				cnt50ms = 0;
				KeyScan();  
                 
			}

			if(KeyChangeFlag)   //Статус кнопки меняется
			{
				KeyChangeFlag = 0;
				SendKeyStatus();
                
			}


		}
	}
}
//========================================================================
BYTE ReadReg(BYTE addr)
{
	BYTE dat;
	while (USBADR & 0x80);
	USBADR = addr | 0x80;
	while (USBADR & 0x80);
	dat = USBDAT;
	return dat;
}
//========================================================================
void WriteReg(BYTE addr, BYTE dat)
{
	while (USBADR & 0x80);
	USBADR = addr & 0x7f;
	USBDAT = dat;
}
//========================================================================
BYTE ReadFifo(BYTE fifo, BYTE *pdat)
{
	BYTE cnt;
	BYTE ret;
	ret = cnt = ReadReg(COUNT0);
	while (cnt--)
	{
		*pdat++ = ReadReg(fifo);
	}
	return ret;
}
//========================================================================
void WriteFifo(BYTE fifo, BYTE *pdat, BYTE cnt)
{
	while (cnt--)
	{
		WriteReg(fifo, *pdat++);
	}
}
//========================================================================
void UsbInit()
{
	P3M0 = 0x00;
	P3M1 = 0x03;
	P_SW2 |= 0x80;
	RSTFLAG = 0x07;
	IRC48MCR = 0x80;
	while (!(IRC48MCR & 0x01));
	P_SW2 &= ~0x80;
	USBCLK = 0x00;
	USBCON = 0x90;
	WriteReg(FADDR, 0x00);
	WriteReg(POWER, 0x08);
	WriteReg(INTRIN1E, 0x3f);
	WriteReg(INTROUT1E, 0x3f);
	WriteReg(INTRUSBE, 0x00);
	WriteReg(POWER, 0x01);
	Ep0Stage.bStage = EPIDLE;
	IE2 |= 0x80;
}
//========================================================================
void usb_isr() __interrupt 25
{
	BYTE intrusb;
	BYTE intrin;
	BYTE introut;
	BYTE csr;
	BYTE cnt;
	WORD len = 0;
                                               
	intrusb = ReadReg(INTRUSB);
	intrin = ReadReg(INTRIN1);
	introut = ReadReg(INTROUT1);
	if (intrusb & RSTIF)
	{
		WriteReg(INDEX, 1);
		WriteReg(INCSR1, INCLRDT);
		WriteReg(INDEX, 1);
		WriteReg(OUTCSR1, OUTCLRDT);
		Ep0Stage.bStage = EPIDLE;
	}
	if (intrin & EP0IF)
	{
		WriteReg(INDEX, 0);
		csr = ReadReg(CSR0);
		if (csr & STSTL)
		{
			WriteReg(CSR0, csr & ~STSTL);
			Ep0Stage.bStage = EPIDLE;
		}
		if (csr & SUEND)
		{
			WriteReg(CSR0, csr | SSUEND);
		}
		switch (Ep0Stage.bStage)
		{
			case EPIDLE:
			if (csr & OPRDY)
			{
				Ep0Stage.bStage = EPSTATUS;
				ReadFifo(FIFO0, (BYTE *)&Setup);
				((BYTE *)&Ep0Stage.wResidue)[0] = Setup.wLengthL;
				((BYTE *)&Ep0Stage.wResidue)[1]= Setup.wLengthH;
				switch (Setup.bmRequestType & REQUEST_MASK)
				{
					case STANDARD_REQUEST:
					switch (Setup.bRequest)
					{
						case SET_ADDRESS:
							WriteReg(FADDR, Setup.wValueL);
						break;
						
						case SET_CONFIG:
							WriteReg(INDEX, 1);
							WriteReg(INCSR2, INMODEIN);
							WriteReg(INMAXP, 8);
							WriteReg(INDEX, 1);
							WriteReg(INCSR2, INMODEOUT);
							WriteReg(OUTMAXP, 8);
							WriteReg(INDEX, 0);
						break;
						
						case GET_DESCRIPTOR:
							Ep0Stage.bStage = EPDATAIN;
							switch (Setup.wValueH)
							{
								case DESC_DEVICE:
									Ep0Stage.pData = (BYTE *)DEVICEDESC;
									len = sizeof(DEVICEDESC);
								break;
								
								case DESC_CONFIG:
									Ep0Stage.pData = (BYTE *)CONFIGDESC;
									len = sizeof(CONFIGDESC);
								break;
								
								case DESC_STRING:
								switch (Setup.wValueL)
								{
									case 0:
										Ep0Stage.pData = (BYTE *)LANGIDDESC;
										len = sizeof(LANGIDDESC);
									break;
									
									case 1:
										Ep0Stage.pData = (BYTE *)MANUFACTDESC;
										len = sizeof(MANUFACTDESC);
									break;
									
									case 2:
										Ep0Stage.pData = (BYTE *)PRODUCTDESC;
										len = sizeof(PRODUCTDESC);
									break;
									
									default:
										Ep0Stage.bStage = EPSTALL;
									break;
								}
								break;
								
								case DESC_HIDREPORT:
									Ep0Stage.pData = (BYTE *)HIDREPORTDESC;
									len = sizeof(HIDREPORTDESC);
								break;
								
								default:
									Ep0Stage.bStage = EPSTALL;
								break;
							}
							if (len < Ep0Stage.wResidue)
							{
								Ep0Stage.wResidue = len;
							}
						break;
							
						default:
							Ep0Stage.bStage = EPSTALL;
						break;
					}
					break;
					
					case CLASS_REQUEST:
						switch (Setup.bRequest)
						{
							case GET_REPORT:
								Ep0Stage.pData = HidFreature;
								Ep0Stage.bStage = EPDATAIN;
							break;
							
							case SET_REPORT:
								Ep0Stage.pData = HidFreature;
								Ep0Stage.bStage = EPDATAOUT;
							break;
							
							case SET_IDLE:
							break;
							
							//case GET_IDLE:
							//case GET_PROTOCOL:
							//case SET_PROTOCOL:
							default:
								Ep0Stage.bStage = EPSTALL;
							break;
						}
					break;
						
					default:
						Ep0Stage.bStage = EPSTALL;
					break;
				}
				
				switch (Ep0Stage.bStage)
				{
					case EPDATAIN:
						WriteReg(CSR0, SOPRDY);
						goto L_Ep0SendData;
					break;
					
					case EPDATAOUT:
						WriteReg(CSR0, SOPRDY);
					break;
					
					case EPSTATUS:
						WriteReg(CSR0, SOPRDY | DATEND);
						Ep0Stage.bStage = EPIDLE;
					break;
					
					case EPSTALL:
						WriteReg(CSR0, SOPRDY | SDSTL);
						Ep0Stage.bStage = EPIDLE;
					break;
				}
			}
			break;
			
			case EPDATAIN:
				if (!(csr & IPRDY))
				{
					L_Ep0SendData:
					cnt = Ep0Stage.wResidue > 64 ? 64 : Ep0Stage.wResidue;
					WriteFifo(FIFO0, Ep0Stage.pData, cnt);
					Ep0Stage.wResidue -= cnt;

                     //togle_led;

					Ep0Stage.pData += cnt;
					if (Ep0Stage.wResidue == 0)
					{
						WriteReg(CSR0, IPRDY | DATEND);
						Ep0Stage.bStage = EPIDLE;
					}
					else
					{
						WriteReg(CSR0, IPRDY);
					}
				}
			break;
			
			case EPDATAOUT:
			if (csr & OPRDY)
			{
				cnt = ReadFifo(FIFO0, Ep0Stage.pData);
				Ep0Stage.wResidue -= cnt;
				Ep0Stage.pData += cnt;
				if (Ep0Stage.wResidue == 0)
				{
					WriteReg(CSR0, SOPRDY | DATEND);
					Ep0Stage.bStage = EPIDLE;
				}
				else
				{
					WriteReg(CSR0, SOPRDY);
				}
			}
			break;
		}
	}
	
	if (intrin & EP1INIF)
	{
		WriteReg(INDEX, 1);
		csr = ReadReg(INCSR1);
		if (csr & INSTSTL)
		{
			WriteReg(INCSR1, INCLRDT);
		}
		if (csr & INUNDRUN)
		{
			WriteReg(INCSR1, 0);
		}
	}
	
	if (introut & EP1OUTIF)
	{
		WriteReg(INDEX, 1);
		csr = ReadReg(OUTCSR1);
		if (csr & OUTSTSTL)
		{
			WriteReg(OUTCSR1, OUTCLRDT);
		}
		if (csr & OUTOPRDY)
		{
			ReadFifo(FIFO1, HidOutput);
			WriteReg(OUTCSR1, 0);
			
			P0 = ~HidOutput[0];	//Отображение состояния индикатора
		}
	}
}

BYTE KeyCount(WORD dat)
{
	BYTE i;

	i = 0;
	while(dat)
	{
		if(dat & 0x8000) i++;
		dat <<= 1;
	}
	return i;
}
//========================================================================
/*HidInput Первый байт используется для указания специальной клавиши, второй байт зарезервирован,
а следующие шесть байтов предназначены для обычных клавиш. */

void SendKeyStatus(void)
{
	BYTE i,n;
	 
	if(KeyCode) //Если нажата кнопка
	{
		//Клавиатура 4*4 распознает нажатие до 3 клавиш одновременно.
		//Если к переключателю подключить диод, одновременно можно распознавать больше кнопок.
		if(KeyCount(KeyCode) > 16) 
		{
			return;  //Слишком много кнопок.
		}
		else
		{
			n = 2; 
			for(i=0;i<16;i++)
			{
				if(i == 0)       //1
				{
					if(KeyCode & (1<<i)) //Левая клавиша Ctrl
					{
						HidInput[0] |= 1;
					}
					else
					{
						HidInput[0] &= ~1;
					}
				}
				else if(i == 1)   //2
				{
					if(KeyCode & (1<<i)) //Левая клавиша ALT
					{
						HidInput[0] |= 1<<2;
					}
					else
					{
						HidInput[0] &= ~(1<<2);
					}
				}
				else
				{
					if(KeyCode & (1<<i))
					{
						HidInput[n++] = KeyBoardCode[i];   //Таблица кодов ключей
                         
					}
				}
			}
			
			for(;n<8;n++)
			{
				HidInput[n]=0;  //Лишние сбрасываются до 0.
			}
		}
	}
	else //Если ни одна клавиша не нажата, возвращает 0
	{
		for(i=0;i<8;i++)
		{
			HidInput[i]=0;
            //togle_led;
		}
  }

	//Вернуть 8 байт данных
	WriteReg(INDEX, 1);
	for(i=0;i<8;i++)
	{
		WriteReg(FIFO1, HidInput[i]);
        
	}
	WriteReg(INCSR1, INIPRDY);
     
}

/********************** Timer0 Функция прерывания 1 мс ************************/
void timer0 (void) __interrupt 1
{
    B_1ms = 1;      //1мс  
     //togle_led;
}

//========================================================================
// Функция: void Timer0_Config(u16 tReload)
// Описание: Настройки таймера.
// Параметры: tReload: время таймера..
// Возврат: NULL.
// Версия: V1.0, 2012-10-22
//========================================================================
void Timer0_Config(WORD tReload)
{
	AUXR = 0x80;    //Timer0 set as 1T, 16 bits timer auto-reload, 
	TH0 = (BYTE)(tReload / 256);
	TL0 = (BYTE)(tReload % 256);
	ET0 = 1;    //Timer0 interrupt enable
	TR0 = 1;    //Tiner0 run
}
//========================================================================
void IO_KeyDelay(void)
{
    BYTE i;
    i = 5;
    while(--i)  ;

//togle_led;
}
//========================================================================
void KeyScan(void)
{
	BYTE temp;
	
	KeyIO = 0x0F;
	IO_KeyDelay();
	if((KeyIO & 0x0F) == 0x0F)  //Если сейчас не нажата ни одна клавиша
	{
		NewKeyCode = 0;   //Ни одна клавиша не нажата
	}
	else  //Начать сканирование клавиатуры
	{
		//Просканируйте первую строку
        
		 
        KeyIO =   0xef;       //KeyIO &= ~0x10;
		IO_KeyDelay();		 
		temp = KeyIO & 0x0F;  //Сохраните четыре состояния переключателя

        KeyIO =   0xef;       //KeyIO &= ~0x10;
		IO_KeyDelay();		 
		temp = KeyIO & 0x0F;  //Сохраните четыре состояния переключателя

		//Просканируйте вторую строку
		 
        KeyIO = 0xdf;    //KeyIO &= ~0x20;
		IO_KeyDelay();
		 
		temp |= KeyIO<<4;  //Сохраните четыре состояния переключателя

		//Сохранить текущее состояние кнопки
		NewKeyCode = (~temp) & 0xFF;        

		//Просканируйте третью строку
		 
        KeyIO = 0xbf;             //KeyIO &= ~0x40;
		IO_KeyDelay();
		 
		temp = KeyIO & 0x0F;  //Сохраните четыре состояния переключателя

		//Просканируйте четвертую строку
		//KeyIO &= ~0x80;
        KeyIO = 0x7f;
		IO_KeyDelay();
		 
		temp |= KeyIO<<4;  //Сохраните четыре состояния переключателя
		 
		//Сохраняем состояние всех 16 переключателей
        //Всего 16 бит. При нажатии переключателя соответствующий бит равен 1
		NewKeyCode |= (((WORD)~temp)<<8);    

	}

	if(NewKeyCode != OldKeyCode) //Определите, изменился ли ключ
	{
		KeyHoldTime = 0;           //Время нажатия клавиатуры равно 0
		OldKeyCode = NewKeyCode;   //Сохранить текущее состояние кнопки
		KeyChangeTemp = 1; 
//togle_led;          
	}
	else
	{
		KeyHoldTime++;         //Накопление времени нажатия
		if(KeyHoldTime >= 1)	 //Если нажать достаточно долго
		{
			KeyHoldTime = 1;
			KeyCode = OldKeyCode;  //Кнопка «Сохранить»
//togle_led; 
			if(KeyChangeTemp)
			{
				KeyChangeTemp = 0;
				KeyChangeFlag = 1;   //Установить флаг отправки
                //togle_led; 
			}
		}
	}
}
