#include<stdio.h>
#include<stdint.h>

static uint32_t tick = 0;


typedef enum {
	READY,
	RUNNING,
	BLOCKED
}task_state_t;


typedef struct tcb{
	char name[16];
	int id;
	int priority;
	task_state_t state;
	void (*fn)(void *arg);
	void *arg;
	uint32_t wake_tick;
	struct tcb *next;

}tcb_t;

typedef struct node {
	int value;
	struct node *next;
}node_t;

static tcb_t *current;

void task_delay(uint32_t ticks){
	current->state = BLOCKED;
	current->wake_tick = tick +ticks;
}

void led(void *arg){
	printf("LED Blink task running\n");
	(void)arg;
	task_delay(2);
}

void temp(void *arg){
	printf("The temperature is normal room temperature\n");
	(void)arg;

}

void pressure (void *arg){
	printf("The pressure is out of the roof\n");
	(void)arg;

}

void schedule_run(tcb_t *tasks , size_t n , int rounds){
	//(void)rounds;
	for (int j=0 ; j < rounds ; j++){
		tick++;
		printf("----tick %d----\n",tick);
		tcb_t *tasksjr = tasks;
		for (size_t i =0 ; i < n; i++){
			if (tasksjr-> state == BLOCKED && tick >= (tasksjr->wake_tick)){
				tasksjr->state = READY;
			}
			if(tasksjr->state == READY){
				current = tasksjr;
				tasksjr->fn(tasksjr->arg);
			}
			tasksjr = tasksjr -> next;
		}
	
	}
}
int main (void) {
	tcb_t tasks [] = {
		{ .name = "Vinil", .id = 0 , .priority =0, .state = READY , .fn = temp, .arg = NULL, .next = &tasks[1]},
		{ .name = "Vinil1", .id = 1 , .priority =1, .state = READY , .fn = led, .arg = NULL, .next = &tasks[2]},
		{ .name = "Vinil2", .id = 2 , .priority =2, .state = READY , .fn = pressure, .arg = NULL , .next = NULL}
	};
//	printf("name = %s\nid = %d\n priority =%d\n state = %d\n",first.name,first.id,first.priority,first.state);
	tcb_t *p = tasks;
	(void)*p;
//	printf("name = %s\nid = %d\n priority =%d\n state = %d",p->name,p->id,p->priority,p->state);
	//first.fn(tasks->arg);
	//p->fn(tasks->arg);
	tcb_t *head = &tasks[0];
	size_t length = sizeof(tasks) / sizeof(tasks[0]);
	int rounds = 6;
	schedule_run(head,length,rounds);
	return 0;
}
