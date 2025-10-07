#include "kernel.h"

void sem_init(Semaphore* sem, int value) {
    sem->count = value;
		list_init(&(sem->waitingList));
}

void sem_wait(Semaphore* sem) {
    uint32_t status = InterruptDisable();
    
    sem->count--;
    if (sem->count < 0) {
        // 将当前任务加入信号量的等待队列
        list_addLast(&sem->waitingList, &(currentTask->semaphoreNode));
        // 从就绪队列移除当前任务
        list_removeReadyList(currentTask);
        // 设置任务状态为阻塞（假设有一个标志位表示任务状态）
        //currentTask->status = TASK_BLOCKED;
        // 进行任务切换
        InterruptEnable(status);
        TasksChed();
    } else {
        // 如果信号量可用，继续执行
        InterruptEnable(status);
    }
}

void sem_signal(Semaphore* sem) {
    uint32_t status = InterruptDisable();
    
    sem->count++;
    if (sem->count <= 0) {
        // 从等待队列中取出一个任务
        Node* node = list_removeFirst(&sem->waitingList);
        if (node != (Node*) 0) {
            tTask* task = NODE_PARENT(node, tTask, semaphoreNode);
            // 将任务移至就绪队列
            list_addReadyList(task);
            // 设置任务状态为就绪（假设有一个标志位表示任务状态）
            //task->status = TASK_READY;
        }
    }
    
    InterruptEnable(status);
}
