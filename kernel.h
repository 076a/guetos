#ifndef KERNEL_H
#define KERNEL_H

#include <stdint.h>
#include <stdlib.h>
#include "stm32f10x.h"

/* -------------------- 1. NVIC相关宏定义 -------------------- */
// NVIC寄存器地址定义
#define NVIC_PENDSV_PRI_REG          0xE000ED22
#define NVIC_ICSR_REG                0xE000ED04
#define NVIC_SHCSR                   0xE000ED24
#define NVIC_MEMFAULT_PRI_REG        0xE000ED18
#define NVIC_BUSFAULT_PRI_REG        0xE000ED19
#define NVIC_USGFAULT_PRI_REG        0xE000ED1A

// NVIC配置值定义
#define NVIC_PENDSV_PRI             0x000000ff  // lowest priority
#define NVIC_PEND_PENDSV            0x10000000  // pending pendsv
#define NVIC_ALLFAULT_ENABLE        0x00070000
#define NVIC_MEMFAULT_PRI           0x00000001
#define NVIC_BUSFAULT_PRI           0x00000001
#define NVIC_USGFAULT_PRI           0x00000001
#define NVIC_SYSTICK_PRI            0x00000002

/* -------------------- 2. 一些便捷操作的宏定义 -------------------- */
#define MEM32(addr)                 *(volatile unsigned long *)(addr)
#define MEM8(addr)                  *(volatile unsigned char *)(addr)
#define NODE_PARENT(node,parent,name)  (parent *)((uint32_t)node - (uint32_t)&((parent *)0)->name)

/* -------------------- 3. 系统配置宏定义 -------------------- */
#define MAX_TASKS                   32		// 当前支持的最大任务数
#define MAX_TASKS_PRI								32		// 最大的优先级数（优先级最低）
#define MAX_TASK_SLICE							10		// 任务最大的时间片，单位是10ms
#define TASK_STATE_READY 					0
#define TASK_STATE_DELAY 					(1 << 1)
//#define TASK_BLOCKED

/* -------------------- 4. 数据类型定义 -------------------- */
typedef uint32_t TaskStack;    // 任务栈类型定义

/* -------------------- 5. 数据结构定义 -------------------- */
//通用节点定义
typedef struct _Node
{
	struct _Node * preNode;
	struct _Node * nextNode;
} Node;

//链表定义
typedef struct _List
{
	Node headNode;
	uint32_t nodeCount;
} List;

// 信号量结构体
typedef struct _Semaphore {
    int count;           // 信号量计数
    List waitingList;    // 等待队列
} Semaphore;

typedef struct _Message {
	Node node;
  void* data;          // 指向实际数据的指针
} Message;

// 消息邮箱结构体
typedef struct _Mailbox {
    List msgQueue;         // 消息队列
    List waitQueue;        // 等待接收任务隊列
    uint32_t maxMessages;  // 邮箱最大消息数
} Mailbox;


// 任务控制块结构体
typedef struct _tTask {
  TaskStack* stack;					// 任务栈指针
  uint32_t delayticks;			// 任务延时计数器
	Node delaynode;						// 与延时队列关联的节点
	Node readynode;						// 与就绪队列关联的节点
	Node semaphoreNode;       // 与信号量等待队列关联的节点
	Node mailboxNode;            // 与邮箱等待队列关联的节点
	uint32_t pri;							// 任务优先级，数值越小，优先级越高
	uint32_t status;
	uint32_t slice;						// 时间片，单位是10ms
} tTask;

// 位图结构体
typedef struct {
    uint32_t bitmap;           // 位图数据
} Bitmap;



/* -------------------- 6. 查找表定义 -------------------- */
// 用于快速查找最高有效位的查找表
extern const uint8_t msb_lookup_table[256];

// 用于快速查找最低有效位的查找表
extern const uint8_t lsb_lookup_table[256];

/* -------------------- 7. 全局变量声明 -------------------- */
extern tTask* currentTask;      // 当前运行的任务
extern tTask* nextTask;         // 下一个将要运行的任务
extern tTask* idleTaskptr;      // 空闲任务指针
extern List taskTable[MAX_TASKS_PRI];  // 任务表
extern Bitmap bitmap_Pri;
extern List delayList;
extern unsigned long long int switchcount;
/* -------------------- 8. 函数声明 -------------------- */

//关中断函数调用，可实现嵌套关闭中断
uint32_t InterruptDisable(void);
void InterruptEnable(uint32_t status);

// 任务调度相关
void tTaskinit(tTask* task,void (*taskEntry)(void*),void* param,uint32_t pri,TaskStack* stack);//任务初始化
void TasksChed(void);          // 任务调度
void TaskSwitch(void);         // 任务切换
void TaskRunFirst(void);       // 运行第一个任务
tTask * FindNextReadyTask(void);

void taskdelay(uint32_t delayticks);
void taskdelaylistinit(void);

// 位图操作相关
void BitmapInit(Bitmap* bitmap);
void BitmapSet(Bitmap* bitmap, uint32_t pos);
void BitmapClear(Bitmap* bitmap, uint32_t pos);
uint32_t BitmapGetLSB(Bitmap* bitmap);

//双向循环链表操作
void 			node_init(Node * node);
uint32_t 	list_count (List * list);//获取节点数量
void 			list_init(List * list);//链表初始化
Node* 		list_first(List * list);//获取首一个节点
Node* 		list_last(List * list);//获取最后一个节点
Node* 		list_pre(List * list,Node * node);//获取指定节点的前一个节点
Node* 		list_next(List * list,Node * node);//获取指定节点的后一个节点
void 			list_removeAll(List * list);//移除所有节点
void 			list_addFirst(List * list,Node * node);//将节点添加到链表头部
void 			list_addLast(List * list,Node * node);//将节点添加到链表尾部
Node* 		list_removeFirst(List * list);//移除第一个节点
void 			list_insertAfter(List * list,Node * nodeAfter,Node * nodetoInsert);//插入到某个节点后面
void 			list_remove(List * list,Node * node);//移除某个节点
void 			list_addReadyList(tTask* task);//添加到就绪队列
void 			list_removeReadyList(tTask * task);//从就绪队列移除
void 			list_addDelayList(tTask* task,uint32_t delay);//增加到延时队列
void 			list_removeDelayList(tTask* task);//从延时队列移除

void sem_init(Semaphore* sem, int value);
void sem_wait(Semaphore* sem);
void sem_signal(Semaphore* sem);

void mailbox_init(Mailbox* mailbox, uint32_t maxMessages);
int mailbox_post(Mailbox* mailbox, void* msg);
void* mailbox_fetch(Mailbox* mailbox);

void InitSysTick(uint32_t ms);
#endif /* KERNEL_H */
