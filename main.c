#include "kernel.h"

tTask* currentTask;
tTask* nextTask;
tTask* idleTaskptr;
List taskTable[MAX_TASKS_PRI];

unsigned long long int switchcount=0;

//创建任务结构体
tTask tTask1;
tTask tTask2;
tTask tTask3;
tTask idleTask;
//每个任务的上下文存储栈
TaskStack task1env[512];
TaskStack task2env[512];
TaskStack task3env[512];
TaskStack idletaskenv[512];

//定义用于查找优先级最高的任务的位图和按优先级排序的任务就绪表
Bitmap bitmap_Pri;
//延时队列
List delayList;



void delay(int time)
{
	while(--time);
}



void idletaskentry(void * param)
{
	while(1);
}



//每个任务的函数体,互相反转对方的变量

int sharedcount;
Semaphore sem;
Mailbox mbox;


int task1flag;
void task1entry(void* param)
{
		int maildata=0x77;
		
		for(;;)
		{
			task1flag++;
			mailbox_post(&mbox,(void *)&maildata);
			//delay(100);
			//sem_wait(&sem);
			//sharedcount--;
			taskdelay(5);
			//sem_signal(&sem);
		}
}

int task2flag;
void task2entry(void* param)
{
	void * dataptr =0;
		for(;;)
		{
			do{
			dataptr = mailbox_fetch(&mbox);
			}while(dataptr == NULL);
			task2flag++;
			//taskdelay(3);
			
			
			//sem_wait(&sem);
			//sharedcount++;
			//taskdelay(50);
			//sem_signal(&sem);
		}
}

int task3flag;
void task3entry(void* param)
{
		for(;;)
		{

			task3flag++;
			//taskdelay(7);

		}
}   

tTask tTask4;
TaskStack task4env[512];
int task4flag;
void task4entry(void* param)
{
		for(;;)
		{

			task4flag++;
			delay(1000);

		}
}   


int main()
{
	MEM8(NVIC_MEMFAULT_PRI_REG) = NVIC_MEMFAULT_PRI;
	MEM8(NVIC_BUSFAULT_PRI_REG) = NVIC_BUSFAULT_PRI;
	MEM8(NVIC_USGFAULT_PRI_REG) = NVIC_USGFAULT_PRI;
	MEM32(NVIC_SHCSR) |= NVIC_ALLFAULT_ENABLE;//开启所有fault异常
	
	taskdelaylistinit();//初始化延时队列
	sem_init(&sem,1);		//互斥锁
	mailbox_init(&mbox,10);
	
	tTaskinit(&tTask1,task1entry,(void*)0x66666666,0,&task1env[512]);
	tTaskinit(&tTask2,task2entry,(void*)0x77777777,1,&task2env[512]);
	tTaskinit(&tTask3,task3entry,(void*)0x99999999,1,&task3env[512]);
	tTaskinit(&tTask4,task4entry,(void*)0x99999999,2,&task4env[512]);
	tTaskinit(&idleTask,idletaskentry,(void*)0x88888888,MAX_TASKS_PRI-1,&idletaskenv[512]);//初始化空闲任务,优先级最低
	

	
	nextTask = FindNextReadyTask();//系统运行的第一个任务
	idleTaskptr = &idleTask;//空闲任务指针指向空闲任务描述块
	
	InitSysTick(10);
	TaskRunFirst();

	while(1);
	
	return 0;
}