#include "kernel.h"


/* -------------------- 1. 查找表定义 -------------------- */
// 最高有效位查找表
__attribute__((section(".rodata")))
const uint8_t msb_lookup_table[256] = {
    0, 0, 1, 1, 2, 2, 2, 2, 3, 3, 3, 3, 3, 3, 3, 3,
    4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4,
    5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5,
    5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5,
    6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6,
    6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6,
    6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6,
    6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6,
    7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7,
    7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7,
    7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7,
    7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7,
    7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7,
    7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7,
    7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7,
    7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7
};

// 最低有效位查找表
__attribute__((section(".rodata")))
const uint8_t lsb_lookup_table[256] = {
    0, 0, 1, 0, 2, 0, 1, 0, 3, 0, 1, 0, 2, 0, 1, 0,
    4, 0, 1, 0, 2, 0, 1, 0, 3, 0, 1, 0, 2, 0, 1, 0,
    5, 0, 1, 0, 2, 0, 1, 0, 3, 0, 1, 0, 2, 0, 1, 0,
    4, 0, 1, 0, 2, 0, 1, 0, 3, 0, 1, 0, 2, 0, 1, 0,
    6, 0, 1, 0, 2, 0, 1, 0, 3, 0, 1, 0, 2, 0, 1, 0,
    4, 0, 1, 0, 2, 0, 1, 0, 3, 0, 1, 0, 2, 0, 1, 0,
    5, 0, 1, 0, 2, 0, 1, 0, 3, 0, 1, 0, 2, 0, 1, 0,
    4, 0, 1, 0, 2, 0, 1, 0, 3, 0, 1, 0, 2, 0, 1, 0,
    7, 0, 1, 0, 2, 0, 1, 0, 3, 0, 1, 0, 2, 0, 1, 0,
    4, 0, 1, 0, 2, 0, 1, 0, 3, 0, 1, 0, 2, 0, 1, 0,
    5, 0, 1, 0, 2, 0, 1, 0, 3, 0, 1, 0, 2, 0, 1, 0,
    4, 0, 1, 0, 2, 0, 1, 0, 3, 0, 1, 0, 2, 0, 1, 0,
    6, 0, 1, 0, 2, 0, 1, 0, 3, 0, 1, 0, 2, 0, 1, 0,
    4, 0, 1, 0, 2, 0, 1, 0, 3, 0, 1, 0, 2, 0, 1, 0,
    5, 0, 1, 0, 2, 0, 1, 0, 3, 0, 1, 0, 2, 0, 1, 0,
    4, 0, 1, 0, 2, 0, 1, 0, 3, 0, 1, 0, 2, 0, 1, 0
};


uint32_t InterruptDisable(void)
{
	uint32_t primask = __get_PRIMASK();//保存此时的中断开关状态
	__disable_irq();	//关闭除了NMI和fault以外的所有中断
	return primask;
}
void InterruptEnable(uint32_t status)
{
	__set_PRIMASK(status);//恢复中断的开关状态
}


void BitmapInit(Bitmap* bitmap)
{
	bitmap->bitmap = 0;
}

void BitmapSet(Bitmap* bitmap,uint32_t pos)
{
	bitmap->bitmap |= 1<<pos;
}

void BitmapClear(Bitmap* bitmap,uint32_t pos)
{
	bitmap->bitmap &= ~(1<<pos);
}

uint32_t BitmapGetLSB(Bitmap* bitmap)
{
	if (bitmap->bitmap & 0x000000FF) return lsb_lookup_table[bitmap->bitmap & 0xFF];
	if (bitmap->bitmap & 0x0000FF00) return lsb_lookup_table[(bitmap->bitmap >> 8) & 0xFF] + 8;
	if (bitmap->bitmap & 0x00FF0000) return lsb_lookup_table[(bitmap->bitmap >> 16) & 0xFF] + 16;
	return lsb_lookup_table[bitmap->bitmap >> 24] + 24;
}

tTask * FindNextReadyTask(void)
{
	uint32_t hightest_pri = BitmapGetLSB(&bitmap_Pri);
	Node * firstnode = list_first(&taskTable[hightest_pri]);
	return NODE_PARENT(firstnode,tTask,readynode);
}





//========================================================================================
uint32_t list_count (List * list)
{
	return list->nodeCount;
}

void node_init(Node * node)
{
   node->nextNode = node;
	 node->preNode =  node;
}

void list_init(List * list)
{
    list->headNode.nextNode = &(list->headNode);
	  list->headNode.preNode  = &(list->headNode);
    list->nodeCount = 0;
}

Node * list_first(List * list)
{
	  Node * node = (Node *)0;
    if(list->nodeCount != 0)    //不存在则返回0
		{
		   node = list->headNode.nextNode;
		}
    return node;
}

Node * list_last(List * list)
{
    Node * node = (Node *)0;
    if(list->nodeCount != 0)    //不存在则返回0
		{
		   node = list->headNode.preNode;//循环链表，preNode指向最后一个节点
		}
    return node;
}

Node* list_pre(List * list,Node * node)
{
	  if(node->preNode == node)
			return (Node*)0;
		
		return node->preNode;
}

Node* list_next(List * list,Node * node)
{
	  if(node->nextNode == node)
			return (Node*)0;
		
		return node->nextNode;
}

void list_removeAll(List * list)
{
    uint32_t count;
	  Node * nextNode;
	  
	  nextNode = list->headNode.nextNode;
	  //第一个结点开始  前后结点指向自己
	  for(count = list->nodeCount; count != 0; count--)
	  {
		     Node * currentNode = nextNode;
			   nextNode = nextNode->nextNode;
			   
			   currentNode->nextNode = currentNode;
			   currentNode->preNode = currentNode;
		}
		
		list->headNode.nextNode = &(list->headNode);
		list->headNode.preNode  = &(list->headNode);
		list->nodeCount = 0;
}

void list_addFirst(List * list,Node * node)
{
    node->preNode = list->headNode.nextNode->preNode;
    node->nextNode = list->headNode.nextNode;
	
	  list->headNode.nextNode->preNode = node;
	  list->headNode.nextNode = node;
	
	  list->nodeCount++;

}

void list_addLast(List * list,Node * node)
{
    node->nextNode = &(list->headNode);
    node->preNode =  list->headNode.preNode;

    list->headNode.preNode->nextNode = node;
    list->headNode.preNode = node;
	
	  list->nodeCount++;
}

Node* list_removeFirst(List * list)
{
    Node * node = (Node*) 0;
	  if(list->nodeCount != 0)
		{
		    node = list->headNode.nextNode;
		    node->nextNode->preNode = &(list->headNode);
		    list->headNode.nextNode = node->nextNode;
			  list->nodeCount--;
		}
		return node;
}

void list_insertAfter(List * list,Node * nodeAfter,Node * nodetoInsert)
{
		nodetoInsert->preNode = nodeAfter;
	  nodetoInsert->nextNode = nodeAfter->nextNode;
	
	  nodeAfter->nextNode->preNode = nodetoInsert;
    nodeAfter->nextNode = nodetoInsert;

    list->nodeCount++;
}

void list_remove(List * list,Node * node)
{
    node->preNode->nextNode = node->nextNode;
	  node->nextNode->preNode = node->preNode;
	  list->nodeCount--;
}

void list_addReadyList(tTask* task)
{
		list_addLast(&taskTable[task->pri],&task->readynode);
		BitmapSet(&bitmap_Pri,task->pri);
}

void list_removeReadyList(tTask * task)
{
	  list_remove(&taskTable[task->pri],&task->readynode);                   
    if(list_count(&taskTable[task->pri]) == 0)
			BitmapClear(&bitmap_Pri,task->pri);			//当该优先级对应的就绪队列没有任务时才可以清除位图的对应位
}

void list_addDelayList(tTask* task,uint32_t delay)
{
	 list_addLast(&delayList,&task->delaynode);
	 task->delayticks = delay;
	 task->status |= TASK_STATE_DELAY;
}

void list_removeDelayList(tTask* task)
{
		list_remove(&delayList,&task->delaynode);
		task-> status &= ~TASK_STATE_DELAY;
}