#include "kernel.h"

void mailbox_init(Mailbox* mailbox, uint32_t maxMessages) {
    list_init(&mailbox->msgQueue);
    list_init(&mailbox->waitQueue);
    mailbox->maxMessages = maxMessages;
}


int mailbox_post(Mailbox* mailbox, void* msg) {
    uint32_t status = InterruptDisable();
    
    if (list_count(&mailbox->msgQueue) < mailbox->maxMessages) {
        // 创建并添加消息到消息队列
        Message* message = (Message*)malloc(sizeof(Message));
        if (message == NULL) {
            InterruptEnable(status);
            return -1; // 内存分配失败
        }
        message->data = msg;
        node_init(&message->node);
        list_addLast(&mailbox->msgQueue, &message->node);
        
        // 检查是否有等待接收的任务
        if (list_count(&mailbox->waitQueue) > 0) {
            Node* waitNode = list_removeFirst(&mailbox->waitQueue);
            tTask* task = NODE_PARENT(waitNode, tTask, mailboxNode);
            list_addReadyList(task);
            //task->status = TASK_READY;
        }
        
        InterruptEnable(status);
        return 0; // 发送成功
    } else {
        // 邮箱已满，发送失败（也可以选择阻塞任务）
        return -1; // 邮箱已满
        InterruptEnable(status);
    }
}


void* mailbox_fetch(Mailbox* mailbox) {
    uint32_t status = InterruptDisable();
    
    if (list_count(&mailbox->msgQueue) > 0) {
        // 从消息队列中取出第一个消息
        Node* msgNode = list_removeFirst(&mailbox->msgQueue);
        Message* message = NODE_PARENT(msgNode, Message, node);
        void* data = message->data;
        free(message);
        
        InterruptEnable(status);
        return data; // 返回消息数据
    } else {
        // 邮箱为空，将当前任务加入等待接收队列并阻塞
        list_addLast(&mailbox->waitQueue, &currentTask->mailboxNode);
        list_removeReadyList(currentTask);
        //currentTask->status = TASK_BLOCKED;
        
        InterruptEnable(status);
        TasksChed();
        return NULL; // 被阻塞，未接收到消息
    }
}

