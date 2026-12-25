#include <stdio.h>

#define MAX 500

struct PrintQueue{
	char jobs[MAX];
    int front;
    int rear;
};

void initQueue(struct PrintQueue *q){
	q->front=0;
	q->rear=-1;
}

int isEmpty(struct PrintQueue *q){
	if(q->rear < q->front) return 1;
	return 0;
}

void enqueue(struct PrintQueue *q, char c){
	if(q->rear < MAX-1){
		q->rear++;
		q->jobs[q->rear] = c;
	}
}

char dequeue(struct PrintQueue *q){
	if(isEmpty(q)){
		return '\0';
	}
	char popped = q->jobs[q->front];
	q->front++;
	return popped;
}

int main(){
	
	struct PrintQueue q;
	initQueue(&q);
	int ch;
	
	FILE *f = fopen("jobs.txt","r");
	if(f==NULL){
	    printf("DNE");
	    return -1;
    }
    
    while( (ch = fgetc(f)) != EOF){
    	if(ch=='P'){
    		if(isEmpty(&q)){
    			printf("Error: Queue is empty\n");
    			break;
			}else{
				char b = dequeue(&q);
				printf("Printing: %c\n",b);
			}
		}else if(ch=='\n'){
			continue;
		}else{
			enqueue(&q,ch);
		}
	}
    
    if(!isEmpty(&q)){
    	printf("Remaining jobs exist.");
	}
    fclose(f);
	return 0;
}
