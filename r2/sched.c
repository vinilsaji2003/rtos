#include<stdio.h>
#include<stdint.h>


typedef  enum {
	READY,
	RUNNING,
	BLOCKED
}task_state_t;


typedef struct tcb_t {
	char name[16];
	task_state_t state;
	void(*fn)(void *arg);
	void *arg;
	uint32_t wake_tick;
	struct tcb_t *next;


}tcb_t;

static tcb_t *current;
static uint32_t tick = 0;
static tcb_t * ready_head = NULL;
static tcb_t * delayed_head = NULL;

void list_push_back(tcb_t **head , tcb_t *t){
	tcb_t * cur = *head;
	if (*head == NULL){
		*head = t;
	} else {
		while (cur -> next != NULL){
			cur = cur -> next;
		}
		cur -> next = t;
	}
	t -> next = NULL;
}

void list_remove(tcb_t **head , tcb_t *t){
	tcb_t * cur = *head;
	tcb_t *prev = NULL;
	while(cur != NULL){
		if (cur == t){
			if (prev == NULL){
				*head =  cur ->  next;
			} else {
				prev -> next = cur -> next;
			}
			cur -> next = NULL;
			return;
		}
		prev = cur ;
		cur = cur ->  next;
	}
}

void list_insert_sorted(tcb_t **head, tcb_t *t){
	tcb_t *cur = *head;
	tcb_t *prev =  NULL;
	while(cur != NULL && cur -> wake_tick <= t -> wake_tick){
		prev = cur;
		cur = cur -> next;
	}
	if (prev == NULL){
		*head  = t;
	} else {
		prev->next = t;
	}
	t -> next = cur;	
}

void list_print(tcb_t *head){
	tcb_t *cur = head;
	while (cur != NULL){
		printf("%s",cur-> name);
		cur = cur-> next;
	}
}

void task_delay(uint32_t ticks){
	current -> state = BLOCKED;
	current -> wake_tick = tick + ticks;
	list_remove(&ready_head,current);
	list_insert_sorted(&delayed_head,current);
}

void schedule_run(int rounds){
	for(int i =0 ; i < rounds ; i++ ){
		tick++;
		printf("-----tick %d------\n",tick);
		tcb_t * cur = delayed_head;
		tcb_t * next = NULL;
		while (cur != NULL){
			next = cur -> next;
			if(tick >= cur -> wake_tick){
				cur ->  state = READY;
				list_remove(&delayed_head,cur);
				list_push_back(&ready_head,cur);
			}
			cur = next;
		}
		cur = ready_head;
		while(cur != NULL){
			next =  cur ->  next;
			current = cur;
			cur->fn(cur-> arg);
			cur = next;
		}
	}
}
void temp(void *arg){
	printf("The temperature is on another level\n");
	(void)arg;
	task_delay(5);

}
void pressure(void *arg){
	printf("The pressure here is ravishing\n");
	(void)arg;
	task_delay(7);
}

void led(void *arg){
	printf("The led  glows like stars in the night sky\n");
	(void)arg;
	task_delay(12);
}

int main(void){
	tcb_t tasks[] = {
		{.name = "temp" , .state = READY , .fn = temp , .arg = NULL },
		{.name = "pressure" , .state = READY , .fn = pressure , .arg = NULL },
		{.name = "led" , .state = READY , .fn = led , .arg = NULL }	
	};
	list_push_back(&ready_head,&tasks[0]);
	list_push_back(&ready_head,&tasks[1]);
	list_push_back(&ready_head,&tasks[2]);
	int rounds = 50;
	schedule_run(rounds);
	printf("THE SORTED LIST \n");
	list_print(delayed_head);

}
