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

static tcb_t *ready_head  = NULL;
static tcb_t *delayed_head = NULL;

void list_push_front(tcb_t **head , tcb_t *t){
	if(*head == NULL){
		*head = t;
		t->next = NULL;
	} else {
		t->next = *head;
		*head = t;
	}
}

void list_push_back(tcb_t  **head, tcb_t *t){
	tcb_t *cur = *head;
	if (*head == NULL){
		*head = t;
	} else {
		while (cur->next != NULL){
			cur = cur -> next ;
		}
	cur -> next = t;
	}
	t -> next = NULL;

}

void list_remove(tcb_t **head,tcb_t *t){
	tcb_t * cur = *head;
	tcb_t *prev = NULL;
	while (cur != NULL){
		if (cur == t){
			if (prev == NULL){
				*head = cur -> next;
			} else {
				prev -> next = cur -> next;
			}
			cur -> next = NULL;
			return;
		}
		prev = cur;
		cur  = cur -> next;
	}

}
void list_insert_sorted(tcb_t *t){
	tcb_t * cur = delayed_head;
	tcb_t *prev = NULL;
	while(cur !=NULL && cur->wake_tick <= t -> wake_tick){
		prev = cur;
		cur = cur -> next;
	}
	t ->  next = cur;
	if (prev== NULL){
		delayed_head = t;
	}else {
		prev -> next = t;
	}
}
void list_print(const tcb_t *head){
	const tcb_t  * cur = head;
	while (cur !=  NULL){
		printf("%s\n",cur->name);
		cur = cur ->  next;
	}
	
}
void task_delay(uint32_t ticks){
	current->state = BLOCKED;
	current->wake_tick = tick +ticks;
	list_remove(&ready_head,current);
	list_insert_sorted(current);
}

void led(void *arg){
	printf("LED Blink task running\n");
	(void)arg;
	task_delay(12);
}

void temp(void *arg){
	printf("The temperature is normal room temperature\n");
	(void)arg;
	task_delay(5);

}

void pressure (void *arg){
	printf("The pressure is out of the roof\n");
	(void)arg;
	task_delay(7);

}

void schedule_run(int rounds){
	//(void)rounds;
	for (int j=0 ; j < rounds ; j++){
		tick++;
		printf("----tick %d----\n",tick);
		tcb_t *cur = delayed_head;
		tcb_t  *next = NULL;
		while (cur != NULL){
			next  = cur  -> next;
			if (tick >= (cur ->wake_tick)){
				cur->state = READY;
				list_remove(&delayed_head,cur);
				list_push_back(&ready_head,cur);

			}
			cur = next;
		}
		cur = ready_head;
		next =NULL;
		while(cur != NULL){
			next  = cur -> next;
			current = cur;
			cur->fn(cur->arg);
			cur = next;
		
		}
	
	}
}

int main (void) {
	tcb_t tasks [] = {
		{ .name = "temperature", .id = 0 , .priority =0, .state = READY , .fn = temp, .arg = NULL},
		{ .name = "led", .id = 1 , .priority =1, .state = READY , .fn = led, .arg = NULL},
		{ .name = "pressure", .id = 2 , .priority =2, .state = READY , .fn = pressure, .arg = NULL}
	};
//	printf("name = %s\nid = %d\n priority =%d\n state = %d\n",first.name,first.id,first.priority,first.state);
	tcb_t *p = tasks;
	(void)*p;
//	printf("name = %s\nid = %d\n priority =%d\n state = %d",p->name,p->id,p->priority,p->state);
	//first.fn(tasks->arg);
	//p->fn(tasks->arg);
	//tcb_t *head = NULL;
	list_push_front(&ready_head,&tasks[0]);
	list_push_front(&ready_head,&tasks[1]);
	//list_remove(&head,&tasks[0]);
	list_push_front(&ready_head,&tasks[2]);
	size_t length = sizeof(tasks) / sizeof(tasks[0]);
	(void)length;
	int rounds = 50;
	schedule_run(rounds);

	printf("Test for the sorted list \n");
	tasks[2].wake_tick = 7;
	tasks[1].wake_tick = 12;
	tasks[0].wake_tick = 5;


	list_print(delayed_head);

	return 0;
}
