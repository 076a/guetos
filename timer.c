#include "kernel.h"

void InitSysTick(uint32_t ms)
{
	SysTick->LOAD= ms * SystemCoreClock / 1000 -1;
	NVIC_SetPriority (SysTick_IRQn, (1<<__NVIC_PRIO_BITS)-1);
	SysTick->VAL	= 0;
	SysTick->CTRL	=	SysTick_CTRL_CLKSOURCE_Msk | SysTick_CTRL_TICKINT_Msk | SysTick_CTRL_ENABLE_Msk;//选择一分频，会触发SysTick异常，使能SysTick计时器
}

void taskSystemTickHandler(void)
{
	
	uint32_t status = InterruptDisable();
	Node * node;

	  for(node = delayList.headNode.nextNode;node!=&(delayList.headNode);node = node->nextNode)//遍历延时队列
    {
			tTask* task =  NODE_PARENT(node,tTask,delaynode);//通过具体的成员，找到对应结构的地址。宏的参数（实际成员，结构类型，结构类型定义时的成员名）
			if(--task->delayticks == 0)
			{
				list_removeDelayList(task);
				list_addReadyList(task);
			}
		}	
		
		//只有当前优先级对应的就绪队列有任务，且时间片已经用完才切换任务
		if(taskTable[currentTask->pri].nodeCount > 0 && --currentTask->slice == 0 )
		{
			list_removeFirst(&taskTable[currentTask->pri]);
			list_addLast(&taskTable[currentTask->pri],&currentTask->readynode);
			currentTask->slice = MAX_TASK_SLICE;
		}
		
	InterruptEnable(status);
	
	TasksChed();
}

void SysTick_Handler (void)
{
	switchcount++;
	taskSystemTickHandler();
}