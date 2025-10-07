#include "kernel.h"

/**任务初始化函数
*	参数:
*	1、tTask* task:								任务结构体
*	2、void (*taskEntryFuntion):	任务函数体地址
*	3、void* param:								传递给任务的参数
*	4、tTaskStack* stack：				存储任务上下文的栈 
*
*	返回值：void
**/
void tTaskinit(tTask* task,void (*taskEntry)(void*),void* param,uint32_t pri,TaskStack* stack)
{
	
	    // 初始化堆栈，模拟任务的初始堆栈帧
    *(--stack) = 0x01000000;                // xPSR,设置T标志位保证
    *(--stack) = (unsigned long)taskEntry; // PC，用于达到切换目的
    *(--stack) = (unsigned long)0xFFFFFFFD;                // LR (线程模式,PSP)
    *(--stack) = (unsigned long)0x00000012;                // R12
    *(--stack) = (unsigned long)0x00000003;                // R3
    *(--stack) = (unsigned long)0x00000002;                // R2
    *(--stack) = (unsigned long)0x00000001;                // R1
    *(--stack) = (unsigned long)param;                		 // R0,因编译器默认用r0保存参数，所以直接保存param

	  *(--stack) = (unsigned long)0x00000011;                // R11
    *(--stack) = (unsigned long)0x00000010;                // R10
    *(--stack) = (unsigned long)0x00000009;                // R9
    *(--stack) = (unsigned long)0x00000008;                // R8
	  *(--stack) = (unsigned long)0x00000007;                // R7
    *(--stack) = (unsigned long)0x00000006;                // R6
    *(--stack) = (unsigned long)0x00000005;                // R5
    *(--stack) = (unsigned long)0x00000004;                // R4
	
		task->stack=stack;//初始化任务结构体中的上下文存储栈
		task->delayticks=0;
		task->pri =pri;	
		task->status = TASK_STATE_READY;
		task->slice = 1;//MAX_TASK_SLICE;
		
		node_init(&(task->delaynode));
		node_init(&(task->readynode));	
		node_init(&(task->semaphoreNode));
		node_init(&(task->mailboxNode));
		
		if(!(bitmap_Pri.bitmap & (uint32_t)(1 << pri)))//同一优先级的就绪队列，第一次加入节点前需要初始化链表的头节点。
			list_init(&taskTable[pri]);
		
		list_addFirst(&taskTable[pri],&task->readynode);//加入就绪队列，此时任务结构体通过readynode节点与就绪队列关联

		BitmapSet(&bitmap_Pri,pri);		//将位图对应优先级位置为1
		
		
}



//将当前任务加入延时队列，并从就绪队列移除
void taskdelay(uint32_t delayticks)
{
	uint32_t status = InterruptDisable();
	
	list_addDelayList(currentTask,delayticks);
	list_removeReadyList(currentTask);
	
	InterruptEnable(status);
	TasksChed();
}

void taskdelaylistinit(void)
{
	list_init(&delayList);
}