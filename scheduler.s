    .syntax unified       // 使用统一汇编语法（ARM/Thumb指令统一格式）
    .thumb                // 使用 Thumb 指令集（Cortex-M 内核通常是Thumb模式）
    .thumb_func           // 指明接下来定义的是一个 Thumb 函数

    // 声明在其他文件中定义的全局变量和函数
    .extern currentTsak
    .extern nextTask 

    .global PendSV_Handler  // 将 PendSV_Handler 符号导出为全局可见
	//.type PendSV_Handler, %function
    .thumb_func             // 再次声明函数属性(有些工具链可能要求)
	
	PendSV_Handler:

		mrs r0,PSP//R0 = PSP
		cbz r0,nosave//若psp为0，说明是第一个程序，不需要保存上下文，直接恢复寄存器即可
		
		//以下是非第一个任务时，需要进行常规的上下文保存，
		//需要保存除了xpsr，pc，lr，r12，r0-r3以外的其他
		//寄存器，以及一些其他的任务数据。
		
		stmdb r0!,{r4-r11}		//将r4-r11保存至任务上下文存储栈
		
		ldr r1, =currentTask	//先取currentTask指针
		ldr r1, [r1]			//解引用currentTask，得到任务的结构体
		str r0, [r1]			//任务结构体的第一个成员就是上下问存储栈的指针直接解引用，并更新保存r4-r11后的新值
		
		//以下片段完成将currentTask指向任务结构变为nextTask指向的任务，及任务结构体的切换
		nosave:
		ldr r0, =currentTask	//取currentTask指针
		ldr r1, =nextTask		//取地址
		ldr r2, [r1]			//解引用取nexttask指向的任务结构体
		str r2, [r0]			//经由r2给，解引用currentTask指向的任务结构体，至此完成next任务结构体向current任务结构的切换
		
		ldr r0, [r2] 			//取下一个task结构的第一个成员，即每个任务的stack指针
		ldmia r0!, {r4-r11}		//将stack中的r4-r11值恢复到寄存器r4-r11
		
		msr PSP, r0  // PSP = R0，此时的r0指向任务栈的最后一个元素，等待返回时，内核自动恢复剩余的寄存器，即xpsr，pc，lr，r12，r0-r3
		orr lr, lr, #0x04 //设置返回任务时使用PSP
 		bx lr
