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
		while (cur != NULL && tick >= cur -> wake_tick){
			next = cur -> next;
			cur ->  state = READY;
			list_remove(&delayed_head,cur);
			list_push_back(&ready_head,cur);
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
void key_scan(void *arg){
	printf("key : sampling the key\n");
	(void)arg;
	task_delay(1);

}
void sidetone(void *arg){
	printf("sidetone  : buzzer follows the key\n");
	(void)arg;
	task_delay(2);
}

void decoder(void *arg){
	printf("decoder : dots/dashes to letters\n");
	(void)arg;
	task_delay(5);
}

void display(void *arg){
	printf("display : refreshing the screen\n");
	(void)arg;
	task_delay(20);
}
void uart_log(void *arg){
	printf("log : sending text to the  pc\n");
	(void)arg;
	task_delay(50);
}
int main(void){
	tcb_t tasks[] = {
		{.name = "KEY SCAN" , .state = READY , .fn = key_scan , .arg = NULL },
		{.name = "SIDE TONE" , .state = READY , .fn = sidetone , .arg = NULL },
		{.name = "DECODER" , .state = READY , .fn = decoder , .arg = NULL },	
		{.name = "DISPLAY" , .state = READY , .fn = display , .arg = NULL },
		{.name = "UART LOG" , .state = READY , .fn = uart_log , .arg = NULL }	
	};
	list_push_back(&ready_head,&tasks[0]);
	list_push_back(&ready_head,&tasks[1]);
	list_push_back(&ready_head,&tasks[2]);
	int rounds = 100;
	schedule_run(rounds);
	printf("THE SORTED LIST \n");
	list_print(delayed_head);

}
