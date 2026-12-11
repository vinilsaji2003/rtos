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


static tcb_t *current;
void list_push_front(tcb_t **head , tcb_t *t){
	if(*head == NULL){
		*head = t;
		t->next = NULL;
	} else {
		t->next = *head;
		*head = t;
	}
}

void list_remove(tcb_t **head,tcb_t *t){
	tcb_t * cur = *head;
	tcb_t *prev = NULL;
	while (cur != NULL){
		if (cur == t){
			if (prev == NULL){
				*head = NULL;
				cur = NULL;
			} else {
				
			}
		}
	}

}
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

void schedule_run(tcb_t *tasks , int rounds){
	//(void)rounds;
	for (int j=0 ; j < rounds ; j++){
		tick++;
		printf("----tick %d----\n",tick);
		tcb_t *tasksjr = tasks;
		while (tasksjr != NULL){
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
		{ .name = "Vinil", .id = 0 , .priority =0, .state = READY , .fn = temp, .arg = NULL},
		{ .name = "Vinil1", .id = 1 , .priority =1, .state = READY , .fn = led, .arg = NULL},
		{ .name = "Vinil2", .id = 2 , .priority =2, .state = READY , .fn = pressure, .arg = NULL}
	};
//	printf("name = %s\nid = %d\n priority =%d\n state = %d\n",first.name,first.id,first.priority,first.state);
	tcb_t *p = tasks;
	(void)*p;
//	printf("name = %s\nid = %d\n priority =%d\n state = %d",p->name,p->id,p->priority,p->state);
	//first.fn(tasks->arg);
	//p->fn(tasks->arg);
	tcb_t *head = NULL;
	list_push_front(&head,&tasks[0]);
	list_push_front(&head,&tasks[1]);
	list_remove(&head,&tasks[0]);
	list_push_front(&head,&tasks[2]);
	size_t length = sizeof(tasks) / sizeof(tasks[0]);
	(void)length;
	int rounds = 6;
	schedule_run(head,rounds);
	return 0;
}
