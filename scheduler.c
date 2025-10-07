#include "kernel.h"



void TaskSwitch(void)
{
	MEM32(NVIC_ICSR_REG) = NVIC_PEND_PENDSV;
}

void TaskRunFirst(void)
{
	__set_PSP(0);
	
	MEM8(NVIC_PENDSV_PRI_REG) = NVIC_PENDSV_PRI;
	MEM32(NVIC_ICSR_REG) = NVIC_PEND_PENDSV;	
}


void TasksChed(void)
{

		tTask * tempTask;
		uint32_t status = InterruptDisable();

		
		tempTask = FindNextReadyTask();
		
		if(tempTask != currentTask)
		{
			nextTask = tempTask;
			TaskSwitch();
		}
		
		
		
		
		InterruptEnable(status);
}