#include "interface_usb.h"

Frame_TypeDef Frame_t=
{
	.tail = 0x7F800000//结束帧为固定的4个字节
};

extern MotorControl_TypeDef MotorControl;
extern Encoder_TypeDef Encoder;
extern FOC_TypeDef FOC;
void Vofa_Upload(void)
{	
	Frame_t.fdata[0] = MotorControl.ia;
	Frame_t.fdata[1] = MotorControl.ib;
	Frame_t.fdata[2] = MotorControl.ic;
	Frame_t.fdata[3] = TIM1->CCR1;
	Frame_t.fdata[4] = TIM1->CCR2;
	Frame_t.fdata[5] = TIM1->CCR3;
	Frame_t.fdata[6] = Encoder.raw;
//	Frame_t.fdata[6]=FOC.Ibus_filt;
//	Frame_t.fdata[7]=SPI_Encoder_t.velocity;
//	Frame_t.fdata[8]=PID_Position.ref_value;
//	Frame_t.fdata[9]=PID_Position.samp_value;
	
	/*由于float和uint32_t都为4个字节,因此无需再做结构体数据对齐*/
	CDC_Transmit_FS((uint8_t *)&Frame_t, sizeof(Frame_TypeDef));
}



